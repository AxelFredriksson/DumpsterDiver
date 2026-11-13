#include "world/Tile_Map.h"
#include <cmath>



Tile_Map::Tile_Map()
  : tiles(grid_width * grid_height), ground_level {0}
{}



bool Tile_Map::is_inside(int row, int col) const
{
  return row >= 0 && row < grid_height && col >= 0 && col < grid_width;
}

sf::Vector2i Tile_Map::tile_at(sf::Vector2f position) const
{
  float col_ { std::floor(position.x / tile_size) };
  float row_ { std::floor((position.y - ground_level) / tile_size) };

  return sf::Vector2i ( static_cast<int> (col_) , static_cast<int> (row_));
}

sf::Vector2f Tile_Map::position_of(int row, int col) const
{
  float x {static_cast<float> (col) * tile_size};
  float y {ground_level + static_cast<float> (row) * tile_size};

  return sf::Vector2f(x, y);
}