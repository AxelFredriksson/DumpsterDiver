#include "Game_state.h"
#include "../core/State.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>

Game_state::Game_state(std::string const& file_name, int seed)
    : State{"Game_state"}, time_left{300.f}
{}

void Game_state::handle(sf::Event const& event)
{}

void Game_state::update(float dt)
{}

void Game_state::draw(sf::RenderWindow& window)
{}

State* Game_state::get_next_state()
{}

bool Game_state::is_finished() const
{}

bool Game_state::is_time_up() const
{
    return time_left <= 0;
}

void Game_state::end_game()
{
    time_left = 0;
}

