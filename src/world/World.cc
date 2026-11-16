#include <fstream>
#include <stdexcept>
#include "World.h"
#include "../objects/Game_Object.h"
#include "../objects/Moving_Objects/Player/Player.h"



void World::load_from_file(std::string const& file_name)
{ 
  std::ifstream input {file_name};
  std::string line {};
  int row {0};

  if (!input)
  {
    throw std::runtime_error{"Kunde inte öppna kart-filen: " + file_name};
  }

  while (std::getline(input, line))
  {
    if (row >= Tile_Map::grid_height)
    {
      throw std::runtime_error{"Angiven fil har för många rader: " + file_name};
    }
    read_row(line, row);
    ++row;
  }

  if (row < Tile_Map::grid_height)
  {
    throw std::runtime_error {"För få rader: " + file_name};
  }
}

void World::read_row(std::string const& line, int row)
{
  if (static_cast<int>(line.size()) !=  Tile_Map::grid_width)
  {
    throw std::runtime_error {"Rad " + std::to_string(row + 1) + " har fel antal tecken."};
  }

  for (int col {0}; col < static_cast<int>(line.size()); ++col)
  {
    read_tile(line[col], row, col);
  }
}

void World::read_tile(char tile, int row, int col)
{
  switch (tile)
  {
    case 'G':
      tile_map.set_ladder(row, col);
      break;
    case '.': case 'K': case 'P': case 'M': case '1': case '2': case '3': case '4': case '5': case 'k': case 'b': case 'o': case 'F':
      break;

    default:
      throw std::runtime_error{"Angivet tecken är okänt: " + std::string{tile} + " Rad: " + std::to_string(row + 1) + " Kolumn: " + std::to_string(col + 1)};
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

void World::update(float dt)
{
  for (Game_Object* object : objects)
  {
    object->update(dt);
  }

  if (player != nullptr)
  {
    player->update(dt);
  }
}

void World::draw(sf::RenderWindow& window) const
{
  tile_map.draw(window);
}

void World::check_collisions()
{

}