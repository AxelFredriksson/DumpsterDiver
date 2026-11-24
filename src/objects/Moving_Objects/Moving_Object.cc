#include "Moving_Object.h"
#include <SFML/Graphics.hpp>

//Konstruktor för moving objects. Kommer behöva anpassas lite.


Moving_Object::Moving_Object(sf::Texture const& texture, sf::Vector2f position,
        Moving_Stats const& stats)
  : Game_Object{texture, position}, 
    velocity{0.f, 0.f}, direction{1.f, 0.f},
    gravity{stats.gravity}, uses_gravity{stats.uses_gravity}
{}

void Moving_Object::move(float dt)
{
  if(uses_gravity)
  {
    velocity.y += gravity * dt;
  }
  sprite.move(velocity * dt);
}


void Moving_Object::move_x(float dt)
{
  sprite.move(velocity.x * dt, 0);
}

void Moving_Object::move_y(float dt)
{
  if(uses_gravity)
  {
    velocity.y += gravity * dt;
  }
  sprite.move(0, velocity.y * dt);
}

void Moving_Object::shift(sf::Vector2f offset)
{
  sprite.move(offset);
}
void Moving_Object::stop_x()
{
  velocity.x = 0;
}
void Moving_Object::stop_y()
{
  velocity.y = 0;
}
sf::Vector2f Moving_Object::get_velocity() const
{
  return velocity;
}