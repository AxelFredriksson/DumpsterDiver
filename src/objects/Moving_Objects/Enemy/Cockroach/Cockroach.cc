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
    /*if(sprite.getPosition().x == 160.f)
    {
        velocity.x = cockroach_velocity;
        sprite.setScale(0.05f, 0.05f);
    }
    if(sprite.getPosition().x <= 20.f)
    {
        velocity.x = cockroach_velocity;
        sprite.setScale(0.05f, 0.05f);
    }

    if(sprite.getPosition().x >= 300.f)
    {
        velocity.x = -cockroach_velocity;
        sprite.setScale(-0.05f, 0.05f);
    }*/
    
    move_and_collide(dt);
}