#include "Toolbar.h"

Toolbar::Toolbar() 
    : selected{0}, tools{}
{}

int Toolbar::get_selected_slot() const
{
    return selected;
}

Tool* Toolbar::get_selected_tool() const
{
    return tools[selected];
}

void Toolbar::select(int i)
{
    if (i >= 0 && i < 5)
    {
        selected = i;
    }
}

void Toolbar::remove_empty()
{
    if (tools[selected]->is_empty())
    {
        tools.erase(tools.begin() - selected);
    }
}

void Toolbar::add(Tool* tool)
{
    tools.push_back(tool);
}

Tool* Toolbar::get_tool(int n) const
{
    if (n >= 0 && n < static_cast<int>(tools.size()))
    {
        return tools[n];
    }
    return nullptr;
}