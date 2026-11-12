#include "Moving_Object.h"
#include <SFML/Graphics.hpp>

//Konstruktor för moving objects. Kommer behöva anpassas lite.


Moving_Object::Moving_Object(sf::Texture const& texture, sf::Vector2f position,
    sf::Vector2f velocity, sf::Vector2f direction, bool uses_gravity)
  : Game_Object{texture, position}, velocity{velocity}, direction {direction}, uses_gravity{uses_gravity}
{}

void Moving_Object::move(float dt)
{
  if(uses_gravity)
  {
    velocity.y += 120.f * dt;
  }
  sprite.move(velocity * dt);
}
