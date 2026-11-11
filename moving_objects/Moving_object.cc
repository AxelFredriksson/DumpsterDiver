#include "Moving_object.h"
#include <SFML/System/Vector2.hpp>

//Konstruktor för moving objects. Kommer behöva anpassas lite.


Moving_Object::Moving_Object(int speed, sf::Vector2f direction)
  : speed {speed}, direction {direction}
  {}

