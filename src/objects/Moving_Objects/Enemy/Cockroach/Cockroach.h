#ifndef COCKROACH_H
#define COCKROACH_H

#include "../Enemy.h"

struct Cockroach_Stats : Enemy_Stats
{
    float cockroach_velocity{100.f};
};

class Cockroach : public Enemy
{
    public:
    Cockroach(sf::Texture const& texture, sf::Vector2f position, Cockroach_Stats const& stats);
    
    void update(float dt) override;
    
    protected:
    float cockroach_velocity;
};

#endif