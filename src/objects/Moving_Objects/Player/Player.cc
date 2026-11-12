#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>

Player::Player(sf::Texture const& texture, float x, float y)
    : Moving_Object{texture, {x, y}, {0.f, 0.f}, {0.f, 0.f}, true},
        lives{3}, buff_time{0.f}
{
    sprite.setOrigin(8.f, 8.f);
    sprite.setScale(1.f, 1.f);
}

void Player::read_input()
{
    direction = {0.f, 0.f};
    velocity.x = 0.f;

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        direction.x = -1.f;
        velocity.x = -150.f;
        sprite.setScale(-1.f, 1.f);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        direction.x = 1.f;
        velocity.x = 150.f;
        sprite.setScale(1.f, 1.f);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
        direction.y = -1.f;
        velocity.y = -75.f;
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
        direction.y = 1.f;
    }

}
void Player::update(float dt)
{
    read_input();
    move(dt);
}