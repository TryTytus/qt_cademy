# Głosy w terenie — filtr archiwum nagrań

**Temat:** QComboBox  
**Poziom:** Początkujący  
**Szacowany czas:** 15–20 minut

## Kontekst

Archiwum nagrań terenowych pomaga przyrodnikom porównywać dźwięki z różnych siedlisk. Na razie tabela pokazuje całą kolekcję, więc żeby znaleźć nagrania z łąki, trzeba przejrzeć wszystkie wiersze. Dodaj listę rozwijaną, która zawęzi widok bez usuwania nagrań z archiwum.

## Czego się nauczysz?

- Tworzyć nieedytowalną listę rozwijaną i dodawać do niej opcje.
- Przypisywać opcjom identyfikatory niezależne od ich tekstu i pozycji.
- Reagować na zmianę wyboru i stosować ten sam filtr przy uruchomieniu okna.

## Jak działa QComboBox?

`QComboBox` pozwala wybrać jedną pozycję z listy i zajmuje niewiele miejsca nad tabelą. Każda pozycja może mieć zarówno tekst widoczny dla użytkownika, jak i osobną wartość zapisaną w `userData`. Tekst „Łąka” jest etykietą, a identyfikator `Meadow` mówi programowi, jakie rekordy pokazać. Dzięki temu zmiana kolejności opcji lub ich nazw nie zmieni działania filtra.

Sygnał `currentIndexChanged(int)` przekazuje **pozycję** na liście, a nie identyfikator siedliska. Identyfikator bieżącej opcji odczytasz przez `currentData()`.

## Twoje zadanie

Dodaj filtr, który po każdej zmianie wyboru od razu pokaże pasujące nagrania i zaktualizuje licznik. Gdy nic nie pasuje, wyświetli informację o pustym wyniku.

### 1. Dodaj listę nad tabelą

Dodaj nagłówek `#include <QComboBox>`. W miejscu `TODO 1` utwórz nieedytowalny `QComboBox` i dodaj go do `filterBar` obok etykiety „Siedlisko”. Wstaw opcje w podanej kolejności, przekazując identyfikator jako `userData`:

| Tekst opcji | Identyfikator ze startera |
| --- | --- |
| Wszystkie siedliska | `AllHabitats` |
| Łąka | `Meadow` |
| Las | `Forest` |
| Mokradła | `Wetland` |

Po uruchomieniu listę powinno dać się rozwinąć i zmienić wybór. Tabela na tym etapie nadal pokazuje wszystkie nagrania.

### 2. Zastosuj filtr do wierszy

W `TODO 2` przygotuj jedną operację aktualizacji widoku, na przykład lambdę. Odczytaj `userData` bieżącej opcji jako liczbę całkowitą. Przejdź po wszystkich wierszach: pokaż wiersz, jeśli wybrano `AllHabitats` albo jego `habitat` odpowiada wybranej wartości; w przeciwnym razie go ukryj. Nie usuwaj wierszy ani nie twórz ich na nowo.

Policz widoczne wiersze i ustaw `countLabel` w formacie `Nagrania: X z Y`, gdzie `X` to liczba widocznych nagrań, a `Y` to liczba wszystkich nagrań. Pokaż `emptyNotice` tylko wtedy, gdy `X` wynosi zero. Nagłówki tabeli mają pozostać widoczne także przy pustym wyniku.

### 3. Uruchom filtr przy starcie i po zmianie wyboru

W `TODO 3` połącz `currentIndexChanged(int)` z przygotowaną aktualizacją. Ustaw „Wszystkie siedliska” jako wybór początkowy i jawnie wywołaj aktualizację po skonfigurowaniu listy. Nie polegaj na tym, że ustawienie już wybranej pozycji wyemituje sygnał.

Po uruchomieniu aplikacja powinna pokazać całą kolekcję. Następne wybory mają działać od razu, także podczas nawigacji klawiaturą.

## Dostępne elementy startera

