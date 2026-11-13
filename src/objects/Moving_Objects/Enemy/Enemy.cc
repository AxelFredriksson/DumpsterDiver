#include "Enemy.h"
#include <iostream>

Enemy::Enemy(sf::Texture const& texture, float x, float y, int health, int enemy_damage)
    : Moving_Object {texture, {x, y}, {50.f, 0}, {0, 0}, false},
      health {health}, enemy_damage {enemy_damage}
    {
        sprite.setOrigin(8.f, 8.f);
        sprite.setScale(0.05f, 0.05f);
    }

void take_damage(int damage)
{
    //health - damage;
}

void Enemy::update(float dt)
{

    if(sprite.getPosition().x <= 20.f)
    {
        velocity.x = -velocity.x;
        sprite.setScale(0.05f, 0.05f);
    }

    if(sprite.getPosition().x >= 300.f)
    {
        velocity.x = -velocity.x;
        sprite.setScale(-0.05f, 0.05f);
    }
    
    move(dt);
}