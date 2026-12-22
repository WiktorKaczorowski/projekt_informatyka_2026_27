#pragma once
#include <SFML/Graphics.hpp>

class Menu {
private:
    int selectedItem;

public:
    Menu();

    void moveUp();
    void moveDown();

    int getSelectedItem() const;

    void draw(sf::RenderTarget& target) const;
};
