#include "block.h"

Block::Block(sf::Texture const& texture, sf::Vector2f position, Material material, Block_Stats const& stats)
    : Static_Object{texture, position}, material{material},
    health{stats.health}

{}


void Block::hit(int damage)
{
    health = health - damage;
}

void Block::on_collision(Player&)
{
    //vad händer när e spelare går in i blocket
}

Material Block::get_material() const
{
    return material;
}

bool Block::is_broken() const
{
    return health <= 0;
}


