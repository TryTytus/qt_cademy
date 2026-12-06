# QLineEdit — zgłoszenie zagubionego przedmiotu

Na dworcu działa biuro rzeczy znalezionych, ale pasażerowie nie mogą jeszcze wpisać, czego szukają. Dodaj do przygotowanego okna pole `QLineEdit`, w którym pasażer poda krótką nazwę przedmiotu. Ogranicz wpis do 40 znaków i ustaw podpowiedź „Wpisz nazwę przedmiotu”. Po naciśnięciu Enter pobierz tekst pola i wyświetl go w przygotowanej etykiecie `status`, na przykład jako potwierdzenie przyjęcia zgłoszenia. Samodzielnie utwórz pole, dodaj je do układu, ustaw jego właściwości i połącz `returnPressed` z obsługą zatwierdzenia. W tym ćwiczeniu uczysz się QLineEdit; etykieta jest tylko miejscem na wynik.

Przykład z innej sytuacji — pole do wpisania nazwy pokoju w aplikacji hotelowej:

```cpp
auto *roomName = new QLineEdit;
roomName->setMaxLength(40);
roomName->setPlaceholderText("Np. Pokój nad morzem");
layout->addWidget(roomName);
QObject::connect(roomName, &QLineEdit::returnPressed, &window, [roomName, status]() {
    status->setText("Szukam: " + roomName->text());
});
```

W przykładzie `setMaxLength()` ustawia limit znaków, `setPlaceholderText()` wyświetla podpowiedź, `returnPressed` sygnalizuje naciśnięcie Enter, a `text()` pobiera aktualną zawartość pola.
