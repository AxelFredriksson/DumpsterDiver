#ifndef GAME_H
#define GAME_H

#include "State.h"
#include "Game.h"
#include <stack>
#include <SFML/Graphics.hpp>
#include <sstream>

class Game
{
public:
    Game();
    ~Game();
    Game(Game const&) = delete;
    Game& operator=(Game const&) = delete;

    void run(sf::RenderWindow& window);
    void push_state(State* new_state);
    void pop_state();

    State* top_state() const;
    int number_of_states() const;
    std::ostringstream print_states() const;

private:
    std::stack<State*> states;
};

#endif