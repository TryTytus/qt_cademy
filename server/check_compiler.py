"""Verify the installed container under the same restrictions as API builds."""
import asyncio
import hashlib
import sys
import tempfile
from pathlib import Path
from uuid import uuid4

from server.app import DATA, ROOT, compile_source


def show_output(chunk):
    sys.stdout.buffer.write(chunk)
    sys.stdout.buffer.flush()


async def check():
    DATA.mkdir(parents=True, exist_ok=True)
    source = (ROOT / "compiler/main.cpp").read_text()
    with tempfile.TemporaryDirectory(dir=DATA) as directory:
        outputs = []
        for step in (1, 2):
            dest = Path(directory) / str(step)
            print(f"Test {step}/3: kompilacja licznika (+{step})", flush=True)
            await compile_source(str(uuid4()), source.replace("count += 1", f"count += {step}"), dest, show_output)
            with (dest / "lesson.wasm").open("rb") as module:
                outputs.append(hashlib.file_digest(module, "sha256").digest())
        if outputs[0] == outputs[1]:
            raise RuntimeError("Zmiana przyrostu nie zmieniła modułu WASM.")
        print("Test 3/3: diagnostyka błędu składni", flush=True)
        try:
            await compile_source(str(uuid4()), source.replace("count += 1;", "count += ;"),
                                 Path(directory) / "invalid", show_output)
        except RuntimeError as error:
            if "main.cpp:" not in str(error) or "error:" not in str(error):
                raise
        else:
            raise RuntimeError("Kompilator zaakceptował błędny kod.")
    print("Qt WASM: dwie wersje licznika i diagnostyka C++ sprawdzone.")


if __name__ == "__main__":
    try:
        asyncio.run(check())
    except RuntimeError as error:
        sys.exit(str(error))
