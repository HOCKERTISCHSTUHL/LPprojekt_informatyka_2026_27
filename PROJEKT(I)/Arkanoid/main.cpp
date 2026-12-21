#include <iostream>
#include <string>
#include "Game.h"
#include "Testy.h"

using namespace std;

int main(int argc, char* argv[]) {
    // Jesli uruchomiono program z argumentem --test, wykonaj testy automatyczne
    if (argc > 1 && string(argv[1]) == "--test") {
        return uruchomWszystkieTesty();
    }

    Game gra;
    gra.run();

    return 0;
}
