#ifndef SHOP_H
#define SHOP_H
#include "../building.h"

class Shop : public Building
{
    public:

    using Building::Building;

    void on_collision(Player& player) override;
    virtual std::unique_ptr<State> open_menu(Player& player) override;

    void sell(Player& player);
    void buy_upgrade(Player& player);

};

#endif