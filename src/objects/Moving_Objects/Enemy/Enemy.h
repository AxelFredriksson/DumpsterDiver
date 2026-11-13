#ifndef ENEMY_H
#define ENEMY_H

#include "../Moving_Object.h"

class Enemy : public Moving_Object
{
    public:
    Enemy(sf::Texture const& texture, float x, float y, int health, int enemy_damage);
    
    void take_damage(int damage);
    void update(float dt) override;
    


    protected:
    int enemy_damage;
    int health;
};

#endif