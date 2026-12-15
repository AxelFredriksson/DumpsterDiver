#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include "World.h"
#include "../objects/Game_Object.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Building/building.h"
#include "../objects/Static_objects/Building/Shop/shop.h"
#include "../objects/Static_objects/Building/Casino/casino.h"
#include "../objects/Moving_Objects/Enemy/Cockroach/Cockroach.h"
#include "../objects/Moving_Objects/Enemy/Drunk_Student/Drunk_Student.h"
#include "../objects/Moving_Objects/Bottle/Bottle.h"
#include "../objects/Moving_Objects/Bomb/Bomb.h"
#include "../objects/Moving_Objects/Player/Tools/Tool.h"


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

    case 'K':
        add_block(row, col, Material::Carton);
        break;
    case 'P':
        add_block(row, col, Material::Plastic);
        break; //plast
    case 'M':
        add_block(row, col, Material::Metal);
        break; //metall
    case 'C':
        add_cockroach(row, col);
        break;
   case 'D':
        break;
    case '1':
        add_valuable(row, col, Valuable_Type::Cap);
        break;
    case '2':
        add_valuable(row, col, Valuable_Type::Can);
        break;
    case '3':
        add_valuable(row, col, Valuable_Type::Coin);
        break;
    case '4':
        add_valuable(row, col, Valuable_Type::Watch);
        break;
    case '5':
        add_valuable(row, col, Valuable_Type::Diamond);
        break;
    case 'k':
        add_powerup(row, col, "k");
        break;
    case 'b':
        add_powerup(row, col, "b");
        break;
    case 'o':
        add_powerup(row, col, "o");
        break;
    case '.':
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

