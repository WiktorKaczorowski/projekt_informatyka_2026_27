#include "paletka.h"

Paletka::Paletka(float sx, float sy, float sszerokosc, float swysokosc, float spredkosc) {
    x = sx;
    y = sy;
    szerokosc = sszerokosc;
    wysokosc = swysokosc;
    predkosc = spredkosc;
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2, wysokosc / 2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Blue);
}

void Paletka::moveLeft() {
    x = x - predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x = x + predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2 < 0) {
        x = szerokosc / 2;
    }
    if (x + szerokosc / 2 > width) {
        x = width - szerokosc / 2;
    }
    shape.setPosition({x, y});
}

void Paletka::setPosition(sf::Vector2f pozycja) {
    x = pozycja.x;
    y = pozycja.y;
    shape.setPosition(pozycja);
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
