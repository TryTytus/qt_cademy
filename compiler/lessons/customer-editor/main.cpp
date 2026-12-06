#include <QApplication>
#include <QLineEdit>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

class CustomerEditor : public QWidget {
public:
    CustomerEditor() {
        setWindowTitle("Aktualizacja danych klienta");
        resize(560, 420);

        auto *root = new QVBoxLayout(this);
        auto *intro = new QLabel(
            "Zaktualizuj dane kontaktowe klienta przed zapisaniem zmian.");
        intro->setWordWrap(true);
        root->addWidget(intro);

        auto *currentBox = new QGroupBox("Dane zapisane na koncie");
        auto *currentForm = new QFormLayout(currentBox);
        currentForm->addRow("Imię i nazwisko:", new QLabel("Anna Kowalska"));
        currentForm->addRow("E-mail:", new QLabel("anna@example.com"));
        currentForm->addRow("Kod pocztowy:", new QLabel("00-001"));
        root->addWidget(currentBox);

        auto *editBox = new QGroupBox("Nowe dane kontaktowe");
        auto *editForm = new QFormLayout(editBox);
        nameInput = new QHBoxLayout;
        emailInput = new QHBoxLayout;
        postalInput = new QHBoxLayout;
        editForm->addRow("Imię i nazwisko:", nameInput);
        editForm->addRow("E-mail:", emailInput);
        editForm->addRow("Kod pocztowy:", postalInput);
        root->addWidget(editBox);

        auto *summaryBox = new QGroupBox("Podgląd zapisanych danych");
        auto *summaryForm = new QFormLayout(summaryBox);
        nameValue = new QLabel("—");
        emailValue = new QLabel("—");
        postalValue = new QLabel("—");
        summaryForm->addRow("Imię i nazwisko:", nameValue);
        summaryForm->addRow("E-mail:", emailValue);
        summaryForm->addRow("Kod pocztowy:", postalValue);
        root->addWidget(summaryBox);

        statusLabel = new QLabel("Uzupełnij dane, aby sprawdzić formularz.");
        statusLabel->setWordWrap(true);
        root->addWidget(statusLabel);

        saveButton = new QPushButton("Zapisz zmiany");
        saveButton->setEnabled(false);
        root->addWidget(saveButton);

        // Miejsce na implementację uczestnika.
    }

    void showValidationMessage(const QString &message) {
        statusLabel->setText(message);
    }

    void setSaveAvailable(bool available) {
        saveButton->setEnabled(available);
    }

    void showSavedData(const QString &name, const QString &email,
                       const QString &postalCode) {
        nameValue->setText(name);
        emailValue->setText(email);
        postalValue->setText(postalCode);
    }

private:
    QHBoxLayout *nameInput;
    QHBoxLayout *emailInput;
    QHBoxLayout *postalInput;
    QLabel *nameValue;
    QLabel *emailValue;
    QLabel *postalValue;
    QLabel *statusLabel;
    QPushButton *saveButton;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    CustomerEditor window;
    window.show();
    return app.exec();
}
