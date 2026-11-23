#include "Game_over_state.h"
#include "../Game_state.h"
#include "Main_menu_state.h"
#include <SFML/Graphics.hpp>

Game_over_state::Game_over_state(int final_score, Game_state& ended_game)
    : Menu_state{"Game_over_state"}, final_score{final_score}, ended_game{ended_game}
{
    add("Play again", [this]() {quit_game(); return new Game_state{"resources/data/maps/", 1};});
    add("Quit", [this]() {quit_game(); return nullptr;});
}

void Game_over_state::draw(sf::RenderWindow& window)
{
    sf::Vector2u window_size{window.getSize()};
    sf::RectangleShape background{{static_cast<float>(window_size.x), static_cast<float>(window_size.y)}};
    background.setFillColor(sf::Color{0, 0, 0, 180});
    ended_game.draw(window);
    window.draw(background);
    
    Menu_state::draw(window);
}

void Game_over_state::quit_game()
{
    finished = true;
    ended_game.quit();
}