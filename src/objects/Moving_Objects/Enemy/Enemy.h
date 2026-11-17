#ifndef ENEMY_H
#define ENEMY_H

#include "../Moving_Object.h"

struct Enemy_Stats : Moving_Stats
{
    int enemy_damage{1};
    int enemy_health{2};
};

class Enemy : public Moving_Object
{
    public:
    Enemy(sf::Texture const& texture, sf::Vector2f position, Enemy_Stats const& stats);

    void take_damage(int damage);
    


    protected:
    int enemy_damage;
    int enemy_health;
};

#endif