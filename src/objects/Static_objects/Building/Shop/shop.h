#ifndef SHOP_H
#define SHOP_H
#include <vector>
#include "../building.h"

class Shop : public Building
{
    public:

    using Building::Building;

    void on_collision(Player& player) override;
    std::unique_ptr<State> open_menu(Player& player) override;

    void sell(Player& player);
    void buy_upgrade(Player& player);

    private:
    std::vector<int> prices{};

};

#endif