#include "valuable.h"
#include "../../Moving_Objects/Player/Player.h" 

Valuable::Valuable(sf::Texture const& texture, sf::Vector2f position, Valuable_Type type, Valuable_Stats const& stats)
    : Static_Object{texture, position}, type{type},
    value{stats.value}, picked_up{false}
{}



void Valuable::on_collision(Player& player)
{
    if(!picked_up && player.pick_up(value))
    {
        picked_up = true;
    }
}

int Valuable::get_value() const
{
    return value;
}

Valuable_Type Valuable::get_type() const
{
    return type;
}

bool Valuable::is_picked_up() const
{
    return picked_up;
}
