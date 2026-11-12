#ifndef MOVING_OBJECT_H
#define MOVING_OBJECT_H

#include "../Game_Object.h"
#include <SFML/Graphics.hpp>

//Definierar allt för moving objects. Ganska självförklarande.
//Behövs förmodligen anpassas för arv.

class Moving_Object : public Game_Object
{
public:
  Moving_Object(sf::Texture const& texture, sf::Vector2f position,
    sf::Vector2f velocity, sf::Vector2f direction, bool uses_gravity);
    
  void move(float dt);

protected:
  sf::Vector2f velocity;
  sf::Vector2f direction;
  bool uses_gravity;

};


#endif