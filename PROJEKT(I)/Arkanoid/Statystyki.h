#ifndef STATYSTYKI_H
#define STATYSTYKI_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

using namespace std;

class Statystyki {
private:
    int punkty;
    int zycia;
    float pozostalyCzas;
    sf::Font font;
    sf::Text napis;

public:
    // Konstruktor
    Statystyki() {
        if (!font.loadFromFile("arial.ttf")) {
            cout << "Blad ladowania czcionki arial.ttf!" << endl;
        }

        napis.setFont(font);
        napis.setCharacterSize(20);
        napis.setFillColor(sf::Color(255, 224, 238));
        napis.setPosition(20, 12);

        reset();
    }

    void reset() {
        punkty = 0;
        zycia = 3;
        pozostalyCzas = 120;
        aktualizujNapis();
    }

    void dodajPunkty(int ile) {
        punkty = punkty + ile;
        aktualizujNapis();
    }

    void odejmijZycie() {
        zycia = zycia - 1;
        if (zycia < 0) {
            zycia = 0;
        }
        aktualizujNapis();
    }

    void aktualizujCzas(float dt) {
        pozostalyCzas = pozostalyCzas - dt;
        if (pozostalyCzas < 0) {
            pozostalyCzas = 0;
        }
        aktualizujNapis();
    }

    void ustawStan(int p, int z, float c) {
        punkty = p;
        zycia = z;
        pozostalyCzas = c;
        aktualizujNapis();
    }

    void aktualizujNapis() {
        int czasSekundy = (int)pozostalyCzas;
        napis.setString("Punkty: " + to_string(punkty) + "      Zycia: " + to_string(zycia) + "      Czas: " + to_string(czasSekundy) + " s");
    }

    void zapiszWynikDoPliku(string nazwaPliku) {
        ofstream file(nazwaPliku, ios::app);
        if (!file.is_open()) {
            return;
        }
        file << "Punkty: " << punkty << "   |   Zostalo czasu: " << (int)pozostalyCzas << " s\n";
        file.close();
    }

    string wczytajWynikiZPliku(string nazwaPliku) {
        ifstream plik(nazwaPliku);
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
                int liczbaLinii = (int)linie.size();
                int start = 0;
                if (liczbaLinii > 8) {
                    start = liczbaLinii - 8;
                }
                for (int w = start; w < liczbaLinii; w++) {
                    tekst += to_string(w + 1) + ". " + linie[w] + "\n";
                }
            }
        }

        tekst += "\nWcisnij ESC lub ENTER aby wrocic do menu";
        return tekst;
    }

    void rysuj(sf::RenderTarget& target) const {
        target.draw(napis);
    }

    int getPunkty() const { return punkty; }
    int getZycia() const { return zycia; }
    float getCzas() const { return pozostalyCzas; }
};

#endif
