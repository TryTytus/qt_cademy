#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Licznik kliknięć");

    auto *layout = new QVBoxLayout(&window);
    auto *label = new QLabel("0");
    auto *button = new QPushButton("Dodaj");
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);
    layout->addWidget(button);

    QObject::connect(button, &QPushButton::clicked,
                     [label, count = 0]() mutable {
        count += 1;
        label->setNum(count);
    });

    window.resize(240, 150);
    window.show();
    return app.exec();
}
