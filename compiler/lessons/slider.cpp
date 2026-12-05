#include <QApplication>
#include <QLabel>
#include <QSlider>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Suwak i sygnały Qt");

    auto *layout = new QVBoxLayout(&window);
    auto *label = new QLabel(QStringLiteral("0%"));
    auto *slider = new QSlider(Qt::Horizontal);
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);
    layout->addWidget(slider);

    slider->setRange(0, 50);
    QObject::connect(slider, &QSlider::valueChanged, label,
                     [label](int value) {
        // TODO: Zaktualizuj etykietę na podstawie value.
    });
    slider->setValue(0);

    window.resize(320, 150);
    window.show();
    return app.exec();
}
