#include "powerup.h"

Powerup::Powerup(sf::Texture const& texture, sf::Vector2f position, float duration)
    : Static_Object{texture, position}, duration{duration}
{}

float Powerup::get_duration() const
{
    return duration;
}

void Powerup::on_collision(Player& player)
{
    activate(player);
}

Coffee::Coffee(sf::Texture const& texture, sf::Vector2f position)
    : Powerup{texture, position, 15.0f}
{}

void Coffee::activate(Player&)
{
    //ska göra att spelaren rör sig 30% snabbare
}

Cheese::Cheese(sf::Texture const& texture, sf::Vector2f position)
    : Powerup{texture, position, 0.0f}
{}

void Cheese::activate(Player&)
{
    //ska göra att spelaren får tillbaka 1 liv, men aldrig blir än högsta antal
}

Beer::Beer(sf::Texture const& texture, sf::Vector2f position)
    : Powerup{texture, position, 15.0f}
{}

void Beer::activate(Player&)
{
    //spelaren hugger 50% snabbare
}