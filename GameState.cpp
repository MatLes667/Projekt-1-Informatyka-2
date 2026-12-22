#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones)
{
    paddlePosition = paddle.getPosition();
    ballPosition = ball.getPosition();
    ballVelocity = ball.getVelocity();

    blocks.clear();
    blocks.reserve(stones.size());
    for (const auto& stone : stones)
    {
        if (!stone.isDestroyed())
        {
            const sf::Vector2f pos = stone.getPosition();
            blocks.push_back({pos.x, pos.y, stone.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE")
    {
        return false;
    }

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL")
    {
        return false;
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0)
    {
        return false;
    }

    blocks.clear();
    blocks.reserve(static_cast<std::size_t>(blocksCount));
    for (int i = 0; i < blocksCount; ++i)
    {
        float x = 0.f;
        float y = 0.f;
        int hp = 0;
        if (!(file >> x >> y >> hp))
        {
            return false;
        }
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& paddle,
                      Pilka& ball,
                      std::vector<Stone>& stones,
                      sf::Vector2f blockSize) const
{
    paddle.setPosition(paddlePosition);
    ball.reset(ballPosition, ballVelocity);

    stones.clear();
    stones.reserve(blocks.size());
    for (const auto& data : blocks)
    {
        if (data.hp > 0)
        {
            stones.emplace_back(sf::Vector2f{data.x, data.y}, blockSize, data.hp);
        }
    }
}