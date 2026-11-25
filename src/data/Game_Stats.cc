#include "Game_Stats.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

static void read_game_settings(std::string const& key, std::istringstream& iss, Game_Settings& s)
{
    if(key == "round_time")
    {
        iss >> s.round_time;
    }
    else
    {
        throw std::runtime_error("Inläsning av round_time felaktik.");
    }
}

static void read_player_stat(std::string const& key, std::istringstream& iss, Player_Stats& s)
{
    if (key == "gravity") {iss >> s.gravity;}
    else if (key == "uses_gravity") {iss >> s.uses_gravity;}
    else if (key == "walk_speed") {iss >> s.walk_speed;}
    else if (key == "climb_speed") {iss >> s.climb_speed;}
    else if (key == "jump_speed") {iss >> s.jump_speed;}
    else if (key == "lives") {iss >> s.lives;}
    else if (key == "buff_time") {iss >> s.buff_time;}
    else if (key == "start_pos") {iss >> s.start_pos.x >> s.start_pos.y;}
    else if (key == "backpack_capacity") {iss >> s.backpack_capacity;}
    else
    {
        throw std::runtime_error{"Okänd egenskap för player: " + key};
    }
}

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