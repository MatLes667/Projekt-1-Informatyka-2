#include "Pilka.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <optional>

Pilka::Pilka(float x, float y, float vx, float vy, float radius)
    : x(x)
    , y(y)
    , vx(vx)
    , vy(vy)
    , radius(radius)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move(sf::Time dt)
{
    x += vx * dt.asSeconds();
    y += vy * dt.asSeconds();
    shape.setPosition({x, y});
}

bool Pilka::collideWalls(float width, float height)
{
    bool odbicie = false;

    if (x - radius <= 0.f)
    {
        x = radius;
        vx = std::abs(vx);
        odbicie = true;
    }
    else if (x + radius >= width)
    {
        x = width - radius;
        vx = -std::abs(vx);
        odbicie = true;
    }

    if (y - radius <= 0.f)
    {
        y = radius;
        vy = std::abs(vy);
        odbicie = true;
    }
    else if (y + radius >= height)
    {
        return true; // Spadek poniżej dolnej krawędzi = przegrana
    }

    if (odbicie)
    {
        shape.setPosition({x, y});
        std::cout << "Odbicie od sciany! x=" << x << " y=" << y
                  << " vx=" << vx << " vy=" << vy << std::endl;
    }

    return false;
}

bool Pilka::collidePaddle(const Paletka& p)
{
    const float palLeft = p.getX() - p.getSzerokosc() / 2.f;
    const float palRight = p.getX() + p.getSzerokosc() / 2.f;
    const float palTop = p.getY() - p.getWysokosc() / 2.f;
    const float palBottom = p.getY() + p.getWysokosc() / 2.f;

    if (vy > 0.f &&
        x >= palLeft - radius && x <= palRight + radius &&
        y + radius >= palTop && y - radius <= palBottom)
    {
        vy = -std::abs(vy);
        y = palTop - radius;

        // Zmiana kąta odbicia zależnie od miejsca trafienia w paletkę
        const float roznica = (x - p.getX()) / (p.getSzerokosc() / 2.f);
        vx = std::clamp(roznica, -1.f, 1.f) * 280.f;
        if (std::abs(vx) < 50.f)
        {
            vx = (roznica < 0.f) ? -50.f : 50.f;
        }

        shape.setPosition({x, y});
        std::cout << "Kolizja: PADDLE! x=" << x << " y=" << y
                  << " vx=" << vx << " vy=" << vy << std::endl;
        return true;
    }

    return false;
}

bool Pilka::collideStone(Stone& blok)
{
    if (blok.isDestroyed())
    {
        return false;
    }

    if (const std::optional intersection = shape.getGlobalBounds().findIntersection(blok.getGlobalBounds()))
    {
        const sf::FloatRect blokBounds = blok.getGlobalBounds();
        const float blokCenterX = blokBounds.position.x + blokBounds.size.x / 2.f;
        const float blokCenterY = blokBounds.position.y + blokBounds.size.y / 2.f;

        if (intersection->size.x < intersection->size.y)
        {
            x += (x < blokCenterX) ? -intersection->size.x : intersection->size.x;
            vx = -vx;
        }
        else
        {
            y += (y < blokCenterY) ? -intersection->size.y : intersection->size.y;
            vy = -vy;
        }

        shape.setPosition({x, y});
        blok.trafienie();
        return true;
    }

    return false;
}

void Pilka::reset(const sf::Vector2f& pos, const sf::Vector2f& vel)
{
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

void Pilka::draw(sf::RenderTarget& target) const
{
    target.draw(shape);
}

float Pilka::getX() const { return x; }
float Pilka::getY() const { return y; }
float Pilka::getVx() const { return vx; }
float Pilka::getVy() const { return vy; }
float Pilka::getRadius() const { return radius; }
sf::Vector2f Pilka::getPosition() const { return {x, y}; }
sf::Vector2f Pilka::getVelocity() const { return {vx, vy}; }