void World::add_bottle(Bottle* bottle)
{
    new_objects.push_back(bottle);
    bottles.push_back(bottle);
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


World::World(std::string const &file_name, Game_Stats const& stats)
    : camera{sf::FloatRect{0.f, -sky_height, view_width, view_height}},
        stats{stats}, 
        player_texture{load_texture("resources/textures/player/mus_sheet.png")},
        player{player_texture, stats.player.start_pos, stats.player}
{
    carton_texture = load_texture("resources/textures/tiles/carton.png");
    plastic_texture = load_texture("resources/textures/tiles/plastic2.png");
    metal_texture = load_texture("resources/textures/tiles/metal.png");
    cockroach_texture = load_texture("resources/textures/enemy/cockroach_2.png");
    drunk_student_texture = load_texture("resources/textures/enemy/drunk_student.png");
    bottle_texture = load_texture("resources/textures/enemy/bottle.png");
    cap_texture = load_texture("resources/textures/items/cap.png");
    can_texture = load_texture("resources/textures/items/can.png");
    coin_texture = load_texture("resources/textures/items/coin.png");
    watch_texture = load_texture("resources/textures/items/watch.png");
    diamond_texture = load_texture("resources/textures/items/diamond.png");
    coffee_texture = load_texture("resources/textures/items/coffee.png");
    cheese_texture = load_texture("resources/textures/items/cheese.png");
    beer_texture = load_texture("resources/textures/items/beer.png");
    pickaxe_texture = load_texture("resources/textures/items/pickaxe.png");
    bomb_texture = load_texture("resources/textures/items/bomb.png");

    load_from_file(file_name);
    tile_map.update_light();
    sky_texture = load_texture("resources/textures/surface/sky.png");
    
    add_buildings();
    player.add_tool(new Pickaxe(pickaxe_texture));
    //Nedan kommer initsiering av player. Möjligen kan vi flytta detta som konstuktions medlem senare
}

World::~World()
{
    for (Game_Object *object : objects)
    {
        delete object;
    }

    for (Game_Object *object : new_objects)
    {
        delete object;
    }
}

void World::update(float dt)
{
    for (Game_Object *object : objects)
    {
        object->update(dt);
    }

    for (Enemy* enemy : enemies)
    {
        move_and_collide(*enemy, dt);
    }
    for (Bomb* bomb : bombs)
    {
        move_and_collide(*bomb, dt);
    }

    update_bombs();
    update_drunk_student(dt);

    //Dessa rader flyttar objekt från "väntelistan till riktiga listan"
    objects.insert(objects.end(), 
    new_objects.begin(), 
    new_objects.end());
    new_objects.clear();

    sf::Vector2i tile {tile_map.tile_at(player.get_position())};
    player.set_on_ladder(tile_map.has_ladder(tile.y, tile.x));
    
    //Player
    player.update(dt);
    move_and_collide(player, dt);
    collect_valuables();
    collect_powerups();
    check_collisions();
    
    if(player.use_request()) { player.use_selected_tool(*this); }
    if(player.get_position().y <= 0.f)
    {
        camera.setCenter(camera.getCenter().x, 0.f);
    }
    else
    {
        camera.setCenter(camera.getCenter().x, player.get_position().y);
    }
}


void World::draw(sf::RenderWindow &window) const
{
    sf::View prev_view{window.getView()};
    sf::FloatRect const visible{visible_area()};

    sf::Sprite sky {sky_texture};
    sky.setPosition(sf::Vector2f(0.f, -sky_height));
    window.setView(camera);
    window.draw(sky);
    tile_map.draw(window);
    for (Game_Object* object : objects)
    {
        if (object->get_bounds().intersects(visible))
        {
            object->draw(window);
        }
    }
    
    player.draw(window);
    draw_darkness(window);

    window.setView(prev_view);
}

void World::check_collisions()
{
    sf::FloatRect const player_bounds{player.get_bounds()};
    for (Enemy* enemy : enemies)
    {
        if (enemy->get_bounds().intersects(player_bounds))
        {
            enemy->on_collision(player);
        }
    }

    std::vector<Bottle*> bottle_to_remove{};
    float const map_bottom{tile_map.position_of(Tile_Map::grid_height, 0).y}; //Kartans botten

    for (Bottle* bottle : bottles)
    {
        if (bottle->get_bounds().intersects(player_bounds))
        {
            player.hit(bottle->get_damage());
            bottle_to_remove.push_back(bottle);
        }

        else if (bottle->get_bounds().top + 16.f > map_bottom)
        {
            bottle_to_remove.push_back(bottle);
        }
    }

    for (Bottle* bottle : bottle_to_remove)
    {
        bottles.erase(std::remove(bottles.begin(), bottles.end(), bottle), bottles.end());
        objects.erase(std::remove(objects.begin(), objects.end(), bottle), objects.end());
        delete bottle;
    }
}

void World::add_block(int row, int col, Material material)
{
    sf::Texture const* texture{&carton_texture};
    Block_Stats const* block_stats{&stats.carton};

    if (material == Material::Plastic)
    {
        texture = &plastic_texture;
        block_stats = &stats.plastic;
    }
    else if (material == Material::Metal)
    {
        texture = &metal_texture;
        block_stats = &stats.metal;
    }

    Block* block{new Block{*texture, tile_map.position_of(row, col), material, *block_stats}};
    objects.push_back(block);
    tile_map.set_block(row, col, block);
}

void World::add_valuable(int row, int col, Valuable_Type type)
{
    sf::Texture const* texture{&cap_texture};
    Valuable_Stats const* valuable_stats{&stats.cap};

    if (type == Valuable_Type::Can)
    {
        texture = &can_texture;
        valuable_stats = &stats.can;
    }
    else if (type == Valuable_Type::Cap)
    {
        texture = &cap_texture;
        valuable_stats = &stats.cap;
    }
    else if (type == Valuable_Type::Coin)
    {
        texture = &coin_texture;
        valuable_stats = &stats.coin;
    }
    else if (type == Valuable_Type::Watch)
    {
        texture = &watch_texture;
        valuable_stats = &stats.watch;
    }
    else if (type == Valuable_Type::Diamond)
    {
        texture = &diamond_texture;
        valuable_stats = &stats.diamond;
    }

    Valuable* valuable{new Valuable{*texture, tile_map.position_of(row, col), type, *valuable_stats}};
    objects.push_back(valuable);
    valuables.push_back(valuable);
}

void World::add_powerup(int row, int col, std::string type)
{
    sf::Texture const* texture{&coffee_texture};
    Powerup_Stats const* powerup_stats{&stats.cheese}; 
    if (type == "o")
    {
        texture = &cheese_texture;
        powerup_stats = &stats.cheese;
        Powerup* powerup{new Cheese{*texture, tile_map.position_of(row, col), *powerup_stats}};
        objects.push_back(powerup);
        powerups.push_back(powerup);
        return;
    }
    else if (type == "k")
    {
        texture = &coffee_texture;
        powerup_stats = &stats.coffee;
        Powerup* powerup{new Coffee{*texture, tile_map.position_of(row, col), *powerup_stats}};
        objects.push_back(powerup);
        powerups.push_back(powerup);
        return;
    }
    else if (type == "b")
    {
        texture = &beer_texture;
        powerup_stats = &stats.beer;
        Powerup* powerup{new Beer{*texture, tile_map.position_of(row, col), *powerup_stats}};
        objects.push_back(powerup);
        powerups.push_back(powerup);
        return;
    }
}

void World::add_buildings()
{
    shop_texture = load_texture("resources/textures/surface/shop.png");
    casino_texture = load_texture("resources/textures/surface/casino.png");

    float const margin{8.f};
    sf::Vector2f shop_size{shop_texture.getSize()};
    sf::Vector2f casino_size{casino_texture.getSize()};

    Shop* shop{new Shop{shop_texture, {margin, -shop_size.y}, stats.shop, stats.coffee.duration, stats.beer.duration,
                        Shop_Textures{coffee_texture, beer_texture, bomb_texture}}};
    Casino* casino{new Casino{casino_texture, {view_width - casino_size.x - margin, -casino_size.y}}};

    objects.push_back(shop);
    objects.push_back(casino);
    buildings.push_back(shop);
    buildings.push_back(casino);
}

void World::add_cockroach(int row, int col)
{
    sf::Vector2f position{tile_map.position_of(row, col) + sf::Vector2f{8.f, 8.f}};
    Cockroach* cockroach{new Cockroach{cockroach_texture, position, stats.cockroach}};
                            
    objects.push_back(cockroach);
    enemies.push_back(cockroach);
}

void World::spawn_drunk_student()
{
    sf::Vector2 position{tile_map.position_of(0, 0) + sf::Vector2{8.f, -8.f}};

    drunk_student = new Drunk_Student{drunk_student_texture, position,
                                     Drunk_Student_Stats{}, *this,
                                     bottle_texture};

    objects.push_back(drunk_student);
    enemies.push_back(drunk_student);
}

void World::update_drunk_student(float dt)
{
      std::uniform_real_distribution<float> roll{0.f, 1.f};

    if (drunk_student == nullptr)
    {
        if (roll(random_engine) < stats.drunk_student.spawn_chance * dt)
        {
            spawn_drunk_student();
        }
    }
    
    else if (drunk_student->on_map())
    {
        remove_drunk_student();
    }
}

void World::remove_drunk_student()
{
    if (drunk_student != nullptr)
    {
        objects.erase(std::remove(objects.begin(), objects.end(), drunk_student), objects.end());
        enemies.erase(std::remove(enemies.begin(), enemies.end(), drunk_student), enemies.end());

        delete drunk_student;

        drunk_student = nullptr;
    }
    
}


void World::move_and_collide(Moving_Object& object, float dt)
{
    object.move_x(dt);
    resolve_x(object);
    object.move_y(dt);
    resolve_y(object);
    

}

Tile_Range World::tiles_covered(sf::FloatRect const& bounds) const
{
    float left{bounds.left};
    float right{left + bounds.width};
    float top{bounds.top};
    float bottom{top + bounds.height};
    sf::Vector2i first{tile_map.tile_at(sf::Vector2f{left + epsilon, top + epsilon})};
    sf::Vector2i last{tile_map.tile_at(sf::Vector2f{right - epsilon, bottom - epsilon})};
    Tile_Range range{};
    range.first_row = first.y;
    range.first_col = first.x;
    range.last_row = last.y;
    range.last_col = last.x;
    return range;
}

void World::resolve_y(Moving_Object& object)
{
    sf::FloatRect bounds{object.get_bounds()};
    Tile_Range range{tiles_covered(bounds)};
    float velocity_y{object.get_velocity().y};
    if(velocity_y > 0)
    {
        for(int col{range.first_col}; col <= range.last_col; ++col)
        {
            if(tile_map.is_solid(range.last_row, col))
            {
                float tile_top{tile_map.position_of(range.last_row, col).y};
                float depth{(bounds.top + bounds.height) - tile_top};
                object.shift(sf::Vector2f(0.f, -depth));
                object.stop_y();
                return;
            }
        }
    }

    else if(velocity_y < 0)
    {
        for(int col{range.first_col}; col <= range.last_col; ++col)
        {
            if(tile_map.is_solid(range.first_row, col))
            {
                float tile_bottom{tile_map.position_of(range.first_row, col).y + Tile_Map::tile_size};
                float depth{(tile_bottom) - bounds.top};
                object.shift(sf::Vector2f(0.f, depth));
                object.stop_y();
                return;
            }
        }
    }
}


void World::resolve_x(Moving_Object& object)
{
    sf::FloatRect bounds{object.get_bounds()};
    Tile_Range range{tiles_covered(bounds)};
    float velocity_x{object.get_velocity().x};
    if(velocity_x > 0)
    {
        for(int row{range.first_row}; row <= range.last_row; ++row)
        {
            if(tile_map.is_solid(row, range.last_col))
            {
                float tile_left{tile_map.position_of(row, range.last_col).x};
                float depth{(bounds.left + bounds.width) - tile_left};
                object.shift(sf::Vector2f(-depth, 0.f));
                object.stop_x();
                return;
            }
        }
    }

    else if(velocity_x < 0)
    {
        for(int row{range.first_row}; row <= range.last_row; ++row)
        {
            if(tile_map.is_solid(row, range.first_col))
            {
                float tile_right{tile_map.position_of(row, range.first_col).x + Tile_Map::tile_size};
                float depth{(tile_right) - bounds.left};
                object.shift(sf::Vector2f(depth, 0.f));
                object.stop_x();
                return;
            }
        }
    }
}

//Dig grejer
sf::Vector2i World::tile_front_of_player() //Hjälpfunktion för att hitta target
{
   sf::FloatRect const bounds{player.get_bounds()};
    sf::Vector2f const center{bounds.left + bounds.width / 2.f,
                              bounds.top + bounds.height / 2.f};
    sf::Vector2f const direction{player.get_direction()};
    sf::Vector2f const target{center.x + direction.x * (bounds.width / 2.f + 1.f),
                              center.y + direction.y * (bounds.height / 2.f + 1.f)}; 

    return tile_map.tile_at(target);
}

void World::dig_at_player()
{
    sf::Vector2i const tile{tile_front_of_player()};
    Block* block{tile_map.block_at(tile.y, tile.x)};

    if(block == nullptr) {return;}

    block->hit(player.get_dig_damage());
    if(block->is_broken()) {remove_block(tile.y, tile.x);}
}

bool World::attack_enemies()
{
    //Tiles framför spelaren
   sf::Vector2i const tile{tile_front_of_player()};
   float const size{static_cast<float>(Tile_Map::tile_size)};
    sf::FloatRect const attack{tile_map.position_of(tile.y, tile.x), {size + 16.f, size}};

    //Skadar fiender
    bool hit{false};
    std::vector<Enemy*> dead_enemy{};

    for (Enemy* enemy : enemies) //Kollar om atacken är i range och skadar fenden
    {
        if (enemy->get_bounds().intersects(attack))
        {
            hit = true;
            enemy->take_damage(1);
            
            if (enemy->is_dead())
            {
                dead_enemy.push_back(enemy);
            }
        }
    }

    //Ta bort fienden
    for (Enemy* enemy : dead_enemy)
    {
        if (enemy == drunk_student)
        {
            drunk_student = nullptr;
        }

        enemies.erase(std::remove(enemies.begin(), enemies.end(), enemy), enemies.end());
        objects.erase(std::remove(objects.begin(), objects.end(), enemy), objects.end());
        delete enemy;
    }

    return hit;
}

void World::place_bomb(sf::Vector2f position)
{
    Bomb* bomb{new Bomb{bomb_texture, position, stats.bomb}};
    new_objects.push_back(bomb);
    bombs.push_back(bomb);
}

void World::update_bombs()
{
    std::vector<Bomb*> exploded{};
    for (Bomb* bomb : bombs)
    {
        if (bomb->has_exploded())
        {
            explode(*bomb);
            exploded.push_back(bomb);
        }
    }

    for (Bomb* bomb: exploded)
    {
        bombs.erase(std::remove(bombs.begin(), bombs.end(), bomb), bombs.end());
        objects.erase(std::remove(objects.begin(), objects.end(), bomb), objects.end());
        delete bomb;
    }
}

void World::explode(Bomb const& bomb)
{
    sf::FloatRect const b{bomb.get_bounds()};
    sf::Vector2f const center{b.left + b.width / 2.f, b.top + b.height / 2.f};
    sf::Vector2i const tile{tile_map.tile_at(center)};
    int const reach{static_cast<int>(std::ceil(bomb.get_radius()))};

    for (int row{tile.y - reach}; row <= tile.y + reach; row++)
    {
        for (int col{tile.x - reach}; col <= tile.x + reach; col++)
        {
            if (row < 0 || row >= Tile_Map::grid_height ||
                col < 0 || col >= Tile_Map::grid_width)
            {
                continue; // ifall bomben placeras i kanterna av kartan, gör inget för de tilesen
            }

            if (std::hypot(row - tile.y, col - tile.x) > bomb.get_radius())
            {
                continue; // rund sprängradie
            }

            Block* block{tile_map.block_at(row, col)};
            if (block == nullptr) continue;


            block ->hit(bomb.get_damage());
            if (block->is_broken()) remove_block(row, col);
        }
    }

    sf::Vector2f const diff{player.get_position() - center};
    if (std::hypot(diff.x, diff.y) / Tile_Map::tile_size <= bomb.get_radius())
    {
        player.hit(1);
    }
}

void World::collect_valuables()
{
    sf::FloatRect const player_bounds{player.get_bounds()};
    std::vector<Valuable*> picked{};

    for (Valuable* v : valuables)
    {
        if(v->get_bounds().intersects(player_bounds))
        {
            v->on_collision(player);
            if(v->is_picked_up())
            {
                picked.push_back(v);
            }
        }
    }

    for(Valuable* v : picked)
    {
        valuables.erase(std::remove(valuables.begin(), valuables.end(), v), valuables.end());
        objects.erase(std::remove(objects.begin(), objects.end(), v), objects.end());
        delete v;
    }
}

void World::collect_powerups()
{
    sf::FloatRect const player_bounds{player.get_bounds()};
    std::vector<Powerup*> picked{};

    for (Powerup* powerup : powerups)
    {
        if (powerup->get_bounds().intersects(player_bounds))
        {
            powerup->on_collision(player);
            if (powerup->is_picked_up())
            {
                picked.push_back(powerup);
            }
        }
    }
    for(Powerup* powerup : picked)
    {
        powerups.erase(std::remove(powerups.begin(), powerups.end(), powerup), powerups.end());
        objects.erase(std::remove(objects.begin(), objects.end(), powerup), objects.end());
        delete powerup;
    }

}


void World::remove_block(int row, int col)
{
    Block* block{tile_map.block_at(row, col)};
    if (block == nullptr) {return;}
    tile_map.set_block(row, col, nullptr);
    objects.erase(std::remove(objects.begin(), objects.end(), block), objects.end());
    delete block;
    tile_map.update_light();
}

void World::draw_darkness(sf::RenderWindow& window) const
{
    sf::RectangleShape shade {sf::Vector2f(static_cast<float>(Tile_Map::tile_size), static_cast<float>(Tile_Map::tile_size))};

    Tile_Range const range{tiles_covered(visible_area())};
    int const first_row{std::max(0, range.first_row)};
    int const last_row{std::min(Tile_Map::grid_height - 1, range.last_row)};

    for (int row{first_row} ; row <= last_row ; row++)
    {
        for (int col{0}; col < Tile_Map::grid_width; ++col)
        {
            float light {std::max(tile_map.light_at(row, col), lantern_light(row, col))};
            sf::Uint8 alpha{static_cast<sf::Uint8>((1.f - light) * 255.f)};
            shade.setPosition(tile_map.position_of(row, col));
            shade.setFillColor(sf::Color(0,0,0,alpha));
            window.draw(shade);

        }
    }

}



float World::lantern_light(int row, int col) const
{
    sf::Vector2f tile_position{tile_map.position_of(row, col) + sf::Vector2f{8.f, 8.f}};
    sf::Vector2f player_position{player.get_position()};

    float dx {tile_position.x - player_position.x};
    float dy {tile_position.y - player_position.y};

    float light_distance {std::hypot(dx, dy) / Tile_Map::tile_size};


    return std::max(0.f , 1 - light_distance / player.get_lantern_radius());



}


sf::FloatRect World::visible_area() const
{
    float const margin{static_cast<float>(Tile_Map::tile_size)};
    sf::Vector2f const size{camera.getSize()};
    sf::Vector2f const top_left{camera.getCenter() - size / 2.f};
    return sf::FloatRect{top_left.x - margin, top_left.y - margin,
                         size.x + 2 * margin, size.y + 2 * margin};
}