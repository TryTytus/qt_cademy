# Szlak krok po kroku

**Temat:** `QPushButton`  
**Poziom:** Początkujący  
**Szacowany czas:** 20 minut

## Kontekst

Muzeum techniki przygotowuje prosty przewodnik po wystawie. Aplikacja wyświetla opis jednego przystanku, ale zwiedzający nie może jeszcze przejść do następnego ani odsłonić wskazówek dojścia. Dodaj przyciski, dzięki którym będzie można przeglądać trasę w obu kierunkach i zdecydować, czy wskazówki mają być widoczne.

## Czego się nauczysz?

- Tworzyć przyciski `QPushButton` i reagować na ich aktywację sygnałem `clicked`.
- Udostępniać akcje tylko wtedy, gdy można je wykonać, używając `setEnabled()`.
- Używać przycisku w trybie przełącznika i reagować na zmianę jego stanu sygnałem `toggled`.

## Jak działa QPushButton?

Zwykły `QPushButton` uruchamia akcję po aktywacji myszą lub klawiaturą. Nadaje się więc do przejścia o jeden przystanek w przód lub w tył. Przycisk skonfigurowany przez `setCheckable(true)` zachowuje stan zaznaczenia po zwolnieniu przycisku myszy. W takim trybie `toggled(bool)` przekazuje nowy stan również wtedy, gdy ustawisz go z kodu. To przydatne, gdy widoczność wskazówek ma zależeć od stanu przycisku, a nie od samego kliknięcia.

## Twoje zadanie

Dodaj trzy przyciski u dołu przewodnika. Trasa ma trzy przystanki w tej kolejności: **Hala maszyn → Warsztat zegarmistrza → Galeria światła**. Aplikacja zaczyna od pierwszego przystanku. Trasa nie zapętla się, a wybór widoczności wskazówek obowiązuje na wszystkich przystankach.

### 1. Dodaj pasek przycisków

Dodaj `#include <QPushButton>`. W miejscu `TODO 1` utwórz trzy przyciski i umieść je w `controlsLayout` w kolejności: **Wstecz**, **Pokaż wskazówki**, **Dalej**. Zostaw przyciski nawigacji w zwykłym trybie. Środkowy przycisk skonfiguruj jako przełącznik, początkowo niezaznaczony.

Po uruchomieniu powinny być widoczne trzy przyciski, a środkowy powinien zmieniać stan przy kolejnych kliknięciach. Na tym etapie nie musi jeszcze odsłaniać wskazówki.

### 2. Uruchom nawigację po trasie

W `TODO 2` podłącz sygnał `clicked` każdego przycisku nawigacji. **Wstecz** ma zmniejszać `currentStop` o 1, a **Dalej** zwiększać go o 1. Po zmianie indeksu wywołaj `renderStop(currentStop)`, aby odświeżyć kartę przystanku.

Ustaw dostępność obu akcji przed pokazaniem okna i odświeżaj ją po każdym przejściu:

| Przystanek | Wstecz | Dalej |
| --- | --- | --- |
| Hala maszyn | nieaktywny | aktywny |
| Warsztat zegarmistrza | aktywny | aktywny |
| Galeria światła | aktywny | nieaktywny |

Po wykonaniu etapu numer i treść karty powinny zmieniać się przy każdym przejściu, bez możliwości wyjścia poza trasę.

### 3. Odsłaniaj wskazówkę na żądanie

W `TODO 3` połącz `toggled(bool)` środkowego przycisku ze zmianą widoczności `hintLabel`. Zaznaczenie ma pokazywać wskazówkę, a odznaczenie ją ukrywać. Nie zmieniaj zaznaczenia przy przejściu między przystankami. `renderStop` aktualizuje tekst wskazówki niezależnie od tego, czy jest ona widoczna.

Po wykonaniu etapu możesz odsłonić wskazówkę, przejść dalej i od razu przeczytać wskazówkę dla nowego przystanku.

## Dostępne elementy startera

- `window` — główne okno. Możesz użyć go jako obiektu kontekstu w `connect()`.
- `controlsLayout` — pusty poziomy układ na trzy przyciski.
- `currentStop` — indeks bieżącego przystanku, początkowo `0`. `stopCount` to liczba przystanków; ostatni indeks to `stopCount - 1`.
- `renderStop(int index)` — lambda aktualizująca numer przystanku, nazwę, opis i tekst wskazówki. Starter wywołuje ją dla pierwszego przystanku.
- `hintLabel` — etykieta z treścią wskazówki, początkowo ukryta.

## Przydatne API

- `clicked(bool)` — obsłuż nim pojedyncze przejście. W lambdzie nawigacji możesz pominąć argument sygnału.
- `setEnabled(bool)` — zablokuj akcję na krańcu trasy, ale pozostaw przycisk na ekranie.
- `setCheckable(bool)` — pozwól przyciskowi zachować stan zaznaczenia między kliknięciami.
- `toggled(bool)` — odbierz `true` po zaznaczeniu i `false` po odznaczeniu przycisku.
- `setVisible(bool)` — pokaż lub ukryj gotową etykietę bez usuwania jej z układu.

## Wskazówki

1. Wyznacz stan obu przycisków nawigacji na podstawie bieżącego indeksu. Możesz użyć tej samej logiki przed pokazaniem okna i po każdym przejściu.
2. Obie akcje nawigacji muszą zmieniać ten sam indeks. Jeśli przechwytujesz `currentStop` przez referencję, zostaw go w zakresie `main()`, a nie w krótkotrwałym bloku kodu. Pętla zdarzeń działa przed zakończeniem `main()`.

## Sprawdź działanie

