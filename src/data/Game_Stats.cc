#include "Game_Stats.h"

#include <fstream>
#include <sstream>
#include <stdexcept>


//Inläsning av settings
static void read_game_settings(std::string const& key, std::istringstream& iss, Game_Settings& s)
{
    if(key == "round_time") {iss >> s.round_time;}
    else if (key == "seed") {iss >> s.seed;}
    else {throw std::runtime_error("Inläsning av round_time felaktik.");};
}

//Inläsning av moving objects nedan gemensamma egenskaper
static bool read_moving_stat(std::string const& key, std::istringstream& iss, Moving_Stats& s)
{
    if (key == "gravity") {iss >> s.gravity; return true;}
    if (key == "uses_gravity") {iss >> s.uses_gravity; return true;}
    return false;
}

//Inläsnig för player
static void read_player_stat(std::string const& key, std::istringstream& iss, Player_Stats& s)
{
    if (read_moving_stat(key, iss, s)) {return;}
    else if (key == "walk_speed") {iss >> s.walk_speed;}
    else if (key == "climb_speed") {iss >> s.climb_speed;}
    else if (key == "jump_speed") {iss >> s.jump_speed;}
    else if (key == "lives") {iss >> s.lives;}
    else if (key == "start_pos") {iss >> s.start_pos.x >> s.start_pos.y;}
    else if (key == "backpack_capacity") {iss >> s.backpack_capacity;}
    else if (key == "climb_time") {iss >> s.climb_time;}
    else if (key == "ladder_climb_boost") {iss >> s.ladder_climb_boost;}
    else if (key == "dig_time") {iss >> s.dig_time;}
    else if (key == "dig_damage") {iss >> s.dig_damage;}
    else if (key == "lantern_radius") {iss >> s.lantern_radius;}
    else if (key == "max_lives") {iss >> s.max_lives;}
    else if (key == "invincible_time") {iss >> s.invincible_time;}
    else if (key == "speed_boost") {iss >> s.speed_boost;}
    else if (key == "dig_boost") {iss >> s.dig_boost;}
    else if (key == "tool_boost") {iss >> s.tool_boost;}
    else if (key == "max_tool_level") {iss >> s.max_tool_level;}
    else {throw std::runtime_error{"Okänd egenskap för player: " + key};}
}

//Inläsning gemensam för enemies
static bool read_enemy_stat(std::string const& key, std::istringstream& iss, Enemy_Stats& s)
{
    if (read_moving_stat(key, iss, s)) {return true;}
    if (key == "damage") {iss >> s.enemy_damage; return true;}
    if (key == "health") {iss >> s.enemy_health; return true;}
    return false;
}

//Inläsning för cockroach
static void read_cockroach_stat(std::string const& key, std::istringstream& iss, Cockroach_Stats& s)
{
    if (read_enemy_stat(key, iss, s)) {return;}
    if (key == "speed") {iss >> s.cockroach_velocity;}
    else {throw std::runtime_error{"Okänd egenskap för cockroach: " + key};}
}

//Inläsning för den fulla stundenten
static void read_drunk_student_stat(std::string const& key, std::istringstream& iss, Drunk_Student_Stats& s)
{
    if (read_enemy_stat(key, iss, s)) {return;}
    if (key == "speed") {iss >> s.drunk_student_velocity;}
    else if (key == "throw_chance") {iss >> s.throw_chance;}
    else if (key == "spawn_chance") {iss >> s.spawn_chance;}
    else if (key == "lifetime") {iss >> s.lifetime;}
    else {throw std::runtime_error{"Okänd egenskap för drunk_student: " + key};}
}

//Inläsning för flaskan
static void read_bottle_stat(std::string const& key, std::istringstream& iss, Bottle_Stats& s)
{
    if (read_moving_stat(key, iss, s)) {return;}
    if (key == "damage") {iss >> s.damage;}
    else {throw std::runtime_error{"Okänd egenskap för bottle: " + key};}
}

static void read_bomb_stats(std::string const& key, std::istringstream& iss, Bomb_Stats& s)
{
    if (read_moving_stat(key, iss, s)) {return;}
    if (key == "fuse_time") {iss >> s.fuse_time;}
    else if (key == "radius") {iss >> s.radius;}
    else if (key == "damage") {iss >> s.damage;}
    else {throw std::runtime_error{"Okänd egenskap för bomb: " + key};}
}

