# Wybór metody dostawy zamówienia

## Kontekst i cel
Klient zamawia zestaw do parzenia kawy za 89 zł i wybiera sposób dostarczenia. Przygotuj wybór, który aktualizuje koszt i termin oraz pozwala potwierdzić zamówienie tylko po wskazaniu dostępnej opcji.

## Do wykonania
1. Udostępnij trzy wzajemnie wykluczające się metody: kuriera standardowego (5 zł, 2–3 dni), kuriera ekspresowego (12 zł, następny dzień) oraz odbiór w punkcie (0 zł, gotowe jutro).
2. Po zmianie zaznaczenia pokaż wybraną metodę, jej koszt, termin i nową kwotę do zapłaty.
3. Przycisk potwierdzenia ma być nieaktywny, dopóki użytkownik nie wybierze metody.
4. Po potwierdzeniu pokaż informację o przyjęciu zamówienia zawierającą wybraną metodę.
5. Jeśli użytkownik zmieni metodę po wyświetleniu potwierdzenia, podsumowanie ma odzwierciedlać nowy wybór, a przycisk ponownie wymaga potwierdzenia.

## Dostępne elementy startera
- **Podsumowanie zamówienia** — produkt i cena początkowa 89 zł.
- **Metoda dostawy** — miejsce na własne opcje wyboru.
- **Koszt i termin** — etykiety aktualizowane przez `updateSummary`.
- **Komunikat i przycisk** — informacja zwrotna; `showStatus` zmienia komunikat, a `setConfirmEnabled` ustawia dostępność przycisku.

## Przydatne API
- `QRadioButton(const QString &, QWidget *)` — tworzy opcję wyboru z tekstem.
- `setChecked(bool)` — ustawia początkowe zaznaczenie.
- `toggled(bool)` — sygnał emitowany przy zmianie zaznaczenia; argument informuje, czy opcja jest zaznaczona.
- `isChecked()` — sprawdza aktualny stan opcji.
- `QButtonGroup` — grupuje przyciski, aby wybór był wzajemnie wykluczający się.

## Sprawdź działanie
1. Uruchom aplikację bez wyboru: przycisk potwierdzenia powinien być nieaktywny.
2. Wybierz kuriera ekspresowego: podsumowanie powinno pokazać 12 zł za dostawę i 101 zł łącznie; potwierdź zamówienie.
3. Zmień wybór na odbiór w punkcie: kwota powinna wrócić do 89 zł, termin się zmienić, a potwierdzenie wymagać ponownego kliknięcia.
