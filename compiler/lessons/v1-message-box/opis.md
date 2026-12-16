# V1 — Ostatnie ostrzeżenie przed usunięciem znaczników

**Temat:** QMessageBox  
**Poziom:** Początkujący  
**Szacowany czas:** 20 minut

## Kontekst

Podczas montażu podcastu realizator oznacza na nagraniu miejsca wymagające uwagi. Po zakończeniu odsłuchu może usunąć wszystkie robocze znaczniki naraz, bez zmieniania nagrania. Przycisk do tej operacji jest już w interfejsie, ale brakuje potwierdzenia, które pokaże zakres usuwania i pozwoli się wycofać.

## Czego się nauczysz?

- Utworzysz `QMessageBox` z tekstem głównym, dodatkowym objaśnieniem i rozwijanymi szczegółami.
- Dodasz własny przycisk operacji destrukcyjnej i ustawisz anulowanie jako bezpieczny wybór z klawiatury.
- Rozpoznasz wybrany przycisk i wykonasz operację tylko po wyraźnym potwierdzeniu.

## Jak działa QMessageBox?

`QMessageBox` to okno dialogowe służące do przekazania komunikatu lub uzyskania decyzji. Tekst główny może zawierać krótkie pytanie, tekst informacyjny wyjaśnia jego konsekwencje, a szczegóły pozostają zwinięte do czasu, aż użytkownik zechce je obejrzeć.

Gdy używasz własnego przycisku, po zamknięciu dialogu porównaj `clickedButton()` ze wskaźnikiem zwróconym przez `addButton()`. Dzięki temu decyzja nie zależy od tekstu przycisku ani od jego położenia. Rola `DestructiveRole` opisuje znaczenie przycisku, ale sama nie usuwa żadnych danych.

## Twoje zadanie

Dodaj potwierdzenie usunięcia wszystkich pozycji z listy `markerList`. Zaznaczenie pojedynczego wiersza nie zmienia zakresu operacji. Po anulowaniu lista ma pozostać bez zmian.

### 1. Otwórz okno potwierdzenia

Dodaj nagłówek `<QMessageBox>`. W miejscu `TODO 1` połącz kliknięcie `clearMarkersButton` z lambdą, w której utworzysz dialog przez `new QMessageBox(&window)`. Ustaw atrybut `Qt::WA_DeleteOnClose`, żeby Qt zwolniło dialog po zamknięciu. Ustaw ikonę ostrzeżenia (`QMessageBox::Warning`), tytuł „Usuwanie znaczników” i tekst główny „Usunąć wszystkie znaczniki?”. Wyświetl okno przez `open()` na końcu lambdy. W podglądzie WebAssembly dialog otwiera się asynchronicznie, więc musi pozostać dostępny po zakończeniu lambdy.

Po uruchomieniu aplikacji kliknięcie przycisku powinno otworzyć ostrzeżenie. Na tym etapie wystarczy domyślny przycisk dialogu, a lista nie powinna się zmieniać.

### 2. Pokaż, co zostanie usunięte

Przed `open()` ustaw tekst informacyjny: „Znaczniki do usunięcia: N. Nagranie pozostanie bez zmian.”, gdzie `N` jest bieżącą liczbą pozycji z `markerList`. Zbuduj tekst szczegółów z treści wszystkich wierszy listy, w tej samej kolejności, po jednym znaczniku w linii. Przekaż go do `setDetailedText()`.

Po rozwinięciu szczegółów w dialogu powinna być widoczna pełna lista znaczników, nawet jeśli w oknie głównym zaznaczono tylko jeden z nich.

### 3. Rozróżnij anulowanie i usunięcie

Przed `open()` dodaj własny przycisk „Usuń znaczniki” z rolą `QMessageBox::DestructiveRole` oraz standardowy przycisk `QMessageBox::Cancel`. Jeśli standardowy przycisk nie ma polskiego napisu, ustaw mu tekst „Anuluj”. Ustaw anulowanie zarówno jako przycisk domyślny, jak i przycisk obsługujący `Esc`.

Przed wywołaniem `open()` połącz sygnał `QDialog::finished(int)` z lambdą. W niej wyczyść `markerList` i wyłącz `clearMarkersButton` tylko wtedy, gdy `clickedButton()` wskazuje przycisk „Usuń znaczniki”. Każdy inny sposób zamknięcia ma zostawić listę i przycisk w dotychczasowym stanie.

## Dostępne elementy startera

- `window` — okno główne. Przekaż `&window` jako rodzica dialogu.
- `markerList` — lista czterech znaczników z czasem i opisem. Pobierz liczbę pozycji przez `count()`, a treść wiersza przez `item(i)->text()`.
- `clearMarkersButton` — przycisk „Usuń wszystkie znaczniki”. W miejscu `TODO 1` dodaj połączenie i całą obsługę dialogu.

## Przydatne API

- `setIcon()` — oznacza komunikat jako ostrzeżenie, a nie zwykłą informację.
- `setText()` i `setInformativeText()` — rozdzielają krótkie pytanie od opisu skutków operacji.
- `setDetailedText()` — dodaje opcję rozwinięcia szczegółów bez wydłużania podstawowego komunikatu.
- `addButton()` — dodaje przycisk standardowy albo własny. Zwrócony wskaźnik pozwala później rozpoznać ten przycisk niezależnie od jego napisu.
- `setDefaultButton()` i `setEscapeButton()` — określają odpowiednio przycisk domyślny i działanie klawisza `Esc`.
- `open()` — wyświetla dialog modalny i od razu oddaje sterowanie.
- `QDialog::finished(int)` — sygnalizuje zakończenie dialogu. W obsłudze sygnału użyj `clickedButton()`, żeby sprawdzić, czy użytkownik wybrał przycisk usuwania.

## Wskazówki

1. Zbuduj szczegóły na podstawie `markerList` podczas otwierania dialogu, zamiast wpisywać ponownie jego cztery wiersze. Możesz zebrać teksty w `QStringList` i połączyć je przez `join('\n')`; dodaj wtedy nagłówek `<QStringList>`.
2. Przechwyć wskaźniki do dialogu, przycisku usuwania, listy i przycisku na pasku przez wartość w lambdzie obsługującej `finished(int)`.

## Sprawdź działanie

1. Uruchom aplikację. Na liście są cztery znaczniki, przycisk usuwania jest aktywny, a dialog nie jest jeszcze widoczny.
2. Zaznacz wiersz „00:24 | Wyrównać głośność” i kliknij „Usuń wszystkie znaczniki”. Dialog pokazuje ikonę ostrzeżenia, pytanie o wszystkie znaczniki i liczbę `4`. Rozwiń szczegóły: widzisz cztery pozycje w tej samej kolejności co w oknie głównym.
3. Kliknij „Anuluj”. Wszystkie wiersze pozostają na liście, zaznaczenie się nie zmienia, a przycisk nadal otwiera dialog.
4. Otwórz dialog ponownie i bez zmiany fokusu naciśnij `Enter`. Okno zamyka się bez usuwania. Otwórz je jeszcze raz i naciśnij `Esc`; lista również pozostaje bez zmian.
5. Otwórz dialog i kliknij „Usuń znaczniki”. Lista jest pusta, a przycisk „Usuń wszystkie znaczniki” jest nieaktywny.
