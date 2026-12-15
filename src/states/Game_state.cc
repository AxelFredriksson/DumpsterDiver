#include "Game_state.h"
#include "Menu_states/Pause_state.h"
#include "Menu_states/Game_over_state.h"
#include "../UI/Game_overlay.h"
#include "../core/State.h"
#include "../world/World.h"
#include "../data/Game_Stats.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>
#include <cmath>
#include <chrono>
#include <random>

Game_state::Game_state(std::string const& file_path, int seed)
    : State{"Game_state"}, world{get_file(file_path, seed), game_stats()}, game_overlay{},
      time_left{game_stats().game.round_time}, pause_requested{false}, interact_requested{false},
      game_over{false}, finished{false}
{}

void Game_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            pause_requested = true;
        }
        else if (event.key.code == sf::Keyboard::E)
        {
            interact_requested = true;
        }
    }
}

void Game_state::update(float dt)
{
    update_in_background(dt);
    world.update(dt);
}

void Game_state::draw(sf::RenderWindow& window)
{
    world.draw(window);
    game_overlay.draw(window, world.get_player(), world.get_player().get_money(), time_left);
}

State* Game_state::get_next_state()
{
    if (game_over)
    {
        return new Game_over_state(world.get_player().get_total_earned(), *this);
    }
    if (pause_requested) 
    {
        pause_requested = false;
        return new Pause_state(*this);
    }
    if (interact_requested)
    {
        interact_requested = false;
        if (Building* building{world.building_at_player()})
        {
            return building->open_menu(world.get_player(), *this);
        }
    }
    return nullptr;
}

bool Game_state::is_finished() const
{
    return finished;
}

bool Game_state::update_in_background(float dt) 
{
    time_left += world.get_player().take_bonus_time();
    time_left -= dt;

    if (time_left <= 0)
    {
        time_left = 0;
        game_over = true;
        return false;
    }
    return true;
}

int Game_state::get_map() {
    int seed{game_stats().game.seed};

    if (seed < 1) {
        static std::mt19937 rng{static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count())};
        std::uniform_int_distribution<int> pick{1, map_count};
        return pick(rng);
    }
    return seed % map_count + 1;
}

void Game_state::quit()
{
    finished = true;
}

std::string Game_state::get_file(std::string const& file_path, int seed) const
{
    std::string file_name{"map" + std::to_string(seed) + ".txt"};

    return file_path + file_name;
}
