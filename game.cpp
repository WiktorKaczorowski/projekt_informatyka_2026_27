#include <iostream>
#include <algorithm>
#include <optional>
#include "stone.h"
#include "pilka.h"
#include "paletka.h"
#include "game.h"
: m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 200.f, 4.f, 3.f, 8.f),
      m_klatka(0){
    
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for(int y = 0; y < ILOSC_WIERSZY; y++){
        for(int x = 0; x < ILOSC_KOLUMN; x++){
            float posX = x*(ROZMIAR_BLOKU_X + 2.f);
            float posY = y*(ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y<1)?3:(y<3)?2:1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
      }
void Game::update(sf::Time dt){
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            m_paletka.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            m_paletka.moveRight();
        }
        m_paletka.clampToBounds(WIDTH);

        m_pilka.move();
        m_pilka.collideWalls(WIDTH, HEIGHT);
        if (m_pilka.collidePaddle(m_paletka)) {
            std::cout << "HIT PADDLE\n";
        }

        if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY" << std::ends;
        }
        for(auto& stone : m_bloki){
            if(m_pilka.collideStone(stone)){
                break;
            }
        }
        m_bloki.erase(std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s){return s.isDestroyed();}), m_bloki.end());

        m_klatka++;
        if (m_klatka % 5 == 0) {
            std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY() << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
        }
}

void Game::render(sf::RenderTarget& target) {
    for (auto& stone : m_bloki) {
        stone.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
}
