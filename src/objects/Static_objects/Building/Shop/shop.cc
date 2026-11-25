#include "shop.h"
#include "../../../../core/State.h"
#include "../../../../states/Shop_state.h"
#include "../../../Moving_Objects/Player/Player.h"

#include <vector>

Shop::Shop(sf::Texture const& texture, sf::Vector2f position)
    : Building{texture, position}, items{}
{
    items.push_back({"Upgrade backpack", 50, [](Player& p){ p.upgrade_backpack(5); }});
    items.push_back({"Extra life", 100, [](Player& p){ p.add_life(); }});

    // Upgrade tool
    // Bomb
    // run faster
    // Jump higher
    // Buy weapon
    // Upgrade weapon
}

void Shop::on_collision(Player&)
{}

State* Shop::open_menu(Player& player, State& background)
{
    return new Shop_state{*this, player, background};
}

std::vector<Shop::Item> const& Shop::get_items() const
{
    return items;
}

bool Shop::buy(unsigned int i, Player& player)
{
    Shop::Item const& item{items.at(i)};
    if (!player.spend(item.price))
    {
        return false; // har inte råd
    }
    item.effect(player);
    return true;
}

void Shop::sell(Player& player)
{
    player.sell_backpack();
}