1. Uruchom aplikację. Zobaczysz **1 / 3** i **Halę maszyn**. **Wstecz** jest nieaktywny, **Dalej** jest aktywny, a wskazówka jest ukryta.
2. Kliknij **Dalej**. Zobaczysz **2 / 3** i **Warsztat zegarmistrza**. Oba przyciski nawigacji są aktywne, a wskazówka nadal jest ukryta.
3. Kliknij **Pokaż wskazówki**. Pojawi się tekst „Wejdź po krótkich schodach obok gabloty z wahadłami.”. Kliknij **Dalej**: karta pokaże **3 / 3** i **Galerię światła**, a widoczna wskazówka zmieni się na „Przejdź przez ciemny korytarz za pracownią.”. **Dalej** jest nieaktywny.
4. Kliknij **Pokaż wskazówki** ponownie, żeby ukryć tekst. Wróć dwa razy przyciskiem **Wstecz**. Wskazówka pozostaje ukryta, a na pierwszym przystanku **Wstecz** znów jest nieaktywny.
5. Na pierwszym przystanku ustaw fokus na **Pokaż wskazówki** i naciśnij spację. Pojawi się tekst „Od wejścia kieruj się w lewo, w stronę koła zamachowego.”. Ponowne naciśnięcie spacji ukryje tekst, bez zmiany przystanku.

## Kod startowy — main.cpp

```cpp
#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

#include <array>

struct TourStop
{
    QString title;
    QString description;
    QString hint;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const std::array<TourStop, 3> stops{{
        {
            QStringLiteral("Hala maszyn"),
            QStringLiteral("Przyjrzyj się kołu zamachowemu, które wyrównywało pracę silnika parowego."),
            QStringLiteral("Od wejścia kieruj się w lewo, w stronę koła zamachowego.")
        },
        {
            QStringLiteral("Warsztat zegarmistrza"),
            QStringLiteral("Porównaj mechanizm zegara wieżowego z mechanizmem kieszonkowym w sąsiedniej gablocie."),
            QStringLiteral("Wejdź po krótkich schodach obok gabloty z wahadłami.")
        },
        {
            QStringLiteral("Galeria światła"),
            QStringLiteral("Zobacz, jak soczewka latarni morskiej skupiała światło w wąską wiązkę."),
            QStringLiteral("Przejdź przez ciemny korytarz za pracownią.")
        }
    }};
    const int stopCount = static_cast<int>(stops.size());
    int currentStop = 0;

    QWidget window;
    window.setWindowTitle(QStringLiteral("Szlak techniki"));
    window.resize(590, 385);
    window.setStyleSheet(QStringLiteral(R"(
        QLabel#guideHeading { font-size: 19px; font-weight: bold; }
        QFrame#stopCard {
            background-color: #F7F1E5;
            border: 1px solid #D9C9AC;
            border-radius: 8px;
        }
        QLabel#stopNumber { color: #69472D; font-weight: bold; }
        QLabel#stopTitle { color: #31251B; font-size: 25px; font-weight: bold; }
        QLabel#stopDescription { color: #31251B; font-size: 15px; }
        QLabel#routeHint {
            background-color: #EBDFCB;
            color: #47311F;
            padding: 10px;
            border-left: 3px solid #926440;
        }
    )"));

    auto *rootLayout = new QVBoxLayout(&window);
    rootLayout->setContentsMargins(22, 20, 22, 20);
    rootLayout->setSpacing(14);

    auto *guideHeading = new QLabel(QStringLiteral("Muzeum techniki · Przewodnik"), &window);
    guideHeading->setObjectName(QStringLiteral("guideHeading"));
    rootLayout->addWidget(guideHeading);

    auto *stopCard = new QFrame(&window);
    stopCard->setObjectName(QStringLiteral("stopCard"));
    auto *cardLayout = new QVBoxLayout(stopCard);
    cardLayout->setContentsMargins(20, 18, 20, 18);
    cardLayout->setSpacing(10);

    auto *numberLabel = new QLabel(stopCard);
    numberLabel->setObjectName(QStringLiteral("stopNumber"));
    auto *titleLabel = new QLabel(stopCard);
    titleLabel->setObjectName(QStringLiteral("stopTitle"));
    titleLabel->setWordWrap(true);
    auto *descriptionLabel = new QLabel(stopCard);
    descriptionLabel->setObjectName(QStringLiteral("stopDescription"));
    descriptionLabel->setWordWrap(true);
    auto *hintLabel = new QLabel(stopCard);
    hintLabel->setObjectName(QStringLiteral("routeHint"));
    hintLabel->setWordWrap(true);

    cardLayout->addWidget(numberLabel);
    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(descriptionLabel);
    cardLayout->addStretch();
    cardLayout->addWidget(hintLabel);
    hintLabel->hide();
    rootLayout->addWidget(stopCard, 1);

    auto *controlsLayout = new QHBoxLayout;
    controlsLayout->setSpacing(10);
    rootLayout->addLayout(controlsLayout);

    const auto renderStop = [stops, stopCount, numberLabel, titleLabel,
                             descriptionLabel, hintLabel](int index) {
        const TourStop &stop = stops[index];
        numberLabel->setText(QStringLiteral("PRZYSTANEK  %1 / %2").arg(index + 1).arg(stopCount));
        titleLabel->setText(stop.title);
        descriptionLabel->setText(stop.description);
        hintLabel->setText(stop.hint);
    };
    renderStop(currentStop);

    // TODO 1: Dodaj przyciski nawigacji i przełącznik wskazówek.
    // TODO 2: Podłącz nawigację i ustaw dostępność przycisków.
    // TODO 3: Powiąż stan przełącznika z widocznością wskazówki.

    window.show();
    return app.exec();
}
```
