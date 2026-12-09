#include "shop.h"
#include "../../../../core/State.h"
#include "../../../../states/Shop_state.h"
#include "../../../Moving_Objects/Player/Player.h"

#include <vector>

Shop::Shop(sf::Texture const& texture, sf::Vector2f position, float coffee_duration, float beer_duration,
           Shop_Textures const& icons)
    : Building{texture, position}, items{}
{
    sf::Texture const& coffee_icon{icons.coffee};
    sf::Texture const& beer_icon{icons.beer};
    sf::Texture const& bomb_icon{icons.bomb};

    items.push_back({"Upgrade backpack", 50, [](Player& player){ player.upgrade_backpack(5); return true; }});
    items.push_back({"Upgrade tool", 50, [](Player& player){ return player.upgrade_tool();}});
    items.push_back({"Bomb", 30, [&bomb_icon](Player& player){ return player.add_tool(new Bomb_tool{bomb_icon, 1}); }});
    items.push_back({"Extra life", 100, [](Player& player){ return player.add_life(); }});
    items.push_back({"Coffee", 15, [&coffee_icon, coffee_duration](Player& player){ return player.add_tool(new Coffee_tool{coffee_icon, 1, coffee_duration}); }});
    items.push_back({"Beer", 15, [&beer_icon, beer_duration](Player& player){ return player.add_tool(new Beer_tool{beer_icon, 1, beer_duration}); }});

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
