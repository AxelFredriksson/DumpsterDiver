#ifndef MOVING_OBJECT_H
#define MOVING_OBJECT_H
#include <SFML/System/Vector2.hpp>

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