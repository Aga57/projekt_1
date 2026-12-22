#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition = {0.f, 0.f};
    sf::Vector2f ballPosition = {0.f, 0.f};
    sf::Vector2f ballVelocity = {0.f, 0.f};
    int points = 0;
    int lives = 3;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int punkty, int zycia) {
        paddlePosition = { paletka.getX(), paletka.getY() };
        ballPosition = { pilka.getX(), pilka.getY() };
        ballVelocity = { pilka.getVx(), pilka.getVy() };
        points = punkty;
        lives = zycia;

        blocks.clear();

        for (int i = 0; i < (int)bloki.size(); i++) {
            if (bloki[i].zniszczony() == false) {
                BlockData dane;
                dane.x = bloki[i].getPosition().x;
                dane.y = bloki[i].getPosition().y;
                dane.hp = bloki[i].getHP();

                blocks.push_back(dane);
            }
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "STATS " << points << " " << lives << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (int i = 0; i < (int)blocks.size(); i++) {
            file << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string etykieta;
        int iloscKlockow = 0;

        if (!(file >> etykieta >> paddlePosition.x >> paddlePosition.y)) return false;
        if (!(file >> etykieta >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) return false;
        if (!(file >> etykieta >> points >> lives)) return false;
        if (!(file >> etykieta >> iloscKlockow)) return false;

        blocks.clear();
        for (int i = 0; i < iloscKlockow; i++) {
            BlockData dane;
            if (!(file >> dane.x >> dane.y >> dane.hp)) return false;
            blocks.push_back(dane);
        }

        file.close();
        return true;
    }

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    int getPoints() const { return points; }
    int getLives() const { return lives; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};