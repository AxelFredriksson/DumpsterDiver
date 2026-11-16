#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
#include "Tile_Map.h"


class Game_Object;
class Player;


class World
{
  public:


    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void check_collisions();

    explicit World(std::string const& file_name);
    World(World const&) = delete;
    World& operator=(World const&) = delete;
    World(World&&) = delete;
    World& operator=(World&&) = delete;
    ~World();



  private:

    std::vector<Game_Object*> objects {};
    Player* player {};
    Tile_Map tile_map {};


    void load_from_file(std::string const& file_name); 
    void read_row(std::string const& line, int row);
    void read_tile(char tile, int row, int col);


};






#endif