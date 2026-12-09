#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <string>
#include <random>
#include <SFML/Graphics.hpp>
#include "Tile_Map.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Block/block.h"
#include "../objects/Static_objects/Building/building.h"
#include "../objects/Static_objects/Valuable/valuable.h"
#include "../data/Game_Stats.h"
#include "../objects/Static_objects/Powerup/powerup.h"

class Game_Object;
class Enemy;
class Bottle;
class Drunk_Student;
class Bomb;

struct Tile_Range
{
    int first_row;
    int last_row;
    int first_col;
    int last_col;
};


class World
{
public:
    void update(float dt);
    void draw(sf::RenderWindow &window) const;
    void check_collisions();
    void center_camera_on(float y);
    void add_object(Game_Object* object);
    void add_bottle(Bottle* bottle);
    Player const& get_player() const;
    Player& get_player();
    Building* building_at_player();
    void dig_at_player();
    void place_bomb(sf::Vector2f position);
    bool attack_enemies();

    World(std::string const &file_name, Game_Stats const& stats);
    World(World const &) = delete;
    World &operator=(World const &) = delete;
    World(World &&) = delete;
    World &operator=(World &&) = delete;
    ~World();

private:
    static constexpr float view_width{static_cast<float>(Tile_Map::grid_width * Tile_Map::tile_size)};  
    static constexpr float view_height{180};
    static constexpr float sky_height{96};

    std::vector<Game_Object *> objects{};
    std::vector<Game_Object*> new_objects{};
    std::vector<Building*> buildings{}; // äger inte, pekar bara för att kunna hitta enkelt
    std::vector<Enemy*> enemies{}; //pekar bara
    std::vector<Bottle*> bottles{};
    std::vector<Valuable*> valuables{};
    std::vector<Powerup*> powerups{};
    
    Drunk_Student* drunk_student{nullptr};
    std::mt19937 random_engine{std::random_device{}()};
    static constexpr float drunk_student_chance{0.05f};

    Game_Stats stats;
    
    sf::Texture player_texture;
    Player player;
    Tile_Map tile_map{};
    sf::View camera{};
    sf::Texture sky_texture {};
    sf::Texture shop_texture{};
    sf::Texture casino_texture{};

    sf::Texture cockroach_texture;
    sf::Texture drunk_student_texture;
    sf::Texture bottle_texture;

    sf::Texture carton_texture {};
    sf::Texture plastic_texture {};
    sf::Texture metal_texture {};

    sf::Texture cap_texture{};
    sf::Texture can_texture{};
    sf::Texture coin_texture{};
    sf::Texture watch_texture{};
    sf::Texture diamond_texture{};

    sf::Texture cheese_texture{};
    sf::Texture beer_texture{};
    sf::Texture coffee_texture{};
    sf::Texture pickaxe_texture{};
    sf::Texture bomb_texture{};

    std::vector<Bomb*> bombs{};
    void update_bombs();
    void explode(Bomb const& bomb);

    void add_block(int row, int col, Material material);
    void load_from_file(std::string const &file_name);
    void read_row(std::string const &line, int row);
    void read_tile(char tile, int row, int col);
    void add_buildings();
    void add_valuable(int row, int col, Valuable_Type type);
    void add_powerup(int row, int col, std::string type);

    float lantern_light(int row, int col) const;

    void add_cockroach(int row, int col);
    void spawn_drunk_student();
    void update_drunk_student(float dt);
    void remove_drunk_student();

    void move_and_collide(Moving_Object& object, float dt);
    Tile_Range tiles_covered(sf::FloatRect const& bounds) const;
    void resolve_y(Moving_Object& object);
    void resolve_x(Moving_Object& object);
    float epsilon{0.01};

    void draw_darkness(sf::RenderWindow& window) const;

    //Dig och atack grejer
    void remove_block(int row, int col);
    sf::Vector2i tile_front_of_player();

    void collect_valuables();
    void collect_powerups();
};

#endif