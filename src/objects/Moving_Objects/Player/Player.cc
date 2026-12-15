#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <stdexcept>

Player::Player(sf::Texture const& texture, sf::Vector2f position, Player_Stats const& stats)
        : Moving_Object{texture, position, stats},
            walk_speed{stats.walk_speed}, climb_speed{stats.climb_speed}, ladder_climb_boost{stats.ladder_climb_boost},
            jump_speed{stats.jump_speed},
            lives{stats.lives}, max_lives{stats.max_lives}, money{0}, 
            invincible_time{stats.invincible_time},
            speed_boost{stats.speed_boost}, dig_boost{stats.dig_boost},
            max_tool_level{stats.max_tool_level}, tool_boost{stats.tool_boost},
            climb_time{stats.climb_time}, dig_time{stats.dig_time}, dig_damage{stats.dig_damage},
            lantern_radius{stats.lantern_radius}, start_pos{stats.start_pos}, 
            backpack{stats.backpack_capacity}, toolbar{}
{
    sprite.setOrigin(8.f, 8.f);
    sprite.setScale(1.f, 1.f);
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

    sf::Keyboard::Key const tool_keys[]{sf::Keyboard::Num1, sf::Keyboard::Num2,
                                        sf::Keyboard::Num3, sf::Keyboard::Num4,
                                        sf::Keyboard::Num5,};
    
    float speed{walk_speed};
    float climb{climb_speed};
    if (speed_boost_timer > 0.f)
    {
        speed *= speed_boost;
        climb *= speed_boost;
    }

    if (on_ladder)
    {
        climb *= ladder_climb_boost;
    }

    // toolbar logik
    for (int i{0}; i < 5; i++) 
    {
        if (sf::Keyboard::isKeyPressed(tool_keys[i])) 
        {
            toolbar.select(i);
        }
    }

    //Generella styningen av spelaren

    if(a)
    {
        direction.x = -1.f;
        direction.y = 0.f;
        velocity.x = -speed;
        facing_left = true;
    }

    if(d)
    {
        direction.x = 1.f;
        direction.y = 0.f;
        velocity.x = speed;
        facing_left = false;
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
        climbing = false;
    }
    else {sprite.setRotation(0.f);}

    if(climbing)
    {
        uses_gravity = false;
        climb_release_time -= dt;
        
        if(w)
        {
            velocity.y = -climb;
        }
        else
        {
            velocity.y = 0.f;
        }
        if(climb_release_time < 0)
        {
            climbing = false;
        }
        
    }
    else
    {
        uses_gravity = true;
        
    }
    // Gräv logik

    if(use_cooldown > 0.f)
    {
        use_cooldown -= dt;
    }

    if(g && use_cooldown <= 0.f)
    {
        use_requested = true;
    }

}


void Player::update(float dt)
{
    if (invincible_timer > 0.f)
    {
        invincible_timer -= dt;
    }

    if (speed_boost_timer > 0.f)
    {
        speed_boost_timer -= dt;
    }

    if (dig_boost_timer > 0.f)
    {
        dig_boost_timer -= dt;
    }
    
    read_input(dt);
    choose_animation();
    animate(dt);
    update_sprite();
}

sf::Vector2f Player::get_position() const
{
    return sprite.getPosition();
}

sf::FloatRect Player::get_bounds() const
{
    sf::Vector2f const pos{sprite.getPosition()};
    return sf::FloatRect{pos.x - 5.f, pos.y - 3.f, 10.f, 10.f};
}


