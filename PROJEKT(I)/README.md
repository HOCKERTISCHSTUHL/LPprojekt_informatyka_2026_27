# Projekt I - Arkanoid (C++ / SFML)

Autor: Lena Pestka  
Język: C++ (C++20), biblioteka SFML 2.6.2 (x64, linkowanie statyczne)

## O grze

Prosta gra typu Arkanoid napisana obiektowo w C++ z użyciem SFML. W folderze `Laby/` zostawiłam wszystkie wcześniejsze etapy z zajęć (od sceny statycznej w Lab3 aż po menu i zapis stanu gry z Lab7), a w `Arkanoid/` jest gotowa, uporządkowana wersja do oddania.

Plansza ma 7 rzędów po 6 klocków na jagodowo-śliwkowym tle. Kolor klocka pokazuje, ile ma jeszcze życia:
- ciemna fuksja (3 HP)
- intensywny róż (2 HP)
- jasny róż (1 HP)

Za samo trafienie klocka wpada 10 punktów, a za jego zniszczenie dodatkowe 20. Na start ma się 3 życia i 120 sekund. Jak piłka spadnie na dół, traci się jedno życie i wraca na środek. Wygrana jest po zbiciu wszystkich klocków, a przegrana po stracie żyć albo kiedy skończy się czas. Na końcu wynik dopisuje się do pliku `wyniki.txt`, który można potem podejrzeć z menu.

## Sterowanie

W menu głównym:
- strzałka w górę / w dół - wybór opcji (Nowa gra, Wczytaj gre, Wyniki, Wyjscie)
- Enter - zatwierdzenie

W trakcie gry:
- A / strzałka w lewo - ruch paletki w lewo
- D / strzałka w prawo - ruch paletki w prawo
- P - pauza (dodatkowo wypisuje aktualny `GameState` w konsoli)
- F5 - zapis stanu gry do pliku `zapis.txt`
- ESC - powrót do menu

## Podział na klasy

Cała logika jest rozbita na osobne klasy, w `main.cpp` uruchamiany jest tylko obiekt `Game` (albo testy z parametrem `--test`). Wszystkie pola klas są prywatne i wystawiane przez publiczne metody oraz gettery `const`.

- `Game` (`Game.h`, `Game.cpp`) - okno SFML, główna pętla (`processEvents`, `update`, `render`) i stany gry (`MenuGlowne`, `Playing`, `EkranWynikow`, `KoniecGry`, `Wygrana`). Obiekty `Menu`, `Paletka`, `Pilka` i `Statystyki` są tworzone dynamicznie przez `new` w konstruktorze i zwalniane przez `delete` w destruktorze `~Game()`. Klocki siedzą w `std::vector<Kamien>` i po zniszczeniu są od razu usuwane przez `erase`.
- `Paletka` (`Paletka.h`) - pozycja, rozmiar, prędkość paletki, ruch w lewo/prawo i pilnowanie krawędzi okna (`ograniczRuch`).
- `Pilka` (`Pilka.h`) - ruch piłki i wykrywanie kolizji ze ścianami (`kolizjaSciana`), paletką (`kolizjaPaletka`) oraz klockiem (`kolizjaKamien`).
- `Kamien` (`Kamien.h`, `Kamien.cpp`) - dziedziczy publicznie po `sf::RectangleShape`. Ma swoje HP, flagę zniszczenia i statyczną tablicę kolorów `static const array<sf::Color, 4> kolory` zdefiniowaną w `Kamien.cpp`, wspólną dla wszystkich klocków.
- `Statystyki` (`Statystyki.h`) - punkty, życia, odliczanie czasu, pasek u góry ekranu oraz zapis i odczyt pliku `wyniki.txt`.
- `GameState` (`gamestate.h`, `gamestate.cpp`) - przechowuje dane potrzebne do zapisu gry (pozycję paletki, piłki, prędkość, statystyki i listę niezniszczonych klocków w `BlockData`). Obsługuje `capture`, `print`, `saveToFile`, `loadFromFile` i `apply`.
- `Menu` (`Menu.h`) - 4 opcje menu i przesuwanie zaznaczenia strzałkami.

## Kompilacja i uruchomienie

Projekt był robiony w Visual Studio (konfiguracja `Release | x64` lub `Debug | x64`) z biblioteką SFML 2.6.2 (wersja statyczna, definicja `SFML_STATIC`). W katalogu roboczym musi leżeć plik czcionki `arial.ttf`.

Potrzebne biblioteki do linkowania w Release: `sfml-graphics-s.lib`, `sfml-window-s.lib`, `sfml-system-s.lib`, `opengl32.lib`, `freetype.lib`, `winmm.lib`, `gdi32.lib`.

## Testy jednostkowe

W pliku `Testy.h` jest 29 prostych testów sprawdzających osobno klasy `Paletka`, `Pilka`, `Kamien`, `Statystyki` i `GameState` bez otwierania okna gry (m.in. ruch, odbicia, kolizje, zmniejszanie HP, naliczanie punktów i pełny zapis/odczyt pliku przez `GameState`).

Można je odpalić na dwa sposoby:
1. Z głównego programu z flagą:
   ```cmd
   ProjektKoncowy.exe --test
   ```
2. Kompilując osobno `testy_main.cpp`, `Kamien.cpp` i `gamestate.cpp` (bez `Game.cpp` i `main.cpp`) z SFML. Program wypisuje `[OK]` lub `[BLAD]` dla każdego testu i zwraca 0, jeśli wszystko przejdzie.
