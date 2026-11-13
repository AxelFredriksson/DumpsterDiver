#ifndef TILE_MAP_H
#define TILE_MAP_H

#include <vector>
#include <SFML/System/Vector2.hpp>

class Block;

enum class Background_type { empty, ladder };


struct Tile
{
  Background_type background_type {Background_type::empty};
  Block* block {nullptr};

};



class Tile_Map
{
  public:

    static constexpr int tile_size {16};  // in pixels.
    static constexpr int grid_width {20};   // in tile_size, defined above. 
    static constexpr int grid_height {100}; // in tile_size, defined above. 

    Tile_Map();

    bool is_inside(int row, int col) const;
    sf::Vector2i tile_at(sf::Vector2f position) const;
    sf::Vector2f position_of(int row, int col) const;


  private:

    std::vector<Tile> tiles {};
    float ground_level {};






        

};




#endif