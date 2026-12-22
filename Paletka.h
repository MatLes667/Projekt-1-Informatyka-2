#pragma once

#include <SFML/Graphics.hpp>

class Paletka
{
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc);

    void moveLeft();
    void moveRight();
    void clampToBounds(float szerOkna);
    void setPosition(float newX, float newY);
    void setPosition(const sf::Vector2f& pos);
    void draw(sf::RenderTarget& target) const;

    float getX() const;
    float getY() const;
    float getSzerokosc() const;
    float getWysokosc() const;
    sf::Vector2f getPosition() const;
    sf::FloatRect getGlobalBounds() const;
};