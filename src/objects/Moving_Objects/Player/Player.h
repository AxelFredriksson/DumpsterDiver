#ifndef PLAYER_H
#define PLAYER_H
#include "../Moving_Object.h"
#include <SFML/Graphics.hpp>


struct Player_Stats : Moving_Stats
{
    float walk_speed{150.f};
    float climb_speed{75.f};
    int lives{3};
    float buff_time{0.f};
};

class Player : public Moving_Object
{
public:
    Player(sf::Texture const& textture, sf::Vector2f position, Player_Stats const& stats);

    void update(float dt) override;
    void take_damage(int damage);
    int get_lives() const;

private:
    void read_input();

    float walk_speed;
    float climb_speed;
    int lives;
    float buff_time;
    bool climbing{false};
    // backpack
    // toolbar
};

#endif