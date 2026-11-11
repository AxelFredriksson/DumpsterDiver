#ifndef PLAYER_H
#define PLAYER_H
#include "moving_object.h"
#include <SFML/Graphics.hpp>

class Player : public Moving_object
{
public:
    Player(sf::Vector2f position);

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