#include "shop.h"
#include "../../../../core/State.h"
#include "../../../../states/Shop_state.h"
#include "../../../Moving_Objects/Player/Player.h"

#include <vector>

Shop::Shop(sf::Texture const& texture, sf::Vector2f position, float coffee_duration, float beer_duration)
    : Building{texture, position}, items{}
{
    items.push_back({"Upgrade backpack", 50, [](Player& player){ player.upgrade_backpack(5); return true; }});
    items.push_back({"Extra life", 100, [](Player& player){ return player.add_life(); }});
    items.push_back({"Coffee", 15, [coffee_duration](Player& player){ player.boost_speed(coffee_duration); return true; }});
    items.push_back({"Beer", 15, [beer_duration](Player& player){ player.boost_dig(beer_duration); return true;}});
    items.push_back({"Upgrade tool", 50, [](Player& player){ return player.upgrade_tool();}});
    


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
    if (player.get_money() < item.price)
    {
        return false; // har inte råd
    }
    if (!item.effect(player))
    {
        return false;
    }
    player.spend(item.price);
    return true;
}

void Shop::sell(Player& player)
{
    player.sell_backpack();
}
