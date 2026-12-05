
NIE UZYWAJ GO!!!!
---
name: frontend-playwright-qa
description: Weryfikuj każdą zmianę frontendu w działającej aplikacji za pomocą Playwright MCP. Otwórz zmienioną stronę, przeklikaj wdrożoną funkcję i zapisz raport Markdown z wynikami i rzeczami do poprawy.
---

# Weryfikacja frontendu w Playwright MCP

1. Ustal zmienione widoki i oczekiwane zachowanie na podstawie zadania oraz zmian w kodzie. Uruchom aplikację według instrukcji projektu albo użyj dostępnego środowiska testowego. Do działań zapisujących dane używaj danych testowych.
2. Otwórz aplikację przez Playwright MCP. Przejdź do funkcji tak, jak zrobiłby to użytkownik. Użyj migawki strony, żeby znaleźć właściwe kontrolki, i faktycznie wykonaj interakcje przez MCP. Dla każdej ścieżki sprawdź widoczny rezultat. Przy zmianie czysto wizualnej otwórz zmieniony widok i sprawdź efekt w przeglądarce.
3. Sprawdź główny scenariusz, istotne przypadki brzegowe oraz bezpośrednio powiązane ścieżki. Przy zmianach układu sprawdź widok na komputerze i telefonie. Sprawdź błędy konsoli i nieudane żądania związane z testowaną ścieżką. Zapisz zrzut ekranu, jeśli ułatwi odtworzenie problemu.
4. Napraw znalezione problemy, jeśli mieszczą się w zakresie zadania, i powtórz przez MCP scenariusze objęte poprawką.
5. Po weryfikacji utwórz raport w `qa/frontend/YYYY-MM-DD-HHMM-<funkcja>.md` w katalogu głównym projektu. Jeśli plik istnieje, wybierz unikatową nazwę. Zapisz adres i środowisko testowe, wykonane scenariusze z oczekiwanym i rzeczywistym wynikiem, wynik ponownego testu po poprawkach oraz problemy pozostałe do poprawy z krokami odtworzenia. Jeśli nic nie wymaga poprawy w sprawdzonym zakresie, odnotuj to w raporcie. Podaj ścieżkę raportu w podsumowaniu zadania.

Jeśli aplikacja, Playwright MCP lub dane testowe blokują scenariusz, zapisz w raporcie przyczynę, wykonane próby i zakres pominiętych sprawdzeń. Oznacz te scenariusze jako „zablokowane”. Testy jednostkowe, build i analiza kodu mogą uzupełnić weryfikację w przeglądarce.
