#ifndef MOVING_OBJECT_H
#define MOVING_OBJECT_H

#include "../Game_Object.h"
#include <SFML/Graphics.hpp>

//Definierar allt för moving objects. Ganska självförklarande.
//Behövs förmodligen anpassas för arv.
struct Moving_Stats
{
  float gravity{100.f};
  bool uses_gravity{false};
};

class Moving_Object : public Game_Object
{
public:
  Moving_Object(sf::Texture const& texture, sf::Vector2f position,
    Moving_Stats const& stats);
    
  void move(float dt);

protected:
  sf::Vector2f velocity;
  sf::Vector2f direction;
  float gravity;
  bool uses_gravity;

};


#endif