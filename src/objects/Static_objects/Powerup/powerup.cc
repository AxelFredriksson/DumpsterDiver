#include "powerup.h"
#include "../../Moving_Objects/Player/Player.h"

Powerup::Powerup(sf::Texture const& texture, sf::Vector2f position, Powerup_Stats const& stats)
    : Static_Object{texture, position}, duration{stats.duration}, picked_up{false}
{}

float Powerup::get_duration() const
{
    return duration;
}

void Powerup::on_collision(Player& player)
{
    if (!picked_up)
    {
        if (activate(player)) picked_up = true;
    }
}

bool Powerup::is_picked_up() const
{
    return picked_up;
}

bool Coffee::activate(Player& player)
{
    return player.add_tool(new Coffee_tool{*sprite.getTexture(), 1, duration});
}

bool Cheese::activate(Player& player)
{
    return player.add_life();
}


bool Beer::activate(Player& player)
{
    return player.add_tool(new Beer_tool{*sprite.getTexture(), 1, duration});
}