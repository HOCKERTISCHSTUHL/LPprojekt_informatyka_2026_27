#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <string>
#include <vector>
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

class Game {
private:
    float m_szerokosc;
    float m_wysokosc;

    sf::RenderWindow m_window;
    sf::Clock m_zegar;

    // Obiekty tworzone dynamicznie (zarzadzanie cyklem zycia w konstruktorze i destruktorze)
    Menu* m_menu;
    Paletka* m_paletka;
    Pilka* m_pilka;
    Statystyki* m_stats;
    vector<Kamien> m_bloki;

    GameState m_stanGry;
    Stan m_aktualnyStan;
    bool m_pauza;

    sf::Font m_font;
    sf::Text m_napisPauza;
    sf::Text m_napisKoniec;
    sf::Text m_napisWyniki;

    int m_klatka;
    string m_kolizja;
    string m_granica;

    void utworzBloki();
    void nowaGra();
    void wczytajGre();
    void pokazWyniki();

    void processEvents();
    void update(float dt);
    void render();

public:
    Game();
    ~Game();
    void run();
};

#endif
