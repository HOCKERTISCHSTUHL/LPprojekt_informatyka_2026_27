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
    sf::Vector2f ballPosition; // pozycja pilki.
    sf::Vector2f ballVelocity; // wektor predkosci pilki (niezbedny, by po wczytaniu pilka leciala w te sama strone).
    std::vector<BlockData> blocks; // lista stanow wszystkich klockow.
    int savedPoints;
    int savedLives;
    float savedTime;

public:
    void capture(const Paletka& pa, const Pilka& pi, const std::vector<Kamien>& st, const Statystyki& stats);
    void print();
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Kamien>& stones, Statystyki& stats);
};

void GameState::capture(const Paletka& pa, const Pilka& pi, const std::vector<Kamien>& st, const Statystyki& stats) {
    paddlePosition = pa.getPosition();
    ballPosition = pi.getPosition();
    ballVelocity = pi.getVelocity();
    savedPoints = stats.getPunkty();
    savedLives = stats.getZycia();
    savedTime = stats.getCzas();

    blocks.clear();
    for (int i = 0; i < st.size(); i++) {
        if (st[i].getZniszczony() == false) {
            BlockData b;
            b.x = st[i].getPosition().x;
            b.y = st[i].getPosition().y;
            b.hp = st[i].getHP();
            blocks.push_back(b);
        }
    }
}

//print() moze byc pozniej save()
void GameState::print() {
    std::cout << "paletka x=" << paddlePosition.x << " paletka y=" << paddlePosition.y << std::endl;
    std::cout << "pilka x=" << ballPosition.x << " pilka y=" << ballPosition.y
              << " vx=" << ballVelocity.x << " vy=" << ballVelocity.y << std::endl;
    std::cout << "punkty=" << savedPoints << " zycia=" << savedLives << " czas=" << (int)savedTime << " s" << std::endl;
    std::cout << "liczba blokow=" << blocks.size() << std::endl;
}

bool GameState::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    // Zapis Paletki
    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

    // Zapis Pilki
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";

    // Zapis statystyk (punkty, zycia, czas)
    file << "STATS " << savedPoints << " " << savedLives << " " << savedTime << "\n";

    // Zapis liczby blokow
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    // Zapis blokow
    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label; // Zmienna na napisy pomocnicze (np. "PADDLE")

    // 1. Wczytaj Paletke
    if (file >> label >> paddlePosition.x >> paddlePosition.y) {
        // Dane wczytane do zmiennych tymczasowych w GameState
    }

    // 2. Wczytaj Pilke
    if (file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) {
        // ...
    }

    // 3. Wczytaj Statystyki
    if (file >> label >> savedPoints >> savedLives >> savedTime) {
        // ...
    }

    // 4. Wczytaj Bloki
    int blocksCount;
    file >> label >> blocksCount;

    blocks.clear(); // Czyscimy stare dane
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

// Metoda aplikujaca stan do gry
void GameState::apply(Paletka& p, Pilka& b, std::vector<Kamien>& stones, Statystyki& stats) {
    // Zakladamy, ze dodales setPosition do Paletki
    p.setPosition(paddlePosition);

    // Pilka ma juz metode reset/setPosition
    b.reset(ballPosition, ballVelocity);

    // Przywrocenie punktow, zyc i czasu
    stats.ustawStan(savedPoints, savedLives, savedTime);

    // Odtwarzanie blokow
    stones.clear();
    float szerokosc = 640;
    int iloscKolumn = 6;
    float rozmiarX = (szerokosc - (iloscKolumn - 1) * 2) / iloscKolumn;
    float rozmiarY = 25;
    sf::Vector2f size(rozmiarX, rozmiarY);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}

#endif
