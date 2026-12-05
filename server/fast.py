"""Incremental Qt/WASM builds using the local macOS SDK."""
import asyncio
import fcntl
import hashlib
import json
import os
import shutil
import signal
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SDK = ROOT / ".qt-fast"
PROFILE = ROOT / "compiler" / "fast.sb"
ASSETS = ("lesson.html", "lesson.js", "lesson.wasm", "qtlogo.svg", "qtloader.js")
TIMEOUT = 180


def installed_kit():
    try:
        return json.loads((SDK / "kit.json").read_text())
    except FileNotFoundError:
        raise RuntimeError("Uruchom ./setup-fast.sh na Macu, aby przygotować szybki build.") from None


def source_key(source):
    generation = installed_kit()["generation"]
    return hashlib.sha256((generation + "\0" + source).encode()).hexdigest()


def publish(build, output):
    with tempfile.TemporaryDirectory(dir=output.parent) as temp:
        stage = Path(temp) / "preview"
        stage.mkdir()
        for name in ASSETS:
            asset = build / name
            if asset.is_symlink() or not asset.is_file() or asset.stat().st_size == 0:
                raise RuntimeError(f"Brak pliku podglądu: {name}")
            shutil.copyfile(asset, stage / name)
        with (stage / "lesson.wasm").open("rb") as module:
            if module.read(8) != b"\0asm\x01\0\0\0":
                raise RuntimeError("Niepoprawny moduł WebAssembly.")
        stage.rename(output)


async def compile_source(source, output):
    kit = installed_kit()
    build = SDK / "build"
    temp = SDK / "tmp"
    env = {**kit["env"], "PATH": kit["path"], "HOME": str(temp), "TMPDIR": str(temp),
           "EM_FROZEN_CACHE": "1", "PYTHONDONTWRITEBYTECODE": "1", "LANG": "en_US.UTF-8"}
    log = bytearray()
    with (SDK / "build.lock").open("a") as lock:
        try:
            async with asyncio.timeout(TIMEOUT):
                while True:
                    try:
                        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
                        break
                    except BlockingIOError:
                        await asyncio.sleep(0.1)
                # Retain Ninja dependencies and all outputs of the last successful link.
                path = SDK / "src/main.cpp"
                contents = source.encode()
                if path.read_bytes() != contents:
                    path.write_bytes(contents)
                proc = await asyncio.create_subprocess_exec(
                    "/usr/bin/sandbox-exec", "-D", f"SDK={SDK}", "-D", f"BUILD={build}",
                    "-D", f"TEMP={temp}", "-f", PROFILE, kit["ninja"], "-C", build, "lesson",
                    env=env, cwd=build, stdin=asyncio.subprocess.DEVNULL,
                    stdout=asyncio.subprocess.PIPE, stderr=asyncio.subprocess.STDOUT,
                    start_new_session=True)
                try:
                    while chunk := await proc.stdout.read(8192):
                        log.extend(chunk)
                        del log[:-32000]
                    if await proc.wait():
                        raise RuntimeError(log.decode(errors="replace").strip() or "Błąd kompilatora.")
                finally:
                    if proc.returncode is None:
                        try:
                            os.killpg(proc.pid, signal.SIGKILL)
                        except ProcessLookupError:
                            pass
                        await proc.communicate()
                await asyncio.to_thread(publish, build, output)
        except TimeoutError:
            raise RuntimeError(f"Przekroczono limit {TIMEOUT} s.\n{log.decode(errors='replace')}") from None
