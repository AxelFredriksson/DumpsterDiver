#ifndef GAME_STATS_H
#define GAME_STATS_H

#include <string>
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Moving_Objects/Enemy/Cockroach/Cockroach.h"
#include "../objects/Moving_Objects/Enemy/Drunk_Student/Drunk_Student.h"
#include "../objects/Static_objects/Block/block.h"
#include "../objects/Static_objects/Valuable/valuable.h"
#include "../objects/Static_objects/Powerup/powerup.h"
#include "../objects/Moving_Objects/Bomb/Bomb.h"
#include "../objects/Static_objects/Building/Shop/shop.h"

struct Game_Settings
{
    float round_time{300.f};
    int seed{-1};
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
    Valuable_Stats cap{};
    Valuable_Stats can{};
    Valuable_Stats coin{};
    Valuable_Stats watch{};
    Valuable_Stats diamond{};
    Powerup_Stats coffee{};
    Powerup_Stats beer{};
    Powerup_Stats cheese{};
    Bomb_Stats bomb{};
    Shop_Stats shop{};
}; 

Game_Stats read_game_stats(std::string const& file_name);
Game_Stats const& game_stats();

#endif