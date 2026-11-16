#include <fstream>
#include <stdexcept>
#include "World.h"
#include "../objects/Game_Object.h"
#include "../objects/Moving_Objects/Player/Player.h"



void World::load_from_file(std::string const& file_name)
{ 
  std::ifstream input {file_name};

  if (!input)
  {
    throw std::runtime_error{"Kunde inte öppna kart-filen: " + file_name};
  }
}

World::World(std::string const& file_name)
{
  load_from_file(file_name);
}

World::~World()
{
  for (Game_Object* object : objects)
  {
    delete object;
  }
  delete player;
}

void World::update()
{

}

void World::draw(sf::RenderWindow& window) const
{

}

void World::check_collisions()
{

}