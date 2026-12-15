#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Pilka.h"
#include "Kamien.h"
#include "Statystyki.h"
#include "gamestate.h"
#include "Menu.h"

using namespace std;

enum Stan {
    MenuGlowne,
    Playing,
    EkranWynikow,
    KoniecGry,
    Wygrana
};

int main() {
    float szerokosc = 640;
    float wysokosc = 480;

    sf::RenderWindow window(sf::VideoMode(640, 480), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(szerokosc, wysokosc);
    Stan aktualnyStan = MenuGlowne;

    Paletka pal(320, 440, 100, 20, 8);
    Pilka p1(320, 300, 4, 3, 8);
    Statystyki stats;

    // Czcionka i napisy na ekrany dodatkowe (Pauza, Wyniki, Koniec Gry / Wygrana)
    sf::Font font;
    font.loadFromFile("arial.ttf");

    sf::Text napisPauza;
    napisPauza.setFont(font);
    napisPauza.setCharacterSize(36);
    napisPauza.setFillColor(sf::Color::Yellow);
    napisPauza.setString("PAUZA (wcisnij P)");
    napisPauza.setPosition(160, 220);

    sf::Text napisKoniec;
    napisKoniec.setFont(font);
    napisKoniec.setCharacterSize(26);
    napisKoniec.setFillColor(sf::Color::White);
    napisKoniec.setPosition(110, 150);

    sf::Text napisWyniki;
    napisWyniki.setFont(font);
    napisWyniki.setCharacterSize(20);
    napisWyniki.setFillColor(sf::Color::White);
    napisWyniki.setPosition(80, 50);

    vector<Kamien> bloki;
    int iloscKolumn = 6;
    int iloscWierszy = 7;
    float rozmiarY = 25;
    float rozmiarX = (szerokosc - (iloscKolumn - 1) * 2) / iloscKolumn;

    for (int y = 0; y < iloscWierszy; y++) {
        for (int x = 0; x < iloscKolumn; x++) {
            float posX = x * (rozmiarX + 2);
            float posY = 50 + y * (rozmiarY + 2);

            int L = 1;
            if (y == 0) {
                L = 3;
            }
            if (y == 1 || y == 2) {
                L = 2;
            }
            if (y >= 3) {
                L = 1;
            }

            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(rozmiarX, rozmiarY), L);
        }
    }

    int i = 0;
    string kolizja;
    string granica;
    bool pauza = false;
    GameState stanGry;
    sf::Clock zegar;

    while (window.isOpen()) {
        float dt = zegar.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                // 1. Obsluga klawiszy w Menu
                if (aktualnyStan == MenuGlowne) {
                    if (event.key.code == sf::Keyboard::Up) {
                        menu.przesunG();
                    }
                    if (event.key.code == sf::Keyboard::Down) {
                        menu.przesunD();
                    }
                    if (event.key.code == sf::Keyboard::Enter) {
                        // Opcja 0: Nowa gra
                        if (menu.getSelectedItem() == 0) {
                            pal.setPosition(sf::Vector2f(320, 440));
                            p1.reset(sf::Vector2f(320, 300), sf::Vector2f(4, 3));
                            stats.reset();
                            bloki.clear();
                            for (int y = 0; y < iloscWierszy; y++) {
                                for (int x = 0; x < iloscKolumn; x++) {
                                    float posX = x * (rozmiarX + 2);
                                    float posY = 50 + y * (rozmiarY + 2);

                                    int L = 1;
                                    if (y == 0) {
                                        L = 3;
                                    }
                                    if (y == 1 || y == 2) {
                                        L = 2;
                                    }
                                    if (y >= 3) {
                                        L = 1;
                                    }

                                    bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(rozmiarX, rozmiarY), L);
                                }
                            }
                            pauza = false;
                            aktualnyStan = Playing;
                        }

                        // Opcja 1: Wczytaj gre
                        if (menu.getSelectedItem() == 1) {
                            GameState wczytany;
                            if (wczytany.loadFromFile("zapis.txt")) {
                                wczytany.apply(pal, p1, bloki, stats);
                                cout << "Gra wczytana!" << endl;
                                pauza = false;
                                aktualnyStan = Playing;
                            }
                            else {
                                cout << "Blad wczytywania pliku zapis.txt!" << endl;
                            }
                        }

                        // Opcja 2: Wyniki (odczyt z pliku wyniki.txt)
                        if (menu.getSelectedItem() == 2) {
                            ifstream plik("wyniki.txt");
                            string tekst = "OSTATNIE WYNIKI:\n\n";

                            if (!plik.is_open()) {
                                tekst += "Brak zapisanych wynikow.\nZagraj najpierw gre!\n";
                            }
                            else {
                                vector<string> linie;
                                string linia;
                                while (getline(plik, linia)) {
                                    linie.push_back(linia);
                                }
                                plik.close();

                                if (linie.size() == 0) {
                                    tekst += "Brak zapisanych wynikow.\n";
                                }
                                else {
                                    int start = 0;
                                    if (linie.size() > 8) {
                                        start = linie.size() - 8;
                                    }
                                    for (int w = start; w < linie.size(); w++) {
                                        tekst += to_string(w + 1) + ". " + linie[w] + "\n";
                                    }
                                }
                            }

                            tekst += "\nWcisnij ESC lub ENTER aby wrocic do menu";
                            napisWyniki.setString(tekst);
                            aktualnyStan = EkranWynikow;
                        }

                        // Opcja 3: Wyjscie
                        if (menu.getSelectedItem() == 3) {
                            window.close();
                        }
                    }
                }
                // 2. Obsluga klawiszy podczas gry (Playing)
                else if (aktualnyStan == Playing) {
                    if (event.key.code == sf::Keyboard::Escape) {
                        aktualnyStan = MenuGlowne;
                    }

                    if (event.key.code == sf::Keyboard::P) {
                        pauza = !pauza;
                        if (pauza == true) {
                            stanGry.capture(pal, p1, bloki, stats);
                            cout << "--- PAUZA (ZAPISANO GAMESTATE) ---" << endl;
                            stanGry.print();
                        }
                    }

                    if (event.key.code == sf::Keyboard::F5) {
                        GameState zapis;
                        zapis.capture(pal, p1, bloki, stats);
                        if (zapis.saveToFile("zapis.txt")) {
                            cout << "Gra zapisana!" << endl;
                        }
                    }
                }
                // 3. Obsluga powrotu z ekranu wynikow / konca gry / wygranej
                else if (aktualnyStan == EkranWynikow || aktualnyStan == KoniecGry || aktualnyStan == Wygrana) {
                    if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Enter) {
                        aktualnyStan = MenuGlowne;
                    }
                }
            }
        }

        // Aktualizacja logiki gry
        if (aktualnyStan == Playing && pauza == false) {
            stats.aktualizujCzas(dt);

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
                pal.przesunLewo();
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
                pal.przesunPrawo();
            }
            granica = pal.ograniczRuch(szerokosc);

            p1.przesun();
            kolizja = p1.kolizjaSciana(szerokosc, wysokosc);

            if (p1.kolizjaPaletka(pal)) {
                cout << "HIT PADDLE" << endl;
            }

            // Kolizja pilki z klockami i naliczanie punktow
            for (int k = 0; k < bloki.size(); k++) {
                if (bloki[k].getZniszczony() == false) {
                    float lewa = bloki[k].getPosition().x;
                    float prawa = lewa + bloki[k].getSize().x;
                    float gora = bloki[k].getPosition().y;
                    float dol = gora + bloki[k].getSize().y;

                    if (p1.getX() + p1.getRadius() >= lewa && p1.getX() - p1.getRadius() <= prawa) {
                        if (p1.getY() + p1.getRadius() >= gora && p1.getY() - p1.getRadius() <= dol) {
                            bloki[k].trafienie();
                            p1.odbijY();
                            stats.dodajPunkty(10);

                            if (bloki[k].getZniszczony() == true) {
                                stats.dodajPunkty(20);
                            }
                            break;
                        }
                    }
                }
            }

            i++;
            if (i % 5 == 0 || kolizja != "") {
                cout << "Krok " << i << ": x=" << p1.getX() << " y=" << p1.getY() << " vx=" << p1.getVx() << " vy=" << p1.getVy();

                if (kolizja != "") {
                    cout << " " << kolizja;
                }
                if (granica != "") {
                    cout << " " << granica;
                }
                cout << endl;
            }

            // Sprawdzenie wygranej (czy zostaly jakies klocki)
            int zostaloBlokow = 0;
            for (int k = 0; k < bloki.size(); k++) {
                if (bloki[k].getZniszczony() == false) {
                    zostaloBlokow = zostaloBlokow + 1;
                }
            }
            if (zostaloBlokow == 0) {
                cout << "WYGRANA! Punkty: " << stats.getPunkty() << endl;
                stats.zapiszWynikDoPliku("wyniki.txt");
                napisKoniec.setFillColor(sf::Color::Green);
                napisKoniec.setString("WYGRANA!\n\nTwoje punkty: " + to_string(stats.getPunkty()) + "\nPozostaly czas: " + to_string((int)stats.getCzas()) + " s\n\nWcisnij ENTER aby wrocic do menu");
                aktualnyStan = Wygrana;
            }

            // Sprawdzenie utraty pilki (strata 1 zycia)
            if (p1.getY() - p1.getRadius() > wysokosc) {
                stats.odejmijZycie();
                cout << "MISS! Zostalo zyc: " << stats.getZycia() << endl;

                if (stats.getZycia() <= 0) {
                    cout << "KONIEC GRY! Punkty: " << stats.getPunkty() << endl;
                    stats.zapiszWynikDoPliku("wyniki.txt");
                    napisKoniec.setFillColor(sf::Color::Red);
                    napisKoniec.setString("KONIEC GRY!\n\nTwoje punkty: " + to_string(stats.getPunkty()) + "\n\nWcisnij ENTER aby wrocic do menu");
                    aktualnyStan = KoniecGry;
                }
                else {
                    pal.setPosition(sf::Vector2f(320, 440));
                    p1.reset(sf::Vector2f(320, 300), sf::Vector2f(4, 3));
                }
            }

            // Sprawdzenie konca czasu (odliczanie doszlo do 0)
            if (stats.getCzas() <= 0 && aktualnyStan == Playing) {
                cout << "KONIEC CZASU! Punkty: " << stats.getPunkty() << endl;
                stats.zapiszWynikDoPliku("wyniki.txt");
                napisKoniec.setFillColor(sf::Color::Red);
                napisKoniec.setString("KONIEC CZASU!\n\nTwoje punkty: " + to_string(stats.getPunkty()) + "\n\nWcisnij ENTER aby wrocic do menu");
                aktualnyStan = KoniecGry;
            }
        }

        // Rysowanie
        window.clear(sf::Color(20, 20, 30));

        if (aktualnyStan == MenuGlowne) {
            menu.rysuj(window);
        }
        else if (aktualnyStan == Playing) {
            stats.rysuj(window);
            for (int k = 0; k < bloki.size(); k++) {
                bloki[k].rysuj(window);
            }
            pal.rysuj(window);
            p1.rysuj(window);
            if (pauza == true) {
                window.draw(napisPauza);
            }
        }
        else if (aktualnyStan == EkranWynikow) {
            window.draw(napisWyniki);
        }
        else if (aktualnyStan == KoniecGry || aktualnyStan == Wygrana) {
            window.draw(napisKoniec);
        }

        window.display();
    }

    return 0;
}
