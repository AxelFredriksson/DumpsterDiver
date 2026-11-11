#include "Game_Objects/Moving_Objects/Player/Player.h"

Player::Player(sf::Texture const& texture, float x, float y)
    : Moving_Object{texture, {x, y}, 150.f, {0.f, 0.f}},
        lives{3}, invincible_time{0.f}
{
    sprite.setOrigin(8.f, 8.f);
    sprite.setOrigin(4.f, 4.f);
}

void Player::update(float)
{}