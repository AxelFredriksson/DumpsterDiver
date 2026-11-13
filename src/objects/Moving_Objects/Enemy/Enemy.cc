#include "Game_Objects/Moving_Objects/Enemy/Enemy.h"

Enemy::Enemy(sf::Texture const& texture, float x, float y)
    : Moving_Object {texture, {x, y}, 0, 0}, health {health}
    {
        sprite.setOrigin(8.f, 8.f);
        sprite.setScale(1.f, 1.f);
    }

void take_damage(int damage)
{
    health - damage;
}