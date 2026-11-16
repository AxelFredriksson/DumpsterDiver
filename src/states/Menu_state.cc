#include "Menu_state.h"
#include "Game_state.h"
#include <SFML/Graphics.hpp>
#include <string>

Menu_state::Menu_state()
    : State{"Menu_state"}, seed{1}, game_requested{false},
      font{}, text{}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error{"Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf"};
    }

    text.setFont(font);
    text.setString("Press <Enter> to start!");
}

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
{
    window.draw(text);
}

State* Menu_state::get_next_state()
{
    if (game_requested)
    {
        game_requested = false;
        return new Game_state{"resources/data/maps/", seed};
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