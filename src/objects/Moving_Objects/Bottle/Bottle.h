#ifndef BOTTLE_H
#define BOTTLE_H

#include "../Moving_Object.h"

struct Bottle_Stats : Moving_Stats
{
    int damage{1};
};

class Bottle : public Moving_Object
{
    public:
    Bottle(sf::Texture const& texture, sf::Vector2f position,
            Bottle_Stats const& stats);
        
    void update(float dt) override;
    int get_damage() const;

    private:
    int damage;

};


#endif