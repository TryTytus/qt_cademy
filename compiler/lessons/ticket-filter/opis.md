# Filtrowanie zgłoszeń według kategorii

## Kontekst i cel
Pracownik wsparcia przegląda zgłoszenia i chce szybko znaleźć te należące do wybranej kategorii. Lista zawiera przykładowe zgłoszenia; kategoria „Sieć” ma służyć do sprawdzenia pustego wyniku.

## Do wykonania
1. Umieść QComboBox w przygotowanym wierszu filtra i dodaj wybór „Wszystkie” oraz kategorie występujące w danych. Dodaj też kategorię „Sieć”, aby sprawdzić pusty wynik.
2. Po uruchomieniu aplikacji pełna lista zgłoszeń powinna być widoczna, a filtr ustawiony na „Wszystkie”.
3. Zmiana kategorii powinna odświeżać listę, pokazując wszystkie zgłoszenia albo tylko te o wybranej kategorii.
4. Licznik powinien zawsze podawać liczbę aktualnie wyświetlanych zgłoszeń.
5. Gdy wybrana kategoria nie ma zgłoszeń, lista powinna być pusta, licznik wynosić zero, a status informować o braku wyników.

## Dostępne elementy startera
- `tickets` — demonstracyjne zgłoszenia z numerem, tytułem, kategorią i priorytetem.
- `filterLayout` — wiersz z etykietą, przeznaczony na kontrolkę filtra.
- `resultList` — lista wyświetlanych zgłoszeń.
- `countLabel`, `statusLabel` — miejsca na liczbę wyników i komunikat.
- `presentTickets(items)` — wyświetla przekazaną listę, aktualizuje licznik i ustawia komunikat także dla pustego wyniku.

## Przydatne API
- `QComboBox::addItem(const QString &)` — dodaje pozycję do listy wyboru.
- `QComboBox::currentText()` — zwraca tekst aktualnie wybranej pozycji.
- `QComboBox::currentTextChanged(const QString &)` — sygnał emitowany po zmianie wybranego tekstu.
- `QComboBox::setCurrentText(const QString &)` — ustawia aktualnie wybraną pozycję.
- `QListWidget::clear()` — usuwa wszystkie elementy listy.
- `QObject::connect(...)` — łączy sygnał kontrolki z reakcją aplikacji.

```cpp
combo->addItem("Wszystkie");
```

```cpp
const QString selected = combo->currentText();
```

## Sprawdź działanie
1. Uruchom aplikację: filtr „Wszystkie” pokazuje sześć zgłoszeń, a licznik wskazuje 6.
2. Wybierz „Konta”: widoczne są dwa zgłoszenia tej kategorii, a licznik wskazuje 2.
3. Wybierz „Sieć”: lista jest pusta, licznik wskazuje 0, a status informuje o braku zgłoszeń.
