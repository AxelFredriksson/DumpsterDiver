#include "Menu_state.h"
#include "Game_state.h"
#include <SFML/Graphics.hpp>
#include <string>

Menu_state::Menu_state()
    : State{"Menu_state"}, seed{0}, game_requested{false}
{}

void Menu_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Enter)
        {
            start_game();
        }
    }
}

// inget uppdateras i Menu_state
void Menu_state::update(float dt)
{}

void Menu_state::draw(sf::RenderWindow& window)
{}

State* Menu_state::get_next_state()
{
    if (game_requested)
    {
        return new Game_state{"test.txt", seed};
    }
    return nullptr;
}

bool Menu_state::is_finished() const
{
    return false;
}

void Menu_state::start_game()
{
    game_requested = true;
}