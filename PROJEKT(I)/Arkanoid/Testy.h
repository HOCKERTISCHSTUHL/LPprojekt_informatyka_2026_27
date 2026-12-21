#ifndef TESTY_H
#define TESTY_H

#include <iostream>
#include <cstdio>
#include <cmath>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Kamien.h"
#include "Statystyki.h"
#include "gamestate.h"

using namespace std;

// Pomocnicza funkcja sprawdzajaca pojedynczy warunek testowy
inline void sprawdzTest(bool warunek, string nazwaTestu, int& zdane, int& wszystkie) {
    wszystkie = wszystkie + 1;
    if (warunek == true) {
        zdane = zdane + 1;
        cout << "[OK]   " << nazwaTestu << endl;
    }
    else {
        cout << "[BLAD] " << nazwaTestu << endl;
    }
}

// 1. Testy jednostkowe klasy Paletka (w pelnej izolacji, bez okna gry)
inline void testPaletka(int& zdane, int& wszystkie) {
    cout << "\n--- TESTY KLASY PALETKA ---" << endl;
    Paletka pal(320, 440, 100, 20, 8);

    sprawdzTest(pal.getX() == 320 && pal.getY() == 440, "Pozycja startowa paletki", zdane, wszystkie);

    pal.przesunLewo();
    sprawdzTest(pal.getX() == 312, "Ruch paletki w lewo", zdane, wszystkie);

    pal.przesunPrawo();
    sprawdzTest(pal.getX() == 320, "Ruch paletki w prawo", zdane, wszystkie);

    // Wyjscie za lewa granice ekranu (szerokosc = 640, polowa paletki = 50)
    pal.setPosition(sf::Vector2f(10, 440));
    string lewa = pal.ograniczRuch(640);
    sprawdzTest(pal.getX() == 50 && lewa == "LEWA GRANICA", "Ograniczenie lewej krawedzi", zdane, wszystkie);

    // Wyjscie za prawa granice ekranu
    pal.setPosition(sf::Vector2f(630, 440));
    string prawa = pal.ograniczRuch(640);
    sprawdzTest(pal.getX() == 590 && prawa == "PRAWA GRANICA", "Ograniczenie prawej krawedzi", zdane, wszystkie);
}

// 2. Testy jednostkowe klasy Pilka (ruch, odbicia, sciany, paletka, kamien)
inline void testPilka(int& zdane, int& wszystkie) {
    cout << "\n--- TESTY KLASY PILKA ---" << endl;
    Pilka p(100, 100, 4, 3, 8);

    p.przesun();
    sprawdzTest(p.getX() == 104 && p.getY() == 103, "Przesuniecie pilki o (vx, vy)", zdane, wszystkie);

    p.odbijX();
    sprawdzTest(p.getVx() == -4, "Odbicie pilki w osi X", zdane, wszystkie);

    p.odbijY();
    sprawdzTest(p.getVy() == -3, "Odbicie pilki w osi Y", zdane, wszystkie);

    // Kolizja z lewa sciana
    p.reset(sf::Vector2f(5, 200), sf::Vector2f(-4, 3));
    string hitLewa = p.kolizjaSciana(640, 480);
    sprawdzTest(hitLewa == "HIT X-WALL" && p.getVx() == 4 && p.getX() == 8, "Odbicie od lewej sciany", zdane, wszystkie);

    // Kolizja z gorna sciana
    p.reset(sf::Vector2f(200, 4), sf::Vector2f(4, -3));
    string hitGora = p.kolizjaSciana(640, 480);
    sprawdzTest(hitGora == "HIT Y-WALL" && p.getVy() == 3 && p.getY() == 8, "Odbicie od gornej sciany", zdane, wszystkie);

    // Kolizja z paletka od gory
    Paletka pal(320, 440, 100, 20, 8); // gorna krawedz paletki: y = 430
    p.reset(sf::Vector2f(320, 425), sf::Vector2f(4, 3));
    bool trafilaPaletke = p.kolizjaPaletka(pal);
    sprawdzTest(trafilaPaletke == true && p.getVy() < 0, "Odbicie pilki od paletki", zdane, wszystkie);

    // Brak kolizji z paletka (pilka wysoko)
    p.reset(sf::Vector2f(320, 100), sf::Vector2f(4, 3));
    bool brakKolizji = p.kolizjaPaletka(pal);
    sprawdzTest(brakKolizji == false, "Brak kolizji gdy pilka jest daleko od paletki", zdane, wszystkie);

    // Kolizja z kamieniem
    Kamien blok(sf::Vector2f(200, 100), sf::Vector2f(100, 25), 2);
    p.reset(sf::Vector2f(250, 128), sf::Vector2f(4, -3));
    bool trafilaBlok = p.kolizjaKamien(blok);
    sprawdzTest(trafilaBlok == true && blok.getHP() == 1 && p.getVy() == 3, "Kolizja pilki z blokiem (Kamien)", zdane, wszystkie);
}

