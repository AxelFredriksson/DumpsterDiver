#ifndef CASINO_H
#define CASINO_H
#include <random>
#include "../building.h"
#include "../../../../core/State.h"

class Casino : public Building
{
public:
    Casino(sf::Texture const& texture, sf::Vector2f position, float win_chance = 0.5f, unsigned int seed = std::random_device{}());

    void on_collision(Player& player) override;
    State* open_menu(Player& player, State& background) override;

    int bet(int amount);
    int play(Player& player, int amount);

private:
    bool roll();
    float win_chance;
    std::mt19937 generator;
};

#endif