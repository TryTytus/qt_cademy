import asyncio
import json
import os
import re
import shutil
import sqlite3
import tempfile
import time
from contextlib import asynccontextmanager, suppress
from pathlib import Path
from uuid import UUID, uuid4

from fastapi import FastAPI, HTTPException, Request
from fastapi.responses import FileResponse
from fastapi.staticfiles import StaticFiles
from starlette.middleware.trustedhost import TrustedHostMiddleware
from server import fast

ROOT = Path(__file__).resolve().parents[1]
DATA = Path(os.environ.get("QT_LAB_DATA", ROOT / ".qt-lab")).resolve()
IMAGE = "qt-lab-compiler:6.8.3"
ASSETS = fast.ASSETS
PORT = 8000
PREVIEW_PORT = 8001
ORIGINS = {f"http://{host}:{port}" for host in ("127.0.0.1", "localhost")
           for port in (PORT, 5173)}
MAX_SOURCE = 64 * 1024
BUILD_TIMEOUT = 180


async def run_compiler(name, source_file, output, on_output):
    try:
        proc = await asyncio.create_subprocess_exec(
            "docker", "run", "--pull=never", "--rm", "--name", name,
            "--platform", "linux/amd64", "--network", "none", "--read-only",
            "--cap-drop=ALL", "--security-opt=no-new-privileges",
            "--pids-limit", "128", "--memory", "2g", "--cpus", "2",
            "--user", f"{os.getuid()}:{os.getgid()}",
            "--tmpfs", "/tmp:rw,exec,nosuid,size=768m,mode=1777",
            "--mount", f"type=bind,src={source_file},dst=/input.cpp,readonly",
            "--mount", f"type=bind,src={ROOT / 'compiler/compile.sh'},dst=/opt/compile.sh,readonly",
            "--mount", f"type=bind,src={output},dst=/output", IMAGE, "/input.cpp",
            stdin=asyncio.subprocess.DEVNULL, stdout=asyncio.subprocess.PIPE,
            stderr=asyncio.subprocess.STDOUT,
        )
    except FileNotFoundError:
        raise RuntimeError("Brak Dockera na serwerze. Uruchom skrypt instalacyjny setup.sh.") from None

    log = bytearray()
    try:
        async with asyncio.timeout(BUILD_TIMEOUT):
            while chunk := await proc.stdout.read(8192):
                log.extend(chunk)
                del log[:-32000]
                if on_output:
                    on_output(chunk)
            code = await proc.wait()
    except TimeoutError:
        detail = log.decode(errors="replace").strip() or "Brak wyjścia z kontenera."
        raise RuntimeError(f"Przekroczono limit {BUILD_TIMEOUT} s. Ostatni log:\n{detail}") from None
    finally:
        if proc.returncode is None:
            proc.kill()
            cleanup = await asyncio.create_subprocess_exec(
                "docker", "rm", "-f", name, stdout=asyncio.subprocess.DEVNULL,
                stderr=asyncio.subprocess.DEVNULL)
            await asyncio.wait_for(cleanup.wait(), 15)
            await proc.communicate()
    if code:
        raise RuntimeError(log.decode(errors="replace").strip() or f"Kompilator zwrócił kod {code}.")


async def compile_source(build_id, source, output, on_output=None):
    output.mkdir()
    with tempfile.TemporaryDirectory(dir=output.parent) as temp:
        source_file = Path(temp) / "main.cpp"
        source_file.write_bytes(source.encode())
        await run_compiler(f"qt-lab-{build_id}", source_file, output, on_output)
    for filename in ASSETS:
        asset = output / filename
        if asset.is_symlink() or not asset.is_file() or not asset.stat().st_size:
            raise RuntimeError(f"Brak poprawnego pliku {filename} w wyniku kompilacji.")
    with (output / "lesson.wasm").open("rb") as module:
        if module.read(8) != b"\0asm\x01\0\0\0":
            raise RuntimeError("Niepoprawny moduł WebAssembly.")


