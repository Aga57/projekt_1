#include <iostream>
#include <cassert>
#include <cstdio>
#include <vector>
#include "Paletka.h"
#include "Stone.h"
#include "Pilka.h"
#include "GameState.h"
#include "Tlo.h"
#include "Pasek.h"

class Testy {
private:
    void testPaletka() {
        Paletka p(320.f, 440.f, 100.f, 20.f, 8.f);

        p.przesunWLewo();
        assert(p.getX() == 312.f);

        p.przesunWPrawo();
        assert(p.getX() == 320.f);

        p.setPosition({10.f, 440.f});
        p.pilnujKrawedzi(640.f);
        assert(p.getX() == 50.f);

        p.setPosition({630.f, 440.f});
        p.pilnujKrawedzi(640.f);
        assert(p.getX() == 590.f);

        std::cout << "[OK] Testy klasy Paletka zaliczone\n";
    }

    void testStone() {
        Stone k({100.f, 100.f}, {50.f, 25.f}, 2);

        assert(k.getHP() == 2);
        assert(k.zniszczony() == false);

        k.trafienie();
        assert(k.getHP() == 1);
        assert(k.zniszczony() == false);

        k.trafienie();
        assert(k.getHP() == 0);
        assert(k.zniszczony() == true);

        k.trafienie();
        assert(k.getHP() == 0);

        std::cout << "[OK] Testy klasy Stone zaliczone\n";
    }

    void testPilka() {
        Pilka pilka(100.f, 100.f, 2.f, 3.f, 8.f);

        pilka.przesun();
        assert(pilka.getX() == 102.f);
        assert(pilka.getY() == 103.f);

        pilka.reset({5.f, 100.f}, {-2.f, 3.f});
        pilka.kolizjaZeScianami(640.f, 480.f);
        assert(pilka.getX() == 8.f);
        assert(pilka.getVx() == 2.f);

        Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
        pilka.reset({320.f, 425.f}, {2.f, 3.f});
        assert(pilka.kolizjaZPaletka(pal) == true);
        assert(pilka.getVy() == -3.f);

        Stone klocek({200.f, 100.f}, {60.f, 25.f}, 2);
        pilka.reset({230.f, 130.f}, {2.f, -3.f});
        assert(pilka.kolizjaZKlockiem(klocek) == true);
        assert(pilka.getVy() == 3.f);
        assert(klocek.getHP() == 1);

        pilka.reset({320.f, 495.f}, {2.f, 3.f});
        assert(pilka.czySpadla(480.f) == true);

        std::cout << "[OK] Testy klasy Pilka zaliczone\n";
    }

    void testGameState() {
        Paletka pal(300.f, 440.f, 100.f, 20.f, 8.f);
        Pilka pilka(150.f, 250.f, 2.f, -3.f, 8.f);

        std::vector<Stone> bloki;
        bloki.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(100.f, 25.f), 2);
        bloki.emplace_back(sf::Vector2f(120.f, 50.f), sf::Vector2f(100.f, 25.f), 1);
        bloki[1].trafienie();

        GameState stanZapis;
        stanZapis.capture(pal, pilka, bloki, 150, 2);
        assert(stanZapis.saveToFile("test_zapis.txt") == true);

        GameState stanOdczyt;
        assert(stanOdczyt.loadFromFile("test_zapis.txt") == true);

        assert(stanOdczyt.getPaddlePosition().x == 300.f);
        assert(stanOdczyt.getBallPosition().x == 150.f);
        assert(stanOdczyt.getBallVelocity().y == -3.f);
        assert(stanOdczyt.getPoints() == 150);
        assert(stanOdczyt.getLives() == 2);
        assert(stanOdczyt.getBlocks().size() == 1);
        assert(stanOdczyt.getBlocks()[0].hp == 2);

        std::remove("test_zapis.txt");
        std::cout << "[OK] Testy klasy GameState zaliczone\n";
    }

    void testTlo() {
        Tlo tlo(640.f, 480.f, 50);
        assert(tlo.getIloscGwiazd() == 50);

        float yPrzed = tlo.getGwiazdaY(0);
        tlo.aktualizuj();
        float yPo = tlo.getGwiazdaY(0);
        assert(yPo != yPrzed);

        std::cout << "[OK] Testy klasy Tlo zaliczone\n";
    }

    void testPasek() {
        Pasek pasek;
        pasek.reset(0, 3);
        assert(pasek.getPunkty() == 0);
        assert(pasek.getZycia() == 3);
        assert(pasek.getStan() == TRWA);

        pasek.dodajPunkty(20);
        assert(pasek.getPunkty() == 20);

        pasek.stracZycie();
        pasek.stracZycie();
        pasek.stracZycie();
        assert(pasek.getZycia() == 0);
        assert(pasek.getStan() == PRZEGRANA);

        pasek.reset(100, 3);
        pasek.ustawWygrana();
        assert(pasek.getStan() == WYGRANA);

        std::cout << "[OK] Testy klasy Pasek zaliczone\n";
    }

public:
    void uruchomWszystkie() {
        testPaletka();
        testStone();
        testPilka();
        testGameState();
        testTlo();
        testPasek();
        std::cout << "Wszystkie testy zakonczone sukcesem!\n";
    }
};

int main() {
    Testy testy;
    testy.uruchomWszystkie();
    return 0;
}