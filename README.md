# Qt Widgets Lab

Lokalne MVP platformy do nauki Qt. Pod adresem `/qt` uczeń edytuje cały plik C++ w Monaco. Przycisk **Uruchom** wysyła kod do FastAPI. Proces roboczy kompiluje go z bibliotekami Qt Widgets do WebAssembly. Przeglądarka ładuje wynik w osobnej ramce. Dotychczasowa aplikacja todo jest dostępna pod `/`.

## Uruchomienie

Na komputerze z Node.js 22.12+, npm, Pythonem 3.11+ i dostępem do sieci wykonaj w katalogu projektu:

```sh
./setup.sh
npm start
```

Otwórz [lekcję licznika](http://127.0.0.1:8000/qt). Na macOS skrypt próbuje zainstalować Docker Desktop przez Homebrew i uruchomić go, jeśli jest potrzebny. Na Linuksie wymagany jest działający lokalny Docker Engine. Obraz kompilatora używa linux/amd64, także na Macach z Apple Silicon. Docker musi mieć dostęp do katalogu projektu. Instalacja pobiera Qt 6.8.3, Emscripten 3.1.56, buduje przykładowy program i sprawdza kompilację dwóch różnych wersji licznika oraz błędu składni. Następne uruchomienia wymagają tylko `npm start`.

## Pierwsze ćwiczenie

1. Kliknij **Uruchom**. Po kompilacji kliknij **Dodaj** w oknie Qt. Licznik pokaże 1.
2. Zmień `count += 1;` na `count += 2;` i uruchom ponownie. Nowa instancja zacznie od zera. Trzy kliknięcia powinny dać 2, 4 i 6.
3. Usuń średnik i uruchom. Sprawdź komunikat z numerem linii oraz ostatni poprawny podgląd. Przywróć średnik i uruchom ponownie.

## Szybki build na macOS

W istniejącej instalacji uruchom raz `./setup-fast.sh`, następnie `npm run build` i ponownie uruchom serwer przez `npm start`. W lekcji przycisk **Szybki build** kompiluje ten sam plik C++ do WebAssembly za pomocą lokalnego Ninja i Emscripten. **Uruchom** nadal korzysta z Dockera. Do używania samego szybkiego trybu na nowym Macu przygotuj Python 3.11+, Node i zależności aplikacji:

```sh
python3 -m venv .venv
.venv/bin/python -m pip install -r server/requirements.txt
npm ci && npm run build
./setup-fast.sh && npm start
```

Instalator zapisuje SDK Qt 6.8.3, Emscripten 3.1.56 i skonfigurowany projekt Ninja w `.qt-fast/`. Pobiera brakujące CMake i Ninja przez Homebrew. Przy pierwszej instalacji kompiluje przykładową lekcję, aby przygotować biblioteki i pliki do kolejnych przebudów. Każda edycja trafia do osobnej kolejki lokalnej. Kompilator działa w piaskownicy macOS. Wygenerowane aplikacje nadal działają po stronie przeglądarki.

Powtórne uruchomienie tego samego kodu wykorzystuje poprzedni udany wynik dla tej samej instalacji SDK i rozpoczyna aplikację od nowa. Pole „Wynik kompilacji” pokazuje czas od kliknięcia do otrzymania gotowego adresu podglądu. Czas ładowania modułu przez przeglądarkę jest osobny.

## Działanie lokalne

Edytor i API działają na porcie 8000, pliki podglądu na porcie 8001. Podczas pracy nad interfejsem można dodatkowo uruchomić `npm run dev` i otworzyć `http://127.0.0.1:5173/qt`. Po zmianie frontendu wykonaj `npm run build`, aby odświeżyć wersję obsługiwaną przez FastAPI.

SQLite przechowuje kolejkę w `.qt-lab/`. Jeden proces pobiera zadania i uruchamia dla każdego osobny kontener bez sieci, z limitem dwóch CPU, 2 GiB pamięci i 180 sekund. Kontener dostaje plik C++ i skrypt kompilacji przez montowania tylko do odczytu. Pobrany toolchain i przygotowana konfiguracja pozostają w obrazie. Wyniki wygasają po godzinie lub po przekroczeniu limitu 32 zapisanych zadań. Serwery nasłuchują na interfejsie lokalnym.

Po zmianie SDK lub konfiguracji szablonu wykonaj ponownie `./setup.sh`. Aby sprawdzić istniejący obraz, uruchom `.venv/bin/python -m server.check_compiler`. Test pokazuje na bieżąco etap kompilacji i komunikaty kompilatora.
