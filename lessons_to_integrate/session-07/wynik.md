# Etykieta pod lupą

**Temat:** `QTextEdit`  
**Poziom:** Początkujący  
**Szacowany czas:** 20–25 minut

## Kontekst

Pracownia muzealna przygotowuje etykiety do gablot. Przykładowy opis jest już gotowy, ale w aplikacji brakuje miejsca, w którym redaktor może go skrócić, wyróżnić nazwę eksponatu i bezpiecznie wycofać nieudaną zmianę. Dodaj edytor, w którym od razu widać efekty tych poprawek.

## Czego się nauczysz?

- Utworzysz `QTextEdit` i wczytasz do niego wieloakapitowy tekst bez formatowania.
- Zmienisz grubość czcionki zaznaczonego fragmentu lub tekstu wpisywanego od pozycji kursora.
- Zsynchronizujesz przyciski paska narzędzi z formatem kursora i historią dokumentu.

## Jak działa QTextEdit?

`QTextEdit` to wielowierszowy edytor, który pozwala formatować poszczególne fragmenty dokumentu. Jeśli zaznaczysz tekst, zmiana grubości czcionki obejmie zaznaczenie. Jeśli nic nie zaznaczysz, zmiana dotyczy znaków wpisywanych od bieżącej pozycji kursora. Przesunięcie kursora do innego fragmentu może zmienić bieżący format bez klikania przycisku na pasku. Samo zapamiętanie, czy przycisk został naciśnięty, nie wystarczy więc do pokazania aktualnego formatowania.

## Twoje zadanie

Dodaj edytor etykiety oraz uruchom trzy przyciski przygotowanego paska: **Pogrubienie**, **Cofnij** i **Ponów**. Pracuj w miejscach oznaczonych `TODO` w `main()`.

### 1. Otwórz szkic w edytorze

Dodaj nagłówek `<QTextEdit>`, utwórz edytor i umieść go w `documentLayout` pod nagłówkiem **Treść etykiety**. Wczytaj `draftText` przez `setPlainText()`. Nie przycinaj pustych wierszy i pozostaw edytor dostępny do pisania. Na pasku wszystkie trzy przyciski mają być początkowo nieaktywne w następującym sensie: **Pogrubienie** jest odznaczone, ale można je kliknąć, a **Cofnij** i **Ponów** są wyłączone. Starter ustawia już te stany.

Po uruchomieniu zobaczysz trzy akapity i będziesz móc zmienić ich treść. Na tym etapie przyciski nie muszą jeszcze reagować.

### 2. Połącz pogrubienie z bieżącym formatem

Użyj sygnału `clicked(bool)` przycisku `boldButton`. Włącz pogrubienie przez `setFontWeight(QFont::Bold)`, a gdy przycisk zostaje odznaczony, przywróć `QFont::Normal`. Po kliknięciu przekaż fokus z powrotem do edytora, żeby można było od razu kontynuować pisanie. Dodaj nagłówki `<QFont>` i `<QTextCharFormat>` potrzebne do pracy z formatem.

Połącz sygnał `currentCharFormatChanged` edytora z aktualizacją stanu przycisku. Przycisk ma być zaznaczony, gdy bieżący format ma grubość co najmniej `QFont::Bold`, i odznaczony w przeciwnym razie. Sprawdzaj to, umieszczając kursor wewnątrz słowa, a nie na granicy dwóch różnych formatów. Zmiana wyglądu przycisku podczas przenoszenia kursora nie powinna modyfikować dokumentu.

Po tym etapie możesz wyróżnić nazwę eksponatu w środku akapitu i odczytać z paska, czy tekst pod kursorem jest pogrubiony.

### 3. Podłącz historię dokumentu

Połącz `undoButton` i `redoButton` z operacjami cofania i ponawiania edytora. Nie twórz własnej historii. Użyj `undoAvailable(bool)` i `redoAvailable(bool)`, żeby włączać każdy przycisk tylko wtedy, gdy jest co cofnąć lub ponowić.

Po tym etapie pasek ma reagować zarówno na zmiany tekstu, jak i na formatowanie zaznaczonego fragmentu.

## Dostępne elementy startera

