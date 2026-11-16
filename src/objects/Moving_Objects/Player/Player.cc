#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <stdexcept>

Player::Player(sf::Texture const& texture, sf::Vector2f position, Player_Stats const& stats)
        : Moving_Object{texture, position, stats},
            walk_speed{stats.walk_speed}, climb_speed{stats.climb_speed},
            lives{stats.lives}, buff_time{stats.buff_time}, backpack{}, toolbar{}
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
        velocity.x = -walk_speed;
        sprite.setScale(-1.f, 1.f);
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        direction.x = 1.f;
        velocity.x = walk_speed;
        sprite.setScale(1.f, 1.f);
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
        direction.y = -1.f;
        climbing = true;
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
        direction.y = 1.f;
        climbing = false;
    }

    if(climbing)
    {
        uses_gravity = false;
        
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            velocity.y = -climb_speed;
        }
        else
        {
            velocity.y = 0.f;
        }
        
    }
    else
    {
        uses_gravity = true;
    }
}


void Player::update(float dt)
{
    read_input();
    move(dt);
}


void Player::take_damage(int damage)
{
    lives -= damage;
    if(lives == 0)
    {
        // kalla på function att man dör och tappar innehållet i backpack
    }
}


void Player::get_lives()
{
    if(lives == 3)
    {
        throw std::logic_error("Har redan fullt liv!");
    }
    else
    {
        lives += 1;
    }
}