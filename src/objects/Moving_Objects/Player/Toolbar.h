#ifndef TOOLBAR_H
#define TOOLBAR_H
#include <SFML/Graphics.hpp>


class Toolbar
{
public:
    Toolbar();

    int get_selected() const;

private:
    int selected;
    //vector<Tools> items;
    
};

#endif