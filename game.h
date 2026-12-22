#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include "stone.h"
#include "pilka.h"
#include "paletka.h"

class Game{
    private:
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    int m_klatka;
    std::vector<Stone> m_bloki;
    
    public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
};
