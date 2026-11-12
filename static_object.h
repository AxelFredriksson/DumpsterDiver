#ifndef STATIC_OBJECT_H
#define STATIC_OBJECT_H
//#include "game_object.h"
class Player;

class Static_Object // : public Game_Object
{
public:
    virtual ~Static_Object() = default;
    virtual void on_collision(Player& player) = 0;
    
};

#endif