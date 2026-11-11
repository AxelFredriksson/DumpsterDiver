#ifndef MOVING_OBJECT_H
#define MOVING_OBJECT_H
#include <SFML/System/Vector2.hpp>

//Definierar allt för moving objects. Ganska självförklarande.
//Behövs förmodligen anpassas för arv.

class Moving_Object
{
  public:
  Moving_Object(int speed, sf::Vector2f direction);
  virtual void move() const = 0;

  protected:
  int speed;
  sf::Vector2f direction;

};


#endif