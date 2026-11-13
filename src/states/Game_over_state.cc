#include "Game_over_state.h"
#include "Game_state.h"
#include "Menu_state.h"

#include <SFML/Graphics.hpp>

Game_over_state::Game_over_state(int final_score)
    : State{"Game_over_state"}, final_score{final_score},
      req_play_again{false}, req_to_menu{false}
{}

void Game_over_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Enter)
        {
            play_again();
        }
        else if (event.key.code == sf::Keyboard::Q)
        {
            to_menu();
        }
    }
}

// inget uppdateras i Menu_state
void Game_over_state::update(float dt)
{}

void Game_over_state::draw(sf::RenderWindow& window)
{}

State* Game_over_state::get_next_state()
{
    if (req_play_again)
    {
        return new Game_state("Test.txt", 1);
    }
    return nullptr;
}

bool Game_over_state::is_finished() const
{
    return (req_play_again || req_to_menu);
}

void Game_over_state::play_again()
{
    req_play_again = true;
    req_to_menu = false;
}

void Game_over_state::to_menu()
{
    req_to_menu = true;
    req_play_again = false;
}