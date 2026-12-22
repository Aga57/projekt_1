#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int pktZycia;
    bool czy_juzniezyje;
    inline static const std::array<sf::Color, 4> m_colorLUT = {
        sf::Color::Transparent,
        sf::Color::Magenta,
        sf::Color::Yellow,
        sf::Color::Blue
    };

    void aktualizujKolor() {
        if (pktZycia >= 0 && pktZycia < 4) {
            this->setFillColor(m_colorLUT[pktZycia]);
        }
    }

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L) {
        pktZycia = L;
        czy_juzniezyje = (pktZycia <= 0);
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::Black);
        aktualizujKolor();
    }

    void trafienie() {
        if (czy_juzniezyje == true) return;
        pktZycia = pktZycia - 1;
        aktualizujKolor();
        if (pktZycia <= 0) czy_juzniezyje = true;
    }

    bool zniszczony() const { return czy_juzniezyje; }
    int getHP() const { return pktZycia; }

    void rysuj(sf::RenderTarget& target) const {
        if (czy_juzniezyje == false) target.draw(*this);
    }
};