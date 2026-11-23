#include "Shop_state.h"
#include "src/core/State.h"
#include "src/objects/Moving_Objects/Player/Player.h"
#include "src/objects/Static_objects/Building/Shop/shop.h"

Shop_state::Shop_state(Shop& s, Player& p, State& b)
    : Menu_state{"Shop_state"}, shop{s}, player{p}, background{b}
{
    add("Sell", [this]() { shop.sell(player); return nullptr; });
    add("Upgrade backpack", [this]() { shop.upgrade_backpack(player); return nullptr; });
    add("Exit", [this]() { finished=true; return nullptr; });
}

void Shop_state::handle(sf::Event const& event)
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

void Shop_state::draw(sf::RenderWindow& window)
{
    draw_over(window, background);
}