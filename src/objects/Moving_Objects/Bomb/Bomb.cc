#include "./Bomb.h"
#include "../Moving_Object.h"
#include <SFML/Graphics.hpp>

Bomb::Bomb(sf::Texture const& texture, sf::Vector2f position, Bomb_Stats const& stats)
    : Moving_Object{texture, position, stats},
      fuse{stats.fuse_time}, radius{stats.radius}, damage{stats.damage}
{
    uses_gravity = true;
    sprite.setOrigin(8.f, 8.f);
}

void Bomb::update(float dt)
{
    fuse -= dt;
    if (fuse < 0.5f && static_cast<int>(fuse * 10) % 2 == 0)
    {
        sprite.setColor(sf::Color{255, 120, 120});
    }
    else
    {
        sprite.setColor(sf::Color::White);
    }
}

sf::FloatRect Bomb::get_bounds() const
{
    sf::Vector2f const pos{sprite.getPosition()};
    return sf::FloatRect{pos.x - 5.f, pos.y - 3.f, 10.f, 10.f};
}

bool Bomb::has_exploded() const
{
    return fuse <= 0.f;
}

float Bomb::get_radius() const
{
    return radius;
}

int Bomb::get_damage() const
{
    return damage;
}