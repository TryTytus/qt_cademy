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