- `documentPanel` i `documentLayout` — panel dokumentu i jego układ; dodaj edytor po etykiecie nagłówka.
- `draftText` — gotowy szkic z trzema akapitami.
- `boldButton` — przycisk dwustanowy na pasku narzędzi.
- `undoButton` i `redoButton` — przyciski historii, początkowo wyłączone.

## Przydatne API

- `QTextEdit::setPlainText()` — wczytuje szkic jako zwykły tekst, zachowuje podziały wierszy i czyści historię zmian.
- `QTextEdit::setFontWeight()` — zmienia grubość czcionki dla zaznaczenia albo aktualizuje format kolejnych wpisywanych znaków.
- `QTextEdit::currentCharFormatChanged(const QTextCharFormat &)` i `QTextCharFormat::fontWeight()` — pozwalają odczytać grubość czcionki bieżącego formatu po jego zmianie.
- `QAbstractButton::clicked(bool)` i `setChecked()` — pierwszy reaguje na użycie przycisku, druga metoda ustawia jego stan bez emitowania `clicked`.
- `QTextEdit::undo()` i `redo()` — cofają i ponawiają zmiany, korzystając z wbudowanej historii edytora.
- `QTextEdit::undoAvailable(bool)` i `redoAvailable(bool)` — przekazują stan dostępności, który można podać do `QWidget::setEnabled()` odpowiedniego przycisku.

## Wskazówki

1. Potraktuj dokument jako źródło informacji o bieżącym formacie. Pasek narzędzi zmienia dokument po kliknięciu, ale przy zwykłym ruchu kursora tylko pokazuje jego stan.
2. Podłącz zmianę formatowania do `clicked(bool)`, a nie do `toggled(bool)`. W przeciwnym razie `setChecked()` wywołane podczas synchronizacji paska może ponownie uruchomić formatowanie.

## Sprawdź działanie

1. **Stan początkowy.** Uruchom aplikację. W edytorze są trzy zwykłe akapity oddzielone pustymi wierszami. **Pogrubienie** jest odznaczone, a **Cofnij** i **Ponów** są wyłączone.
2. **Formatowanie zaznaczenia.** Zaznacz tylko „kompas kieszonkowy” w pierwszym akapicie i kliknij **Pogrubienie**. Ma się pogrubić wyłącznie zaznaczony fragment, a **Cofnij** ma się włączyć.
3. **Przenoszenie kursora.** Kliknij wewnątrz słowa „kompas”, a następnie wewnątrz zwykłego słowa „mosiężnej”. Przycisk ma się najpierw zaznaczyć, a potem odznaczyć. Wygląd tekstu nie powinien się zmienić.
4. **Cofanie i ponawianie.** Po wykonaniu punktów 2 i 3 kliknij **Cofnij**. Zwrot ma stracić pogrubienie, **Cofnij** ma się wyłączyć, a **Ponów** włączyć. Kliknij **Ponów**: pogrubienie ma wrócić, a **Ponów** ponownie się wyłączyć.
5. **Powrót do zwykłej czcionki.** Zaznacz ponownie dokładnie pogrubiony zwrot i kliknij zaznaczony przycisk **Pogrubienie**. Zwrot ma wrócić do zwykłej grubości, bez zmiany jego treści.
6. **Pisanie bez zaznaczenia.** Ustaw kursor po ostatniej kropce i naciśnij Enter. Włącz **Pogrubienie** i od razu wpisz „Nota:”. Wyłącz pogrubienie i od razu dopisz „ opis roboczy”. W nowym wierszu tylko „Nota:” ma być pogrubione; po żadnym kliknięciu nie trzeba ponownie klikać w edytor.

## Kod startowy — main.cpp

