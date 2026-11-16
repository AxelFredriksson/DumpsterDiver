#ifndef MENU_STATE_H
#define MENU_STATE_H

#include "../core/State.h"
#include <SFML/Graphics.hpp>
#include <string>

class Menu_state : public State
{
public:
    Menu_state();
    ~Menu_state() = default;

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    State* get_next_state() override;
    bool is_finished() const override;

    void start_game();

private:
    int seed;
    bool game_requested;

    sf::Font font;
    sf::Text text;
};

#endif