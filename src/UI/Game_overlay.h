#ifndef GAME_OVERLAY_H
#define GAME_OVERLAY_H

#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Moving_Objects/Player/Backpack.h"
#include "../objects/Moving_Objects/Player/Toolbar.h"
#include <SFML/Graphics.hpp>
#include <string>

class Game_overlay
{
public:
    Game_overlay();
    ~Game_overlay() = default;

    std::string format_time(float seconds) const;
    void draw(sf::RenderWindow& window, Player const& player, 
              int score, float time) const;

private:
    sf::Font font;
    sf::Texture heart_full;
    sf::Texture heart_empty;
    sf::Texture piggy_bank;
    sf::Texture coin;
    sf::Texture backpack_texture;
    void draw_stats(sf::RenderWindow& window, int score, float time) const;
    void draw_toolbar(sf::RenderWindow& window, Toolbar const& toolbar) const;
    void draw_backpack(sf::RenderWindow& window, Backpack const& backpack) const;
    void draw_lives(sf::RenderWindow& window, int lives, int max_lives) const;
};

#endif