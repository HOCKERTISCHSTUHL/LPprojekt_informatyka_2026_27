#include "gamestate.h"

GameState::GameState() {
    paddlePosition = sf::Vector2f(320, 440);
    ballPosition = sf::Vector2f(320, 300);
    ballVelocity = sf::Vector2f(4, 3);
    savedPoints = 0;
    savedLives = 3;
    savedTime = 120;
}

void GameState::capture(const Paletka& pa, const Pilka& pi, const std::vector<Kamien>& st, const Statystyki& stats) {
    paddlePosition = pa.getPosition();
    ballPosition = pi.getPosition();
    ballVelocity = pi.getVelocity();
    savedPoints = stats.getPunkty();
    savedLives = stats.getZycia();
    savedTime = stats.getCzas();

    blocks.clear();
    for (int i = 0; i < (int)st.size(); i++) {
        if (st[i].getZniszczony() == false) {
            BlockData b;
            b.x = st[i].getPosition().x;
            b.y = st[i].getPosition().y;
            b.hp = st[i].getHP();
            blocks.push_back(b);
        }
    }
}

void GameState::print() const {
    std::cout << "paletka x=" << paddlePosition.x << " paletka y=" << paddlePosition.y << std::endl;
    std::cout << "pilka x=" << ballPosition.x << " pilka y=" << ballPosition.y
              << " vx=" << ballVelocity.x << " vy=" << ballVelocity.y << std::endl;
    std::cout << "punkty=" << savedPoints << " zycia=" << savedLives << " czas=" << (int)savedTime << " s" << std::endl;
    std::cout << "liczba blokow=" << blocks.size() << std::endl;
}

bool GameState::saveToFile(const std::string& filename) const {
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
    for (int i = 0; i < (int)blocks.size(); i++) {
        file << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label;

    // 1. Wczytaj Paletke
    if (!(file >> label >> paddlePosition.x >> paddlePosition.y)) {
        return false;
    }

    // 2. Wczytaj Pilke
    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) {
        return false;
    }

    // 3. Wczytaj Statystyki
    if (!(file >> label >> savedPoints >> savedLives >> savedTime)) {
        return false;
    }

    // 4. Wczytaj Bloki
    int blocksCount = 0;
    if (!(file >> label >> blocksCount)) {
        return false;
    }

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp)) {
            return false;
        }
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Kamien>& stones, Statystyki& stats) const {
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);
    stats.ustawStan(savedPoints, savedLives, savedTime);

    stones.clear();
    float szerokosc = 640;
    int iloscKolumn = 6;
    float rozmiarX = (szerokosc - (iloscKolumn - 1) * 2) / iloscKolumn;
    float rozmiarY = 25;
    sf::Vector2f size(rozmiarX, rozmiarY);

    for (int i = 0; i < (int)blocks.size(); i++) {
        stones.emplace_back(sf::Vector2f(blocks[i].x, blocks[i].y), size, blocks[i].hp);
    }
}
