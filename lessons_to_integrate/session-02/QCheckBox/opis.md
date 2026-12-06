# Wybór dodatków do dostawy zamówienia

## Kontekst i cel
Klient zamawia biurko i może dobrać płatne dodatki do dostawy. Przygotuj panel, który pokazuje wybrane usługi, ich łączną cenę i pozwala złożyć zamówienie również bez dodatków.

## Do wykonania
1. Utwórz i umieść w sekcji dodatków trzy pola wyboru: wniesienie na piętro (49 zł), odbiór opakowań (15 zł) oraz dostawę w wybranym przedziale godzinowym (29 zł); wszystkie zaczynają niezaznaczone.
2. Po każdej zmianie wyboru aktualizuj listę dodatków i łączną cenę zamówienia, uwzględniając cenę produktu 850 zł i dostawy standardowej 39 zł.
3. Przycisk składania zamówienia jest dostępny tylko wtedy, gdy wybrano co najmniej jeden dodatek.
4. Gdy nie wybrano żadnego dodatku, podsumowanie informuje o braku dodatków, pokazuje cenę 889 zł i wyjaśnia, że zamówienie można złożyć bez usług dodatkowych.
5. Po kliknięciu dostępnego przycisku pokaż w panelu potwierdzenie z wybranymi dodatkami i kwotą do zapłaty.

## Dostępne elementy startera
- `optionsLayout` — miejsce na utworzone pola wyboru.
- `summaryLabel`, `totalLabel`, `statusLabel` — przygotowane obszary podsumowania i informacji zwrotnej.
- `placeOrderButton` — przycisk składania zamówienia, początkowo niedostępny.
- `updateOrderView(summary, total, status, canSubmit)` — aktualizuje widok i dostępność przycisku na podstawie przekazanych wartości.
- `showOrderConfirmation(message)` — wyświetla komunikat potwierdzenia.

## Przydatne API
- `QCheckBox(const QString &, QWidget *)` — tworzy pole wyboru z tekstem.
- `QCheckBox::setChecked(bool)` — ustawia zaznaczenie.
- `QCheckBox::isChecked() const` — odczytuje stan pola.
- `QCheckBox::toggled(bool)` — sygnał emitowany przy zmianie zaznaczenia.
- `QVBoxLayout::addWidget(QWidget *)` — umieszcza pole w przygotowanym układzie.
- `QPushButton::clicked` — sygnał kliknięcia przycisku.

## Sprawdź działanie
1. Zaznacz wniesienie i odbiór opakowań: podsumowanie zawiera obie usługi, suma wynosi 914 zł, a przycisk jest dostępny.
2. Zaznacz wszystkie dodatki: podsumowanie zawiera trzy usługi, suma wynosi 952 zł, a kliknięcie przycisku pokazuje potwierdzenie.
3. Odznacz wszystkie dodatki: podsumowanie informuje o ich braku, suma wraca do 889 zł, a przycisk jest niedostępny.
