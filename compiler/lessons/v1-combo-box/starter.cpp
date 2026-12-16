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
