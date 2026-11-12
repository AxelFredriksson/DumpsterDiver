#include "Pause_state.h"
#include <SFML/Graphics.hpp>
#include <string>

Pause_state::Pause_state()
    : State{"Pause_state"}
{}

void Pause_state::handle(sf::Event const& event)
{}

void Pause_state::update(float dt)
{}

void Pause_state::draw(sf::RenderWindow& window)
{}

State* Pause_state::get_next_state()
{}

bool Pause_state::is_finished() const
{}

void Pause_state::resume()
{}

void Pause_state::quit()
{}