#include "game.h"

Game::Game()
    : m_window(sf::VideoMode({640, 480}), "Arkanoid"),
      m_tlo(640.f, 480.f, 60),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 2.5f, -2.5f, 8.f)
{
    m_window.setFramerateLimit(60);
    resetujGre();
}

void Game::utworzKlocki() {
    m_bloki.clear();

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::resetujPozycje() {
    m_paletka.setPosition({320.f, 440.f});
    m_pilka.reset({320.f, 300.f}, {2.5f, -2.5f});
}

void Game::resetujGre() {
    m_pasek.reset(0, 3);
    utworzKlocki();
    resetujPozycje();
    m_pasek.zastosujNaOknie(m_window);
    std::cout << "Nowa gra!\n";
}

void Game::zapiszGre() {
    GameState stan;
    stan.capture(m_paletka, m_pilka, m_bloki, m_pasek.getPunkty(), m_pasek.getZycia());
    std::cout << (stan.saveToFile("zapis.txt") ? "Gra zapisana!\n" : "Blad zapisu gry!\n");
}

void Game::wczytajGre() {
    GameState stan;
    if (!stan.loadFromFile("zapis.txt")) {
        std::cout << "Blad wczytywania gry!\n";
        return;
    }

    m_paletka.setPosition(stan.getPaddlePosition());
    m_pilka.reset(stan.getBallPosition(), stan.getBallVelocity());
    m_pasek.ustawStan(stan.getPoints(), stan.getLives(), TRWA);

    m_bloki.clear();
    const std::vector<BlockData>& wczytane = stan.getBlocks();
    for (int i = 0; i < (int)wczytane.size(); i++) {
        m_bloki.emplace_back(
            sf::Vector2f(wczytane[i].x, wczytane[i].y),
            sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
            wczytane[i].hp
        );
    }

    m_pasek.zastosujNaOknie(m_window);
    std::cout << "Gra wczytana!\n";
}

void Game::run() {
    while (m_window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) m_window.close();

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::F5) zapiszGre();
            if (keyPressed->code == sf::Keyboard::Key::F9) wczytajGre();
            if (keyPressed->code == sf::Keyboard::Key::R) resetujGre();
        }
    }
}

void Game::update() {
    m_tlo.aktualizuj();
    if (m_pasek.getStan() != TRWA) return;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        m_paletka.przesunWLewo();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        m_paletka.przesunWPrawo();

    m_paletka.pilnujKrawedzi(WIDTH);
    m_pilka.przesun();
    m_pilka.kolizjaZeScianami(WIDTH, HEIGHT);
    m_pilka.kolizjaZPaletka(m_paletka);

    for (int i = 0; i < (int)m_bloki.size(); i++) {
        if (m_pilka.kolizjaZKlockiem(m_bloki[i])) {
            m_pasek.dodajPunkty(10);
            if (m_bloki[i].zniszczony()) m_bloki.erase(m_bloki.begin() + i);
            if (m_bloki.empty()) {
                m_pasek.ustawWygrana();
                std::cout << "WYGRANA! Punkty: " << m_pasek.getPunkty() << "\n";
            }
            m_pasek.zastosujNaOknie(m_window);
            break;
        }
    }

    if (m_pilka.czySpadla(HEIGHT)) {
        m_pasek.stracZycie();
        if (m_pasek.getStan() == PRZEGRANA) {
            std::cout << "KONIEC GRY! Punkty: " << m_pasek.getPunkty() << "\n";
        } else {
            resetujPozycje();
            std::cout << "Strata zycia! Pozostalo: " << m_pasek.getZycia() << "\n";
        }
        m_pasek.zastosujNaOknie(m_window);
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));
    m_tlo.rysuj(m_window);
    for (int i = 0; i < (int)m_bloki.size(); i++) m_bloki[i].rysuj(m_window);
    m_paletka.rysuj(m_window);
    m_pilka.rysuj(m_window);
    m_window.display();
}