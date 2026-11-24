#ifndef SHOP_H
#define SHOP_H
#include <vector>
#include "../building.h"
#include "../../../../core/State.h"
#include "../../../Moving_Objects/Player/Player.h"

class Shop : public Building
{
    public:

    using Building::Building;

    void on_collision(Player& player) override;
    State* open_menu(Player& player, State& background) override;

    void sell(Player& player);
    void upgrade_backpack(Player& player);

    private:
    std::vector<int> prices{};

};

#endif