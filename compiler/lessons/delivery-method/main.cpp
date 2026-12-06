#include <QApplication>
#include <QRadioButton>
#include <QButtonGroup>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QString>

class CheckoutWindow : public QWidget {
public:
    CheckoutWindow() {
        setWindowTitle("Zamówienie — dostawa");
        auto *root = new QVBoxLayout(this);

        auto *orderBox = new QGroupBox("Podsumowanie zamówienia", this);
        auto *orderLayout = new QVBoxLayout(orderBox);
        orderLayout->addWidget(new QLabel("Zestaw do parzenia kawy", orderBox));
        orderLayout->addWidget(new QLabel("Ilość: 1", orderBox));
        orderLayout->addWidget(new QLabel("Wartość produktów: 89,00 zł", orderBox));
        root->addWidget(orderBox);

        auto *deliveryBox = new QGroupBox("Metoda dostawy", this);
        auto *deliveryLayout = new QVBoxLayout(deliveryBox);
        deliveryLayout->addWidget(new QLabel(
            "Miejsce na implementację uczestnika — utwórz tutaj opcje dostawy.",
            deliveryBox));
        root->addWidget(deliveryBox);

        auto *summaryBox = new QGroupBox("Koszt i termin", this);
        auto *summaryLayout = new QVBoxLayout(summaryBox);
        summaryLayout->addWidget(new QLabel("Dostawa: —", summaryBox));
        summaryLayout->addWidget(new QLabel("Do zapłaty: 89,00 zł", summaryBox));
        summaryLayout->addWidget(new QLabel("Przewidywany termin: —", summaryBox));
        root->addWidget(summaryBox);

        auto *actions = new QHBoxLayout;
        actions->addWidget(new QLabel("Wybierz dostawę, aby kontynuować.", this));
        actions->addStretch();
        auto *confirmButton = new QPushButton("Potwierdź zamówienie", this);
        confirmButton->setEnabled(false);
        actions->addWidget(confirmButton);
        root->addLayout(actions);
    }

    // Gotowe funkcje prezentacji; nie obsługują wyboru metody dostawy.
    void updateSummary(const QString &method, int fee, const QString &estimate) {
        const auto labels = findChildren<QLabel *>();
        for (auto *label : labels) {
            if (label->text().startsWith("Dostawa:"))
                label->setText("Dostawa: " + method + " — " + QString::number(fee) + ".00 zł");
            else if (label->text().startsWith("Do zapłaty:"))
                label->setText("Do zapłaty: " + QString::number(89 + fee) + ".00 zł");
            else if (label->text().startsWith("Przewidywany termin:"))
                label->setText("Przewidywany termin: " + estimate);
        }
    }

    void showStatus(const QString &message) {
        for (auto *label : findChildren<QLabel *>()) {
            if (label->text().startsWith("Wybierz dostawę") ||
                label->text().startsWith("Zamówienie przyjęte")) {
                label->setText(message);
                return;
            }
        }
    }

    void setConfirmEnabled(bool enabled) {
        for (auto *button : findChildren<QPushButton *>())
            button->setEnabled(enabled);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    CheckoutWindow window;
    window.resize(440, 340);
    window.show();
    return app.exec();
}
