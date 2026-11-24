#include "valuable.h"

Valuable::Valuable(sf::Texture const& texture, sf::Vector2f position, Valuable_Type type)
    : Static_Object{texture, position}, type{type},
    value{value_for(type)}
{}

int Valuable::value_for(Valuable_Type type)
{
    switch (type)
    {
    case Valuable_Type::Cap: return 1;
    case Valuable_Type::Can: return 2;
    case Valuable_Type::Coin: return 5;
    case Valuable_Type::Watch: return 20;
    case Valuable_Type::Diamond: return 50;
    }
    return 0;
}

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
