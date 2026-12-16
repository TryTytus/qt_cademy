#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>
#include <QPushButton>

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

    auto* nextButton = new QPushButton("Next");
    auto* hintButton = new QPushButton("Hint");
    auto* backButton = new QPushButton("Back");

    controlsLayout->addWidget(backButton);
    controlsLayout->addWidget(hintButton);
    controlsLayout->addWidget(nextButton);

    bool hintState = false;

    auto handleHint = [&hintState, &hintLabel] () {
        hintState = !hintState;
        hintLabel->setVisible(hintState);
    };

    auto handleClick = [&currentStop, &renderStop, &stops, &nextButton, &backButton] (bool increment)
    {
        if (increment)
        {
            if ((currentStop + 1) >= stops.size())
            {
                return;
            }
            currentStop += 1;
            renderStop(currentStop);
        }
        else
        {
            if ((currentStop - 1) < 0)
            {
                return;
            }

            currentStop -= 1;
            renderStop(currentStop);
        }

        nextButton->setEnabled((currentStop + 1) != stops.size());
        backButton->setEnabled(currentStop != 0);
    };

    backButton->setEnabled(false);

    QPushButton::connect(nextButton, &QPushButton::clicked, &window, 
    [&currentStop, &renderStop, &stops, &handleClick, &nextButton, &backButton] ()
    {
        handleClick(true);
    });

    QPushButton::connect(backButton, &QPushButton::clicked, &window, 
    [&currentStop, &renderStop, &stops, &handleClick, &nextButton, &backButton] ()
    {
        handleClick(false);
    });

    QPushButton::connect(hintButton, &QPushButton::clicked, &window, handleHint);

    // TODO 1: Dodaj przyciski nawigacji i przełącznik wskazówek.
    // TODO 2: Podłącz nawigację i ustaw dostępność przycisków.
    // TODO 3: Powiąż stan przełącznika z widocznością wskazówki.

    window.show();
    return app.exec();
}
