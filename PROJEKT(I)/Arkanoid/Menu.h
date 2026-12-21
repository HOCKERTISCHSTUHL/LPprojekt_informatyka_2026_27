#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <SFML/Graphics.hpp>

using namespace std;

#define MAX_LICZBA_POZIOMOW 4

class Menu {
private:
    sf::Font font;
    sf::Text menu[MAX_LICZBA_POZIOMOW];
    int selectedItem;

public:
    Menu(float width, float height) {
        selectedItem = 0;

        if (!font.loadFromFile("arial.ttf")) {
            cout << "Blad ladowania czcionki arial.ttf!" << endl;
        }

        menu[0].setFont(font);
        menu[0].setFillColor(sf::Color(255, 105, 180));
        menu[0].setString("Nowa gra");
        menu[0].setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 1));

        menu[1].setFont(font);
        menu[1].setFillColor(sf::Color(255, 224, 238));
        menu[1].setString("Wczytaj gre");
        menu[1].setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 2));

        menu[2].setFont(font);
        menu[2].setFillColor(sf::Color(255, 224, 238));
        menu[2].setString("Wyniki");
        menu[2].setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 3));

        menu[3].setFont(font);
        menu[3].setFillColor(sf::Color(255, 224, 238));
        menu[3].setString("Wyjscie");
        menu[3].setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 4));
    }

    void rysuj(sf::RenderTarget& target) const {
        for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
            target.draw(menu[i]);
        }
    }

    void przesunG() {
        if (selectedItem - 1 >= 0) {
            menu[selectedItem].setFillColor(sf::Color(255, 224, 238));
            selectedItem = selectedItem - 1;
            menu[selectedItem].setFillColor(sf::Color(255, 105, 180));
        }
    }

    void przesunD() {
        if (selectedItem + 1 < MAX_LICZBA_POZIOMOW) {
            menu[selectedItem].setFillColor(sf::Color(255, 224, 238));
            selectedItem = selectedItem + 1;
            menu[selectedItem].setFillColor(sf::Color(255, 105, 180));
        }
    }

    int getSelectedItem() const {
        return selectedItem;
    }
};

#endif
