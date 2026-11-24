#ifndef SHOP_STATE_H
#define SHOP_STATE_H

#include "Menu_state.h"
#include "../core/State.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Shop;
class Player;

class Shop_state: public Menu_state
{
public:
    Shop_state(Shop& shop, Player& player, State& background);

    void handle(sf::Event const& event) override;
    void draw(sf::RenderWindow& window) override;

private:
    Shop& shop;
    Player& player;
    State& background;

    std::vector<int> prices;
    void add_item(std::string const& label, int string, Action action);
};

#endif