// 3. Testy jednostkowe klasy Kamien (wytrzymalosc i niszczenie)
inline void testKamien(int& zdane, int& wszystkie) {
    cout << "\n--- TESTY KLASY KAMIEN ---" << endl;
    Kamien k(sf::Vector2f(0, 50), sf::Vector2f(100, 25), 2);

    sprawdzTest(k.getHP() == 2 && k.getZniszczony() == false, "Stan poczatkowy bloku (HP=2)", zdane, wszystkie);

    k.trafienie();
    sprawdzTest(k.getHP() == 1 && k.getZniszczony() == false, "Stan bloku po 1 trafieniu (HP=1)", zdane, wszystkie);

    k.trafienie();
    sprawdzTest(k.getHP() == 0 && k.getZniszczony() == true, "Zniszczenie bloku po 2 trafieniach (HP=0)", zdane, wszystkie);

    // Kolejne trafienie nie powinno zejsc ponizej 0
    k.trafienie();
    sprawdzTest(k.getHP() == 0 && k.getZniszczony() == true, "Zniszczony blok nie traci dalej HP", zdane, wszystkie);
}

// 4. Testy jednostkowe klasy Statystyki (punkty, zycia, czas)
inline void testStatystyki(int& zdane, int& wszystkie) {
    cout << "\n--- TESTY KLASY STATYSTYKI ---" << endl;
    Statystyki s;

    sprawdzTest(s.getPunkty() == 0 && s.getZycia() == 3 && (int)s.getCzas() == 120, "Wartosci poczatkowe statystyk", zdane, wszystkie);

    s.dodajPunkty(10);
    s.dodajPunkty(20);
    sprawdzTest(s.getPunkty() == 30, "Naliczanie punktow (+10, +20)", zdane, wszystkie);

    s.odejmijZycie();
    sprawdzTest(s.getZycia() == 2, "Odejmowanie zycia", zdane, wszystkie);

    s.aktualizujCzas(15.0f);
    sprawdzTest(fabs(s.getCzas() - 105.0f) < 0.01f, "Odliczanie czasu (dt=15s)", zdane, wszystkie);

    s.aktualizujCzas(500.0f);
    sprawdzTest(s.getCzas() == 0.0f, "Czas nie spada ponizej zera", zdane, wszystkie);

    s.reset();
    sprawdzTest(s.getPunkty() == 0 && s.getZycia() == 3 && (int)s.getCzas() == 120, "Reset statystyk", zdane, wszystkie);
}

// 5. Testy jednostkowe klasy GameState (zapis i odczyt stanu gry z pliku)
inline void testGameState(int& zdane, int& wszystkie) {
    cout << "\n--- TESTY KLASY GAMESTATE ---" << endl;

    Paletka pal1(250, 440, 100, 20, 8);
    Pilka pilka1(180, 220, -4, 3, 8);
    Statystyki stats1;
    stats1.ustawStan(150, 2, 85.0f);

    vector<Kamien> bloki1;
    bloki1.emplace_back(sf::Vector2f(10, 50), sf::Vector2f(105, 25), 3);
    bloki1.emplace_back(sf::Vector2f(120, 50), sf::Vector2f(105, 25), 1);
    bloki1[1].trafienie(); // ten blok jest zniszczony i nie powinien byc zapisany

    GameState zapis;
    zapis.capture(pal1, pilka1, bloki1, stats1);
    bool zapisOK = zapis.saveToFile("test_zapis_tmp.txt");
    sprawdzTest(zapisOK == true, "Zapis stanu gry do pliku testowego", zdane, wszystkie);

    GameState odczyt;
    bool odczytOK = odczyt.loadFromFile("test_zapis_tmp.txt");
    sprawdzTest(odczytOK == true, "Odczyt stanu gry z pliku testowego", zdane, wszystkie);

    // Przywrocenie do calkiem nowych obiektow
    Paletka pal2(320, 440, 100, 20, 8);
    Pilka pilka2(320, 300, 4, 3, 8);
    Statystyki stats2;
    vector<Kamien> bloki2;

    odczyt.apply(pal2, pilka2, bloki2, stats2);

    sprawdzTest(pal2.getX() == 250 && pal2.getY() == 440, "Odtworzenie pozycji paletki", zdane, wszystkie);
    sprawdzTest(pilka2.getX() == 180 && pilka2.getY() == 220 && pilka2.getVx() == -4 && pilka2.getVy() == 3, "Odtworzenie pozycji i predkosci pilki", zdane, wszystkie);
    sprawdzTest(stats2.getPunkty() == 150 && stats2.getZycia() == 2 && (int)stats2.getCzas() == 85, "Odtworzenie punktow, zyc i czasu", zdane, wszystkie);
    sprawdzTest(bloki2.size() == 1 && bloki2[0].getHP() == 3, "Odtworzenie tylko niezniszczonych blokow i ich HP", zdane, wszystkie);

    // Usuniecie pliku tymczasowego po tescie
    remove("test_zapis_tmp.txt");
}

// Funkcja uruchamiajaca caly zestaw testow automatycznych
inline int uruchomWszystkieTesty() {
    int zdane = 0;
    int wszystkie = 0;

    cout << "=========================================" << endl;
    cout << "   AUTOMATYCZNE TESTY JEDNOSTKOWE OOP    " << endl;
    cout << "=========================================" << endl;

    testPaletka(zdane, wszystkie);
    testPilka(zdane, wszystkie);
    testKamien(zdane, wszystkie);
    testStatystyki(zdane, wszystkie);
    testGameState(zdane, wszystkie);

    cout << "\n=========================================" << endl;
    cout << "WYNIK: " << zdane << " / " << wszystkie << " testow zdanych." << endl;
    cout << "=========================================" << endl;

    if (zdane == wszystkie) {
        return 0;
    }
    return 1;
}

#endif
