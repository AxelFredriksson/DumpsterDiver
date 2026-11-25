#ifndef CASINO_STATE_H
#define CASINO_STATE_H

#include "Menu_state.h"
#include "../core/State.h"
#include <SFML/Graphics.hpp>

class Casino;
class Player;

class Casino_state: public Menu_state
{
public:
    Casino_state(Casino& casino, Player& player, State& background);

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    Casino& casino;
    Player& player;
    State& background;
    int bet_amount;

    bool spinning;
    float spin_timer;
    std::string result_text;
    float spin_time;
    int pending_payout;
    bool won;
    sf::Texture coin_texture;

    int last_selected;
    float flash_timer;
};

#endif