#include <QApplication>
#include <QLabel>
#include <QRadioButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Zamówienie jedzenia");

    auto *layout = new QVBoxLayout(&window);
    auto *status = new QLabel("Wybierz sposób odbioru zamówienia.", &window);
    layout->addWidget(status);

    // Uzupełnij interfejs i jego działanie zgodnie z opisem.

    window.show();
    return app.exec();
}
