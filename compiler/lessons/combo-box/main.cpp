#include <QApplication>
#include <QLabel>
#include <QComboBox>
#include <QVBoxLayout>
#include <QWidget>

class RepairForm : public QWidget
{
public:
    RepairForm()
    {
        auto *layout = new QVBoxLayout(this);
        instructionLabel = new QLabel(QStringLiteral("Wybierz rodzaj usterki."), this);
        layout->addWidget(instructionLabel);

        // Uzupełnij formularz wyborem rodzaju usterki.
    }

private:
    QLabel *instructionLabel = nullptr;

    void updateInstruction(const QString &fault)
    {
        // Uzupełnij reakcję na wybrany rodzaj usterki.
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    RepairForm form;
    form.show();
    return app.exec();
}
