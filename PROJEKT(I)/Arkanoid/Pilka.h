#ifndef PILKA_H
#define PILKA_H

#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Kamien.h"

using namespace std;

class Pilka {
private:
    sf::Vector2f pos;
    sf::Vector2f vel;
    float radius;
    sf::CircleShape shape;

public:
    // Konstruktor
    Pilka(float startX, float startY, float startVx, float startVy, float startRadius) {
        pos.x = startX;
        pos.y = startY;
        vel.x = startVx;
        vel.y = startVy;
        radius = startRadius;

        shape.setRadius(radius);
        shape.setOrigin(radius, radius);
        shape.setPosition(pos);
        shape.setFillColor(sf::Color(255, 235, 245));
    }

    void przesun() {
        pos.x += vel.x;
        pos.y += vel.y;
        shape.setPosition(pos);
    }

    void odbijX() {
        vel.x = -vel.x;
    }

    void odbijY() {
        vel.y = -vel.y;
    }

    // Sprawdzenie kolizji ze scianami
    string kolizjaSciana(float width, float height) {
        string hit = "";

        if (pos.x - radius <= 0) {
            odbijX();
            pos.x = radius;
            shape.setPosition(pos);
            hit = "HIT X-WALL";
        }

        if (pos.x + radius >= width) {
            odbijX();
            pos.x = width - radius;
            shape.setPosition(pos);
            hit = "HIT X-WALL";
        }

        if (pos.y - radius <= 0) {
            odbijY();
            pos.y = radius;
            shape.setPosition(pos);
            if (hit != "") {
                hit += " ";
            }
            hit += "HIT Y-WALL";
        }

        return hit;
    }

    bool kolizjaPaletka(const Paletka& pal) {
        float lewaKrawedz = pal.getX() - pal.getSzerokosc() / 2;
        float prawaKrawedz = pal.getX() + pal.getSzerokosc() / 2;
        float gornaKrawedz = pal.getY() - pal.getWysokosc() / 2;

        if (pos.x >= lewaKrawedz && pos.x <= prawaKrawedz) {
            if (pos.y + radius >= gornaKrawedz && pos.y - radius < gornaKrawedz) {
                if (vel.y > 0) {
                    vel.y = -vel.y;
                }
                pos.y = gornaKrawedz - radius;
                shape.setPosition(pos);
                return true;
            }
        }

        return false;
    }

    // Sprawdzenie kolizji z pojedynczym blokiem (Kamien)
    bool kolizjaKamien(Kamien& blok) {
        if (blok.getZniszczony() == true) {
            return false;
        }

        float lewa = blok.getPosition().x;
        float prawa = lewa + blok.getSize().x;
        float gora = blok.getPosition().y;
        float dol = gora + blok.getSize().y;

        if (pos.x + radius >= lewa && pos.x - radius <= prawa) {
            if (pos.y + radius >= gora && pos.y - radius <= dol) {
                blok.trafienie();
                odbijY();
                return true;
            }
        }

        return false;
    }

    void reset(sf::Vector2f newPos, sf::Vector2f newVel) {
        pos = newPos;
        vel = newVel;
        shape.setPosition(pos);
    }

    sf::Vector2f getPosition() const {
        return shape.getPosition();
    }

    sf::Vector2f getVelocity() const {
        return vel;
    }

    void rysuj(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return pos.x; }
    float getY() const { return pos.y; }
    float getVx() const { return vel.x; }
    float getVy() const { return vel.y; }
    float getRadius() const { return radius; }
};

#endif
