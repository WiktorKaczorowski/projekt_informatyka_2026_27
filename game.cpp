#include "game.h"
#include "gamestate.h"
#include <algorithm>
#include <iostream>

Game::Game()
    : m_paletka(config::SZEROKOSC / 2, config::WYSOKOSC - 40.f, 100.f, 20.f, 8.f),
      m_pilka(config::SZEROKOSC / 2, 300.f, 4.f, 3.f, 8.f),
      m_klatka(0),
      m_koniec(false) {

    for (int y = 0; y < config::ILOSC_WIERSZY; y++) {
        for (int x = 0; x < config::ILOSC_KOLUMN; x++) {
            float posX = x * (config::ROZMIAR_BLOKU_X + config::PRZERWA);
            float posY = y * (config::ROZMIAR_BLOKU_Y + config::PRZERWA) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(config::ROZMIAR_BLOKU_X, config::ROZMIAR_BLOKU_Y),
                L);
        }
    }
}

void Game::update(sf::Time /*dt*/) {
    if (m_koniec) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(config::SZEROKOSC);

    m_pilka.move();
    m_pilka.collideWalls(config::SZEROKOSC, config::WYSOKOSC);
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& stone : m_bloki) {
        if (m_pilka.collideStone(stone)) {
            break;
        }
    }
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end());

    m_klatka++;
    if (m_klatka % 5 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > config::WYSOKOSC) {
        std::cout << "MISS! KONIEC GRY" << std::endl;
        m_koniec = true;
    } else if (m_bloki.empty()) {
        std::cout << "WYGRANA!" << std::endl;
        m_koniec = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    for (auto& stone : m_bloki) {
        stone.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::save(const std::string& filename) const {
    GameState stan;
    stan.capture(m_paletka, m_pilka, m_bloki);
    return stan.saveToFile(filename);
}

bool Game::load(const std::string& filename) {
    GameState stan;
    if (!stan.loadFromFile(filename)) {
        return false;
    }
    stan.apply(m_paletka, m_pilka, m_bloki);
    m_koniec = false;
    return true;
}
