#ifndef TILE_MAP_H
#define TILE_MAP_H

#include <vector>
#include <SFML/Graphics.hpp>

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
    sf::Vector2i tile_at(sf::Vector2f const& position) const;
    sf::Vector2f position_of(int row, int col) const;
    bool has_ladder(int row, int col) const;
    void set_ladder(int row, int col);
    void set_block(int row, int col, Block* block);
    bool is_solid(int row, int col) const;
    void draw(sf::RenderWindow& window) const;

    Block* block_at(int row, int col) const;
    



  private:

    std::vector<Tile> tiles {};
    float ground_level {};
    sf::Texture ladder_texture {};
    sf::Texture background_texture {};

    int index(int row, int col) const;







        

};




#endif