#include "Game.h"
#include "State.h"
#include "../states/Menu_states/Main_menu_state.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <sstream>
#include <stdexcept>
#include <string>

Game::Game()
    : states{}, music{}
{}

Game::~Game()
{
    while (!states.empty())
    {
        delete states.top();
        states.pop();
    }
}

void Game::handle(sf::Event const& event)
{
    if(!states.empty())
    {
        states.top()->handle(event);
    }
}

void Game::update(float delta)
{
    if (states.empty()) return;

    states.top()->update(delta);

    State* next{states.top()->get_next_state()};
    while (!states.empty() && states.top()->is_finished())
    {
        pop_state();
    }
    if (next)
    {
        push_state(next);
    }
}

// skriven med mycket inspiration från kodexemplena från föreläsning 8
void Game::run(sf::RenderWindow& window)
{
    State* base_menu{new Main_menu_state{}};
    push_state(base_menu);

    if (music.openFromFile("resources/audio/ljud.wav"))
    {
        music.setLoop(true);
        music.play();
    }
    else
    {
        std::cerr << "Kunde inte öppna resources/audio/ljud.wav" << std::endl;
    }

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
            else
            {
                handle(event);
            }
        }

        float dt{clock.restart().asSeconds()};
        if (dt > 0.05f) {dt = 0.05f;} // begränsa frameraten, 20fps, så att gubben inte blir för snabb
        update(dt);

        if (states.empty()) 
        {
            window.close();
            continue;
        }
        
        window.clear();
        states.top()->draw(window);
        window.display();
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

std::string Game::top_state() const
{
    if (states.empty())
    {
        throw std::logic_error("Game::top_state: Invalid index");
    }
    std::ostringstream ss{};
    ss << *states.top();
    return ss.str();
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