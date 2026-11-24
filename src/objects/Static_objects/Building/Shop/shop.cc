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

}

void Shop::upgrade_backpack(Player& player)
{

}
