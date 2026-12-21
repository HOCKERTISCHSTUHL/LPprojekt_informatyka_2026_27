#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Pilka.h"
#include "Kamien.h"
#include "Statystyki.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState
{
private:
    sf::Vector2f paddlePosition; // pozycja paletki.
    sf::Vector2f ballPosition;   // pozycja pilki.
    sf::Vector2f ballVelocity;   // wektor predkosci pilki.
    std::vector<BlockData> blocks; // lista stanow wszystkich klockow.
    int savedPoints;
    int savedLives;
    float savedTime;

public:
    GameState();
    void capture(const Paletka& pa, const Pilka& pi, const std::vector<Kamien>& st, const Statystyki& stats);
    void print() const;
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Kamien>& stones, Statystyki& stats) const;

    int getSavedPoints() const { return savedPoints; }
    int getSavedLives() const { return savedLives; }
    float getSavedTime() const { return savedTime; }
    int getBlocksCount() const { return (int)blocks.size(); }
};

#endif
