#ifndef BLOCK_H
#define BLOCK_H
#include "../static_object.h"

class Block : public Static_Object
{
public:
    virtual ~Block() = default;
    void hit(int damage);
    bool is_broken() const;
    void on_collision(Player& player) override;

protected:
    Block(sf::Texture const& texture, sf::Vector2f position, int health);
    int health;
};

class Carton : public Block
{
public:
    Carton(sf::Texture const& texture, sf::Vector2f position);
};

class Plastic : public Block
{
public:
    Plastic(sf::Texture const& texture, sf::Vector2f position);
};

class Metal : public Block
{
public:
    Metal(sf::Texture const& texture, sf::Vector2f position);
};




#endif