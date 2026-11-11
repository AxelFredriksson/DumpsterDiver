#ifndef MOVING_OBJECT_H
#define MOVING_OBJECT_H
#include "Game_Objects/game_object.h"

//Definierar allt för moving objects. Ganska självförklarande.
//Behövs förmodligen anpassas för arv.

class Moving_Object : public Game_Object
{
public:
  Moving_Object(int speed, sf::Vector2f direction);
  void move();

protected:
  int speed;
  sf::Vector2f direction;

};


#endif