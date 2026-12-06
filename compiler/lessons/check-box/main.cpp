#include <QApplication>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    auto *layout = new QVBoxLayout(&window);
    auto *status = new QLabel(QStringLiteral("Uzupełnij formularz."), &window);

    // W tym miejscu utwórz i skonfiguruj pole zgody.

    layout->addWidget(status);

    // W tym miejscu dodaj pole do układu i obsłuż jego zmianę.

    window.setWindowTitle(QStringLiteral("Klub książki — rejestracja"));
    window.show();
    return app.exec();
}
