#include "Game_state.h"
#include "Pause_state.h"
#include "Game_over_state.h"
#include "../core/State.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>

Game_state::Game_state(std::string const& file_name, int seed)
    : State{"Game_state"}, time_left{300.f}, score{0},
      pause_requested{false}, game_over{false}
{}

void Game_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed
        && event.key.code == sf::Keyboard::Escape)
    {
        pause_requested = true;
    }
}

void Game_state::update(float dt)
{
    time_left -= dt;

    if (time_left <= 0)
    {
        time_left = 0;
        end_game();
    }
    // world.update();
}

void Game_state::draw(sf::RenderWindow& window)
{
    // world.draw();
}

State* Game_state::get_next_state()
{
    if (pause_requested) 
    {
        pause_requested = false;
        return new Pause_state(*this);
    }
    else if (game_over)
    {
        return new Game_over_state(score);
    }
    return nullptr;
}

bool Game_state::is_finished() const
{
    return game_over;
}

void Game_state::end_game()
{
    game_over = true;
}

