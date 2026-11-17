#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "../Menu_state.h"

class Main_menu_state : public Menu_state
{
public:
    Main_menu_state();

private:
    int seed;
};

#endif