#ifndef HIGHSCORE_STATE_H
#define HIGHSCORE_STATE_H

#include "../Menu_state.h"
#include "../../data/Highscore.h"
#include <SFML/Graphics.hpp>

class Highscore_state : public Menu_state
{
public:
    explicit Highscore_state(State& background);
    void handle(sf::Event const& event) override;
    void draw(sf::RenderWindow& window) override;

private:
    State& background;
    Highscore highscore;

    sf::Color const purple{60, 20, 80};
    float const row_height{36.f};
    unsigned int const text_size{24};
};

#endif
