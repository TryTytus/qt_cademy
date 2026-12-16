#include <QApplication>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSizePolicy>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Park Nadbrzeżny — mapa");
    window.resize(850, 430);
    window.setStyleSheet(R"(
        QLabel#parkTitle {
            font-size: 24px;
            font-weight: bold;
        }
        QLabel#layerTitle {
            font-size: 16px;
            font-weight: bold;
        }
        QFrame[terrain="land"] {
            background-color: #e8eee1;
            border-radius: 6px;
        }
        QFrame[terrain="river"] {
            background-color: #d7eaf0;
            border-radius: 6px;
        }
        QLabel#placeName {
            color: #23332d;
            font-weight: bold;
        }
        QLabel#mapMarker {
            background-color: #32594a;
            color: white;
            border-radius: 4px;
            padding: 3px 6px;
        }
    )");

    auto *rootLayout = new QVBoxLayout(&window);
    rootLayout->setContentsMargins(22, 18, 22, 18);
    rootLayout->setSpacing(12);

    auto *title = new QLabel("Park Nadbrzeżny");
    title->setObjectName("parkTitle");
    rootLayout->addWidget(title);
    rootLayout->addWidget(new QLabel("Mapa orientacyjna · wejście od strony miasta"));

    auto *bodyLayout = new QHBoxLayout;
    bodyLayout->setSpacing(18);
    rootLayout->addLayout(bodyLayout, 1);

    auto *mapLayout = new QGridLayout;
    mapLayout->setSpacing(5);
    bodyLayout->addLayout(mapLayout, 1);
    for (int i = 0; i < 3; ++i) {
        mapLayout->setRowStretch(i, 1);
        mapLayout->setColumnStretch(i, 1);
    }

    // Kafelek ma stałą nazwę i może zawierać dodatkowe oznaczenie.
    const auto addTile = [mapLayout](int row, int column,
                                     const QString &name, const QString &annotation,
                                     bool isRiver = false) -> QLabel * {
        auto *tile = new QFrame;
        tile->setProperty("terrain", QString::fromLatin1(isRiver ? "river" : "land"));
        auto *tileLayout = new QVBoxLayout(tile);
        tileLayout->setContentsMargins(9, 8, 9, 8);
        auto *placeName = new QLabel(name, tile);
        placeName->setObjectName("placeName");
        tileLayout->addWidget(placeName);

        QLabel *marker = nullptr;
        if (!annotation.isEmpty()) {
            marker = new QLabel(annotation, tile);
            marker->setObjectName("mapMarker");
            // Zachowaj miejsce na etykietę także po jej ukryciu.
            auto policy = marker->sizePolicy();
            policy.setRetainSizeWhenHidden(true);
            marker->setSizePolicy(policy);
            tileLayout->addWidget(marker, 0, Qt::AlignLeft);
        }

        tileLayout->addStretch();
        mapLayout->addWidget(tile, row, column);
        return marker;
    };

    addTile(0, 0, "Brama miejska", QString());
    auto *waterMarker = addTile(0, 1, "Polana", "Punkt wody pitnej");
    addTile(0, 2, "Dąbrowa", QString());
    addTile(1, 0, "Zakole", QString(), true);
    auto *bikeMarker = addTile(1, 1, "Most", "Stojaki rowerowe", true);
    addTile(1, 2, "Nurt rzeki", QString(), true);
    addTile(2, 0, "Łąka", QString());
    addTile(2, 1, "Aleja lipowa", QString());
    auto *viewMarker = addTile(2, 2, "Wzgórze", "Punkt widokowy");

    waterMarker->show();
    bikeMarker->hide();
    viewMarker->show();

    auto *sidebar = new QWidget;
    sidebar->setMinimumWidth(200);
    bodyLayout->addWidget(sidebar);
    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(4, 8, 4, 0);
    sidebarLayout->setSpacing(10);

    auto *layerTitle = new QLabel("Warstwy mapy", sidebar);
    layerTitle->setObjectName("layerTitle");
    sidebarLayout->addWidget(layerTitle);

    auto *layerLayout = new QVBoxLayout;
    layerLayout->setSpacing(8);
    sidebarLayout->addLayout(layerLayout);
    sidebarLayout->addStretch();

    // TODO 1: Dodaj trzy pola odpowiadające warstwom mapy.
    // TODO 2: Powiąż stan każdego pola z widocznością jego oznaczenia.
    // TODO 3: Dodaj pole zbiorcze i odświeżaj jego stan.
    // TODO 4: Obsłuż włączanie i wyłączanie kompletu warstw.

    window.show();
    return app.exec();
}
