#include "Game_overlay.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Moving_Objects/Player/Backpack.h"
#include "../objects/Moving_Objects/Player/Toolbar.h"
#include "../objects/Moving_Objects/Player/Tools/Tool.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>

Game_overlay::Game_overlay()
    : font{}, heart_full{}, heart_empty{}, piggy_bank{}, coin{}, backpack_texture{}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error("Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf");
    }
    if (!heart_full.loadFromFile("resources/textures/player/heart_full.png")|| 
        !heart_empty.loadFromFile("resources/textures/player/heart_empty.png"))
    {
        throw std::runtime_error("Kan inte ladda hjärt-texturer");
    }
    if (!piggy_bank.loadFromFile("resources/textures/surface/piggy_bank.png")|| 
        ! coin.loadFromFile("resources/textures/items/coin.png"))
    {
        throw std::runtime_error("Kan inte öppna ikoner för overlay");
    }
    if (!backpack_texture.loadFromFile("resources/textures/items/backpack.png"))
    {
        throw std::runtime_error("Kan inte öppna: resources/textures/items/backpack.png");
    }
}

std::string Game_overlay::format_time(float seconds) const
{
    int total{static_cast<int>(std::ceil(seconds))};

    std::ostringstream oss{};
    oss << total / 60 << ':' << std::setw(2) << std::setfill('0') 
        << std::right << total % 60;
    return oss.str();
}

void Game_overlay::draw(sf::RenderWindow& window, Player const& player, int score, float time) const
{
    sf::Vector2u window_size{window.getSize()};
    window.setView(sf::View{sf::FloatRect{0.f, 0.f, 
        static_cast<float>(window_size.x), static_cast<float>(window_size.y)}});

    draw_stats(window, score, time);
    draw_toolbar(window, player.get_toolbar());
    draw_backpack(window, player.get_backpack());
    draw_lives(window, player.get_lives(), player.get_max_lives());

}

void Game_overlay::draw_stats(sf::RenderWindow& window, int score, float time) const
{
    sf::Text time_text{format_time(time), font, 32};
    sf::Text score_text{std::to_string(score), font, 32};
    sf::Sprite piggy{piggy_bank};
    piggy.setScale(2.f, 2.f);
    piggy.setPosition(16.f, 16.f);

    score_text.setPosition(16.f + 32.f + 16.f, 16.f);  

    sf::FloatRect time_bounds{time_text.getLocalBounds()};
    time_text.setOrigin(time_bounds.left + time_bounds.width, 0);
    time_text.setPosition(std::round(static_cast<float>(window.getSize().x)) - 16.f, 16.f);

    window.draw(score_text);
    window.draw(time_text);
    window.draw(piggy);
}

void Game_overlay::draw_backpack(sf::RenderWindow& window, Backpack const& backpack) const
{
    sf::Sprite backpack_icon{backpack_texture};
    backpack_icon.setScale(2.f, 2.f);
    backpack_icon.setPosition(16.f, 16.f + 32.f + 16.f);
    std::string backpack_string{std::to_string(backpack.get_count()) + "/" + std::to_string(backpack.get_capacity())};
    sf::Text text{backpack_string, font, 32};
    text.setPosition(16.f + 32.f + 16.f, 16.f + 32.f + 16.f);
    window.draw(text);
    window.draw(backpack_icon);
}

void Game_overlay::draw_toolbar(sf::RenderWindow& window, Toolbar const& toolbar) const
{
    int const n{5};
    float const side{80.f}, gap{16.f}, margin{16.f};
    sf::Vector2u window_size{window.getSize()};
    
    float const x0{(static_cast<float>(window_size.x) - (n*side + (n-1)*gap)) / 2};
    float const y{static_cast<float>(window_size.y) - side - margin};

    int const selected{toolbar.get_selected_slot()};

    for (int i{0}; i < n; i++)
    {
        float const x{x0 + i * (side + gap)};

        sf::RectangleShape slot{{side, side}};
        slot.setPosition(x, y);
        slot.setFillColor(sf::Color{0, 0, 0, 180});
        if (i == selected)
        {
            slot.setOutlineColor(sf::Color{255, 255, 0});
            slot.setOutlineThickness(-4.f);
        }
        else
        {
            slot.setOutlineColor(sf::Color{180, 180, 180});
            slot.setOutlineThickness(-2.f);

        }
        window.draw(slot);

        Tool* const tool{toolbar.get_tool(i)};
        if (tool)
        {
            sf::Sprite icon{tool->get_icon()};
            icon.setScale(4.f, 4.f);
            float const icon_size{16.f * 4.f};
            icon.setPosition(x + (side - icon_size) / 2.f,
                             y + (side - icon_size) / 2.f);
            window.draw(icon);

            if (tool->get_count() > 1)
            {
                sf::Text count{std::to_string(tool->get_count()), font, 16};
                sf::FloatRect b{count.getLocalBounds()};
                count.setOrigin(b.left + b.width, b.top + b.height);
                count.setPosition(x + side - 6.f, y + side - 6.f);
                window.draw(count);
            }
        }

        sf::Text number{std::to_string(i+1), font, 16};
        number.setPosition(x + 8.f, y + 8.f);
        window.draw(number);
    }
}

void Game_overlay::draw_lives(sf::RenderWindow& window, int lives, int max_lives) const
{
    float start_x{static_cast<float>(window.getSize().x -50*max_lives)};

    for(int i{0}; i < max_lives; ++i)
    {
        sf::Sprite heart{};
        if(i < lives)
        {
            heart.setTexture(heart_full);
        }
        else{
            heart.setTexture(heart_empty);
        }
        heart.setScale(3.f, 3.f);
        heart.setPosition(start_x + i * 48.f, 64.f);
        window.draw(heart);
    }
}