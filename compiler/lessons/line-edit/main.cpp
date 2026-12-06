#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Biuro rzeczy znalezionych");

    auto *layout = new QVBoxLayout(&window);
    auto *status = new QLabel("Zgłoszenie nie zostało jeszcze wysłane.");
    layout->addWidget(status);

    // Miejsce na pole formularza.

    window.show();
    return app.exec();
}
