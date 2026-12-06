#include <QApplication>
#include <QComboBox>
#include <QFont>
#include <QLabel>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QStringList>
#include <vector>

struct Ticket {
    int number;
    QString title;
    QString category;
    QString priority;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    const std::vector<Ticket> tickets = {
        {1042, "Brak dostępu do poczty", "Konta", "Wysoki"},
        {1043, "Monitor w sali 2 nie wyświetla obrazu", "Sprzęt", "Średni"},
        {1044, "Instalacja edytora PDF", "Oprogramowanie", "Niski"},
        {1045, "Reset hasła po blokadzie", "Konta", "Średni"},
        {1046, "Drukarka nie pobiera papieru", "Sprzęt", "Wysoki"},
        {1047, "Aktualizacja programu księgowego", "Oprogramowanie", "Średni"}
    };

    QWidget window;
    window.setWindowTitle("Centrum wsparcia — zgłoszenia");
    window.resize(620, 430);

    auto *mainLayout = new QVBoxLayout(&window);
    auto *heading = new QLabel("Zgłoszenia serwisowe");
    QFont headingFont = heading->font();
    headingFont.setPointSize(16);
    headingFont.setBold(true);
    heading->setFont(headingFont);
    mainLayout->addWidget(heading);

    auto *description = new QLabel(
        "Przeglądaj zgłoszenia i zawęź listę do wybranej kategorii.");
    mainLayout->addWidget(description);

    auto *filterLayout = new QHBoxLayout;
    filterLayout->addWidget(new QLabel("Kategoria:"));
    // Miejsce na implementację uczestnika.
    mainLayout->addLayout(filterLayout);

    auto *countLabel = new QLabel;
    auto *statusLabel = new QLabel;
    statusLabel->setWordWrap(true);
    mainLayout->addWidget(countLabel);
    mainLayout->addWidget(statusLabel);

    auto *resultList = new QListWidget;
    mainLayout->addWidget(resultList, 1);

    // Prezentuje przekazaną listę; nie wybiera ani nie filtruje zgłoszeń.
    auto presentTickets = [resultList, countLabel, statusLabel](
                             const std::vector<Ticket> &items) {
        resultList->clear();
        for (const Ticket &ticket : items) {
            resultList->addItem(
                QString("#%1  %2  —  %3  |  Priorytet: %4")
                    .arg(ticket.number)
                    .arg(ticket.title)
                    .arg(ticket.category)
                    .arg(ticket.priority));
        }
        countLabel->setText(QString("Liczba zgłoszeń: %1").arg(items.size()));
        statusLabel->setText(items.empty()
            ? "Brak zgłoszeń w tej kategorii. Wybierz inną kategorię."
            : "Wyświetlane są pasujące zgłoszenia.");
    };

    // Stan początkowy: pełna lista demonstracyjna.
    presentTickets(tickets);

    window.show();
    return app.exec();
}
