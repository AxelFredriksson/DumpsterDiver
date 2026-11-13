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
    Block(int health);
    int health;
};

class Carton : public Block
{
public:
    Carton();
};

class Plastic : public Block
{
public:
    Plastic();
};

class Metal : public Block
{
public:
    Metal();
};




#endif