#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L)
    , m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);
    this->setOutlineColor(sf::Color::Black);
    aktualizujKolor();

    if (m_punktyZycia <= 0)
    {
        m_jestZniszczony = true;
    }
}

void Stone::trafienie()
{
    if (m_jestZniszczony)
    {
        return;
    }

    --m_punktyZycia;
    aktualizujKolor();

    if (m_punktyZycia <= 0)
    {
        m_jestZniszczony = true;
    }
}

void Stone::aktualizujKolor()
{
    if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size()))
    {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
    else if (m_punktyZycia >= static_cast<int>(m_colorLUT.size()))
    {
        this->setFillColor(m_colorLUT.back());
    }
    else
    {
        this->setFillColor(m_colorLUT[0]);
    }
}

bool Stone::isDestroyed() const
{
    return m_jestZniszczony;
}

int Stone::getHP() const
{
    return m_punktyZycia;
}

void Stone::draw(sf::RenderTarget& target) const
{
    if (!m_jestZniszczony)
    {
        target.draw(*this);
    }
}