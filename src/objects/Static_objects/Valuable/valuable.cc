#include "valuable.h"

Valuable::Valuable(sf::Texture const& texture, sf::Vector2f position, Valuable_Type type, Valuable_Stats const& stats)
    : Static_Object{texture, position}, type{type},
    value{stats.value}
{}



void Valuable::on_collision(Player&)
{
    //fyndet ska läggas i spelarens ryggsäck när Backpack::add() finns
}

int Valuable::get_value() const
{
    return value;
}

Valuable_Type Valuable::get_type() const
{
    return type;
}
