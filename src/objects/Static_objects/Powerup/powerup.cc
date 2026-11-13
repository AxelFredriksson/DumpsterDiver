#include "powerup.h"

Powerup::Powerup(float duration)
    : duration{duration}
{}

float Powerup::get_duration() const
{
    return duration;
}

void Powerup::on_collision(Player& player)
{
    activate(player);
}

Coffee::Coffee()
    : Powerup{15.0f}
{}

void Coffee::activate(Player& player)
{
    //ska göra att spelaren rör sig 30% snabbare
}

Cheese::Cheese()
    : Powerup{0.0f}
{}

void Cheese::activate(Player& player)
{
    //ska göra att spelaren får tillbaka 1 liv, men aldrig blir än högsta antal
}

Beer::Beer()
    : Powerup{15.0f}
{}

void Beer::activate(Player& player)
{
    //spelaren hugger 50% snabbare
}