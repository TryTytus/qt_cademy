# Znajdź nagranie w archiwum

**Temat:** QLineEdit  
**Poziom:** Początkujący  
**Szacowany czas:** 20 minut

## Kontekst

Archiwum nagrań terenowych pozwala przeglądać tytuły, miejsca nagrania i czasy trwania. Na razie trzeba przewijać spis, nawet gdy zna się miasto albo fragment tytułu. Dodaj pole wyszukiwania, które zawęża listę w trakcie pisania i pozwala jednym kliknięciem wrócić do pełnego spisu.

## Czego się nauczysz?

- Utworzysz `QLineEdit` z podpowiedzią w pustym polu i wbudowanym przyciskiem czyszczenia.
- Użyjesz sygnału `textChanged`, aby aktualizować wyniki bez naciskania Entera.
- Rozróżnisz pustą frazę, która pokazuje wszystkie nagrania, od frazy, dla której nie ma wyników.

## Jak działa QLineEdit?

`QLineEdit` służy do edycji jednego wiersza tekstu, więc dobrze pasuje do krótkich zapytań. Tekst podpowiedzi jest widoczny, gdy pole jest puste, ale nie jest jego zawartością. Sygnał `textChanged(const QString &)` przekazuje nową zawartość po każdej zmianie tekstu — także wtedy, gdy użytkownik kliknie wbudowany przycisk czyszczenia. Dzięki temu wpisywanie, poprawianie i czyszczenie frazy możesz obsłużyć w jednym miejscu.

## Twoje zadanie

Rozbuduj starter tak, aby wpisana fraza filtrowała tabelę według tytułu lub miejsca nagrania. Nie usuwaj rekordów z tabeli: ukrywaj całe wiersze, które nie pasują, i odsłaniaj je, gdy znów spełnią warunek.

### 1. Dodaj pole wyszukiwania

Dodaj `#include <QLineEdit>`. Przy `TODO 1` utwórz `QLineEdit` i umieść je w `searchLayout`, obok etykiety „Szukaj”. Pole ma być początkowo puste i wyświetlać podpowiedź „Wpisz fragment tytułu lub nazwę miasta”. Włącz wbudowany przycisk czyszczenia.

Po uruchomieniu możesz już wpisać i wyczyścić tekst. Tabela na tym etapie jeszcze się nie zmienia.

### 2. Filtruj w trakcie pisania

Przy `TODO 2` podłącz `textChanged` i użyj tekstu przekazanego przez sygnał. Na potrzeby porównania pomiń białe znaki na początku i końcu frazy, ale nie zmieniaj zawartości pola. Jeżeli po tej operacji fraza jest pusta, pokaż wszystkie wiersze. W przeciwnym razie pokaż tylko wiersze, w których fraza występuje jako fragment tytułu **lub** nazwy miejsca. Ignoruj wielkość liter. Nie przeszukuj kolumny „Czas”.

Po wpisaniu `gda` powinny zostać dwa wiersze. Usunięcie frazy powinno przywrócić wszystkie sześć, w tej samej kolejności.

### 3. Pokaż liczbę wyników i obsłuż brak dopasowań

Przy `TODO 3` uzupełnij obsługę sygnału z poprzedniego etapu. Policz pasujące wiersze i zaktualizuj `resultCount` w formacie „Wyniki: 2 / 6”, gdzie pierwsza liczba to liczba dopasowań, a druga to liczba wszystkich nagrań. Gdy nic nie pasuje, pokaż `emptyState` zamiast tabeli. Gdy pojawi się choć jedno dopasowanie, przywróć tabelę. Pole wyszukiwania i licznik mają pozostać widoczne w obu przypadkach.

## Dostępne elementy startera

- `searchLayout` — układ paska wyszukiwania; zawiera już etykietę „Szukaj”.
- `recordings` — tabela z sześcioma wierszami najwyższego poziomu. Kolumna `0` zawiera tytuł, kolumna `1` miejsce, a kolumna `2` czas trwania.
- `resultCount` — etykieta licznika, początkowo wyświetla „Wyniki: 6 / 6”.
- `resultsStack` — układ, który wyświetla albo `recordings`, albo przygotowaną etykietę `emptyState` z komunikatem „Nie znaleziono nagrań”.

## Przydatne API

- `QLineEdit::setPlaceholderText()` — wyświetla podpowiedź bez wstawiania jej do pola jako wartości.
- `QLineEdit::setClearButtonEnabled(true)` — pozwala usunąć całą frazę wbudowanym przyciskiem.
- `QLineEdit::textChanged(const QString &)` — uruchamia filtrowanie po każdej zmianie zawartości pola.
- `QString::trimmed()` i `QString::contains(..., Qt::CaseInsensitive)` — przygotowują frazę do porównania i pozwalają wyszukać fragment z pominięciem wielkości liter.
- `QTreeWidget::topLevelItemCount()` i `topLevelItem(i)` — pozwalają przejść po wszystkich rekordach, również ukrytych.
- `QTreeWidgetItem::text(kolumna)` i `setHidden(bool)` — pozwalają odczytać tekst komórki i zmienić widoczność całego wiersza.
- `QStackedLayout::setCurrentWidget()` — przełącza między tabelą a komunikatem o braku wyników.

## Wskazówki

1. Dla każdego wiersza wyznacz jeden warunek dopasowania. Użyj go zarówno do ustawienia widoczności wiersza, jak i do zliczenia wyników.
2. Ustawiaj widoczność każdego wiersza przy każdej zmianie frazy. Jeśli będziesz tylko ukrywać niedopasowane wiersze, nie wrócą po skróceniu lub wyczyszczeniu frazy.

