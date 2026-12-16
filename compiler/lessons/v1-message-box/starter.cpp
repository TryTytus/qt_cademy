#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setObjectName(QStringLiteral("markerWindow"));
    window.setWindowTitle(QStringLiteral("Znaczniki montażowe"));
    window.resize(590, 385);
    window.setStyleSheet(QStringLiteral(R"(
        QWidget#markerWindow { background: #f1f5f4; }
        QLabel#episodeMeta { color: #355b53; font-weight: bold; }
        QLabel#episodeTitle { color: #142e29; font-size: 23px; font-weight: bold; }
        QLabel#markerHeading { color: #142e29; font-weight: bold; }
        QLabel#scopeNote { color: #405953; }
        QFrame#separator { color: #c9d8d4; }
        QListWidget#markerList {
            background: #ffffff;
            color: #142e29;
            border: 1px solid #b6cbc5;
            border-radius: 6px;
            padding: 5px;
            selection-background-color: #256458;
            selection-color: #ffffff;
        }
        QListWidget#markerList::item { padding: 8px; }
        QPushButton#clearMarkersButton {
            background: #ffffff;
            color: #7b2c29;
            border: 1px solid #bb8580;
            border-radius: 5px;
            padding: 8px 12px;
        }
        QPushButton#clearMarkersButton:hover { background: #fff3f1; }
        QPushButton#clearMarkersButton:focus { border: 1px solid #7b2c29; }
        QPushButton#clearMarkersButton:disabled { color: #5a6864; border-color: #c9d8d4; }
    )"));

    auto *mainLayout = new QVBoxLayout(&window);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(10);

    auto *episodeMeta = new QLabel(QStringLiteral("ODCINEK 07  /  MONTAŻ PODCASTU"), &window);
    episodeMeta->setObjectName(QStringLiteral("episodeMeta"));
    auto *episodeTitle = new QLabel(QStringLiteral("Głosy znad rzeki"), &window);
    episodeTitle->setObjectName(QStringLiteral("episodeTitle"));
    mainLayout->addWidget(episodeMeta);
    mainLayout->addWidget(episodeTitle);

    auto *separator = new QFrame(&window);
    separator->setObjectName(QStringLiteral("separator"));
    separator->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(separator);

    auto *markerHeading = new QLabel(QStringLiteral("Robocze znaczniki odsłuchu"), &window);
    markerHeading->setObjectName(QStringLiteral("markerHeading"));
    mainLayout->addWidget(markerHeading);

    auto *markerList = new QListWidget(&window);
    markerList->setObjectName(QStringLiteral("markerList"));
    markerList->addItem(QStringLiteral("00:08 | Przyciąć początek"));
    markerList->addItem(QStringLiteral("00:24 | Wyrównać głośność"));
    markerList->addItem(QStringLiteral("01:16 | Skrócić pauzę"));
    markerList->addItem(QStringLiteral("02:48 | Wyciszyć tło"));
    mainLayout->addWidget(markerList, 1);

    auto *footerLayout = new QHBoxLayout;
    footerLayout->setSpacing(14);
    auto *scopeNote = new QLabel(QStringLiteral("Znaczniki nie są częścią nagrania."), &window);
    scopeNote->setObjectName(QStringLiteral("scopeNote"));
    scopeNote->setWordWrap(true);
    footerLayout->addWidget(scopeNote, 1);

    auto *clearMarkersButton = new QPushButton(QStringLiteral("Usuń wszystkie znaczniki"), &window);
    clearMarkersButton->setObjectName(QStringLiteral("clearMarkersButton"));
    footerLayout->addWidget(clearMarkersButton);
    mainLayout->addLayout(footerLayout);

    // TODO 1: Połącz przycisk z otwarciem okna potwierdzenia.
    // TODO 2: W dialogu pokaż liczbę znaczników i treść wszystkich wierszy.
    // TODO 3: Ustaw bezpieczne anulowanie i obsłuż potwierdzone usunięcie.

    window.show();
    return app.exec();
}
