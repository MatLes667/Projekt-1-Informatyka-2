#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"

enum class AppState
{
    Menu,
    Playing,
    Scores,
    Exiting
};

void showGameOverWindow()
{
    constexpr float uiScale = 1.5f; // <-- 1.0f = 500x400, 1.5f = 750x600, 1.8f = 900x720

    const unsigned int winW = static_cast<unsigned int>(500.f * uiScale);
    const unsigned int winH = static_cast<unsigned int>(400.f * uiScale);

    sf::RenderWindow gameOverWindow(
        sf::VideoMode({winW, winH}),
        "Koniec gry",
        sf::Style::Titlebar | sf::Style::Close
    );
    gameOverWindow.setFramerateLimit(60);

    // Wczytanie czcionki (w SFML 3 jest to openFromFile)
    sf::Font font;
    std::optional<sf::Text> titleText;

    if (font.openFromFile("arial.ttf"))
    {
        titleText.emplace(font, "Przegrana!", static_cast<unsigned int>(42.f * uiScale));
        titleText->setFillColor(sf::Color(255, 75, 75));
        titleText->setStyle(sf::Text::Bold);
        const sf::FloatRect titleBounds = titleText->getLocalBounds();
        titleText->setOrigin(titleBounds.position + titleBounds.size / 2.f);
        titleText->setPosition({static_cast<float>(winW) / 2.f, 55.f * uiScale});
    }
    else
    {
        std::cout << "Blad: nie udalo sie wczytac pliku arial.ttf!" << std::endl;
    }

    sf::Texture imgTexture;
    std::optional<sf::Sprite> imgSprite;

    if (imgTexture.loadFromFile("holownia.png"))
    {
        imgTexture.setSmooth(true);
        imgSprite.emplace(imgTexture);

        const sf::Vector2u texSize = imgTexture.getSize();
        if (texSize.x > 0 && texSize.y > 0)
        {
            // Skalowanie "contain": proporcjonalnie dopasowane do powiększonego okna
            const float maxW = 420.f * uiScale;
            const float maxH = 240.f * uiScale;
            const float scaleX = maxW / static_cast<float>(texSize.x);
            const float scaleY = maxH / static_cast<float>(texSize.y);
            const float scale = std::min(scaleX, scaleY);

            imgSprite->setScale({scale, scale});
            imgSprite->setOrigin({
                static_cast<float>(texSize.x) / 2.f,
                static_cast<float>(texSize.y) / 2.f
            });
            imgSprite->setPosition({static_cast<float>(winW) / 2.f, 235.f * uiScale});
        }
    }
    else
    {
        std::cout << "Blad: nie udalo sie wczytac pliku holownia.png!" << std::endl;
    }

    // Pętla zdarzeń i rysowania (zamykanie tylko przyciskiem X)
    while (gameOverWindow.isOpen())
    {
        while (const std::optional event = gameOverWindow.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                gameOverWindow.close();
            }
        }

        gameOverWindow.clear(sf::Color(20, 20, 25));

        if (titleText.has_value())
        {
            gameOverWindow.draw(*titleText);
        }
        if (imgSprite.has_value())
        {
            gameOverWindow.draw(*imgSprite);
        }

        gameOverWindow.display();
    }
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    // Wczytanie tła (bgTexture musi być zadeklarowane przed bgSprite)
    sf::Texture bgTexture;
    std::optional<sf::Sprite> bgSprite;

    if (bgTexture.loadFromFile("skrzypas.png")) // <-- podmień na nazwę swojego pliku
    {
        bgTexture.setSmooth(true);
        bgSprite.emplace(bgTexture);

        const sf::Vector2u texSize = bgTexture.getSize();
        const sf::Vector2u winSize = window.getSize();

        if (texSize.x > 0 && texSize.y > 0)
        {
            // Skalowanie "cover": wypełnia całe okno 800x600 bez zniekształcenia zdjęcia
            const float scaleX = static_cast<float>(winSize.x) / static_cast<float>(texSize.x);
            const float scaleY = static_cast<float>(winSize.y) / static_cast<float>(texSize.y);
            const float scale = std::max(scaleX, scaleY);

            bgSprite->setScale({scale, scale});
            bgSprite->setPosition({
                (static_cast<float>(winSize.x) - static_cast<float>(texSize.x) * scale) / 2.f,
                (static_cast<float>(winSize.y) - static_cast<float>(texSize.y) * scale) / 2.f
            });
        }

        // Lekkie przyciemnienie (alpha 0..255), żeby napisy i piłka były czytelne
        bgSprite->setColor(sf::Color(255, 255, 255, 140));
    }
    else
    {
        std::cout << "Blad: nie udalo sie wczytac pliku skrzypas.png!" << std::endl;
    }

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        // 1. Obsługa zdarzeń
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                switch (currentState)
                {
                case AppState::Menu:
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        int selected = menu.getSelectedItem();
                        if (selected == 0) // Nowa gra
                        {
                            game.resetGame();
                            currentState = AppState::Playing;
                        }
                        else if (selected == 1) // Wczytaj grę
                        {
                            if (game.loadGame("zapis.txt"))
                            {
                                std::cout << "Gra wczytana!" << std::endl;
                                currentState = AppState::Playing;
                            }
                            else
                            {
                                std::cout << "Blad: nie znaleziono pliku zapis.txt!" << std::endl;
                            }
                        }
                        else if (selected == 2) // Ostatnie wyniki
                        {
                            currentState = AppState::Scores;
                        }
                        else if (selected == 3) // Wyjście
                        {
                            currentState = AppState::Exiting;
                        }
                    }
                    break;

                case AppState::Playing:
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        if (game.saveGame("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!" << std::endl;
                        }
                        else
                        {
                            std::cout << "Blad zapisu gry!" << std::endl;
                        }
                    }
                    break;

                case AppState::Scores:
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                    break;

                case AppState::Exiting:
                    break;
                }
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        // 2. Aktualizacja logiki
        if (currentState == AppState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                std::cout << "Koniec gry" << std::endl;
                window.close();
                showGameOverWindow();
                continue;
            }
        }
        else if (currentState == AppState::Exiting)
        {
            window.close();
            continue;
        }

        // 3. Rysowanie
        window.clear();

        if (bgSprite.has_value())
        {
            window.draw(*bgSprite);
        }

        if (currentState == AppState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing)
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}