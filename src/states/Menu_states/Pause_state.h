#ifndef PAUSE_STATE_H
#define PAUSE_STATE_H

#include "../Menu_state.h"
#include "../Game_state.h"

class Pause_state : public Menu_state
{
public:
    Pause_state(Game_state& game_state);

    void draw(sf::RenderWindow& window) override;
    void resume();
    void quit();

private:
    Game_state& paused_game;
};

#endif