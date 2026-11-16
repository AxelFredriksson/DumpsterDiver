#include "Game_over_state.h"
#include "Game_state.h"
#include "Menu_state.h"

#include <SFML/Graphics.hpp>

Game_over_state::Game_over_state(int final_score)
    : State{"Game_over_state"}, final_score{final_score},
      req_play_again{false}, req_to_menu{false}, font{}, text{}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error("Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf");
    }

    text.setFont(font);
    text.setString("Game over\nEnter: spela igen, Q: avsluta");
}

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
{
    window.draw(text);
}

State* Game_over_state::get_next_state()
{
    if (req_play_again)
    {
        return new Game_state("resources/data/maps/", 1);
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