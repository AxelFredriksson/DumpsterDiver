#include "Game.h"
#include "State.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <sstream>
#include <stdexcept>
#include <string>

Game::Game()
    : states{}
{}

Game::~Game()
{
    while (!states.empty())
    {
        delete states.top();
        states.pop();
    }
}

// skriven med mycket inspiration från kodexemplena från föreläsning 8
void Game::run(sf::RenderWindow& window)
{
    sf::Clock clock{};
    while (window.isOpen())
    {
        sf::Event event{};
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (!states.empty())
            {
                states.top()->handle(event);
            }
        }

        if (!states.empty())
        {
            states.top()->update(clock.restart().asSeconds());
            window.clear();
            states.top()->draw(window);
            window.display();
        }

        State* next{nullptr};

        while (!states.empty() && states.top()->is_finished())
        {
            next = states.top()->get_next_state();
            pop_state();
        }
        if(next)
        {
            push_state(next);
        }
    }
}

void Game::push_state(State* new_state)
{
    states.push(new_state);
}

void Game::pop_state()
{
    if (states.empty())
    {
        throw std::logic_error("Game::pop_state: Invalid index");
    }
    State* temp{states.top()};
    states.pop();
    delete temp;
}

State* Game::top_state() const
{
    if (states.empty())
    {
        throw std::logic_error("Game::top_state: Invalid index");
    }
    return states.top();
}

int Game::number_of_states() const
{
    return states.size();
}

std::string Game::print_states() const
{
    std::stack<State*> copy{states};
    std::ostringstream oss{};

    while (!copy.empty())
    {
        oss << *copy.top();
        if (copy.size() > 1)
        {
            oss << ", ";
        }
        copy.pop();
    }

    return oss.str();
}