#ifndef PAUSE_STATE_H
#define PAUSE_STATE_H

#include "../core/State.h"
#include "Game_state.h"
#include <SFML/Graphics.hpp>
#include <string>

class Pause_state : public State
{
public:
    Pause_state(Game_state& game_state);
    ~Pause_state() = default;

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    State* get_next_state() override;
    bool is_finished() const override;

    void resume();
    void quit();

private:
    Game_state& paused_game;
    bool finished;

    sf::Font font;
    sf::Text text;
};

#endif