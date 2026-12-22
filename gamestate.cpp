#include "gamestate.h"

#include <fstream>
#include <iomanip>
#include <string>
#include <utility>

// ZADANIE 1 - ZAPAMIETYWANIE STANU GRY

void GameState::capture(
    const Paletka& paddle,
    const Pilka& ball,
    const std::vector<Stone>& stones)
{
    // Zapamietanie pozycji paletki
    paddlePosition = {
        paddle.getX(),
        paddle.getY()
    };

    // Zapamietanie pozycji pilki
    ballPosition = {
        ball.getX(),
        ball.getY()
    };

    // Zapamietanie predkosci pilki
    ballVelocity = {
        ball.getVx(),
        ball.getVy()
    };

    // Usuniecie poprzednio zapamietanych blokow
    blocks.clear();

    // Zapamietanie aktualnych blokow
    for (const Stone& stone : stones) {

        if (!stone.isDestroyed()) {

            BlockData block;

            block.x = stone.getPosition().x;
            block.y = stone.getPosition().y;
            block.hp = stone.getHP();

            blocks.push_back(block);
        }
    }
}


// ZADANIE 2 - ZAPISYWANIE GRY DO PLIKU

bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);

    // Sprawdzenie, czy plik zostal otwarty
    if (!file.is_open()) {
        return false;
    }

    // Dokladnosc zapisywanych liczb
    file << std::setprecision(9);

    // Zapis pozycji paletki
    file << "PADDLE "
         << paddlePosition.x << " "
         << paddlePosition.y << "\n";

    // Zapis pozycji i predkosci pilki
    file << "BALL "
         << ballPosition.x << " "
         << ballPosition.y << " "
         << ballVelocity.x << " "
         << ballVelocity.y << "\n";

    // Zapis liczby blokow
    file << "BLOCKS_COUNT "
         << blocks.size() << "\n";

    // Zapis kazdego bloku
    for (const BlockData& block : blocks) {

        file << block.x << " "
             << block.y << " "
             << block.hp << "\n";
    }

    file.close();

    return !file.fail();
}


// ZADANIE 3 - WCZYTYWANIE GRY Z PLIKU

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);

    // Sprawdzenie, czy plik istnieje
    if (!file.is_open()) {
        return false;
    }

    std::string label;

    sf::Vector2f newPaddle;
    sf::Vector2f newBall;
    sf::Vector2f newVelocity;

    std::size_t blocksCount;

    std::vector<BlockData> newBlocks;

    // Odczyt pozycji paletki
    if (!(file >> label) || label != "PADDLE") {
        return false;
    }

    if (!(file >> newPaddle.x >> newPaddle.y)) {
        return false;
    }

    // Odczyt pozycji i predkosci pilki
    if (!(file >> label) || label != "BALL") {
        return false;
    }

    if (!(file >> newBall.x
               >> newBall.y
               >> newVelocity.x
               >> newVelocity.y)) {
        return false;
    }

    // Odczyt liczby blokow
    if (!(file >> label) || label != "BLOCKS_COUNT") {
        return false;
    }

    if (!(file >> blocksCount) || blocksCount > 10000) {
        return false;
    }

    // Odczyt wszystkich blokow
    for (std::size_t i = 0; i < blocksCount; i++) {

        BlockData block;

        if (!(file >> block.x
                   >> block.y
                   >> block.hp)) {
            return false;
        }

        if (block.hp <= 0 || block.hp > 3) {
            return false;
        }

        newBlocks.push_back(block);
    }

    // Przepisanie odczytanych danych
    paddlePosition = newPaddle;
    ballPosition = newBall;
    ballVelocity = newVelocity;

    blocks = std::move(newBlocks);

    file.close();

    return true;
}


// ZADANIE 3 - PRZYWRACANIE STANU GRY

void GameState::apply(
    Paletka& paddle,
    Pilka& ball,
    std::vector<Stone>& stones)
{
    // Przywrocenie pozycji paletki
    paddle.setPosition(paddlePosition);

    // Przywrocenie pozycji i predkosci pilki
    ball.setPosition(ballPosition);
    ball.setVx(ballVelocity.x);
    ball.setVy(ballVelocity.y);

    // Usuniecie aktualnych blokow
    stones.clear();

    // Odtworzenie zapisanych blokow
    for (const BlockData& block : blocks) {

        stones.emplace_back(
            sf::Vector2f(block.x, block.y),
            sf::Vector2f(config::ROZMIAR_BLOKU_X, config::ROZMIAR_BLOKU_Y),
            block.hp
        );
    }
}
