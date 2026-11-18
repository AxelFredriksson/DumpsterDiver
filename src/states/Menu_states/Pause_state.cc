#include "Pause_state.h"
#include "../Game_state.h"

Pause_state::Pause_state(Game_state& paused_game)
    : Menu_state{"Pause_state"}, paused_game{paused_game}
{
    add("Resume", [this]() {resume(); return nullptr;});
    add("Quit", [this]() {quit(); return nullptr;});
}

void Pause_state::draw(sf::RenderWindow& window)
{
    sf::Vector2u window_size{window.getSize()};
    sf::RectangleShape background{{static_cast<float>(window_size.x), static_cast<float>(window_size.y)}};
    background.setFillColor(sf::Color{0, 0, 0, 180});
    paused_game.draw(window);
    window.draw(background);

    Menu_state::draw(window);
}

void Pause_state::resume()
{
    finished = true;
}

void Pause_state::quit()
{
    finished = true;
    paused_game.quit();
}