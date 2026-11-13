#include "Pause_state.h"
#include "Game_state.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>

Pause_state::Pause_state(Game_state& paused_game)
    : State{"Pause_state"}, paused_game{paused_game},
      finished{false}, font{}, text{}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error("Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf");
    }

    text.setFont(font);
    text.setString("Paus\nEsc: resume, Q: avsluta");
}

void Pause_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Enter ||
            event.key.code == sf::Keyboard::Escape)
        {
            resume();
        }
        else if (event.key.code == sf::Keyboard::Q)
        {
            quit();
        }
    }
}

// inget händer under paus
void Pause_state::update(float dt)
{}

void Pause_state::draw(sf::RenderWindow& window)
{
    window.draw(text);
}

State* Pause_state::get_next_state()
{
    // Pause_state kommer aldrig att anropa ett nytt state, utan bara popas bort.
    return nullptr;
}

bool Pause_state::is_finished() const
{
    return finished;
}

void Pause_state::resume()
{
    finished = true;
}

void Pause_state::quit()
{
    finished = true;
    paused_game.end_game();
}