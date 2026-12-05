# Ponowna próba Playwright MCP z Brave

Środowisko: macOS, Brave i lokalny serwer Playwright MCP 0.0.86. Serwer uruchomiono przez stdio ze wskazaniem pliku wykonywalnego Brave oraz flagą `--isolated`. Adres testowy: `file:///tmp/todo-qa-preview.html` (kompilacja produkcyjna TODO).

| Scenariusz | Oczekiwany wynik | Rzeczywisty wynik |
| --- | --- | --- |
| Inicjalizacja MCP | Serwer przyjmuje żądania | Zgodny |
| Otwarcie aplikacji bez okna | Brave otwiera aplikację | Zablokowane. Proces Brave zakończył się `SIGABRT` |
| Otwarcie aplikacji z oknem | Brave otwiera aplikację | Zablokowane. Proces Brave zakończył się `SIGABRT` |
| Dodawanie, zaznaczanie, usuwanie i zapis | Funkcje działają przez Playwright MCP | Zablokowane przed otwarciem strony |
| Zrzuty widoku komputerowego i mobilnego | Playwright MCP zapisuje dwa pliki PNG | Zablokowane przed otwarciem strony |

Raport awarii macOS wskazuje, że przerwanie nastąpiło podczas rejestracji aplikacji (`_RegisterApplication`). W tej próbie nie zmieniano kodu aplikacji i nie powstały nowe zrzuty.
