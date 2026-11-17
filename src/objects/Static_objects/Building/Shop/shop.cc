#include <iostream>
#include "shop.h"
#include "../../../../core/State.h"

void Shop::on_collision(Player&)
{

}

std::unique_ptr<State> Shop::open_menu(Player&)
{
    return nullptr;
}

void Shop::sell(Player&)
{

}

void Shop::buy_upgrade(Player&)
{

}
