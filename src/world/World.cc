#include <fstream>
#include <stdexcept>
#include <algorithm>
#include "World.h"
#include "../objects/Game_Object.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Building/building.h"
#include "../objects/Static_objects/Building/Shop/shop.h"
#include "../objects/Static_objects/Building/Casino/casino.h"

void World::load_from_file(std::string const &file_name)
{
    std::ifstream input{file_name};
    std::string line{};
    int row{0};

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
        throw std::runtime_error{"För få rader: " + file_name};
    }
}

void World::read_row(std::string const &line, int row)
{
    if (static_cast<int>(line.size()) != Tile_Map::grid_width)
    {
        throw std::runtime_error{"Rad " + std::to_string(row + 1) + " har fel antal tecken."};
    }

    for (int col{0}; col < static_cast<int>(line.size()); ++col)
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
    case '.':
    case 'K':
        add_block(row, col, Material::Carton);
        break;
    case 'P':
        add_block(row, col, Material::Plastic);
        break; //plast
    case 'M':
        add_block(row, col, Material::Metal);
        break; //metall
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case 'k':
    case 'b':
    case 'o':
    case 'C': //Fiende cockroach
    case 'D': //Fiende drunk student
    case 'F': // Ta ej bord så länge, txt filen med mappen innehåller F och det krashar om ej detta case finns
        break;

    default:
        throw std::runtime_error{"Angivet tecken är okänt: " + std::string{tile} + " Rad: " + std::to_string(row + 1) + " Kolumn: " + std::to_string(col + 1)};
    }
}

void World::center_camera_on(float y)
{
    float y_limit{tile_map.position_of(Tile_Map::grid_height, 0).y - view_height / 2};
    float center{std::clamp(y, -sky_height + view_height / 2, y_limit)};

    camera.setCenter(sf::Vector2f(static_cast<float>((Tile_Map::grid_width) * (Tile_Map::tile_size) / 2), center));
}

void World::add_object(Game_Object* object)
{
    new_objects.push_back(object);
}

Player const& World::get_player() const
{
    return player;
}

Player& World::get_player()
{
    return player;
}

Building* World::building_at_player()
{
    sf::FloatRect player_bounds{player.get_bounds()};

    for (Building* b : buildings)
    {
        if (b->get_bounds().intersects(player_bounds))
        {
            return b;
        }
    }
    return nullptr;
}

static sf::Texture load_texture(std::string const& filename)
{
    sf::Texture texture;
    if (!texture.loadFromFile(filename))
        throw std::runtime_error{"Kunde inte ladda " + filename};
    return texture;
}

static Player_Stats read_player_stats()
{
    // tillfälligt innan riktig inläsning från fil
    Player_Stats stats{};
    stats.gravity = 100.f;    
    stats.uses_gravity = true;     
    stats.walk_speed = 150.f;
    stats.climb_speed = 75.f;
    stats.lives = 3;
    return stats;
}

World::World(std::string const &file_name, Game_Stats const& stats)
    : camera{sf::FloatRect{0.f, -sky_height, view_width, view_height}},
        stats{stats}, 
        player_texture{load_texture("resources/textures/player/mus.png")},
        player{player_texture, stats.player.start_pos, stats.player}
{
    carton_texture = load_texture("resources/textures/tiles/carton.png");
    plastic_texture = load_texture("resources/textures/tiles/plastic.png");
    metal_texture = load_texture("resources/textures/tiles/metal.png");
    
    load_from_file(file_name);
    sky_texture = load_texture("resources/textures/surface/sky.png");
    
    add_buildings();
    //Nedan kommer initsiering av player. Möjligen kan vi flytta detta som konstuktions medlem senare
}

World::~World()
{
    for (Game_Object *object : objects)
    {
        delete object;
    }

    for (Game_Object *new_objects : new_objects)
    {
        delete new_objects;
    }
}

void World::update(float dt)
{
    for (Game_Object *object : objects)
    {
        object->update(dt);
    }


    //Dessa rader flyttar objekt från "väntelistan till riktiga listan"
    objects.insert(objects.end(), 
    new_objects.begin(), 
    new_objects.end());
    new_objects.clear();

    //Player
    player.update(dt);
    camera.setCenter(camera.getCenter().x, player.get_position().y);
    
}


void World::draw(sf::RenderWindow &window) const
{
    sf::View prev_view{window.getView()};

    sf::Sprite sky {sky_texture};
    sky.setPosition(sf::Vector2f(0.f, -sky_height));
    window.setView(camera);
    window.draw(sky);
    tile_map.draw(window);
    for (Game_Object* object : objects)
    {
        object->draw(window);
    }
    
    player.draw(window);

    window.setView(prev_view);
}

void World::check_collisions()
{
}

void World::add_block(int row, int col, Material material)
{
    sf::Texture const* texture{&carton_texture};
    if (material == Material::Plastic)
    {
        texture = &plastic_texture;
    }
    else if (material == Material::Metal)
    {
        texture = &metal_texture;
    }

    Block* block{new Block{*texture, tile_map.position_of(row, col), material}};
    objects.push_back(block);
    tile_map.set_block(row, col, block);
}

void World::add_buildings()
{
    shop_texture = load_texture("resources/textures/surface/shop.png");
    casino_texture = load_texture("resources/textures/surface/casino.png");

    float const margin{8.f};
    sf::Vector2f shop_size{shop_texture.getSize()};
    sf::Vector2f casino_size{casino_texture.getSize()};

    Shop* shop{new Shop{shop_texture, {margin, -shop_size.y}}};
    Casino* casino{new Casino{casino_texture, {view_width - casino_size.x - margin, -casino_size.y}}};

    objects.push_back(shop);
    objects.push_back(casino);
    buildings.push_back(shop);
    buildings.push_back(casino);
}