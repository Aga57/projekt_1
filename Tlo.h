#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>

struct Gwiazda {
    float x, y;
    float predkosc;
    sf::CircleShape shape;
};

class Tlo {
private:
    float m_width;
    float m_height;
    std::vector<Gwiazda> m_gwiazdy;

public:
    Tlo(float width, float height, int ilosc) {
        m_width = width;
        m_height = height;

        for (int i = 0; i < ilosc; i++) {
            Gwiazda g;
            g.x = (float)(std::rand() % (int)m_width);
            g.y = (float)(std::rand() % (int)m_height);

            if (i % 2 == 0) {
                g.predkosc = 0.4f;
                g.shape.setRadius(1.f);
                g.shape.setFillColor(sf::Color(130, 130, 160));
            } else {
                g.predkosc = 1.0f;
                g.shape.setRadius(2.f);
                g.shape.setFillColor(sf::Color(220, 220, 255));
            }

            g.shape.setPosition({g.x, g.y});
            m_gwiazdy.push_back(g);
        }
    }

    void aktualizuj() {
        for (int i = 0; i < (int)m_gwiazdy.size(); i++) {
            m_gwiazdy[i].y = m_gwiazdy[i].y + m_gwiazdy[i].predkosc;

            if (m_gwiazdy[i].y > m_height) {
                m_gwiazdy[i].y = 0.f;
                m_gwiazdy[i].x = (float)(std::rand() % (int)m_width);
            }

            m_gwiazdy[i].shape.setPosition({m_gwiazdy[i].x, m_gwiazdy[i].y});
        }
    }

    void rysuj(sf::RenderTarget& target) const {
        for (int i = 0; i < (int)m_gwiazdy.size(); i++) {
            target.draw(m_gwiazdy[i].shape);
        }
    }

    int getIloscGwiazd() const { return (int)m_gwiazdy.size(); }
    float getGwiazdaY(int index) const { return m_gwiazdy[index].y; }
};