#include <iostream>
#include "casino.h"
#include "../../../../core/State.h"
#include "../../../../states/Casino_state.h"


Casino::Casino(sf::Texture const& texture, sf::Vector2f position, float win_chance, unsigned int seed)
    : Building{texture, position}, win_chance{win_chance}, generator{seed}
{}


void Casino::on_collision(Player&)
{

}

State* Casino::open_menu(Player& player, State& background)
{
    return new Casino_state{*this, player, background};
}

int Casino::bet(int amount)
{
    int result{0};

    if(amount > 0 && roll())
    {
        result = amount * 2;
    }

    return result;

}

bool Casino::roll()
{
    std::bernoulli_distribution distribution{win_chance};
    return distribution(generator);
}