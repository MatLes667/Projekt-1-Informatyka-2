#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game
{
public:
    static constexpr float SZEROKOSC = 800.f;
    static constexpr float WYSOKOSC = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float PRZERWA = 2.f;
    static constexpr float OFFSET_Y = 50.f;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    void resetGame();
    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);
    bool isGameOver() const;

private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;
    int m_licznikKlatek = 0;
};