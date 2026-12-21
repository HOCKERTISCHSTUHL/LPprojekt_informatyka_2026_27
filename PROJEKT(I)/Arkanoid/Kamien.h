#ifndef KAMIEN_H
#define KAMIEN_H

#include <iostream>
#include <array>
#include <SFML/Graphics.hpp>

using namespace std;

class Kamien : public sf::RectangleShape {
private:
    int punktyZycia;
    bool jestZniszczony;
    static const array<sf::Color, 4> kolory;

public:
    // Konstruktor
    Kamien(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : punktyZycia(L), jestZniszczony(false)
    {
        setPosition(startPos);
        setSize(rozmiar);
        setOutlineThickness(2);
        setOutlineColor(sf::Color(255, 220, 238));
        aktualizujKolor();
    }

    void trafienie() {
        if (jestZniszczony == true) {
            return;
        }

        punktyZycia = punktyZycia - 1;
        aktualizujKolor();

        if (punktyZycia <= 0) {
            jestZniszczony = true;
        }
    }

    void aktualizujKolor() {
        if (punktyZycia >= 0 && punktyZycia < 4) {
            setFillColor(kolory[punktyZycia]);
        }
    }

    bool getZniszczony() const {
        return jestZniszczony;
    }

    int getHP() const {
        return punktyZycia;
    }

    void rysuj(sf::RenderTarget& target) const {
        if (jestZniszczony == false) {
            target.draw(*this);
        }
    }
};

#endif
