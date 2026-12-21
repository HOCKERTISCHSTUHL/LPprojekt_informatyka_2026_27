# PROJEKT I – Gra Arkanoid (C++ / SFML)

**Autor:** Lena Pestka  
**Język i biblioteka:** C++ (C++20), SFML 2.6.2 (wersja statyczna x64)

---

## 1. Opis projektu

Celem Projektu I jest realizacja gry zręcznościowej **Arkanoid** w języku C++ z wykorzystaniem programowania obiektowego oraz zewnętrznej biblioteki graficznej **SFML**.

W folderze `Laby/` zachowano kolejne etapy iteracyjnego rozwoju aplikacji wykonywane podczas zajęć (od podstawowej sceny SFML w `Lab3`, przez klasy `Paletka`, `Pilka`, `Kamien`, klasę `Game`, aż po `Menu` i `GameState` w `Lab7`).  
Finalna, uporządkowana wersja projektu znajduje się w folderze **`Arkanoid/`**.

---

## 2. Struktura folderu `PROJEKT(I)`

```text
PROJEKT(I)/
├── Arkanoid/              # Finalna wersja projektu
│   ├── main.cpp           # Punkt wejścia (uruchomienie gry lub testów --test)
│   ├── Game.h / Game.cpp  # Główna klasa zarządzająca grą i pętlą gry
│   ├── Paletka.h          # Klasa paletki gracza
│   ├── Pilka.h            # Klasa piłki (ruch i detekcja kolizji)
│   ├── Kamien.h / .cpp    # Klasa bloku dziedzicząca po sf::RectangleShape
│   ├── Statystyki.h       # Punkty, życia, czas oraz obsługa pliku wyniki.txt
│   ├── gamestate.h / .cpp # Zapis i odczyt stanu gry (zapis.txt)
│   ├── Menu.h             # Menu główne gry
│   ├── Testy.h            # Automatyczne testy jednostkowe klas
│   ├── testy_main.cpp     # Niezależny program uruchamiający same testy
│   └── arial.ttf          # Czcionka używana w menu i statystykach
├── Laby/                  # Archiwum etapów pośrednich z zajęć (Lab3–Lab7)
└── README.md              # Dokumentacja Projektu I
```

---

## 3. Projekt klas i decyzje obiektowe

Logika gry została w całości podzielona na niezależne klasy, dzięki czemu w `main.cpp` nie ma żadnej logiki gry umieszczonej luzem.

| Klasa | Pliki | Odpowiedzialność |
| :--- | :--- | :--- |
| `Game` | `Game.h`, `Game.cpp` | Zarządza oknem SFML, stanami aplikacji (`MenuGlowne`, `Playing`, `EkranWynikow`, `KoniecGry`, `Wygrana`), pętlą gry (`processEvents`, `update`, `render`) oraz cyklem życia obiektów. |
| `Paletka` | `Paletka.h` | Przechowuje pozycję, wymiary i prędkość paletki; odpowiada za ruch w lewo/prawo, ograniczenie do krawędzi ekranu (`ograniczRuch`) i rysowanie. |
| `Pilka` | `Pilka.h` | Przechowuje pozycję, wektor prędkości i promień; realizuje ruch (`przesun`) oraz kolizje ze ścianami (`kolizjaSciana`), paletką (`kolizjaPaletka`) i blokiem (`kolizjaKamien`). |
| `Kamien` | `Kamien.h`, `Kamien.cpp` | Dziedziczy publicznie po `sf::RectangleShape`. Rozszerza blok o punkty życia (`punktyZycia`), flagę zniszczenia oraz wspólną dla wszystkich obiektów statyczną tablicę kolorów (`kolory`). |
| `Statystyki` | `Statystyki.h` | Odpowiada za punkty, liczbę żyć, odliczanie czasu, wyświetlanie paska HUD oraz zapis/odczyt pliku `wyniki.txt`. |
| `GameState` | `gamestate.h`, `gamestate.cpp` | Kontener danych stanu gry (bez logiki rysowania). Wykonuje zrzut stanu (`capture`), zapis do pliku (`saveToFile`), odczyt (`loadFromFile`) oraz przywrócenie stanu obiektów (`apply`). |
| `Menu` | `Menu.h` | Obsługuje nawigację strzałkami i wyświetlanie 4 opcji menu głównego. |

