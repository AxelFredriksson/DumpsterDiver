#include <iostream>
#include "casino.h"
#include "../../../../core/State.h"


Casino::Casino(sf::Texture const& texture, sf::Vector2f position, float win_chance, unsigned int seed)
    : Building{texture, position}, win_chance{win_chance}, generator{seed}
{}


void Casino::on_collision(Player&)
{

}

std::unique_ptr<State> Casino::open_menu(Player&)
{
    return nullptr;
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