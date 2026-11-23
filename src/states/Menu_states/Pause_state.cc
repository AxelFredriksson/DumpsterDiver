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
    draw_over(window, paused_game);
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