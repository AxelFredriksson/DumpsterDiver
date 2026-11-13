#ifndef BUILDING_H
#define BUILDING_H
#include <memory>
#include "../static_object.h"

class Player;
class State;

class Building : public Static_Object
{
    public:
    Building() = default;
    
    virtual ~Building() = default;
    virtual std::unique_ptr<State> open_menu(Player& player) = 0;
};


#endif
