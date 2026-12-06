#include <QApplication>
#include <QCheckBox>
#include <QFont>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

// Miejsce na implementację uczestnika.

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Zamówienie — dodatki do dostawy");
    auto *mainLayout = new QVBoxLayout(&window);

    auto *title = new QLabel("Podsumowanie zamówienia");
    QFont titleFont = title->font();
    titleFont.setPointSize(titleFont.pointSize() + 3);
    titleFont.setBold(true);
    title->setFont(titleFont);
    mainLayout->addWidget(title);

    auto *orderInfo = new QLabel(
        "Zamówienie: biurko dębowe\n"
        "Cena produktu: 850,00 zł\n"
        "Dostawa standardowa: 39,00 zł");
    mainLayout->addWidget(orderInfo);

    auto *optionsTitle = new QLabel("Dodatki do dostawy");
    mainLayout->addWidget(optionsTitle);

    // W tym układzie uczestnik umieszcza tworzone przez siebie opcje.
    auto *optionsLayout = new QVBoxLayout;
    mainLayout->addLayout(optionsLayout);

    auto *summaryTitle = new QLabel("Wybrane dodatki");
    mainLayout->addWidget(summaryTitle);

    auto *summaryLabel = new QLabel("Brak wybranych dodatków.");
    summaryLabel->setWordWrap(true);
    mainLayout->addWidget(summaryLabel);

    auto *totalLabel = new QLabel("Łącznie: 889,00 zł");
    mainLayout->addWidget(totalLabel);

    auto *statusLabel = new QLabel("Wybierz co najmniej jeden dodatek, aby złożyć zamówienie w tym panelu.");
    statusLabel->setWordWrap(true);
    mainLayout->addWidget(statusLabel);

    auto *placeOrderButton = new QPushButton("Złóż zamówienie");
    placeOrderButton->setEnabled(false);
    mainLayout->addWidget(placeOrderButton);

    // Gotowe wyjście dla podsumowania; nie odczytuje ani nie obsługuje opcji.
    auto updateOrderView = [summaryLabel, totalLabel, statusLabel, placeOrderButton](
                               const QString &summary,
                               const QString &total,
                               const QString &status,
                               bool canSubmit) {
        summaryLabel->setText(summary);
        totalLabel->setText(total);
        statusLabel->setText(status);
        placeOrderButton->setEnabled(canSubmit);
    };

    // Można użyć tej funkcji po przyjęciu zamówienia.
    auto showOrderConfirmation = [statusLabel](const QString &message) {
        statusLabel->setText(message);
    };

    Q_UNUSED(updateOrderView);
    Q_UNUSED(showOrderConfirmation);

    window.resize(420, 360);
    window.show();
    return app.exec();
}
