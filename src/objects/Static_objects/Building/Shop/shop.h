#ifndef SHOP_H
#define SHOP_H
#include <vector>
#include <string>
#include <functional>
#include "../building.h"
#include "../../../../core/State.h"
#include "../../../Moving_Objects/Player/Player.h"

struct Shop_Textures
{
    sf::Texture const& coffee;
    sf::Texture const& beer;
    sf::Texture const& bomb;
};

class Shop : public Building
{
public:
    Shop(sf::Texture const& texture, sf::Vector2f position, float coffee_duration, float beer_duration, 
         Shop_Textures const& icons);

    void on_collision(Player&) override;
    State* open_menu(Player& player, State& background) override;

    struct Item
    {
        std::string label;
        int price;
        std::function<bool(Player&)> effect;
    };

    std::vector<Item> const& get_items() const;
    bool buy(unsigned int i, Player& player);
    void sell(Player& player);

    void upgrade_backpack(Player& player, unsigned int slots);
    
private:
    std::vector<Item> items{};
};

#endif