#pragma once
#include <SFML/Graphics.hpp>
#include <string>

enum StanGry {
    TRWA,
    WYGRANA,
    PRZEGRANA
};

class Pasek {
private:
    int m_punkty = 0;
    int m_zycia = 3;
    StanGry m_stan = TRWA;

public:
    void reset(int punkty = 0, int zycia = 3) {
        m_punkty = punkty;
        m_zycia = zycia;
        m_stan = TRWA;
    }

    void ustawStan(int punkty, int zycia, StanGry stan) {
        m_punkty = punkty;
        m_zycia = zycia;
        m_stan = stan;
    }

    void dodajPunkty(int ile) {
        m_punkty = m_punkty + ile;
    }

    void stracZycie() {
        m_zycia = m_zycia - 1;
        if (m_zycia <= 0) {
            m_zycia = 0;
            m_stan = PRZEGRANA;
        }
    }

    void ustawWygrana() {
        m_stan = WYGRANA;
    }

    int getPunkty() const { return m_punkty; }
    int getZycia() const { return m_zycia; }
    StanGry getStan() const { return m_stan; }

    std::string zbudujTytulOkna() const {
        if (m_stan == WYGRANA) {
            return "WYGRANA! Punkty: " + std::to_string(m_punkty) + " | Wcisnij R aby zagrac ponownie";
        }
        if (m_stan == PRZEGRANA) {
            return "KONIEC GRY! Punkty: " + std::to_string(m_punkty) + " | Wcisnij R aby zagrac ponownie";
        }
        return "Arkanoid | Punkty: " + std::to_string(m_punkty) +
               " | Zycia: " + std::to_string(m_zycia) +
               " | F5-Zapis F9-Wczytaj R-Restart";
    }

    void zastosujNaOknie(sf::RenderWindow& window) const {
        window.setTitle(zbudujTytulOkna());
    }
};