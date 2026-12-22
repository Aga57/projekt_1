#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"
#include "Tlo.h"
#include "Pasek.h"

class Game {
private:
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (640.f - (6 - 1) * 2.f) / 6;

    sf::RenderWindow m_window;
    Pasek m_pasek;
    Tlo m_tlo;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    void utworzKlocki();
    void resetujPozycje();
    void resetujGre();
    void zapiszGre();
    void wczytajGre();

    void processEvents();
    void update();
    void render();

public:
    Game();
    void run();
};