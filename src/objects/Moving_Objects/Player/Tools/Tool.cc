#include "Tool.h"
#include "../Player.h"
#include "../../../../world/World.h"
#include <SFML/Graphics.hpp>

Tool::Tool(sf::Texture const& icon, int count)
    : icon{icon}, count{count}
{}

sf::Texture const& Tool::get_icon() const
{
    return icon;
}

int Tool::get_count() const
{
    return count;
}

int Tool::is_empty() const
{
    return count == 0;
}

void Tool::add_count(int n)
{
    if (count >= 0)
    {
        count += n;
    }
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
    if (!world.attack_enemies())
    {
        world.dig_at_player();
    }
    player.play_dig_animation();
}

float Pickaxe::cooldown(Player const& player) const
{
    return player.get_dig_time();
}

void Bomb_tool::use(Player& player, World& world)
{
    world.place_bomb(player.get_position());
    consume();
}

float Bomb_tool::cooldown(Player const& player) const
{
    return 1.f;
}

Coffee_tool::Coffee_tool(sf::Texture const& icon, int count, float duration)
    : Tool{icon, count}, duration{duration}
{}

void Coffee_tool::use(Player& player, World& world)
{
    player.boost_speed(duration);
    consume();
}

float Coffee_tool::cooldown(Player const& player) const
{
    return 0.5f;
}

Beer_tool::Beer_tool(sf::Texture const& icon, int count, float duration)
    : Tool{icon, count}, duration{duration}
{}

void Beer_tool::use(Player& player, World& world)
{
    player.boost_dig(duration);
    consume();
}

float Beer_tool::cooldown(Player const& player) const
{
    return 0.5f;
}