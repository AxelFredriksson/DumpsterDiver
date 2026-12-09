#include "Enemy.h"
#include <iostream>
#include "../Player/Player.h"

Enemy::Enemy(sf::Texture const& texture, sf::Vector2f position, Enemy_Stats const& stats)
    : Moving_Object {texture, position, stats},
      enemy_damage{stats.enemy_damage}, enemy_health{stats.enemy_health}
    {}

void Enemy::take_damage(int damage)
{
    enemy_health -= damage;
}

bool Enemy::is_dead()
{
    return enemy_health <= 0;
}

void Enemy::on_collision(Player& player)
{
    player.hit(enemy_damage);
}