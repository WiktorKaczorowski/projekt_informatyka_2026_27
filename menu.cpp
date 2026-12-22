#include "menu.h"
#include <iostream>

Menu::Menu(float width, float height) : selectedItem(0), m_szerokosc(width) {
    // Najpierw czcionka z folderu programu, potem systemowe
    bool jestCzcionka = false;
    for (const char* sciezka : {"arial.ttf",
                                "C:/Windows/Fonts/arial.ttf",
                                "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                                "/System/Library/Fonts/Supplemental/Arial.ttf"}) {
        if (m_font.openFromFile(sciezka)) {
            jestCzcionka = true;
            break;
        }
    }
    if (!jestCzcionka) {
        std::cerr << "Brak czcionki - skopiuj arial.ttf obok programu\n";
        return;
    }

    // \u0119 = e z ogonkiem, \u015B = s z kreska
    const wchar_t* teksty[MAX_LICZBA_POZIOMOW] = {
        L"Nowa gra", L"Wczytaj gr\u0119", L"Wyniki", L"Wyj\u015Bcie"};

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        sf::Text napis(m_font, teksty[i], 30);
        const sf::FloatRect ramka = napis.getLocalBounds();
        napis.setOrigin({ramka.position.x + ramka.size.x / 2.f,
                         ramka.position.y + ramka.size.y / 2.f});
        napis.setPosition({width / 2.f, height / 2.f - 150.f + i * 100.f});
        m_napisy.push_back(napis);
    }
}

void Menu::moveUp() {
    selectedItem = (selectedItem + MAX_LICZBA_POZIOMOW - 1) % MAX_LICZBA_POZIOMOW;
}

void Menu::moveDown() {
    selectedItem = (selectedItem + 1) % MAX_LICZBA_POZIOMOW;
}

int Menu::getSelectedItem() const {
    return selectedItem;
}

void Menu::draw(sf::RenderTarget& target) const {
    const float wysokoscOkna = static_cast<float>(target.getSize().y);

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        sf::RectangleShape item({300.f, 60.f});
        item.setOrigin({150.f, 30.f});
        item.setPosition({m_szerokosc / 2.f, wysokoscOkna / 2.f - 150.f + i * 100.f});
        item.setFillColor(i == selectedItem ? sf::Color::Green : sf::Color::Blue);
        item.setOutlineThickness(2.f);
        item.setOutlineColor(sf::Color::White);
        target.draw(item);
    }

    for (const sf::Text& napis : m_napisy) {
        target.draw(napis);
    }
}
