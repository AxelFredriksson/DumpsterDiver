#include "State.h"
#include <string>
#include <ostream>

State::State(std::string const& name)
    : name{name}
{}

std::string State::get_name() const
{
    return name;
}

bool State::update_in_background(float dt)
{
    return true;
}

std::ostream& operator<<(std::ostream& os, State const& s)
{
    return os << s.get_name();
}