def expire(db):
    expired = db.execute("""
        SELECT id FROM builds WHERE state IN ('succeeded','failed') AND
        (created < ? OR id NOT IN (SELECT id FROM builds ORDER BY created DESC LIMIT 32))
    """, (time.time() - 3600,)).fetchall()
    for (build_id,) in expired:
        shutil.rmtree(DATA / build_id, ignore_errors=True)
        db.execute("DELETE FROM builds WHERE id=?", (build_id,))


async def work(db, signal, mode):
    while True:
        expire(db)
        row = db.execute("SELECT id, source FROM builds WHERE state='queued' AND mode=? ORDER BY created LIMIT 1",
                         (mode,)).fetchone()
        if row is None:
            signal.clear()
            with suppress(TimeoutError):
                await asyncio.wait_for(signal.wait(), 60)
            continue
        build_id, source = row
        db.execute("UPDATE builds SET state='building' WHERE id=?", (build_id,))
        try:
            if mode == "fast":
                await fast.compile_source(source, DATA / build_id)
            else:
                await compile_source(build_id, source, DATA / build_id)
        except Exception as error:
            diagnostic = "Przekroczono czas kompilacji." if isinstance(error, TimeoutError) else str(error)
            shutil.rmtree(DATA / build_id, ignore_errors=True)
            db.execute("UPDATE builds SET state='failed', log=?, source='' WHERE id=?", (diagnostic, build_id))
        else:
            db.execute("UPDATE builds SET state='succeeded', source='' WHERE id=?", (build_id,))


@asynccontextmanager
async def lifespan(app):
    DATA.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(DATA / "queue.sqlite", isolation_level=None)
    db.execute("""CREATE TABLE IF NOT EXISTS builds (
        id TEXT PRIMARY KEY, created REAL, source TEXT, state TEXT, log TEXT DEFAULT ''
    )""")
    columns = {row[1] for row in db.execute("PRAGMA table_info(builds)")}
    if "mode" not in columns:
        db.execute("ALTER TABLE builds ADD COLUMN mode TEXT NOT NULL DEFAULT 'docker'")
    if "cache_key" not in columns:
        db.execute("ALTER TABLE builds ADD COLUMN cache_key TEXT")
    db.execute("CREATE INDEX IF NOT EXISTS build_cache ON builds(cache_key, state)")
    db.execute("CREATE TABLE IF NOT EXISTS lesson_saves (id TEXT PRIMARY KEY, source TEXT NOT NULL)")
    db.execute("UPDATE builds SET state='failed', log='Serwer przerwał kompilację.', source='' WHERE state='building'")
    app.state.db = db
    app.state.signals = {mode: asyncio.Event() for mode in ("docker", "fast")}
    workers = [asyncio.create_task(work(db, signal, mode)) for mode, signal in app.state.signals.items()]
    try:
        yield
    finally:
        for worker in workers:
            worker.cancel()
        await asyncio.gather(*workers, return_exceptions=True)
        db.close()


api = FastAPI(lifespan=lifespan, docs_url=None, redoc_url=None)
preview = FastAPI(docs_url=None, redoc_url=None)
for app in (api, preview):
    app.add_middleware(TrustedHostMiddleware, allowed_hosts=["127.0.0.1", "localhost"])


def check_origin(request):
    if request.headers.get("origin") not in ORIGINS | {None}:
        raise HTTPException(403, "Niedozwolone źródło żądania.")


async def read_source(request, *, allow_empty=False):
    check_origin(request)
    if request.headers.get("content-type", "").split(";")[0] != "application/json":
        raise HTTPException(415, "Wymagany JSON.")
    body = bytearray()
    async for chunk in request.stream():
        if len(body) + len(chunk) > MAX_SOURCE * 6 + 512:
            raise HTTPException(413, "Za duży plik.")
        body.extend(chunk)
    try:
        payload = json.loads(body)
        source = payload["source"]
        if not isinstance(source, str) or len(source.encode()) > MAX_SOURCE or (not allow_empty and not source.strip()):
            raise ValueError()
    except (ValueError, KeyError, TypeError, RecursionError):
        raise HTTPException(422, "Podaj kod C++ o rozmiarze do 64 KiB.") from None
    return source


def check_lesson_id(lesson_id):
    if not re.fullmatch(r"[a-z][a-z0-9-]{0,63}", lesson_id):
        raise HTTPException(404, "Nieznana lekcja.")


