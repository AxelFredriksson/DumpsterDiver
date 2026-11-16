#ifndef CASINO_H
#define CASINO_H
#include "../building.h"

class Casino : public Building
{
    public:

    using Building::Building;

    void on_collision(Player& player) override;
    virtual std::unique_ptr<State> open_menu(Player& player) override;

    void bet(Player& player);
};

#endif