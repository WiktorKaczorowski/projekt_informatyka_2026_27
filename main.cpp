#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "pilka.h"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");  
    window.setFramerateLimit(60);
    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);
    int klatka = 0;

    while (window.isOpen()) {
        // 1. Obsluga zdarzen (SFML 3)
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            paletka.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            paletka.moveRight();
        }
        paletka.clampToBounds(WIDTH);

        m_pilka.move();
        m_pilka.collideWalls(WIDTH, HEIGHT);
        if (pilka.collidePaddle(m_paletka)) {
            std::cout << "HIT PADDLE\n";
        }

        if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY" << std::ends;
        }
        for(auto& stone : m_bloki){
            if(pilka.collideStone(stone)){
                break;
            }
        }
        bloki.erase(std::remove_if(bloki.begin(), bloki.end(), [](const Stone& s){return s.isDestroyed();}), bloki.end());

        klatka++;
        if (klatka % 5 == 0) {
            std::cout << "x=" << pilka.getX() << " y=" << pilka.getY() << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
        }
}

        // 6. Rysowanie
        window.clear(sf::Color(20, 20, 30));
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }

    return 0;
}
