#ifndef PLAYER_H
#define PLAYER_H
#include "../Moving_Object.h"
#include <SFML/Graphics.hpp>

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