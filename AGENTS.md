# delegate_to_copilot

Qt Widgets Lab to lokalna aplikacja edukacyjna. Na `/qt` użytkownik edytuje C++ w Monaco, kompiluje go do WebAssembly i uruchamia widżety Qt w przeglądarce. Lekcja startowa to licznik kliknięć. Pod `/` działa osobna aplikacja TODO.

## Przepływ kompilacji

1. Frontend React/Vite wysyła `main.cpp` do FastAPI. **Uruchom** używa `POST /api/builds` i kompiluje w Dockerze. **Szybki build** używa `POST /api/builds/fast` i uruchamia lokalny Ninja z Emscripten na macOS.
2. Backend zapisuje zadanie w SQLite i zwraca identyfikator. Każdy tryb ma osobną kolejkę. Frontend odpytuje `GET /api/builds/{id}` o stan i diagnostykę. Szybki build może zwrócić od razu gotowy wynik dla identycznego kodu i tej samej instalacji SDK.
3. Po sukcesie frontend otwiera wynik w iframe. Edytor i API działają na `127.0.0.1:8000`, a pliki HTML, JS i WASM podglądu na osobnym originie `127.0.0.1:8001`.

## Gdzie szukać kodu

| Plik lub katalog | Rola |
| --- | --- |
| `src/main.jsx`, `src/styles.css` | Wybór widoku i aplikacja TODO |
| `src/qt.jsx`, `src/qt.css` | Lekcja Qt, Monaco, przyciski kompilacji, diagnostyka i iframe |
| `server/app.py`, `server/start.py` | API, SQLite, kolejki, kompilacja Docker i uruchomienie obu serwerów |
| `server/fast.py`, `compiler/fast.sb` | Kompilacja przyrostowa na macOS i profil piaskownicy |
| `compiler/main.cpp`, `compiler/CMakeLists.txt` | Kod startowy lekcji i wspólny projekt Qt |
| `compiler/Dockerfile`, `compiler/compile.sh` | Obraz SDK i skrypt kompilacji w Dockerze |
| `setup.sh`, `setup-fast.sh`, `README.md` | Instalacja oraz instrukcje uruchomienia |
| `server/check_compiler.py`, `qa/frontend/` | Test kompilatora Docker i raporty weryfikacji frontendu |

`npm run build` aktualizuje frontend serwowany z `dist/`. `npm start` uruchamia aplikację, a `npm run dev` uruchamia Vite z proxy do API. `.qt-lab/` zawiera kolejkę i wyniki kompilacji. `.qt-fast/` zawiera lokalne SDK i przyrostowy katalog roboczy. Są to dane generowane.
