#include "Casino_state.h"
#include "../core/State.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Building/Casino/casino.h"

Casino_state::Casino_state(Casino& c, Player& p, State& b)
    : Menu_state{"Casino_state"}, casino{c}, player{p}, background{b}
{
    add("Bet 10", [this]() { casino.play(player, 10); return nullptr; });
    add("Exit", [this]() { finished=true; return nullptr; });
}

void Casino_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        finished = true;
    }
    else
    {
        Menu_state::handle(event);
    }
}

void Casino_state::draw(sf::RenderWindow& window)
{
    draw_over(window, background);
}