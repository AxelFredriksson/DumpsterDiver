#include "block.h"

Block::Block(int health)
    : health{health}
{}

void Block::hit(int damage)
{
    health = health - damage;
}

void Block::on_collision(Player& player)
{
    //vad händer när e spelare går in i blocket
}

//Här sätter vi styrkan för olika material

bool Block::is_broken() const
{
    return health <= 0;
}

Carton::Carton()
    : Block{1}
{}

Plastic::Plastic()
    : Block{2}
{}

Metal::Metal()
    : Block{4}
{}

