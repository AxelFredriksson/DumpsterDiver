#ifndef GAME_H
#define GAME_H

#include "State.h"
#include <stack>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

class Game
{
public:
    Game();
    ~Game();
    Game(Game const&) = delete;
    Game& operator=(Game const&) = delete;

    void handle(sf::Event const& event);
    void update(float dt);
    void run(sf::RenderWindow& window);
    void push_state(State* new_state);
    void pop_state();

    std::string top_state() const;
    int number_of_states() const;
    std::string print_states() const;

private:
    std::stack<State*> states;
    sf::Music music;
};

#endif