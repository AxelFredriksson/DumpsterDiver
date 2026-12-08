#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <stdexcept>

Player::Player(sf::Texture const& texture, sf::Vector2f position, Player_Stats const& stats)
        : Moving_Object{texture, position, stats},
            walk_speed{stats.walk_speed}, climb_speed{stats.climb_speed}, jump_speed{stats.jump_speed},
            lives{stats.lives}, buff_time{stats.buff_time}, money{0}, invincible_time{stats.invincible_time},
            climb_time{stats.climb_time}, dig_time{stats.dig_time}, dig_damage{stats.dig_damage},
            backpack{stats.backpack_capacity}, toolbar{}
{
    sprite.setOrigin(8.f, 8.f);
    sprite.setScale(0.8f, 0.8f);
}

void Player::read_input(float dt)
{
    //direction = {0.f, 0.f};
    velocity.x = 0.f;
    
    bool a{sf::Keyboard::isKeyPressed(sf::Keyboard::A)};
    bool d{sf::Keyboard::isKeyPressed(sf::Keyboard::D)};
    bool w{sf::Keyboard::isKeyPressed(sf::Keyboard::W)};
    bool s{sf::Keyboard::isKeyPressed(sf::Keyboard::S)};
    bool space{sf::Keyboard::isKeyPressed(sf::Keyboard::Space)};
    bool g{sf::Keyboard::isKeyPressed(sf::Keyboard::G)};

    //Generella styningen av spelaren
    if(a)
    {
        direction.x = -1.f;
        direction.y = 0.f;
        velocity.x = -walk_speed;
        sprite.setScale(-0.8f, 0.8f);
    }

    if(d)
    {
        direction.x = 1.f;
        direction.y = 0.f;
        velocity.x = walk_speed;
        sprite.setScale(0.8f, 0.8f);
    }

    if(w && get_position().y >= 0.f)
    {
        direction.y = -1.f;
        direction.x = 0.f;
        climbing = true;
        climb_release_time = climb_time;
    }

    if(space && velocity.y == 0)
    {
        direction.y = -1.f;
        direction.x = 0.f;
        velocity.y = -jump_speed;
    }

    if(s)
    {
        direction.y = 1.f;
        direction.x = 0.f;
        sprite.setRotation(112.5f * sprite.getScale().x);
        //climbing = false;
    }
    else {sprite.setRotation(0.f);}

    if(climbing)
    {
        uses_gravity = false;
        //sprite.setScale(0.8f, 0.8f);
        sprite.setRotation(-112.5f * sprite.getScale().x);
        climb_release_time -= dt;
        
        if(w)
        {
            velocity.y = -climb_speed;
        }
        else
        {
            velocity.y = 0.f;
        }
        if(climb_release_time < 0)
        {
            climbing = false;
            sprite.setRotation(0.f);
        }
        
    }
    else
    {
        uses_gravity = true;
        
    }
    // Gräv logik

    if(dig_cooldown_time > 0.f)
    {
        dig_cooldown_time -= dt;
        sprite.setRotation(sprite.getRotation() + 2.f);
    }

    if(g && dig_cooldown_time <= 0.f)
    {
        diging = true;
        dig_cooldown_time = dig_time;
        sprite.setRotation(sprite.getRotation() - 2.f);
    }



}


void Player::update(float dt)
{
    if (invincible_timer > 0.f)
    {
        invincible_timer -dt;
    }
    
    read_input(dt);
}

sf::Vector2f Player::get_position() const
{
    return sprite.getPosition();
}


void Player::take_damage(int damage)
{
    lives -= damage;
    if(lives <= 0)
    {
        lives = 0;
        // kalla på function att man dör och tappar innehållet i backpack
    }
}

bool Player::hit(int damage)
{
    if (invincible_timer > 0.f) //Kollar om spelaren är redo att ta skada
    {
        return false;
    }

    take_damage(damage);
    invincible_timer = invincible_time;
    return true;
}


void Player::add_life()
{
    if(lives < 3)
    {
        lives += 1;
    }
}

int Player::get_lives() const
{
    return lives;
}

Backpack const& Player::get_backpack() const
{
    return backpack;
}

Toolbar const& Player::get_toolbar() const
{
    return toolbar;
}

int Player::get_money() const
{
    return money;
}

void Player::add_money(int amount)
{
    if(amount > 0)
    {
        money += amount;
    }
}

bool Player::spend(int amount)
{
    bool paid{false};

    if (amount > 0 && amount <= money)
    {
        money -= amount;
        paid = true;
    }

    return paid;
}

bool Player::pick_up(int value)
{
    return backpack.add_item(value);
}

int Player::sell_backpack()
{
    int earned{backpack.remove_all()};
    money += earned;
    return earned;

}

void Player::upgrade_backpack(int extra_slots)
{
    backpack.upgrade(extra_slots);
}

//Dig funktioner

bool Player::dig_request()
{
    bool const requested{diging};
    diging = false;
    return requested;
}

sf::Vector2f Player::get_direction() const
{
    return direction;
}

int Player::get_dig_damage() const
{
    return dig_damage;
}
