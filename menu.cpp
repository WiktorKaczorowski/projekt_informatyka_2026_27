#include "menu.h"

Menu::Menu() : selectedItem(0) {
}

void Menu::moveUp() {
    selectedItem--;

    if (selectedItem < 0) {
        selectedItem = 2;
    }
}

void Menu::moveDown() {
    selectedItem++;

    if (selectedItem > 2) {
        selectedItem = 0;
    }
}

int Menu::getSelectedItem() const {
    return selectedItem;
}

void Menu::draw(sf::RenderTarget& target) const {

    const sf::Vector2u size = target.getSize();

    const float width = 300.f;
    const float height = 60.f;

    const float startX =
        (static_cast<float>(size.x) - width) / 2.f;

    for (int i = 0; i < 3; i++) {

        sf::RectangleShape item({width, height});

        item.setPosition({
            startX,
            150.f + i * 100.f
        });

        if (i == selectedItem) {
            item.setFillColor(sf::Color::Green);
        }
        else {
            item.setFillColor(sf::Color::Blue);
        }

        item.setOutlineThickness(2.f);
        item.setOutlineColor(sf::Color::White);

        target.draw(item);
    }
}
