#include "powerup.h"
#include "../../Moving_Objects/Player/Player.h"

Powerup::Powerup(sf::Texture const& texture, sf::Vector2f position, Powerup_Stats const& stats)
    : Static_Object{texture, position}, duration{stats.duration}
{}

float Powerup::get_duration() const
{
    return duration;
}

void Powerup::on_collision(Player& player)
{
    activate(player);
}

void Coffee::activate(Player&)
{
    //ska göra att spelaren rör sig 30% snabbare
}

void Cheese::activate(Player& player)
{
    player.add_life();
}


void Beer::activate(Player&)
{
    //spelaren hugger 50% snabbare
}