#include "Game.h"
#include "GameState.h"
#include <iostream>

Game::Game()
    : m_paletka(SZEROKOSC / 2.f, 550.f, 100.f, 20.f, 7.f)
    , m_pilka(SZEROKOSC / 2.f, WYSOKOSC / 2.f, 250.f, -250.f, 8.f)
{
    resetGame();
}

void Game::resetGame()
{
    m_paletka.setPosition(SZEROKOSC / 2.f, 550.f);
    m_pilka.reset({SZEROKOSC / 2.f, WYSOKOSC / 2.f}, {250.f, -250.f});
    m_gameOver = false;
    m_licznikKlatek = 0;

    m_bloki.clear();
    m_bloki.reserve(ILOSC_WIERSZY * ILOSC_KOLUMN);

    for (int y = 0; y < ILOSC_WIERSZY; ++y)
    {
        // Wiersze 0-1: 3 HP (niebieskie), 2-3: 2 HP (żółte), 4-6: 1 HP (czerwone)
        int L = (y <= 1) ? 3 : ((y <= 3) ? 2 : 1);

        for (int x = 0; x < ILOSC_KOLUMN; ++x)
        {
            float posX = x * (ROZMIAR_BLOKU_X + PRZERWA);
            float posY = OFFSET_Y + y * (ROZMIAR_BLOKU_Y + PRZERWA);
            m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }
}

bool Game::saveGame(const std::string& filename) const
{
    GameState state;
    state.capture(m_paletka, m_pilka, m_bloki);
    return state.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename)
{
    GameState state;
    if (!state.loadFromFile(filename))
    {
        return false;
    }

    state.apply(m_paletka, m_pilka, m_bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y});
    m_gameOver = false;
    m_licznikKlatek = 0;
    return true;
}

bool Game::isGameOver() const
{
    return m_gameOver;
}

void Game::update(sf::Time dt)
{
    if (m_gameOver)
    {
        return;
    }

    // Sterowanie paletką (poza klasą Paletka)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(SZEROKOSC);

    m_pilka.move(dt);

    if (m_pilka.collideWalls(SZEROKOSC, WYSOKOSC))
    {
        m_gameOver = true;
        return;
    }

    m_pilka.collidePaddle(m_paletka);

    for (auto it = m_bloki.begin(); it != m_bloki.end(); )
    {
        if (m_pilka.collideStone(*it))
        {
            if (it->isDestroyed())
            {
                it = m_bloki.erase(it);
            }
            break; // Jedna kolizja z blokiem na klatkę zapobiega podwójnemu odwróceniu prędkości
        }
        ++it;
    }

    // Okresowe logi debugujące w konsoli (co ~1 s przy 60 FPS)
    if (++m_licznikKlatek >= 60)
    {
        m_licznikKlatek = 0;
        std::cout << "Pilka: x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }
}

void Game::render(sf::RenderTarget& target)
{
    m_paletka.draw(target);
    m_pilka.draw(target);

    for (const auto& blok : m_bloki)
    {
        blok.draw(target);
    }
}