#include "shop.h"
#include "../../../../core/State.h"
#include "../../../../states/Shop_state.h"
#include "../../../Moving_Objects/Player/Player.h"

#include <vector>

Shop::Shop(sf::Texture const& texture, sf::Vector2f position, Shop_Stats const& stats,
            float coffee_duration, float beer_duration, Shop_Textures const& icons)
    : Building{texture, position}, items{}
{
    sf::Texture const& coffee_icon{icons.coffee};
    sf::Texture const& beer_icon{icons.beer};
    sf::Texture const& bomb_icon{icons.bomb};
    int const slots{stats.backpack_slots};
    float const extra_time{stats.time_amount};

    items.push_back({"Upgrade backpack", stats.backpack_price,
         [slots](Player& player){ player.upgrade_backpack(slots); return true; }, 2.f});
    items.push_back({"Upgrade tool", stats.tool_price,
         [](Player& player){ return player.upgrade_tool();}, 2.f});
    items.push_back({"Bomb", stats.bomb_price,
         [&bomb_icon](Player& player){ return player.add_tool(new Bomb_tool{bomb_icon, 1}); }});
    items.push_back({"Extra life", stats.life_price,
         [](Player& player){ return player.add_life(); }});
    items.push_back({"Extra time", stats.time_price,
    [extra_time](Player& player){return player.add_time(extra_time);}, 2.f});
    items.push_back({"Coffee", stats.coffee_price,
         [&coffee_icon, coffee_duration](Player& player){ return player.add_tool(new Coffee_tool{coffee_icon, 1, coffee_duration}); }});
    items.push_back({"Beer", stats.beer_price,
         [&beer_icon, beer_duration](Player& player){ return player.add_tool(new Beer_tool{beer_icon, 1, beer_duration}); }});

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
    Shop::Item& item{items.at(i)};
    if (player.get_money() < item.price)
    {
        return false; // har inte råd
    }
    if (!item.effect(player))
    {
        return false;
    }
    player.spend(item.price);
    item.price = static_cast<int>(item.price * item.price_increase);
    return true;
}

void Shop::sell(Player& player)
{
    player.sell_backpack();
}

int Shop::get_price(int i) const
{
    return items.at(i).price;
}