- `filterBar` — poziomy układ z etykietą „Siedlisko”; dodaj listę przed końcowym odstępem.
- `recordings` — dane archiwum. Wiersz o indeksie `row` odpowiada `recordings[row]`, a pole `habitat` zawiera identyfikator siedliska. Tabela nie jest sortowana.
- `recordingTable` — wypełniona tabela nagrań. Ukrywanie wierszy nie zmienia ich indeksów ani wyniku `rowCount()`.
- `countLabel` — licznik pod tabelą; `emptyNotice` — gotowy komunikat nad tabelą, początkowo ukryty.

## Przydatne API

- `QComboBox::setEditable(false)` — ogranicza wybór do gotowych opcji; to również domyślne zachowanie listy.
- `QComboBox::addItem(text, userData)` — dodaje etykietę i przypisuje jej wartość używaną w kodzie.
- `QComboBox::currentData()` — zwraca dane wybranej pozycji jako `QVariant`; dla tych identyfikatorów użyj `toInt()`.
- `QComboBox::setCurrentIndex(index)` — wybiera opcję według jej pozycji na liście, nie według identyfikatora.
- `QComboBox::currentIndexChanged(int)` — pozwala zaktualizować widok bez przycisku zatwierdzającego; reaguje też na programową zmianę pozycji.
- `QTableWidget::setRowHidden(row, hide)` — drugi argument oznacza, czy wiersz ma być **ukryty**, a nie czy pasuje do filtra.

## Wskazówki

1. Przy każdej zmianie sprawdź każdy wiersz, również te już ukryte. W przeciwnym razie przełączenie z „Łąka” na „Las” nie przywróci leśnych nagrań.
2. Aktualizacja może odczytywać bieżącą opcję bezpośrednio z listy. Nie musisz używać indeksu przekazanego przez sygnał jako argumentu logiki filtra.

## Sprawdź działanie

1. **Uruchom aplikację.** Lista pokazuje „Wszystkie siedliska”, tabela zawiera pięć nagrań, a licznik wskazuje `Nagrania: 5 z 5`. Komunikat o pustym wyniku jest ukryty.
2. **Wybierz „Łąka”.** Zostają tylko „Skowronek nad polaną” i „Turkawka przy miedzy”, w tej kolejności. Licznik wskazuje `Nagrania: 2 z 5`.
3. **Przełącz na „Las”.** Zobaczysz tylko „Dzięcioł o świcie”, „Sójka na skraju boru” i „Kos po deszczu”, w tej kolejności. Licznik wskazuje `Nagrania: 3 z 5`.
4. **Przejdź z „Las” na „Mokradła” klawiszem strzałki w dół, gdy zamknięta lista ma fokus.** Tabela zachowuje nagłówki, ale nie pokazuje wierszy. Pojawia się komunikat „Brak nagrań dla wybranego siedliska.”, a licznik wskazuje `Nagrania: 0 z 5`.
5. **Wróć do „Wszystkie siedliska”.** Wraca pięć wierszy w pierwotnej kolejności, licznik wskazuje `Nagrania: 5 z 5`, a komunikat znika.

## Kod startowy — main.cpp

