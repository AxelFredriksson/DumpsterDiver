#include "Overlay.h"
#include "src/objects/Moving_Objects/Player/Player.h"
#include "src/objects/Moving_Objects/Player/Backpack.h"
#include "src/objects/Moving_Objects/Player/Toolbar.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>

Overlay::Overlay()
    : font{}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error("Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf");
    }
}

std::string Overlay::format_time(float seconds) const
{
    int total{static_cast<int>(std::ceil(seconds))};

    std::ostringstream oss{};
    oss << total / 60 << ':' << std::setw(2) << std::setfill('0') 
        << std::right << total % 60;
    return oss.str();
}

void Overlay::draw(sf::RenderWindow& window, Player const& player, int score, float time) const
{
    sf::Vector2u window_size{window.getSize()};
    window.setView(sf::View{sf::FloatRect{0.f, 0.f, 
        static_cast<float>(window_size.x), static_cast<float>(window_size.y)}});

    draw_stats(window, score, time);
    // draw_toolbar(window, player.get_toolbar());
    // draw_backpack(window, player.get_backpack());
}

void Overlay::draw_stats(sf::RenderWindow& window, int score, float time) const
{
    sf::Text time_text{format_time(time), font, 32};
    sf::Text score_text{"Score: " + std::to_string(score), font, 32};

    score_text.setPosition(16.f, 16.f);  

    sf::FloatRect time_bounds{time_text.getLocalBounds()};
    time_text.setOrigin(time_bounds.left + time_bounds.width, 0);
    time_text.setPosition(std::round(static_cast<float>(window.getSize().x)) - 16.f, 16.f);

    window.draw(score_text);
    window.draw(time_text);
}

void Overlay::draw_backpack(sf::RenderWindow& window, Backpack const& backpack) const
{}

void Overlay::draw_toolbar(sf::RenderWindow& window, Toolbar const& toolbar) const
{}

