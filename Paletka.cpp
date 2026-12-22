#include "Paletka.h"

Paletka::Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc)
    : x(x)
    , y(y)
    , szerokosc(szerokosc)
    , wysokosc(wysokosc)
    , predkosc(predkosc)
{
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Cyan);
}

void Paletka::moveLeft()
{
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight()
{
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float szerOkna)
{
    if (x - szerokosc / 2.f < 0.f)
    {
        x = szerokosc / 2.f;
    }
    else if (x + szerokosc / 2.f > szerOkna)
    {
        x = szerOkna - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::setPosition(float newX, float newY)
{
    x = newX;
    y = newY;
    shape.setPosition({x, y});
}

void Paletka::setPosition(const sf::Vector2f& pos)
{
    setPosition(pos.x, pos.y);
}

void Paletka::draw(sf::RenderTarget& target) const
{
    target.draw(shape);
}

float Paletka::getX() const { return x; }
float Paletka::getY() const { return y; }
float Paletka::getSzerokosc() const { return szerokosc; }
float Paletka::getWysokosc() const { return wysokosc; }
sf::Vector2f Paletka::getPosition() const { return {x, y}; }
sf::FloatRect Paletka::getGlobalBounds() const { return shape.getGlobalBounds(); }