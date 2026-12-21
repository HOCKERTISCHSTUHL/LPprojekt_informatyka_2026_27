#include "Game.h"

Game::Game()
    : m_window(sf::VideoMode(640, 480), "Arkanoid")
{
    m_szerokosc = 640;
    m_wysokosc = 480;
    m_aktualnyStan = MenuGlowne;
    m_pauza = false;
    m_klatka = 0;

    m_window.setFramerateLimit(60);

    // Dynamiczne utworzenie obiektow gry
    m_menu = new Menu(m_szerokosc, m_wysokosc);
    m_paletka = new Paletka(320, 440, 100, 20, 8);
    m_pilka = new Pilka(320, 300, 4, 3, 8);
    m_stats = new Statystyki();

    // Czcionka i napisy na ekrany dodatkowe
    if (!m_font.loadFromFile("arial.ttf")) {
        cout << "Blad ladowania czcionki arial.ttf!" << endl;
    }

    m_napisPauza.setFont(m_font);
    m_napisPauza.setCharacterSize(36);
    m_napisPauza.setFillColor(sf::Color(255, 182, 213));
    m_napisPauza.setString("PAUZA (wcisnij P)");
    m_napisPauza.setPosition(160, 220);

    m_napisKoniec.setFont(m_font);
    m_napisKoniec.setCharacterSize(26);
    m_napisKoniec.setFillColor(sf::Color(255, 224, 238));
    m_napisKoniec.setPosition(110, 150);

    m_napisWyniki.setFont(m_font);
    m_napisWyniki.setCharacterSize(20);
    m_napisWyniki.setFillColor(sf::Color(255, 224, 238));
    m_napisWyniki.setPosition(80, 50);

    utworzBloki();
}

Game::~Game() {
    // Zwolnienie dynamicznie zaalokowanych obiektow
    delete m_menu;
    delete m_paletka;
    delete m_pilka;
    delete m_stats;
}

void Game::utworzBloki() {
    m_bloki.clear();

    int iloscKolumn = 6;
    int iloscWierszy = 7;
    float rozmiarY = 25;
    float rozmiarX = (m_szerokosc - (iloscKolumn - 1) * 2) / iloscKolumn;

    for (int y = 0; y < iloscWierszy; y++) {
        for (int x = 0; x < iloscKolumn; x++) {
            float posX = x * (rozmiarX + 2);
            float posY = 50 + y * (rozmiarY + 2);

            int L = 1;
            if (y == 0) {
                L = 3;
            }
            if (y == 1 || y == 2) {
                L = 2;
            }
            if (y >= 3) {
                L = 1;
            }

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(rozmiarX, rozmiarY), L);
        }
    }
}

void Game::nowaGra() {
    m_paletka->setPosition(sf::Vector2f(320, 440));
    m_pilka->reset(sf::Vector2f(320, 300), sf::Vector2f(4, 3));
    m_stats->reset();
    utworzBloki();
    m_pauza = false;
    m_klatka = 0;
    m_aktualnyStan = Playing;
}

void Game::wczytajGre() {
    GameState wczytany;
    if (wczytany.loadFromFile("zapis.txt")) {
        wczytany.apply(*m_paletka, *m_pilka, m_bloki, *m_stats);
        cout << "Gra wczytana!" << endl;
        m_pauza = false;
        m_aktualnyStan = Playing;
    }
    else {
        cout << "Blad wczytywania pliku zapis.txt!" << endl;
    }
}

void Game::pokazWyniki() {
    string tekst = m_stats->wczytajWynikiZPliku("wyniki.txt");
    m_napisWyniki.setString(tekst);
    m_aktualnyStan = EkranWynikow;
}

void Game::run() {
    while (m_window.isOpen()) {
        float dt = m_zegar.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        }

        if (event.type == sf::Event::KeyPressed) {
            // 1. Obsluga klawiszy w Menu
            if (m_aktualnyStan == MenuGlowne) {
                if (event.key.code == sf::Keyboard::Up) {
                    m_menu->przesunG();
                }
                if (event.key.code == sf::Keyboard::Down) {
                    m_menu->przesunD();
                }
                if (event.key.code == sf::Keyboard::Enter) {
                    if (m_menu->getSelectedItem() == 0) {
                        nowaGra();
                    }
                    else if (m_menu->getSelectedItem() == 1) {
                        wczytajGre();
                    }
                    else if (m_menu->getSelectedItem() == 2) {
                        pokazWyniki();
                    }
                    else if (m_menu->getSelectedItem() == 3) {
                        m_window.close();
                    }
                }
            }
            // 2. Obsluga klawiszy podczas gry (Playing)
            else if (m_aktualnyStan == Playing) {
                if (event.key.code == sf::Keyboard::Escape) {
                    m_aktualnyStan = MenuGlowne;
                }

                if (event.key.code == sf::Keyboard::P) {
                    m_pauza = !m_pauza;
                    if (m_pauza == true) {
                        m_stanGry.capture(*m_paletka, *m_pilka, m_bloki, *m_stats);
                        cout << "--- PAUZA (ZAPISANO GAMESTATE) ---" << endl;
                        m_stanGry.print();
                    }
                }

                if (event.key.code == sf::Keyboard::F5) {
                    GameState zapis;
                    zapis.capture(*m_paletka, *m_pilka, m_bloki, *m_stats);
                    if (zapis.saveToFile("zapis.txt")) {
                        cout << "Gra zapisana!" << endl;
                    }
                }
            }
            // 3. Obsluga powrotu z ekranu wynikow / konca gry / wygranej
            else if (m_aktualnyStan == EkranWynikow || m_aktualnyStan == KoniecGry || m_aktualnyStan == Wygrana) {
                if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Enter) {
                    m_aktualnyStan = MenuGlowne;
                }
            }
        }
    }
}

