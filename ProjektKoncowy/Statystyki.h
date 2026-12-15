#ifndef STATYSTYKI_H
#define STATYSTYKI_H

#include <iostream>
#include <fstream>
#include <string>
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
        napis.setFillColor(sf::Color::White);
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

    void rysuj(sf::RenderWindow& window) {
        window.draw(napis);
    }

    int getPunkty() const { return punkty; }
    int getZycia() const { return zycia; }
    float getCzas() const { return pozostalyCzas; }
};

#endif
