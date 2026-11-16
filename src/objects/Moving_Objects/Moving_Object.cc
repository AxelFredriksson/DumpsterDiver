#include "Moving_Object.h"
#include <SFML/Graphics.hpp>

//Konstruktor för moving objects. Kommer behöva anpassas lite.


Moving_Object::Moving_Object(sf::Texture const& texture, sf::Vector2f position,
    float speed, sf::Vector2f direction)
  : Game_Object{texture, position}, speed {speed}, direction {direction}
{}

void Moving_Object::move(float dt)
{
  sprite.move(direction * speed * dt);
}
