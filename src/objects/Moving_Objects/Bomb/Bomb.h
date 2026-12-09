#ifndef BOMB_H
#define BOMB_H

#include <SFML/Graphics.hpp>
#include "../Moving_Object.h"

struct Bomb_Stats : Moving_Stats
{
    float fuse_time{2.f};
    float radius{1.5f};
    int damage{3};
};

class Bomb : public Moving_Object
{
public:
    Bomb(sf::Texture const& texture, sf::Vector2f position, Bomb_Stats const& stats);

    void update(float dt) override;
    sf::FloatRect get_bounds() const override;

    bool has_exploded() const;
    float get_radius() const;
    int get_damage() const;

private:
    float fuse;
    float radius;
    int damage;
};

#endif