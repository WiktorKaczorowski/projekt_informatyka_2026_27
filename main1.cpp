#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include "game.h"
#include "menu.h"

// Nie "GameState" - tak nazywa sie juz klasa zapisu gry z zadania 7
enum class StanAplikacji { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned>(config::SZEROKOSC),
                       static_cast<unsigned>(config::WYSOKOSC)}),
        "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(config::SZEROKOSC, config::WYSOKOSC);
    Game game;
    sf::Clock zegar;
    StanAplikacji stan = StanAplikacji::Menu;
    const char* PLIK = "zapis.txt";

    while (window.isOpen()) {
        const sf::Time dt = zegar.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                stan = StanAplikacji::Exiting;
            }

            const auto* klawisz = event->getIf<sf::Event::KeyPressed>();
            if (!klawisz) {
                continue;
            }
            const auto kod = klawisz->scancode;

            if (stan == StanAplikacji::Menu) {
                if (kod == sf::Keyboard::Scancode::Up) {
                    menu.moveUp();
                } else if (kod == sf::Keyboard::Scancode::Down) {
                    menu.moveDown();
                } else if (kod == sf::Keyboard::Scancode::Enter) {
                    switch (menu.getSelectedItem()) {
                    case 0:
                        game = Game();
                        stan = StanAplikacji::Playing;
                        break;
                    case 1:
                        if (game.load(PLIK)) {
                            stan = StanAplikacji::Playing;
                        } else {
                            std::cerr << "Nie udalo sie wczytac gry!\n";
                        }
                        break;
                    case 2:
                        std::cout << "Brak zapisanych wynikow (ESC - powrot)\n";
                        stan = StanAplikacji::Scores;
                        break;
                    case 3:
                        stan = StanAplikacji::Exiting;
                        break;
                    }
                }
            } else if (kod == sf::Keyboard::Scancode::Escape) {
                stan = StanAplikacji::Menu;
            } else if (stan == StanAplikacji::Playing && kod == sf::Keyboard::Scancode::F5) {
                if (game.save(PLIK)) {
                    std::cout << "Gra zapisana!\n";
                } else {
                    std::cerr << "Blad zapisu!\n";
                }
            }
        }

        if (stan == StanAplikacji::Exiting) {
            window.close();
            break;
        }

        if (stan == StanAplikacji::Playing) {
            game.update(dt);
            if (game.isOver()) {
                stan = StanAplikacji::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        if (stan == StanAplikacji::Menu) {
            menu.draw(window);
        } else if (stan == StanAplikacji::Playing) {
            game.render(window);
        }
        window.display();
    }
    return 0;
}
