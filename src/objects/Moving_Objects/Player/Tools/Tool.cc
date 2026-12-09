#include "Tool.h"
#include "../Player.h"
#include "../../../../world/World.h"
#include <SFML/Graphics.hpp>

Tool::Tool(sf::Texture const& icon, int count)
    : icon{icon}, count{count}
{}

int Tool::get_count() const
{
    return count;
}

int Tool::is_empty() const
{
    return count == 0;
}

sf::Texture const& Tool::get_icon() const
{
    return icon;
}

void Tool::consume()
{
    if (count > 0) count--;
}

Pickaxe::Pickaxe(sf::Texture const& icon)
    : Tool{icon, -1}
{}

void Pickaxe::use(Player& player, World& world)
{
    world.dig_at_player();
    player.play_dig_animation();
}

float Pickaxe::cooldown(Player const& player) const
{
    return player.get_dig_time();
}

void Bomb::use(Player& player, World& world)
{
    world.place_bomb(player.get_position());
    consume();
}

float Bomb::cooldown(Player const& player) const
{
    return 1.f;
}
