#include "Bottle.h"

Bottle::Bottle(sf::Texture const& texture, sf::Vector2f position,
                Bottle_Stats const& stats)
    : Moving_Object {texture, position, stats},
        damage {stats.damage}
{
    uses_gravity = true;
    sprite.setOrigin(8.f, 8.f);
}

void Bottle::update(float dt)
{
    if (velocity.y > 50.f)
    {
        velocity.y = 50.f;
    }

    move(dt);
}

int Bottle::get_damage() const
{
    return damage;
}