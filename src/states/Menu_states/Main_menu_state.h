#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "../Menu_state.h"
#include "../../UI/Menu_background.h"
#include <SFML/Graphics.hpp>

class Main_menu_state : public Menu_state
{
public:
    Main_menu_state();

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;

private:
    int seed;
    Menu_background background;
};

#endif