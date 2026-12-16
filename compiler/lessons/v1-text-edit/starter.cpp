#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const QString draftText = QStringLiteral(
        "Ten kompas kieszonkowy zamknięto w mosiężnej oprawie. "
        "Pokrywa chroniła szkiełko podczas wędrówki.\n\n"
        "Na tarczy umieszczono skróty kierunków świata. "
        "Zachowany ślad po uchwycie wskazuje, że kompas można było "
        "przypiąć do paska.\n\n"
        "Eksponat pochodzi ze zbiorów pracowni kartograficznej.");

    QWidget window;
    window.setWindowTitle(QStringLiteral("Pracownia etykiet"));
    window.resize(800, 450);
    window.setMinimumWidth(600);
    window.setObjectName(QStringLiteral("workbench"));
    window.setStyleSheet(QStringLiteral(R"(
        QWidget#workbench { background: #e8eee8; }
        QLabel#heading { color: #172f29; font-size: 23px; font-weight: bold; }
        QLabel#eyebrow { color: #3a6055; font-size: 12px; font-weight: bold; }
        QFrame#documentPanel { background: #fcfdf9; border: 1px solid #c5d2c8; }
        QFrame#documentPanel QLabel { color: #243f37; font-weight: bold; }
        QFrame#briefPanel { background: #233d35; border-radius: 6px; }
        QFrame#briefPanel QLabel { color: #f3f7ef; }
        QLabel#inventory { font-size: 20px; font-weight: bold; }
    )"));

    auto *rootLayout = new QVBoxLayout(&window);
    rootLayout->setContentsMargins(22, 18, 22, 22);
    rootLayout->setSpacing(10);

    auto *eyebrow = new QLabel(QStringLiteral("WYSTAWA  /  MAPY I PODRÓŻE"), &window);
    eyebrow->setObjectName(QStringLiteral("eyebrow"));
    auto *heading = new QLabel(QStringLiteral("Etykieta do gabloty"), &window);
    heading->setObjectName(QStringLiteral("heading"));
    rootLayout->addWidget(eyebrow);
    rootLayout->addWidget(heading);

    auto *toolbarLayout = new QHBoxLayout;
    auto *boldButton = new QPushButton(QStringLiteral("Pogrubienie"), &window);
    boldButton->setCheckable(true);
    auto *undoButton = new QPushButton(QStringLiteral("Cofnij"), &window);
    auto *redoButton = new QPushButton(QStringLiteral("Ponów"), &window);
    undoButton->setEnabled(false);
    redoButton->setEnabled(false);
    toolbarLayout->addWidget(boldButton);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(undoButton);
    toolbarLayout->addWidget(redoButton);
    rootLayout->addLayout(toolbarLayout);

    auto *workspaceLayout = new QHBoxLayout;
    workspaceLayout->setSpacing(12);
    rootLayout->addLayout(workspaceLayout, 1);

    auto *documentPanel = new QFrame(&window);
    documentPanel->setObjectName(QStringLiteral("documentPanel"));
    documentPanel->setMinimumHeight(265);
    auto *documentLayout = new QVBoxLayout(documentPanel);
    documentLayout->setContentsMargins(14, 14, 14, 14);
    auto *documentTitle = new QLabel(QStringLiteral("Treść etykiety"), documentPanel);
    documentLayout->addWidget(documentTitle, 0, Qt::AlignTop);
    workspaceLayout->addWidget(documentPanel, 1);

    auto *briefPanel = new QFrame(&window);
    briefPanel->setObjectName(QStringLiteral("briefPanel"));
    briefPanel->setFixedWidth(185);
    auto *briefLayout = new QVBoxLayout(briefPanel);
    briefLayout->setContentsMargins(14, 16, 14, 16);
    briefLayout->setSpacing(10);
    auto *inventory = new QLabel(QStringLiteral("K-014"), briefPanel);
    inventory->setObjectName(QStringLiteral("inventory"));
    briefLayout->addWidget(new QLabel(QStringLiteral("Gablota 02"), briefPanel));
    briefLayout->addWidget(inventory);
    auto *brief = new QLabel(QStringLiteral(
        "Pamiątki podróżne. Etykieta ma być czytelna dla osoby stojącej przy gablocie. "
        "Wyróżnij nazwę eksponatu, nie cały opis."), briefPanel);
    brief->setWordWrap(true);
    briefLayout->addWidget(brief);
    briefLayout->addStretch();
    workspaceLayout->addWidget(briefPanel);

    // TODO 1: Dodaj edytor do panelu dokumentu i wczytaj szkic.
    // TODO 2: Połącz przycisk pogrubienia z bieżącym formatem tekstu.
    // TODO 3: Podłącz cofanie, ponawianie i dostępność obu operacji.

    window.show();
    return app.exec();
}
