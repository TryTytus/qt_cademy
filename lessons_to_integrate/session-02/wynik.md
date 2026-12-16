# Odbitka z cyfrowego zielnika

**Temat:** QLabel  
**Poziom:** Początkujący  
**Szacowany czas:** 15–20 minut

## Kontekst

Pracownia digitalizacji przygotowuje podgląd kart zielnika. Aplikacja ma już obraz odbitki i opis okazu, ale nie wyświetla ich w oknie. Uzupełnij kartę tak, by można było obejrzeć odbitkę bez zniekształceń i skopiować sygnaturę do notatek.

## Czego się nauczysz?

- Wyświetlać obraz i tekst w osobnych instancjach `QLabel`.
- Dopasowywać obraz do dostępnego miejsca z zachowaniem proporcji.
- Włączać zawijanie tekstu i zaznaczanie go myszą.

## Jak działa QLabel?

`QLabel` wyświetla m.in. tekst albo obraz. Wywołanie `setText()` zastępuje wcześniejszą zawartość etykiety, więc do jednoczesnego pokazania obrazu i opisu potrzebujesz dwóch etykiet. Rozmiar etykiety nie musi odpowiadać rozmiarowi obrazu: możesz wyśrodkować w niej wcześniej przeskalowaną odbitkę. W tym zadaniu obraz ma zachować stały rozmiar po zmianie wielkości okna, natomiast tekst ma dopasować się do szerokości karty.

## Twoje zadanie

Uzupełnij oba pola karty, korzystając z danych i układów przygotowanych w `main.cpp`.

### 1. Umieść etykiety na karcie

Dodaj nagłówek `<QLabel>`. Przy `TODO 1` utwórz dwie etykiety: jedną dodaj do `previewLayout`, a drugą do `detailsLayout`. Ustaw tekst drugiej etykiety na `recordDescription`. Po uruchomieniu opis powinien pojawić się w sekcji „Opis okazu”.

### 2. Dopasuj odbitkę bez rozciągania

Przy `TODO 2` przeskaluj `sourceImage` tak, by mieścił się w prostokącie **360 × 200 px**. Zachowaj proporcje obrazu i użyj płynnego skalowania (`Qt::SmoothTransformation`). Przekaż wynik etykiecie podglądu i wyśrodkuj go w pionie oraz w poziomie. Nie włączaj `scaledContents`: odbitka ma mieć **360 × 180 px** również po powiększeniu okna.

### 3. Przygotuj opis do czytania i kopiowania

Przy `TODO 3` ustaw format opisu na zwykły tekst (`Qt::PlainText`). Włącz zawijanie wierszy oraz zaznaczanie tekstu myszą. Po zwężeniu okna opis powinien układać się w większą liczbę wierszy, a sygnaturę `ZL-047` powinno dać się zaznaczyć i skopiować skrótem systemowym. Opis ma pozostać nieedytowalny.

## Dostępne elementy startera

- `previewLayout` — układ sekcji „Odbitka cyfrowa”.
- `detailsLayout` — układ sekcji „Opis okazu”.
- `sourceImage` — gotowy obraz typu `QPixmap` o wymiarach 640 × 320 px.
- `recordDescription` — gotowy opis okazu wraz z sygnaturą.

## Przydatne API

- `setText()` i `setPixmap()` — ustawiają treść etykiety; stosuj je na dwóch różnych etykietach.
- `QPixmap::scaled()` — zwraca nową kopię obrazu. Przy `Qt::KeepAspectRatio` mieści ją w podanych wymiarach bez zmiany proporcji.
- `setAlignment(Qt::AlignCenter)` — centruje zawartość etykiety w obu osiach.
- `setTextFormat(Qt::PlainText)` — wyświetla dane katalogowe dosłownie, bez interpretacji jako HTML.
- `setWordWrap(true)` — przenosi tekst do kolejnych wierszy, gdy brakuje miejsca.
- `setTextInteractionFlags(Qt::TextSelectableByMouse)` — pozwala zaznaczać tekst przeciągnięciem kursora i kopiować zaznaczenie.

## Wskazówki

- Prostokąt 360 × 200 px opisuje maksymalne wymiary, a nie docelowy kształt odbitki. Oryginał jest dwa razy szerszy niż wyższy, więc przy szerokości 360 px wystarczy 180 px wysokości.
- Wyśrodkuj zawartość etykiety, nie samą etykietę w układzie. Dzięki temu etykieta może zajmować wolne miejsce, a odbitka pozostanie na środku.

## Sprawdź działanie

1. Uruchom aplikację. W sekcji „Odbitka cyfrowa” powinien pojawić się rysunek rośliny, a w sekcji „Opis okazu” — opis zaczynający się od `ZL-047`.
2. Powiększ okno w obu kierunkach. Odbitka powinna pozostać na środku sekcji i nie zmieniać rozmiaru. Jej siatka powinna nadal składać się z kwadratów.
3. Zwęź okno w kierunku jego minimalnej szerokości. Opis powinien zająć więcej wierszy, ale jego ostatnie zdanie powinno pozostać widoczne.
4. Zaznacz myszą tylko `ZL-047`. Sygnatura powinna się podświetlić. Skopiuj ją skrótem `Ctrl+C` (na macOS `⌘C`) i wklej np. do edytora, w którym pracujesz nad kodem. W schowku powinna znaleźć się sama sygnatura. Pisanie przy zaznaczonym tekście w oknie aplikacji nie powinno zmieniać opisu.

## Kod startowy — main.cpp

```cpp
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
```
