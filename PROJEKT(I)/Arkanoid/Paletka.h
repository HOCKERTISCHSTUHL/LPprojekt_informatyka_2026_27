#ifndef PALETKA_H
#define PALETKA_H

#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>

using namespace std;

class Paletka {
private:
    sf::Vector2f pos;
    float szerokosc;
    float wysokosc;
    float vx;
    sf::RectangleShape shape;

public:
    // Konstruktor 
    Paletka(float startX, float startY, float startSzerokosc, float startWysokosc, float startVx) {
        pos.x = startX;
        pos.y = startY;
        szerokosc = startSzerokosc;
        wysokosc = startWysokosc;
        vx = startVx;

        shape.setSize(sf::Vector2f(szerokosc, wysokosc));
        shape.setOrigin(szerokosc / 2, wysokosc / 2);
        shape.setPosition(pos);
        shape.setFillColor(sf::Color(255, 128, 191));
    }

    void przesunLewo() {
        pos.x -= vx;
        shape.setPosition(pos);
    }

    void przesunPrawo() {
        pos.x += vx;
        shape.setPosition(pos);
    }

    // Sprawdza, czy paletka nie wychodzi poza ekran, nadpisuje granice
    string ograniczRuch(float width) {
        string granica = "";

        if (pos.x - szerokosc / 2 < 0) {
            pos.x = szerokosc / 2;
            shape.setPosition(pos);
            granica = "LEWA GRANICA";
        }

        if (pos.x + szerokosc / 2 > width) {
            pos.x = width - szerokosc / 2;
            shape.setPosition(pos);
            granica = "PRAWA GRANICA";
        }
        return granica;
    }

    void setPosition(sf::Vector2f newPos) {
        pos = newPos;
        shape.setPosition(pos);
    }

    sf::Vector2f getPosition() const {
        return shape.getPosition();
    }

    void rysuj(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return pos.x; }
    float getY() const { return pos.y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
    float getVx() const { return vx; }
};

#endif
