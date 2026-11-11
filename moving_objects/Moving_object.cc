#include "Moving_object.h"
#include <SFML/System/Vector2.hpp>


Moving_Object::Moving_Object(int speed, sf::Vector2f direction)
  : speed {speed}, direction {direction}
  {}

