# V1 — Co pokazać na mapie parku?

**Temat:** QCheckBox  
**Poziom:** Początkujący  
**Szacowany czas:** 20–25 minut

## Kontekst

Punkt informacji w Parku Nadbrzeżnym korzysta z prostej mapy, żeby wskazywać odwiedzającym miejsca przydatne podczas spaceru lub wycieczki rowerowej. Mapa pokazuje stałe nazwy miejsc i dodatkowe oznaczenia, ale na razie nie można zdecydować, które oznaczenia mają być widoczne. Dodaj panel, w którym da się przełączać każdą warstwę osobno albo włączyć i ukryć wszystkie naraz.

## Czego się nauczysz?

- Tworzyć niezależne pola `QCheckBox` i wiązać ich stan z widocznością elementów interfejsu.
- Używać stanu częściowego do sygnalizowania, że zaznaczono tylko część opcji.
- Rozróżniać zmianę stanu (`toggled`) od aktywacji pola przez użytkownika (`clicked`).

## Jak działa QCheckBox?

Zwykłe pole wyboru ma dwa stany: zaznaczony i odznaczony. Pola działają niezależnie, więc włączenie warstwy rowerowej nie musi wpływać na pozostałe. Pole trójstanowe może dodatkowo pokazać stan częściowy. Tutaj oznacza on, że włączono jedną lub dwie warstwy, a nie że którekolwiek oznaczenie jest częściowo widoczne.

Sygnał `toggled(bool)` zwykłego pola jest emitowany także po zmianie stanu przez `setChecked()`. Dzięki temu ta sama obsługa zadziała przy kliknięciu pojedynczej opcji i przy zmianie wszystkich naraz. Z kolei `setCheckState()` nie wywołuje `clicked`, więc aktualizacja wyglądu pola zbiorczego nie uruchomi ponownie jego akcji.

## Twoje zadanie

Dodaj cztery pola wyboru w panelu obok mapy. Steruj tylko dodatkowymi oznaczeniami: nazwy miejsc i kafelki mapy mają pozostać widoczne.

### 1. Dodaj niezależne przełączniki

Dodaj nagłówek `#include <QCheckBox>`. Przy `TODO 1` utwórz trzy zwykłe pola i dodaj je do `layerLayout` w kolejności z tabeli. Ustaw podane stany początkowe.

| Tekst pola | Oznaczenie na mapie | Stan początkowy |
|---|---|---|
| Woda pitna | `waterMarker` — „Punkt wody pitnej” przy Polanie | Zaznaczone |
| Stojaki rowerowe | `bikeMarker` — „Stojaki rowerowe” przy Moście | Odznaczone |
| Punkty widokowe | `viewMarker` — „Punkt widokowy” przy Wzgórzu | Zaznaczone |

Po uruchomieniu zobaczysz trzy niezależne opcje. Na tym etapie ich przełączanie jeszcze nie zmienia mapy.

### 2. Połącz pola z mapą

Przy `TODO 2` połącz `toggled(bool)` każdego pola z aktualizacją widoczności jego oznaczenia. Gdy pole jest zaznaczone, pokaż oznaczenie. Gdy jest odznaczone, ukryj je. Upewnij się, że przed pokazaniem okna mapa odpowiada stanom pól także wtedy, gdy użytkownik jeszcze niczego nie kliknął.

Po tym etapie możesz ukryć punkt wody i nadal widzieć punkt widokowy.

### 3. Zsynchronizuj pole „Wszystkie warstwy”

Przy `TODO 3` utwórz pole „Wszystkie warstwy”, włącz jego tryb trójstanowy i umieść je na początku `layerLayout`, nad pozostałymi polami. Ustawiaj jego stan na podstawie liczby zaznaczonych opcji: `Qt::Unchecked` dla zera, `Qt::PartiallyChecked` dla jednej lub dwóch, `Qt::Checked` dla trzech. Wylicz stan przy uruchomieniu i odświeżaj go po zmianie dowolnego pojedynczego pola.

Po tym etapie pole zbiorcze zaczyna w stanie częściowym i odzwierciedla zmiany dokonywane w trzech opcjach poniżej.

