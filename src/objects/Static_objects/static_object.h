#ifndef STATIC_OBJECT_H
#define STATIC_OBJECT_H
#include "../Game_Object.h"


class Player;

class Static_Object  : public Game_Object
{
public:
    Static_Object(sf::Texture const& texture, sf::Vector2f position)
        : Game_Object(texture, position)
    {}

    virtual ~Static_Object() = default;

    void update(float) override {}
    virtual void on_collision(Player& player) = 0;
    
};

#endif 