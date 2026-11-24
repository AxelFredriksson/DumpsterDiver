#include "shop.h"
#include "../../../../core/State.h"
#include "../../../../states/Shop_state.h"
#include "../../../Moving_Objects/Player/Player.h"

void Shop::on_collision(Player& player)
{

}

State* Shop::open_menu(Player& player, State& background)
{
    return new Shop_state{*this, player, background};
}

void Shop::sell(Player& player)
{
    player.sell_backpack();
}

void Shop::upgrade_backpack(Player& player)
{
    int price{50};
    int extra_slots{5};

    if (player.spend(price))
    {
        player.upgrade_backpack(extra_slots);
    }
}
