#include <iostream>
#include "casino.h"
#include "../../../../core/State.h"

void Casino::on_collision(Player&)
{

}

std::unique_ptr<State> Casino::open_menu(Player&)
{
    return nullptr;
}

void Casino::bet(Player&)
{

}

bool Casino::roll()
{
    std::bernoulli_distribution distribution{win_chance};
    return distribution(generator);
}