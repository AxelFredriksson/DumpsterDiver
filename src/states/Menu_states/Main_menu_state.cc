#include "Main_menu_state.h"
#include "Highscore_state.h"
#include "../Menu_state.h"
#include "../Game_state.h"
#include "../../UI/Menu_background.h"
#include <SFML/Graphics.hpp>

Main_menu_state::Main_menu_state()
    : Menu_state{"Main_menu_state"}, background{"resources/data/maps/map1.txt"}
{
    add("Start Game", [this]() {return new Game_state{"resources/data/maps/", Game_state::get_map()};});
    add("Highscores", [this](){return new Highscore_state{*this};});
    add("Quit", [this]() {finished = true; return nullptr;});
}

void Main_menu_state::update(float dt)
{
    background.update(dt);
    Menu_state::update(dt);
}

void Main_menu_state::draw(sf::RenderWindow& window)
{
    background.draw(window);
    draw_dim(window, 120);
    Menu_state::draw(window);
}