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

struct Shop_Stats
{
    int backpack_price{50};
    int backpack_slots{5};
    int tool_price{50};
    int bomb_price{30};
    int life_price{100};
    int coffee_price{15};
    int beer_price{15};
    int time_price{40};
    float time_amount{30.f};
};

class Shop : public Building
{
public:
    Shop(sf::Texture const& texture, sf::Vector2f position, Shop_Stats const& stats,
            float coffee_duration, float beer_duration, Shop_Textures const& icons);

    void on_collision(Player&) override;
    State* open_menu(Player& player, State& background) override;

    struct Item
    {
        std::string label;
        int price;
        std::function<bool(Player&)> effect;
        float price_increase{1.f};
    };

    std::vector<Item> const& get_items() const;
    bool buy(unsigned int i, Player& player);
    void sell(Player& player);
    int get_price(int i) const;

    // void upgrade_backpack(Player& player, unsigned int slots);
    
private:
    std::vector<Item> items{};
};

#endif