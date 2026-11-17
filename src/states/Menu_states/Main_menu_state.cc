#include "Main_menu_state.h"
#include "../Menu_state.h"
#include "../Game_state.h"

Main_menu_state::Main_menu_state()
    : Menu_state{"Main_menu_state"}, seed{1}
{
    add("Start Game", [this]() {return new Game_state{"resources/data/maps/", seed};});
    add("Quit", [this]() {finished = true; return nullptr;});
}