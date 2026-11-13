#ifndef ENEMY_H
#define ENEMY_H

#include "/Game_Objects/Moving_Objects/Moving_Objects.h"

class Enemy : public Moving_Object
{
    public:
    Enemy(sf::Texture texture, float x, float y);
    
    void take_damage(int damage);
    


    protected:
    int damage;
    int health;
}

#endif