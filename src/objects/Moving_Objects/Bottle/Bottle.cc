#include "Bottle.h"

Bottle::Bottle(sf::Texture const& texture, sf::Vector2f position,
                Bottle_Stats const& stats)
    : Moving_Object {texture, position, stats},
        damage {stats.damage}, lifetime {stats.lifetime}
{
    uses_gravity = true;
    sprite.setOrigin(8.f, 8.f);
}

void Bottle::update(float dt)
{
    move(dt);
    lifetime -= dt;
}

int Bottle::get_damage() const
{
    return damage;
}

bool Bottle::is_expired() const
{
    return lifetime <= 0.f;
}