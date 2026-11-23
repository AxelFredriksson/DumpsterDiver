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

class Valuable : public Static_Object
{
public:
    Valuable(sf::Texture const& texture, sf::Vector2f position, Valuable_Type type);

    void on_collision(Player& player) override;

    int get_value() const;
    Valuable_Type get_type() const;

protected:
    static int value_for(Valuable_Type type);
    Valuable_Type type;
    int value;
};

#endif
