#pragma once

#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include "Stone.h"

class Pilka
{
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float radius);

    void move(sf::Time dt);
    bool collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    bool collideStone(Stone& blok);
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel);
    void draw(sf::RenderTarget& target) const;

    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
    sf::Vector2f getPosition() const;
    sf::Vector2f getVelocity() const;
};