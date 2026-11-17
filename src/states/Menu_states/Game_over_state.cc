#include "Game_over_state.h"
#include "../Game_state.h"
#include "Main_menu_state.h"

Game_over_state::Game_over_state(int final_score)
    : Menu_state{"Game_over_state"}, final_score{final_score}
{
    add("Play again", [this]() {finished = true; return new Game_state{"resources/data/maps/", 1};});
    add("Quit", [this]() {finished = true; return nullptr;});
}