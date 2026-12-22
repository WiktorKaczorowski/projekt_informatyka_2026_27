#pragma once
#include <optional>
#include <vector>
#include <SFML/Graphics.hpp>

constexpr int MAX_LICZBA_POZIOMOW = 4;

class Menu {
private:
    int selectedItem;
    float m_szerokosc;
    sf::Font m_font;
    std::vector<sf::Text> m_napisy;

public:
    Menu(float width, float height);

    // sf::Text trzyma wskaznik na m_font, wiec nie kopiujemy menu
    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    void moveUp();
    void moveDown();

    int getSelectedItem() const;

    void draw(sf::RenderTarget& target) const;
};

