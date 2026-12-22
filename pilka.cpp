#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "pilka.h"

Pilka::Pilka(float sx, float sy, float svx, float svy, float sradius) {
    x = sx;
    y = sy;
    vx = svx;
    vy = svy;
    radius = sradius;
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0 || x + radius >= width) {
        bounceX();
    }
    if (y - radius <= 0) {
        bounceY();
    }
    shape.setPosition({x, y});
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();
    if (x >= palX - palW / 2 && x <= palX + palW / 2) {
        if ((y + radius) >= (palY - palH / 2) && (y - radius) < (palY - palH / 2)) {
            vy = -std::abs(vy);
            y = (palY - palH / 2) - radius;
            shape.setPosition({x, y});
            return true;
        }
    }
    return false;
}
bool Pilka::collideStone(Stone& stone) {
    if (stone.isDestroyed()) {
        return false;
    }

    sf::FloatRect bounds = stone.getGlobalBounds();
    float left = bounds.position.x;
    float right = bounds.position.x + bounds.size.x;
    float top = bounds.position.y;
    float bottom = bounds.position.y + bounds.size.y;

    float closestX = std::clamp(x, left, right);
    float closestY = std::clamp(y, top, bottom);

    float dx = x - closestX;
    float dy = y - closestY;
    float distSq = dx * dx + dy * dy;

    if (distSq < radius * radius) {
        stone.trafienie();

        if (y < top || y > bottom) {
            bounceY();
        } else {
            bounceX();
        }

        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
