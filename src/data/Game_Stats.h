#ifndef GAME_STATS_H
#define GAME_STATS_H

#include <string>
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Moving_Objects/Enemy/Enemy.h"

struct Game_Settings
{
    float round_time{300.f};
};

struct Game_Stats
{
    Game_Settings game{};
    Player_Stats player{};
    Enemy_Stats cockroach{};
    Enemy_Stats drunk_student{};
};

Game_Stats read_game_stats(std::string const& file_name);
Game_Stats const& game_stats();

#endif