### 4. Przełączaj komplet warstw

Przy `TODO 4` obsłuż `clicked` pola zbiorczego. Jeśli przed kliknięciem wszystkie warstwy były włączone, wyłącz je. W przeciwnym razie włącz wszystkie. Ustal docelową wartość raz, na podstawie trzech pól warstw, zanim zmienisz którekolwiek z nich. Pole zbiorcze mogło już zmienić własny stan, zanim sygnał dotarł do Twojej obsługi.

Zmień stany trzech pól przez `setChecked()`, korzystając z połączeń z poprzednich etapów. Po kliknięciu pole zbiorcze ma wskazywać pełne zaznaczenie albo jego brak, a mapa ma od razu pokazywać odpowiednie oznaczenia.

## Dostępne elementy startera

- `layerLayout` — pionowy układ na cztery pola. Użyj `insertWidget(0, ...)`, aby dodać pole zbiorcze nad trzema istniejącymi opcjami.
- `waterMarker`, `bikeMarker`, `viewMarker` — gotowe etykiety oznaczeń. Starter pokazuje wodę i punkt widokowy, a ukrywa stojaki. Ukrycie etykiety nie usuwa nazwy miejsca ani nie przesuwa kafelków.
- `window` — główne okno. Jeśli podłączasz lambdę, możesz przekazać `&window` jako obiekt kontekstu w `connect()`.

## Przydatne API

- `setChecked(bool)` i `isChecked()` — ustawiaj i odczytuj stan pojedynczych warstw. Programowa zmiana stanu zwykłego pola uruchomi jego obsługę `toggled`, jeśli rzeczywiście zmieni wartość.
- `toggled(bool)` — wykorzystaj do aktualizacji mapy i podsumowania po zmianie pojedynczej warstwy.
- `setVisible(bool)` — pokaż albo ukryj etykietę bez usuwania jej z układu.
- `setTristate(true)` — pozwól polu zbiorczemu reprezentować także częściowy wybór.
- `setCheckState(Qt::CheckState)` — ustaw jeden z trzech stanów pola zbiorczego bez wywoływania `clicked`.
- `clicked(bool)` — obsłuż pole zbiorcze po aktywacji myszą lub klawiaturą. Nie używaj argumentu `bool` do ustalenia, czy wszystkie warstwy były wcześniej włączone.

## Wskazówki

1. Potraktuj trzy pola warstw jako źródło informacji o wyborze. Pole zbiorcze podsumowuje ich stan, a kliknięcie go zmienia ich wartości.
2. Możesz użyć tej samej lambdy do odświeżania pola zbiorczego po zmianie każdej z trzech opcji. Wywołaj ją też raz przy uruchomieniu.

## Sprawdź działanie

1. **Uruchom aplikację.** Zaznaczone są „Woda pitna” i „Punkty widokowe”; „Stojaki rowerowe” są odznaczone. Na mapie widać oznaczenia przy Polanie i Wzgórzu, a „Wszystkie warstwy” ma stan częściowy.
2. **Odznacz „Woda pitna”.** Znika tylko „Punkt wody pitnej”. Nazwa Polany i oznaczenie przy Wzgórzu pozostają widoczne. Pole zbiorcze nadal jest częściowo zaznaczone.
3. **Kliknij częściowo zaznaczone pole „Wszystkie warstwy”.** Wszystkie trzy opcje zostają zaznaczone. Widać wszystkie oznaczenia, a pole zbiorcze jest w pełni zaznaczone.
4. **Kliknij „Wszystkie warstwy” ponownie.** Wszystkie opcje są odznaczone i znikają wszystkie trzy oznaczenia. Nazwy miejsc oraz układ mapy pozostają bez zmian. Kliknij pole jeszcze raz: wszystkie oznaczenia wracają, a pole jest w pełni zaznaczone.
5. **Odznacz kolejno wszystkie trzy pojedyncze opcje.** Po pierwszej i drugiej zmianie pole zbiorcze jest częściowo zaznaczone. Po trzeciej jest odznaczone i na mapie nie ma żadnego z dodatkowych oznaczeń.
