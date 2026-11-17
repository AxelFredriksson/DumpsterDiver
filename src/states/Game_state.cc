#include "Game_state.h"
#include "Menu_states/Pause_state.h"
#include "Menu_states/Game_over_state.h"
#include "../core/State.h"
#include "../world/World.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>
#include <cmath>

Game_state::Game_state(std::string const& file_path, int seed)
    : State{"Game_state"}, world{get_file(file_path, seed)}, time_left{300.f}, score{0},
      pause_requested{false}, game_over{false}, font{}, text{}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error("Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf");
    }

    text.setFont(font);
}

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
    world.update(dt);
}

void Game_state::draw(sf::RenderWindow& window)
{
    world.draw(window);
    int seconds_left{static_cast<int>(std::ceil(time_left))};
    text.setString("Score: " + std::to_string(score) + "\nTime: " +  std::to_string(seconds_left));
    window.draw(text);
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

std::string Game_state::get_file(std::string const& file_path, int seed) const
{
    std::string file_name{"map" + std::to_string(seed) + ".txt"};

    return file_path + file_name;
}
