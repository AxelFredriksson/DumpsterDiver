#ifndef STATE_H
#define STATE_H

#include <SFML/Graphics.hpp>
#include <string>
#include <ostream>

class State
{
public:
    State(std::string const& name);
    virtual ~State() = default;

    virtual void handle(sf::Event const& event) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual State* get_next_state() = 0;
    virtual bool is_finished() const = 0;
    virtual bool update_in_background(float dt);
    
    std::string get_name() const;

protected:
    std::string name;
};

std::ostream& operator<<(std::ostream& os, State const& s);

#endif