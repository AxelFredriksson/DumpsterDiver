#ifndef VALUABLE_H
#define VALUABLE_H
#include "../static_object.h"

enum class Valuable_Type
{
    Cap,
    Can,
    Coin,
    Watch,
    Diamond
};

struct Valuable_Stats
{
    int value{1};
};


class Valuable : public Static_Object
{
public:
    Valuable(sf::Texture const& texture, sf::Vector2f position, Valuable_Type type, Valuable_Stats const& stats);

    void on_collision(Player& player) override;

    int get_value() const;
    Valuable_Type get_type() const;
    bool is_picked_up() const;

protected:

    Valuable_Type type;
    int value;
    bool picked_up;
};

#endif