```cpp
#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const QString draftText = QStringLiteral(
        "Ten kompas kieszonkowy zamknięto w mosiężnej oprawie. "
        "Pokrywa chroniła szkiełko podczas wędrówki.\n\n"
        "Na tarczy umieszczono skróty kierunków świata. "
        "Zachowany ślad po uchwycie wskazuje, że kompas można było "
        "przypiąć do paska.\n\n"
        "Eksponat pochodzi ze zbiorów pracowni kartograficznej.");

    QWidget window;
    window.setWindowTitle(QStringLiteral("Pracownia etykiet"));
    window.resize(800, 450);
    window.setMinimumWidth(600);
    window.setObjectName(QStringLiteral("workbench"));
    window.setStyleSheet(QStringLiteral(R"(
        QWidget#workbench { background: #e8eee8; }
        QLabel#heading { color: #172f29; font-size: 23px; font-weight: bold; }
        QLabel#eyebrow { color: #3a6055; font-size: 12px; font-weight: bold; }
        QFrame#documentPanel { background: #fcfdf9; border: 1px solid #c5d2c8; }
        QFrame#documentPanel QLabel { color: #243f37; font-weight: bold; }
        QFrame#briefPanel { background: #233d35; border-radius: 6px; }
        QFrame#briefPanel QLabel { color: #f3f7ef; }
        QLabel#inventory { font-size: 20px; font-weight: bold; }
    )"));

    auto *rootLayout = new QVBoxLayout(&window);
    rootLayout->setContentsMargins(22, 18, 22, 22);
    rootLayout->setSpacing(10);

    auto *eyebrow = new QLabel(QStringLiteral("WYSTAWA  /  MAPY I PODRÓŻE"), &window);
    eyebrow->setObjectName(QStringLiteral("eyebrow"));
    auto *heading = new QLabel(QStringLiteral("Etykieta do gabloty"), &window);
    heading->setObjectName(QStringLiteral("heading"));
    rootLayout->addWidget(eyebrow);
    rootLayout->addWidget(heading);

    auto *toolbarLayout = new QHBoxLayout;
    auto *boldButton = new QPushButton(QStringLiteral("Pogrubienie"), &window);
    boldButton->setCheckable(true);
    auto *undoButton = new QPushButton(QStringLiteral("Cofnij"), &window);
    auto *redoButton = new QPushButton(QStringLiteral("Ponów"), &window);
    undoButton->setEnabled(false);
    redoButton->setEnabled(false);
    toolbarLayout->addWidget(boldButton);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(undoButton);
    toolbarLayout->addWidget(redoButton);
    rootLayout->addLayout(toolbarLayout);

    auto *workspaceLayout = new QHBoxLayout;
    workspaceLayout->setSpacing(12);
    rootLayout->addLayout(workspaceLayout, 1);

    auto *documentPanel = new QFrame(&window);
    documentPanel->setObjectName(QStringLiteral("documentPanel"));
    documentPanel->setMinimumHeight(265);
    auto *documentLayout = new QVBoxLayout(documentPanel);
    documentLayout->setContentsMargins(14, 14, 14, 14);
    auto *documentTitle = new QLabel(QStringLiteral("Treść etykiety"), documentPanel);
    documentLayout->addWidget(documentTitle, 0, Qt::AlignTop);
    workspaceLayout->addWidget(documentPanel, 1);

    auto *briefPanel = new QFrame(&window);
    briefPanel->setObjectName(QStringLiteral("briefPanel"));
    briefPanel->setFixedWidth(185);
    auto *briefLayout = new QVBoxLayout(briefPanel);
    briefLayout->setContentsMargins(14, 16, 14, 16);
    briefLayout->setSpacing(10);
    auto *inventory = new QLabel(QStringLiteral("K-014"), briefPanel);
    inventory->setObjectName(QStringLiteral("inventory"));
    briefLayout->addWidget(new QLabel(QStringLiteral("Gablota 02"), briefPanel));
    briefLayout->addWidget(inventory);
    auto *brief = new QLabel(QStringLiteral(
        "Pamiątki podróżne. Etykieta ma być czytelna dla osoby stojącej przy gablocie. "
        "Wyróżnij nazwę eksponatu, nie cały opis."), briefPanel);
    brief->setWordWrap(true);
    briefLayout->addWidget(brief);
    briefLayout->addStretch();
    workspaceLayout->addWidget(briefPanel);

    // TODO 1: Dodaj edytor do panelu dokumentu i wczytaj szkic.
    // TODO 2: Połącz przycisk pogrubienia z bieżącym formatem tekstu.
    // TODO 3: Podłącz cofanie, ponawianie i dostępność obu operacji.

    window.show();
    return app.exec();
}
```
