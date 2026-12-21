# LPprojekt_informatyka_2026_27

**Autor:** Lena Pestka  
**Przedmiot:** Informatyka – Laboratorium / Projekt (2026/27)

Repozytorium zawiera kody z realizacji zajęć oraz projektów z przedmiotu Informatyka (Etap I w języku C++ z biblioteką SFML oraz Etap II w języku Python).

---

## Struktura repozytorium

```text
LPprojekt_informatyka_2026_27/
├── PROJEKT(I)/               # Etap I – gra Arkanoid w C++ (SFML 2.6.2)
│   ├── Arkanoid/             # Finalna wersja gry + testy jednostkowe
│   ├── Laby/                 # Kolejne etapy rozwoju gry z zajęć (Lab3 – Lab7)
│   └── README.md             # Szczegółowa dokumentacja Projektu I
├── PROJEKT(II)/              # Etap II – projekt w języku Python
│   └── PYTprojekt09.py
├── program2.cpp              # Plik testowy z ćwiczenia Git/GitHub
└── README.md                 # Opis repozytorium
```

---

## Projekt I – Gra Arkanoid (C++ / SFML)

Finalna wersja Projektu I znajduje się w folderze **`PROJEKT(I)/Arkanoid/`**, a pełna dokumentacja projektu (opis klas, paradygmatów obiektowych, sterowania, kompilacji oraz testów jednostkowych) znajduje się w pliku [`PROJEKT(I)/README.md`](PROJEKT(I)/README.md).

### Najważniejsze elementy Projektu I:
- obiektowa architektura oparta na klasach: `Game`, `Paletka`, `Pilka`, `Kamien` (dziedziczenie po `sf::RectangleShape`), `Statystyki`, `GameState`, `Menu`,
- dynamiczne zarządzanie obiektami (`new`/`delete` w `Game` i destruktorze `~Game()` oraz dynamiczny wektor bloków `std::vector<Kamien>` z usuwaniem zniszczonych klocków),
- system punktacji (+10 pkt za trafienie, +20 pkt za zniszczenie bloku), 3 życia, licznik czasu (120 s),
- zapis i odczyt stanu gry do pliku `zapis.txt` (`GameState`) oraz zapis historii wyników do pliku `wyniki.txt`,
- automatyczne testy jednostkowe klas w izolacji bez uruchamiania okna SFML (`Testy.h`, `testy_main.cpp` oraz flaga `--test`).
