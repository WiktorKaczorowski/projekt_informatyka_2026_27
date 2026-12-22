#pragma once
#include <SFML/Graphics.hpp>
#include <array>

// Wspolne wymiary - uzywane przez Game, GameState i main
namespace config {
    constexpr float SZEROKOSC = 800.f;
    constexpr float WYSOKOSC = 600.f;

    constexpr int ILOSC_KOLUMN = 6;
    constexpr int ILOSC_WIERSZY = 7;
    constexpr float PRZERWA = 2.f;
    constexpr float ROZMIAR_BLOKU_Y = 25.f;
    constexpr float ROZMIAR_BLOKU_X =
        (SZEROKOSC - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;
}

class Stone : public sf::RectangleShape
{
    private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;
    public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
    void trafienie();
    void aktualizujKolor();
    bool isDestroyed() const;
    void draw(sf::RenderTarget &target) const;
    int getHP() const {return m_punktyZycia;}
};