```cpp
#include <QAbstractItemView>
#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QString>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

#include <array>

enum Habitat {
    AllHabitats = 0,
    Forest = 10,
    Meadow = 20,
    Wetland = 40
};

struct Recording {
    const char* title;
    const char* location;
    const char* duration;
    Habitat habitat;
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    static constexpr std::array<Recording, 5> recordings{{
        {"Dzięcioł o świcie", "Brzezina Północna", "0:38", Forest},
        {"Skowronek nad polaną", "Polana Wschodnia", "1:12", Meadow},
        {"Sójka na skraju boru", "Bór Sosnowy", "0:24", Forest},
        {"Turkawka przy miedzy", "Łąka za młynem", "0:46", Meadow},
        {"Kos po deszczu", "Jar Bukowy", "0:57", Forest}
    }};

    QWidget window;
    window.setObjectName("archiveWindow");
    window.setWindowTitle(QStringLiteral("Głosy w terenie"));
    window.resize(680, 440);
    window.setMinimumWidth(540);
    window.setStyleSheet(R"(
        QWidget#archiveWindow { background: #f3f5ef; }
        QLabel#collectionLabel { color: #435c46; font-weight: bold; }
        QLabel#archiveTitle { color: #182b21; font-size: 24px; font-weight: bold; }
        QFrame#recordingPanel {
            background: #ffffff;
            border: 1px solid #cbd6c9;
            border-radius: 8px;
        }
        QTableWidget#recordingTable { border: 0; alternate-background-color: #edf3ee; }
        QLabel#emptyNotice { background: #edf3ee; color: #263d2e; padding: 8px; }
        QLabel#countLabel { color: #435c46; }
    )");

    auto* layout = new QVBoxLayout(&window);
    layout->setContentsMargins(22, 20, 22, 20);
    layout->setSpacing(10);

    auto* collectionLabel = new QLabel(QStringLiteral("ARCHIWUM TERENOWE"), &window);
    collectionLabel->setObjectName("collectionLabel");
    layout->addWidget(collectionLabel);

    auto* title = new QLabel(QStringLiteral("Głosy w terenie"), &window);
    title->setObjectName("archiveTitle");
    layout->addWidget(title);
    layout->addSpacing(4);

    auto* panel = new QFrame(&window);
    panel->setObjectName("recordingPanel");
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(14, 14, 14, 12);
    panelLayout->setSpacing(10);
    layout->addWidget(panel, 1);

    auto* filterBar = new QHBoxLayout;
    auto* habitatLabel = new QLabel(QStringLiteral("Siedlisko"), panel);
    filterBar->addWidget(habitatLabel);
    panelLayout->addLayout(filterBar);

    auto* emptyNotice = new QLabel(
        QStringLiteral("Brak nagrań dla wybranego siedliska."), panel);
    emptyNotice->setObjectName("emptyNotice");
    emptyNotice->hide();
    panelLayout->addWidget(emptyNotice);

    const int recordingCount = static_cast<int>(recordings.size());
    auto* recordingTable = new QTableWidget(recordingCount, 3, panel);
    recordingTable->setObjectName("recordingTable");
    recordingTable->setHorizontalHeaderLabels({
        QStringLiteral("Nagranie"), QStringLiteral("Miejsce"), QStringLiteral("Czas")
    });
    recordingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recordingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    recordingTable->setAlternatingRowColors(true);
    recordingTable->setSortingEnabled(false);
    recordingTable->setShowGrid(false);
    recordingTable->verticalHeader()->hide();
    recordingTable->verticalHeader()->setDefaultSectionSize(32);
    recordingTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    recordingTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    recordingTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    panelLayout->addWidget(recordingTable, 1);

    for (int row = 0; row < recordingCount; ++row) {
        const auto& recording = recordings[row];
        recordingTable->setItem(row, 0,
            new QTableWidgetItem(QString::fromUtf8(recording.title)));
        recordingTable->setItem(row, 1,
            new QTableWidgetItem(QString::fromUtf8(recording.location)));
        recordingTable->setItem(row, 2,
            new QTableWidgetItem(QString::fromUtf8(recording.duration)));
    }

    auto* countLabel = new QLabel(
        QStringLiteral("Nagrania: %1 z %1").arg(recordingCount), panel);
    countLabel->setObjectName("countLabel");
    panelLayout->addWidget(countLabel);

    // TODO 1: Dodaj listę siedlisk i przypisz opcjom identyfikatory.
    filterBar->addStretch();

    // TODO 2: Przygotuj aktualizację wierszy, licznika i komunikatu.
    // TODO 3: Powiąż aktualizację z wyborem i ustaw stan początkowy.

    window.show();
    return app.exec();
}
```
