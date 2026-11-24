#ifndef BUILDING_H
#define BUILDING_H
#include "../static_object.h"

class Player;
class State;

class Building : public Static_Object
{
public:
    Building(sf::Texture const& texture, sf::Vector2f position)
        : Static_Object(texture, position)
    {}
    
    virtual ~Building() = default;
    virtual State* open_menu(Player& player, State& background) = 0;
};


#endif
