#pragma once
#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "stone.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;
public:
    Pilka(float sx, float sy, float svx, float svy, float sr);
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    bool collideStone(Stone& stone);
    void draw(sf::RenderTarget& target);
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    void setPosition(sf::Vector2f pozycja);
    void setVx(float nowaVx) { vx = nowaVx; }
    void setVy(float nowaVy) { vy = nowaVy; }
};
