#ifndef GAME_OVER_STATE_H
#define GAME_OVER_STATE_H

#include "../core/State.h"
#include <SFML/Graphics.hpp>

class Game_over_state : public State
{
public:
    Game_over_state(int final_score);
    ~Game_over_state() = default;

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    State* get_next_state() override;
    bool is_finished() const override;

    void play_again();
    void to_menu();

private:
    int final_score;
    bool req_play_again;
    bool req_to_menu;

    sf::Font font;
    sf::Text text;
};

#endif