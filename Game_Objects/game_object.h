#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H
#include <SFML/Graphics.hpp>

class Game_Object 
{
public:
    Game_Object();
    virtual ~Game_Object() = default;

    virtual void update() = 0;
    void draw() const;

protected:
    sf:Sprite sprite;

};

#endif