## Sprawdź działanie

1. **Uruchom aplikację.** Pole jest puste i widać podpowiedź. Tabela pokazuje sześć nagrań, a licznik wskazuje „Wyniki: 6 / 6”.
2. **Wpisz `gda`, nie naciskając Entera.** W tabeli zostają „Deszcz pod dachem” i „Fale przy molo”, a licznik wskazuje „Wyniki: 2 / 6”.
3. **Zastąp frazę tekstem `  TRZCI  ` (z dwiema spacjami z każdej strony).** W polu pozostaje wpisany tekst, ale tabela pokazuje tylko „Wiatr w trzcinach”, a licznik wskazuje „Wyniki: 1 / 6”.
4. **Zastąp frazę tekstem `02:18`.** Tabela ustępuje miejsca komunikatowi „Nie znaleziono nagrań”, a licznik wskazuje „Wyniki: 0 / 6”, mimo że jedno nagranie ma taki czas trwania.
5. **Zastąp frazę tekstem `olsz`.** Tabela wraca i pokazuje „Świt nad jeziorem” oraz „Wiatr w trzcinach”. Licznik wskazuje „Wyniki: 2 / 6”.
6. **Kliknij przycisk czyszczenia w polu.** Podpowiedź pojawia się ponownie, wszystkie nagrania wracają w początkowej kolejności, a licznik wskazuje „Wyniki: 6 / 6”. Wpisz trzy spacje: nadal widać wszystkie nagrania, ale podpowiedź znika, bo pole nie jest puste.

## Kod startowy — main.cpp

```cpp
#include <QAbstractItemView>
#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QStackedLayout>
#include <QString>
#include <QStringList>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle(QStringLiteral("Archiwum nagrań terenowych"));
    window.resize(660, 420);

    auto *mainLayout = new QVBoxLayout(&window);
    mainLayout->setContentsMargins(22, 20, 22, 16);
    mainLayout->setSpacing(12);

    auto *title = new QLabel(QStringLiteral("Archiwum nagrań terenowych"), &window);
    title->setStyleSheet("font-size: 23px; font-weight: bold;");
    mainLayout->addWidget(title);

    auto *searchBar = new QFrame(&window);
    searchBar->setObjectName(QStringLiteral("searchBar"));
    searchBar->setStyleSheet(R"(
        QFrame#searchBar {
            background-color: #edf4f1;
            border: 1px solid #c5d8d0;
            border-radius: 6px;
        }
        QLabel#searchLabel {
            color: #234b3e;
            font-weight: bold;
        }
    )");

    auto *searchLayout = new QHBoxLayout(searchBar);
    searchLayout->setContentsMargins(12, 8, 12, 8);
    searchLayout->setSpacing(10);
    auto *searchLabel = new QLabel(QStringLiteral("Szukaj"), searchBar);
    searchLabel->setObjectName(QStringLiteral("searchLabel"));
    searchLayout->addWidget(searchLabel);
    mainLayout->addWidget(searchBar);

    auto *resultsArea = new QWidget(&window);
    auto *resultsStack = new QStackedLayout(resultsArea);
    auto *recordings = new QTreeWidget(resultsArea);
    recordings->setColumnCount(3);
    recordings->setHeaderLabels({
        QStringLiteral("Tytuł"),
        QStringLiteral("Miejsce"),
        QStringLiteral("Czas")
    });
    recordings->setRootIsDecorated(false);
    recordings->setAlternatingRowColors(true);
    recordings->setSelectionMode(QAbstractItemView::NoSelection);
    recordings->header()->setStretchLastSection(false);
    recordings->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    recordings->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    recordings->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    recordings->setStyleSheet("QTreeWidget::item { padding: 6px; }");

    const QStringList entries[] = {
        {QStringLiteral("Świt nad jeziorem"), QStringLiteral("Olsztyn"), QStringLiteral("02:18")},
        {QStringLiteral("Deszcz pod dachem"), QStringLiteral("Gdańsk"), QStringLiteral("01:46")},
        {QStringLiteral("Fale przy molo"), QStringLiteral("Gdańsk"), QStringLiteral("03:12")},
        {QStringLiteral("Kroki na żwirze"), QStringLiteral("Toruń"), QStringLiteral("00:54")},
        {QStringLiteral("Wiatr w trzcinach"), QStringLiteral("Olsztyn"), QStringLiteral("02:37")},
        {QStringLiteral("Dzwony o zmierzchu"), QStringLiteral("Toruń"), QStringLiteral("01:08")}
    };
    for (const auto &entry : entries) {
        new QTreeWidgetItem(recordings, entry);
    }

    auto *emptyState = new QLabel(QStringLiteral("Nie znaleziono nagrań"), resultsArea);
    emptyState->setAlignment(Qt::AlignCenter);
    emptyState->setStyleSheet("font-size: 16px; font-weight: bold;");
    resultsStack->addWidget(recordings);
    resultsStack->addWidget(emptyState);
    resultsStack->setCurrentWidget(recordings);
    mainLayout->addWidget(resultsArea, 1);

    const int totalCount = recordings->topLevelItemCount();
    auto *resultCount = new QLabel(&window);
    resultCount->setText(QStringLiteral("Wyniki: %1 / %2").arg(totalCount).arg(totalCount));
    mainLayout->addWidget(resultCount, 0, Qt::AlignRight);

    // TODO 1: Utwórz i skonfiguruj pole wyszukiwania w searchLayout.
    // TODO 2: Reaguj na zmianę frazy i filtruj wiersze tabeli.
    // TODO 3: Zaktualizuj licznik i wybierz widok wyników.

    window.show();
    return app.exec();
}
```
