#include "powerup.h"
#include "../../Moving_Objects/Player/Player.h"

Powerup::Powerup(sf::Texture const& texture, sf::Vector2f position, Powerup_Stats const& stats)
    : Static_Object{texture, position}, duration{stats.duration}, picked_up{false}
{}

float Powerup::get_duration() const
{
    return duration;
}

void Powerup::on_collision(Player& player)
{
    if (!picked_up)
    {
        activate(player);
        picked_up = true;
    }
}

bool Powerup::is_picked_up() const
{
    return picked_up;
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