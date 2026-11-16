#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>


class Game_Object;
class Player;


class World
{
  public:


    void update();
    void draw(sf::RenderWindow& window) const;
    void check_collisions();

    explicit World(std::string const& file_name);
    World(World const&) = delete;
    World& operator=(World const&) = delete;
    World(World && other);
    World& operator=(World && rhs);
    ~World();



  private:

    std::vector<Game_Object*> objects {};
    Player* player {};

    void load_from_file(std::string const& file_name); 


};






#endif