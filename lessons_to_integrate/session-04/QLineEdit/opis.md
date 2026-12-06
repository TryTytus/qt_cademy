# Edycja i walidacja danych klienta

## Kontekst i cel
Edytujesz dane kontaktowe klienta przed zapisaniem ich na koncie. Formularz ma zapobiegać zapisaniu niekompletnych lub niepoprawnych danych i pokazywać podgląd po zatwierdzeniu.

## Do wykonania
1. Formularz udostępnia pola na imię i nazwisko, e-mail oraz kod pocztowy; każde pole ma czytelny tekst podpowiedzi i rozsądne ograniczenie długości.
2. Zmiana tekstu powoduje sprawdzenie wszystkich pól: imię i nazwisko nie może być puste po usunięciu skrajnych spacji, e-mail musi zawierać `@`, a kod pocztowy musi mieć format `00-000`.
3. Informacja zwrotna wskazuje, czy dane są poprawne; przy niepoprawnych danych przycisk zapisu pozostaje niedostępny.
4. Po poprawieniu wszystkich pól przycisk zapisu staje się dostępny, a zatwierdzenie aktualizuje podgląd zapisanych danych i potwierdzenie.
5. Puste pole oraz tekst złożony wyłącznie ze spacji są traktowane jako niepoprawne; przy walidacji skrajne spacje nie zmieniają wyniku.

## Dostępne elementy startera
- **Dane zapisane na koncie** — przykładowe dane klienta do porównania.
- **Układy `nameInput`, `emailInput`, `postalInput`** — miejsca na pola edycyjne, bez utworzonych instancji QLineEdit.
- **Podgląd zapisanych danych** — etykiety aktualizowane przez `showSavedData(...)`.
- **`statusLabel` i `saveButton`** — informacja zwrotna oraz przycisk początkowo niedostępny.
- **Metody `showValidationMessage(...)` i `setSaveAvailable(...)`** — gotowe funkcje do aktualizacji interfejsu.

## Przydatne API
- `QLineEdit::setPlaceholderText()` — ustawia tekst podpowiedzi widoczny, gdy pole jest puste.
- `QLineEdit::setMaxLength()` — ogranicza maksymalną liczbę znaków.
- `QLineEdit::text()` — zwraca aktualną treść pola.
- `QLineEdit::textChanged(const QString &)` — sygnał emitowany po zmianie treści.
- `QPushButton::clicked()` — sygnał emitowany po kliknięciu przycisku.
- `QString::trimmed()` — zwraca tekst bez skrajnych białych znaków.

```cpp
emailEdit->setPlaceholderText("nazwa@example.com");
```

```cpp
connect(edit, &QLineEdit::textChanged, this, handler);
```

## Sprawdź działanie
1. Wpisz poprawne imię, e-mail z `@` i kod w formacie `12-345`; zapis powinien być dostępny, a zatwierdzenie powinno zmienić podgląd.
2. Usuń `@` z e-maila, a następnie popraw go; sprawdź, czy dostępność zapisu i komunikat zmieniają się wraz z poprawnością formularza.
3. Wpisz same spacje w polu imienia albo pozostaw kod pusty; zapis powinien być niedostępny, także po wpisaniu spacji na początku i końcu pozostałych wartości.
