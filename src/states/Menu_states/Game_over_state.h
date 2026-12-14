#ifndef GAME_OVER_STATE_H
#define GAME_OVER_STATE_H

#include "../Menu_state.h"
#include "../Game_state.h"
#include <SFML/Graphics.hpp>

class Game_over_state : public Menu_state
{
public:
    Game_over_state(int final_score, Game_state& ended_game);

    void draw(sf::RenderWindow& window) override;
    void quit_game();
    
private:
    int final_score;
    Game_state& ended_game;
    int placement;
};

#endif