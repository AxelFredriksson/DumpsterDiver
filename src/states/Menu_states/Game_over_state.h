#ifndef GAME_OVER_STATE_H
#define GAME_OVER_STATE_H

#include "../Menu_state.h"

class Game_over_state : public Menu_state
{
public:
    Game_over_state(int final_score);
    
private:
    int final_score;
};

#endif