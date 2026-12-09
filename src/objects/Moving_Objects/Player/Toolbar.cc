#include "Toolbar.h"

Toolbar::Toolbar() 
    : selected{0}, tools{}
{}

Toolbar::~Toolbar()
{
    for (Tool* t : tools)
    {
        delete t;
    }
}

int Toolbar::get_selected_slot() const
{
    return selected;
}

Tool* Toolbar::get_selected_tool() const
{
    return get_tool(selected);
}

void Toolbar::select(int i)
{
    if (i >= 0 && i < slots)
    {
        selected = i;
    }
}

void Toolbar::remove_empty()
{
    Tool* tool{get_selected_tool()};
    if (tool != nullptr && tool->is_empty())
    {
        delete tool;
        tools.erase(tools.begin() + selected);
        if (selected > 0) selected--;
    }
}

bool Toolbar::add(Tool* tool)
{
    for (Tool* existing : tools)
    {
        if (typeid(*existing) == typeid(*tool))
        {
            existing->add_count(tool->get_count());
            delete tool;
            return true;
        }
    }

    if (static_cast<int>(tools.size()) >= slots)
    {
        delete tool;
        return false;
    }
    tools.push_back(tool);
    return true;
}

Tool* Toolbar::get_tool(int n) const
{
    if (n >= 0 && n < static_cast<int>(tools.size()))
    {
        return tools[n];
    }
    return nullptr;
}