#ifndef CASINO_STATE_H
#define CASINO_STATE_H

#include "Menu_state.h"
#include "../core/State.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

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

    sf::Color const purple{62, 0, 62};
    sf::Color const button_border{124, 0, 124};
    sf::Vector2f const box_size{320.f, 80.f};
    sf::Vector2f const button_size{112.f, 48.f};
    float const button_gap{16.f};
    std::vector<std::string> const button_labels{"+10", "+50", "+100", "x2", "MAX"};

    int draw_betbox(sf::RenderWindow& window, float mid, float y) const;
    int draw_coin(sf::RenderWindow& window, float mid, float y) const;
    void draw_result(sf::RenderWindow& window, float mid, float y) const;
    void draw_buttons(sf::RenderWindow& window, float mid, float bottom) const;
};

#endif