//===============================================================================
//Inläsning för statiska objekt
//Inläsning för block
static void read_block_stat(std::string const& key, std::istringstream& iss, Block_Stats& s)
{
    if (key == "health") {iss >> s.health;}
    else {throw std::runtime_error{"Okänd egenskap för block: " + key};}
}

//Inläsning för valuables
static void read_valuable_stat(std::string const& key, std::istringstream& iss, Valuable_Stats& s)
{
    if (key == "value") {iss >> s.value;}
    else {throw std::runtime_error{"Okänd egenskap för valuable: " + key};}
}

//Inläsning för powerups
static void read_powerup_stat(std::string const& key, std::istringstream& iss, Powerup_Stats& s)
{
    if (key == "duration") {iss >> s.duration;}
    else {throw std::runtime_error{"Okänd egenskap för powerup: " + key};}
}

//Inläsning för shop
static void read_shop_stat(std::string const& key, std::istringstream& iss, Shop_Stats& s)
{
    if      (key == "backpack_price") {iss >> s.backpack_price;}
    else if (key == "backpack_slots") {iss >> s.backpack_slots;}
    else if (key == "tool_price")     {iss >> s.tool_price;}
    else if (key == "bomb_price")     {iss >> s.bomb_price;}
    else if (key == "life_price")     {iss >> s.life_price;}
    else if (key == "coffee_price")   {iss >> s.coffee_price;}
    else if (key == "beer_price")     {iss >> s.beer_price;}
    else if (key == "time_price")  {iss >> s.time_price;}
    else if (key == "time_amount") {iss >> s.time_amount;}
    else {throw std::runtime_error{"Okänd egenskap för shop: " + key};}
}

//=============================================================================
//Huvud funktionen som loopar över rader i game_stats.txt
Game_Stats read_game_stats(std::string const& file_name)
{
    std::ifstream input{file_name};
    if(!input){throw std::runtime_error("Kunde ej läsa stats filen.");}

    Game_Stats stats{};
    std::string line{};
    int line_num{0};

    while (std::getline(input, line))
    {
        ++line_num;

        if(line.empty() || line[0] == '#') {continue;}

        std::istringstream iss{line};
        std::string type{};
        std::string key{};
        iss >> type >> key;

        if(type == "game"){read_game_settings(key, iss, stats.game);}
        else if(type == "player"){read_player_stat(key,iss, stats.player);}
        else if (type == "cockroach") {read_cockroach_stat(key, iss, stats.cockroach);}
        else if (type == "drunk_student") {read_drunk_student_stat(key, iss, stats.drunk_student);}
        else if (type == "bottle") {read_bottle_stat(key, iss, stats.drunk_student.bottle);}
        else if (type == "carton") {read_block_stat(key, iss, stats.carton);}
        else if (type == "plastic") {read_block_stat(key, iss, stats.plastic);}
        else if (type == "metal") {read_block_stat(key, iss, stats.metal);}
        else if (type == "cap") {read_valuable_stat(key, iss, stats.cap);}
        else if (type == "can") {read_valuable_stat(key, iss, stats.can);}
        else if (type == "coin") {read_valuable_stat(key, iss, stats.coin);}
        else if (type == "watch") {read_valuable_stat(key, iss, stats.watch);}
        else if (type == "diamond") {read_valuable_stat(key, iss, stats.diamond);}
        else if (type == "coffee") {read_powerup_stat(key, iss, stats.coffee);}
        else if (type == "cheese") {read_powerup_stat(key, iss, stats.cheese);}
        else if (type == "beer") {read_powerup_stat(key, iss, stats.beer);}
        else if (type == "bomb") {read_bomb_stats(key, iss, stats.bomb);}
        else if (type == "shop") {read_shop_stat(key, iss, stats.shop);}
        else
        {
            throw std::runtime_error{"Ökänd typ " + type};
        }

        if(!iss)
        {
            throw std::runtime_error("Felaktigt värde p en rad, felstaving i filen?");
        }

    }
    return stats;
}


Game_Stats const& game_stats()
{
    static Game_Stats const stats{read_game_stats("resources/data/game_stats.txt")};
    return stats;
}

