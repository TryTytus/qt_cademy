"""Start the loopback API and the independent Qt preview origin."""
import subprocess
import sys
import time

if __name__ == "__main__":
    processes = []
    try:
        for app, port in (("preview", "8001"), ("api", "8000")):
            processes.append(subprocess.Popen([sys.executable, "-m", "uvicorn",
                f"server.app:{app}", "--host", "127.0.0.1", "--port", port]))
        print("Lekcja: http://127.0.0.1:8000/qt", flush=True)
        while all(p.poll() is None for p in processes):
            time.sleep(0.25)
        sys.exit(next(p.returncode for p in processes if p.returncode is not None))
    except KeyboardInterrupt:
        pass
    finally:
        for process in processes:
            if process.poll() is None:
                process.terminate()
        for process in processes:
            process.wait()
