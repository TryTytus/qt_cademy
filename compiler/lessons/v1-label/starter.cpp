#include <QApplication>
#include <QColor>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

QPixmap drawSpecimen()
{
    QPixmap image(640, 320);
    image.fill(QColor("#173743"));

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor("#345460"), 1));
    for (int x = 20; x < image.width(); x += 20) {
        painter.drawLine(x, 0, x, image.height());
    }
    for (int y = 20; y < image.height(); y += 20) {
        painter.drawLine(0, y, image.width(), y);
    }

    const QColor ink("#d0e6dc");
    QPainterPath stem;
    stem.moveTo(293, 278);
    stem.cubicTo(315, 211, 322, 131, 344, 49);
    painter.setPen(QPen(ink, 4, Qt::SolidLine, Qt::RoundCap));
    painter.drawPath(stem);

    QPainterPath leaf;
    leaf.moveTo(0, 0);
    leaf.quadTo(38, -46, 92, -26);
    leaf.quadTo(58, 15, 0, 0);
    painter.setPen(Qt::NoPen);
    painter.setBrush(ink);
    for (int row = 0; row < 3; ++row) {
        painter.save();
        painter.translate(307 + 12 * row, 220 - 52 * row);
        painter.drawPath(leaf);
        painter.scale(-1, 1);
        painter.rotate(12);
        painter.drawPath(leaf);
        painter.restore();
    }

    painter.setPen(QPen(ink, 2));
    painter.drawLine(474, 266, 554, 266);
    painter.drawLine(474, 261, 474, 271);
    painter.drawLine(554, 261, 554, 271);
    painter.end();
    return image;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.setObjectName("herbariumCard");
    window.setWindowTitle(QStringLiteral("Zielnik cyfrowy — karta okazu"));
    window.resize(660, 450);
    window.setStyleSheet(R"(
        QWidget#herbariumCard { background-color: #edf2ee; color: #203931; }
        QGroupBox#previewBox, QGroupBox#detailsBox {
            background-color: #ffffff;
            border: 1px solid #aebfb5;
            border-radius: 6px;
            margin-top: 12px;
        }
        QGroupBox#previewBox::title, QGroupBox#detailsBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 5px;
            color: #244b3e;
            font-weight: bold;
        }
    )");

    const QPixmap sourceImage = drawSpecimen();
    const QString recordDescription = QStringLiteral(
        "ZL-047 — Mięta nadwodna (Mentha aquatica). "
        "Okaz zebrano przy brzegu stawu w sierpniu 1986 r. "
        "Na odbitce widać trzy pary liści i podziałkę w prawym dolnym rogu.");

    auto *mainLayout = new QVBoxLayout(&window);
    mainLayout->setContentsMargins(20, 16, 20, 16);
    mainLayout->setSpacing(12);

    auto *previewBox = new QGroupBox(QStringLiteral("Odbitka cyfrowa"), &window);
    previewBox->setObjectName("previewBox");
    previewBox->setMinimumHeight(236);
    auto *previewLayout = new QVBoxLayout(previewBox);
    previewLayout->setContentsMargins(14, 22, 14, 14);
    mainLayout->addWidget(previewBox, 1);

    auto *detailsBox = new QGroupBox(QStringLiteral("Opis okazu"), &window);
    detailsBox->setObjectName("detailsBox");
    detailsBox->setMinimumHeight(86);
    auto *detailsLayout = new QVBoxLayout(detailsBox);
    detailsLayout->setContentsMargins(14, 22, 14, 14);
    mainLayout->addWidget(detailsBox);

    auto *footerLayout = new QHBoxLayout;
    auto *closeButton = new QPushButton(QStringLiteral("Zamknij"), &window);
    footerLayout->addStretch();
    footerLayout->addWidget(closeButton);
    mainLayout->addLayout(footerLayout);
    QObject::connect(closeButton, &QPushButton::clicked, &window, &QWidget::close);

    // TODO 1: Dodaj etykiety do obu sekcji i wyświetl opis okazu.
    // TODO 2: Dopasuj odbitkę do obszaru podglądu i ją wyśrodkuj.
    // TODO 3: Włącz zawijanie i zaznaczanie tekstu opisu.

    window.show();
    return app.exec();
}
