#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
private:
    float x, y, vx, vy, radius;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float r) {
        x = startX; y = startY; vx = startVx; vy = startVy; radius = r;
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void przesun() {
        x = x + vx;
        y = y + vy;
        shape.setPosition({x, y});
    }

    void odbijX() { vx = -vx; }
    void odbijY() { vy = -vy; }

    void kolizjaZeScianami(float width, float height) {
        if (x - radius <= 0) { x = radius; odbijX(); }
        else if (x + radius >= width) { x = width - radius; odbijX(); }
        if (y - radius <= 0) { y = radius; odbijY(); }
    }

    bool kolizjaZPaletka(const Paletka& p) {
        float palX = p.getX(), palY = p.getY(), palW = p.getSzerokosc(), palH = p.getWysokosc();
        if (x >= palX - palW / 2.f && x <= palX + palW / 2.f) {
            if (y + radius >= palY - palH / 2.f && y - radius < palY - palH / 2.f) {
                if (vy > 0) vy = -vy;
                y = palY - palH / 2.f - radius;
                shape.setPosition({x, y});
                return true;
            }
        }
        return false;
    }

    bool kolizjaZKlockiem(Stone& k) {
        if (k.zniszczony()) return false;

        float left = k.getPosition().x;
        float right = left + k.getSize().x;
        float top = k.getPosition().y;
        float bottom = top + k.getSize().y;

        if (x + radius >= left && x - radius <= right &&
            y + radius >= top && y - radius <= bottom) {

            float srodekX = left + k.getSize().x / 2.f;
            float srodekY = top + k.getSize().y / 2.f;
            float dx = (x - srodekX) / (k.getSize().x / 2.f);
            float dy = (y - srodekY) / (k.getSize().y / 2.f);

            if (std::abs(dx) > std::abs(dy)) {
                odbijX();
            } else {
                odbijY();
            }

            k.trafienie();
            return true;
        }
        return false;
    }

    bool czySpadla(float height) const {
        return (y - radius) > height;
    }

    void rysuj(sf::RenderTarget& target) const { target.draw(shape); }
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }
};