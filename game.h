#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include "stone.h"
#include "pilka.h"
#include "paletka.h"

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_klatka;
    bool m_koniec;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isOver() const { return m_koniec; }
    bool save(const std::string& filename) const;
    bool load(const std::string& filename);
};
