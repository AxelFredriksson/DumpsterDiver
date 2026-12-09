#ifndef ENEMY_H
#define ENEMY_H

#include "../Moving_Object.h"

class Player; //Framåtdeklaration för att göra så player kan skadas

struct Enemy_Stats : Moving_Stats
{
    int enemy_damage{1};
    int enemy_health{2};
};

class Enemy : public Moving_Object
{
    public:
    Enemy(sf::Texture const& texture, sf::Vector2f position, Enemy_Stats const& stats);

    virtual void on_collision(Player& Player);
    void take_damage(int damage);
    bool is_dead();
    


    protected:
    int enemy_damage;
    int enemy_health;
};

#endif