# V1 — Odbitka z cyfrowego zielnika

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
