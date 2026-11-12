#include "Menu_state.h"
#include <SFML/Graphics.hpp>
#include <string>

Menu_state::Menu_state()
    : State{"Menu_state"}, seed{0}
{}

void Menu_state::handle(sf::Event const& event)
{}

void Menu_state::update(float dt)
{}

void Menu_state::draw(sf::RenderWindow& window)
{}

State* Menu_state::get_next_state()
{}

bool Menu_state::is_finished() const
{}

void Menu_state::start_game()
{}