#include "Enemy.h"
#include <iostream>

Enemy::Enemy(sf::Texture const& texture, sf::Vector2f position, Enemy_Stats const& stats)
    : Moving_Object {texture, position, stats},
      enemy_damage{stats.enemy_damage}, enemy_health{stats.enemy_health}
    {}

void Enemy::take_damage(int damage)
{
    enemy_health -= damage;
}
