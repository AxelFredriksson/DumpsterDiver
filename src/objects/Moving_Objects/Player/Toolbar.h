#ifndef TOOLBAR_H
#define TOOLBAR_H
#include "./Tools/Tool.h"
#include <SFML/Graphics.hpp>
#include <vector>   

class Toolbar
{
public:
    Toolbar();
    ~Toolbar();

    int get_selected_slot() const;
    Tool* get_selected_tool() const;
    void select(int i);
    void remove_empty();
    bool add(Tool* tool);
    Tool* get_tool(int n) const;

private:
    int selected;
    int const slots{5};
    std::vector<Tool*> tools;
    
};

#endif