@api.get("/api/lessons/{lesson_id}/save")
async def get_lesson_save(lesson_id: str):
    check_lesson_id(lesson_id)
    row = api.state.db.execute("SELECT source FROM lesson_saves WHERE id=?", (lesson_id,)).fetchone()
    return {"source": row[0] if row else None}


@api.put("/api/lessons/{lesson_id}/save")
async def put_lesson_save(lesson_id: str, request: Request):
    check_lesson_id(lesson_id)
    source = await read_source(request, allow_empty=True)
    api.state.db.execute("INSERT INTO lesson_saves (id,source) VALUES (?,?) "
                         "ON CONFLICT(id) DO UPDATE SET source=excluded.source", (lesson_id, source))
    return {"source": source}


@api.delete("/api/lessons/{lesson_id}/save")
async def delete_lesson_save(lesson_id: str, request: Request):
    check_lesson_id(lesson_id)
    check_origin(request)
    api.state.db.execute("DELETE FROM lesson_saves WHERE id=?", (lesson_id,))
    return {"source": None}


@api.post("/api/builds", status_code=202)
@api.post("/api/builds/fast", status_code=202)
async def submit(request: Request):
    source = await read_source(request)
    db = api.state.db
    mode = "fast" if request.url.path == "/api/builds/fast" else "docker"
    cache_key = None
    if mode == "fast":
        try:
            cache_key = fast.source_key(source)
        except RuntimeError as err:
            raise HTTPException(503, str(err)) from None
        row = db.execute("""SELECT id,state FROM builds WHERE cache_key=? AND mode='fast'
                            AND state IN ('queued','building','succeeded') AND created>?
                            ORDER BY created DESC LIMIT 1""", (cache_key, time.time() - 3600)).fetchone()
        if row and row[1] in ("queued", "building"):
            return {"buildId": row[0], "state": row[1]}
        if row and all((DATA / row[0] / name).is_file() for name in ASSETS):
            db.execute("UPDATE builds SET created=? WHERE id=?", (time.time(), row[0]))
            return {"buildId": row[0], "cached": True, **await status(UUID(row[0]))}
    if db.execute("SELECT count(*) FROM builds WHERE mode=? AND state IN ('queued','building')", (mode,)).fetchone()[0] >= 5:
        raise HTTPException(429, "Kolejka jest pełna. Spróbuj ponownie za chwilę.")
    build_id = str(uuid4())
    db.execute("INSERT INTO builds (id,created,source,state,mode,cache_key) VALUES (?,?,?,'queued',?,?)",
               (build_id, time.time(), source, mode, cache_key))
    api.state.signals[mode].set()
    return {"buildId": build_id, "state": "queued"}


@api.get("/api/builds/{build_id}")
async def status(build_id: UUID):
    row = api.state.db.execute("SELECT state,log FROM builds WHERE id=?", (str(build_id),)).fetchone()
    if row is None:
        raise HTTPException(404, "Wynik wygasł lub nie istnieje.")
    return {"state": row[0], "diagnostics": row[1],
            "previewUrl": f"http://127.0.0.1:{PREVIEW_PORT}/{build_id}/lesson.html" if row[0] == "succeeded" else None}


@preview.get("/{build_id}/{filename}")
async def artifact(build_id: UUID, filename: str):
    path = DATA / str(build_id) / filename
    if filename not in ASSETS or path.is_symlink() or not path.is_file():
        raise HTTPException(404)
    return FileResponse(path, headers={"X-Content-Type-Options": "nosniff",
        "Cache-Control": "private, max-age=3600, immutable",
        "Content-Security-Policy": "default-src 'self'; script-src 'self' 'unsafe-inline' 'wasm-unsafe-eval'; "
        "style-src 'self' 'unsafe-inline'; img-src 'self' data:; connect-src 'self'; object-src 'none'; "
        "base-uri 'none'; form-action 'none'; frame-ancestors " + " ".join(sorted(ORIGINS))})


@api.get("/qt")
@api.get("/qt/")
async def lesson():
    return FileResponse(ROOT / "dist/index.html")


api.mount("/", StaticFiles(directory=ROOT / "dist", html=True, check_dir=False))
