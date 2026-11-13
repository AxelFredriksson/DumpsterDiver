#include "block.h"

Block::Block(sf::Texture const& texture, sf::Vector2f position, int health)
    : Static_Object{texture, position}, health{health}
{}

void Block::hit(int damage)
{
    health = health - damage;
}

void Block::on_collision(Player&)
{
    //vad händer när e spelare går in i blocket
}

//Här sätter vi styrkan för olika material

bool Block::is_broken() const
{
    return health <= 0;
}

Carton::Carton(sf::Texture const& texture, sf::Vector2f position)
    : Block{texture, position, 1}
{}

Plastic::Plastic(sf::Texture const& texture, sf::Vector2f position)
    : Block{texture, position, 2}
{}

Metal::Metal(sf::Texture const& texture, sf::Vector2f position)
    : Block{texture, position, 4}
{}

