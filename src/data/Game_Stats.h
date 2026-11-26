#ifndef GAME_STATS_H
#define GAME_STATS_H

#include <string>
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Moving_Objects/Enemy/Cockroach/Cockroach.h"
#include "../objects/Moving_Objects/Enemy/Drunk_Student/Drunk_Student.h"
#include "../objects/Static_objects/Block/block.h"

struct Game_Settings
{
    float round_time{300.f};
};

struct Game_Stats
{
    Game_Settings game{};
    Player_Stats player{};
    Cockroach_Stats cockroach{};
    Drunk_Student_Stats drunk_student{};
    Block_Stats carton{};
    Block_Stats plastic{};
    Block_Stats metal{};
};

Game_Stats read_game_stats(std::string const& file_name);
Game_Stats const& game_stats();

#endif