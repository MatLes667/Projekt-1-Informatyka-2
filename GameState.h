#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData
{
    float x, y;
    int hp;
};

class GameState
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    GameState() = default;

    void capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paddle,
               Pilka& ball,
               std::vector<Stone>& stones,
               sf::Vector2f blockSize = {(800.f - (6 - 1) * 2.f) / 6.f, 25.f}) const;
};