#include "Cockroach.h"

Cockroach::Cockroach(sf::Texture const& texture, sf::Vector2f position, Cockroach_Stats const& stats )
    : Enemy {texture, position, stats}, cockroach_velocity {stats.cockroach_velocity}
    {
        sprite.setOrigin(8.f, 8.f);
        sprite.setScale(1.f, 1.f);
        uses_gravity = true;
    }


void Cockroach::update(float dt)
{
    
    if (velocity.x == 0)
    {
        direction.x = -direction.x;
    }

    velocity.x = direction.x * cockroach_velocity;
    sprite.setScale({direction.x, 1.f});
}