void Player::take_damage(int damage)
{
    lives -= damage;
    if(lives <= 0)
    {
        lives = 0;
        backpack.clear();
        sprite.setPosition(start_pos);
        velocity = {0.f, 0.f};
        lives = max_lives;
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


bool Player::add_life()
{
    if(lives < max_lives)
    {
        lives += 1;
        return true;
    }
    return false;
}

bool Player::add_tool(Tool* tool)
{
    return toolbar.add(tool);
}

bool Player::add_time(float seconds)
{
    bonus_time += seconds;
    return true;
}

float Player::take_bonus_time()
{
    float const time{bonus_time};
    bonus_time = 0.f;
    return time;
}

int Player::get_lives() const
{
    return lives;
}

int Player::get_max_lives() const
{
    return max_lives;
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

int Player::get_total_earned() const
{
    return total_earned;
}

void Player::add_earned(int amount)
{
    if (amount > 0)
    {
        total_earned += amount;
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
    total_earned += earned;
    return earned;

}

void Player::upgrade_backpack(int extra_slots)
{
    backpack.upgrade(extra_slots);
}

//Dig funktioner

bool Player::use_request()
{
    bool const requested{use_requested};
    use_requested = false;
    return requested;
}

void Player::use_selected_tool(World& world)
{
    Tool* tool{toolbar.get_selected_tool()};
    if (tool == nullptr) return;

    tool->use(*this, world);
    use_cooldown = tool->cooldown(*this);
    toolbar.remove_empty();
}

sf::Vector2f Player::get_direction() const
{
    return direction;
}

int Player::get_dig_damage() const
{
    return dig_damage;
}

float Player::get_lantern_radius() const
{
    return lantern_radius;
}

void Player::boost_speed(float duration)
{
    speed_boost_timer = duration;
}

void Player::boost_dig(float duration)
{
    dig_boost_timer = duration;
}

bool Player::upgrade_tool()
{
    if (tool_level >= max_tool_level)
    {
        return false;
    }
    tool_level += 1;
    dig_time /= tool_boost;
    return true;
}

void Player::play_dig_animation()
{
    dig_anim_timer = 4 * frame_duration;
}

float Player::get_dig_time() const
{
    float time{dig_time};
    if (dig_boost_timer > 0.f) { time /= dig_boost; }
    return time;
}

void Player::set_on_ladder(bool ladder)
{
    on_ladder = ladder;
}


//==================================
//Animation av player
int Player::frame_count(Animation a)
{
    if (a == Animation::climb || a == Animation::front)
    {
        return 2;
    }
    return 4;
}

void Player::choose_animation()
{
    Animation next{Animation::walk};

    if (dig_anim_timer > 0.f)
    {
        if (direction.y > 0.f) next = Animation::dig_down;
        else if (direction.y < 0.f) next = Animation::dig_up;
        else next = Animation::dig_side;
    }
    else if (climbing)
    {
        next = Animation::climb;
    }
    else if (velocity.x == 0.f && direction.y > 0.f)
    {
        next = Animation::front;
    }

    if (next != animation)          // ny animation: börja om från första rutan
    {
        animation = next;
        frame = 0;
        frame_timer = 0.f;
    }
}

void Player::animate(float dt)
{
    if (dig_anim_timer > 0.f)
    {
        dig_anim_timer -= dt;
    }

    bool moving{true};
    if (animation == Animation::walk)
    {
        moving = velocity.x != 0.f;      // står still: ingen gånganimation
    }
    else if (animation == Animation::climb)
    {
        moving = velocity.y != 0.f;      // hänger still: ingen klätteranimation
    }
    else if (animation == Animation::front)
    {
        moving = false;
    }

    if (!moving)
    {
        frame = 0;
        frame_timer = 0.f;
        return;
    }

    frame_timer += dt;
    if (frame_timer >= frame_duration)
    {
        frame_timer -= frame_duration;
        frame = (frame + 1) % frame_count(animation);
    }
}

void Player::update_sprite()
{
    int const row{static_cast<int>(animation)};
    sf::IntRect rect{frame * frame_size, row * frame_size, frame_size, frame_size};

    bool const side_view{animation == Animation::walk || animation == Animation::dig_side};
    if (side_view && facing_left)
    {
        rect.left += rect.width;
        rect.width = -rect.width;
    }
    sprite.setTextureRect(rect);
}