### Zastosowane mechanizmy C++ / OOP:
- **Hermetyzacja (enkapsulacja):** wszystkie pola klas są prywatne (`private`), a komunikacja odbywa się wyłącznie przez publiczne metody i gettery `const`.
- **Dziedziczenie i pola statyczne:** `Kamien` dziedziczy po `sf::RectangleShape` oraz korzysta ze statycznej tablicy kolorów `static const array<sf::Color, 4> kolory` zdefiniowanej w `Kamien.cpp`, aby nie powielać tabeli kolorów w każdym obiekcie.
- **Dynamiczna obsługa obiektów:** obiekty `Menu`, `Paletka`, `Pilka` i `Statystyki` są tworzone dynamicznie operatorem `new` w konstruktorze `Game::Game()` i zwalniane operatorem `delete` w destruktorze `Game::~Game()`. Plansza bloków jest zarządzana dynamicznie przez `std::vector<Kamien>` (`emplace_back`, `clear` oraz `erase` po zniszczeniu bloku).
- **Niezależność klas:** klasy `Paletka`, `Pilka`, `Kamien`, `Statystyki` i `GameState` nie zależą od klasy `Game` ani od otwartego okna SFML, co pozwala na ich osobne testowanie jednostkowe.

---

## 4. Zasady gry i sterowanie

### Menu główne
- **Strzałka w górę / w dół** – wybór opcji (`Nowa gra`, `Wczytaj gre`, `Wyniki`, `Wyjscie`)
- **Enter** – zatwierdzenie wyboru

### Rozgrywka
- **A / Strzałka w lewo** – ruch paletki w lewo
- **D / Strzałka w prawo** – ruch paletki w prawo
- **P** – pauza (z wypisaniem zrzutu `GameState` w konsoli)
- **F5** – zapis bieżącego stanu gry do pliku `zapis.txt`
- **ESC** – powrót do menu głównego

### Punktacja i warunki końca gry
- Plansza składa się z siatki **7 × 6 bloków** o wytrzymałości zależnej od rzędu (fuksja: 3 HP, intensywny róż: 2 HP, jasny róż: 1 HP) na jagodowo-śliwkowym tle.
- **+10 pkt** za trafienie bloku, **+20 pkt** bonusu za całkowite zniszczenie bloku.
- Gracz zaczyna z **3 życiami** i limitem **120 sekund**.
- Utrata piłki poniżej dolnej krawędzi odejmuje 1 życie. Wygrana następuje po usunięciu wszystkich bloków, a przegrana po utracie wszystkich żyć lub upływie czasu. Wynik zapisywany jest automatycznie do `wyniki.txt`.

---

## 5. Kompilacja i uruchomienie

### Wymagania
- Kompilator C++ (Visual Studio / MSVC lub MinGW g++)
- Biblioteka **SFML 2.6.2** (x64)
- Plik czcionki `arial.ttf` w katalogu roboczym uruchomienia programu

### Visual Studio (konfiguracja statyczna x64)
1. Otwórz projekt w Visual Studio i wybierz konfigurację `Release | x64` (lub `Debug | x64`).
2. Ustaw ścieżki do `SFML-2.6.2/include` i `SFML-2.6.2/lib`, definicję preprocesora `SFML_STATIC` oraz biblioteki `sfml-graphics-s.lib`, `sfml-window-s.lib`, `sfml-system-s.lib`, `opengl32.lib`, `freetype.lib`, `winmm.lib`, `gdi32.lib`.
3. Skompiluj i uruchom (`F5`).

---

## 6. Testy jednostkowe (automatyczne)

W pliku `Testy.h` zaimplementowano automatyczny zestaw **29 testów jednostkowych**, sprawdzających w izolacji (bez otwierania okna gry) poprawność działania metod klas:
- `Paletka` – pozycja startowa, ruch w lewo/prawo, ograniczenie lewej i prawej granicy ekranu,
- `Pilka` – ruch, odbicia X/Y, odbicia od ścian, kolizja z paletką, brak fałszywej kolizji, kolizja z blokiem `Kamien`,
- `Kamien` – stan początkowy HP, zmniejszanie HP po trafieniu, niszczenie przy 0 HP, blokada zejścia poniżej 0 HP,
- `Statystyki` – wartości startowe, dodawanie punktów, odejmowanie żyć, odliczanie czasu, zabezpieczenie przed ujemnym czasem, reset,
- `GameState` – pełny cykl `capture` → `saveToFile` → `loadFromFile` → `apply` na nowych obiektach oraz weryfikacja pomijania zniszczonych bloków.

### Jak uruchomić testy:
1. **Przez parametr programu głównego:**
   ```cmd
   ProjektKoncowy.exe --test
   ```
2. **Jako osobny, niezależny program testowy** (kompilowany bez `Game.cpp` i `main.cpp`):
   skompilować razem pliki `testy_main.cpp`, `Kamien.cpp`, `gamestate.cpp` z biblioteką SFML i uruchomić plik wynikowy. Program wypisuje wynik `[OK]` / `[BLAD]` dla każdego testu i zwraca kod wyjścia `0` (gdy wszystkie testy przejdą) lub `1` (gdy którykolwiek test zawiedzie).