void Game::update(float dt) {
    if (m_aktualnyStan != Playing || m_pauza == true) {
        return;
    }

    m_stats->aktualizujCzas(dt);

    // Sterowanie paletka
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        m_paletka->przesunLewo();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        m_paletka->przesunPrawo();
    }
    m_granica = m_paletka->ograniczRuch(m_szerokosc);

    // Ruch pilki i kolizje ze scianami / paletka
    m_pilka->przesun();
    m_kolizja = m_pilka->kolizjaSciana(m_szerokosc, m_wysokosc);

    if (m_pilka->kolizjaPaletka(*m_paletka)) {
        cout << "HIT PADDLE" << endl;
    }

    // Kolizja pilki z klockami i dynamiczne usuwanie zniszczonych klockow
    for (int k = 0; k < (int)m_bloki.size(); k++) {
        if (m_pilka->kolizjaKamien(m_bloki[k])) {
            m_stats->dodajPunkty(10);

            if (m_bloki[k].getZniszczony() == true) {
                m_stats->dodajPunkty(20);
                m_bloki.erase(m_bloki.begin() + k);
            }
            break;
        }
    }

    // Wypisywanie pozycji w konsoli co 5 klatek
    m_klatka++;
    if (m_klatka % 5 == 0 || m_kolizja != "") {
        cout << "Krok " << m_klatka << ": x=" << m_pilka->getX() << " y=" << m_pilka->getY()
             << " vx=" << m_pilka->getVx() << " vy=" << m_pilka->getVy();

        if (m_kolizja != "") {
            cout << " " << m_kolizja;
        }
        if (m_granica != "") {
            cout << " " << m_granica;
        }
        cout << endl;
    }

    // Sprawdzenie wygranej (wszystkie klocki usuniete)
    if (m_bloki.size() == 0) {
        cout << "WYGRANA! Punkty: " << m_stats->getPunkty() << endl;
        m_stats->zapiszWynikDoPliku("wyniki.txt");
        m_napisKoniec.setFillColor(sf::Color(255, 182, 213));
        m_napisKoniec.setString("WYGRANA!\n\nTwoje punkty: " + to_string(m_stats->getPunkty()) +
                                "\nPozostaly czas: " + to_string((int)m_stats->getCzas()) +
                                " s\n\nWcisnij ENTER aby wrocic do menu");
        m_aktualnyStan = Wygrana;
        return;
    }

    // Sprawdzenie utraty pilki (strata 1 zycia)
    if (m_pilka->getY() - m_pilka->getRadius() > m_wysokosc) {
        m_stats->odejmijZycie();
        cout << "MISS! Zostalo zyc: " << m_stats->getZycia() << endl;

        if (m_stats->getZycia() <= 0) {
            cout << "KONIEC GRY! Punkty: " << m_stats->getPunkty() << endl;
            m_stats->zapiszWynikDoPliku("wyniki.txt");
            m_napisKoniec.setFillColor(sf::Color(255, 90, 150));
            m_napisKoniec.setString("KONIEC GRY!\n\nTwoje punkty: " + to_string(m_stats->getPunkty()) +
                                    "\n\nWcisnij ENTER aby wrocic do menu");
            m_aktualnyStan = KoniecGry;
            return;
        }
        else {
            m_paletka->setPosition(sf::Vector2f(320, 440));
            m_pilka->reset(sf::Vector2f(320, 300), sf::Vector2f(4, 3));
        }
    }

    // Sprawdzenie konca czasu
    if (m_stats->getCzas() <= 0 && m_aktualnyStan == Playing) {
        cout << "KONIEC CZASU! Punkty: " << m_stats->getPunkty() << endl;
        m_stats->zapiszWynikDoPliku("wyniki.txt");
        m_napisKoniec.setFillColor(sf::Color(255, 90, 150));
        m_napisKoniec.setString("KONIEC CZASU!\n\nTwoje punkty: " + to_string(m_stats->getPunkty()) +
                                "\n\nWcisnij ENTER aby wrocic do menu");
        m_aktualnyStan = KoniecGry;
    }
}

void Game::render() {
    m_window.clear(sf::Color(42, 16, 46));

    if (m_aktualnyStan == MenuGlowne) {
        m_menu->rysuj(m_window);
    }
    else if (m_aktualnyStan == Playing) {
        m_stats->rysuj(m_window);
        for (int k = 0; k < (int)m_bloki.size(); k++) {
            m_bloki[k].rysuj(m_window);
        }
        m_paletka->rysuj(m_window);
        m_pilka->rysuj(m_window);
        if (m_pauza == true) {
            m_window.draw(m_napisPauza);
        }
    }
    else if (m_aktualnyStan == EkranWynikow) {
        m_window.draw(m_napisWyniki);
    }
    else if (m_aktualnyStan == KoniecGry || m_aktualnyStan == Wygrana) {
        m_window.draw(m_napisKoniec);
    }

    m_window.display();
}
