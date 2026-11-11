#ifndef PLAYER_H
#define PLAYER_H
#include "Game_Objects/Moving_Objects/Moving_Object.h"

class Player : public Moving_Object
{
public:
    Player(sf::Texture const& textture, float x, float y);

    void update(float dt) override;
    void take_damage(int damage);
    int get_lives() const;

private:
    void read_input();

    int lives;
    float invincible_time;
    // backpack
    // toolbar
};

#endif