#include "block.h"

Block::Block(sf::Texture const& texture, sf::Vector2f position, Material material)
    : Static_Object{texture, position}, material{material},
    health{health_for(material)}

{}





int Block::health_for(Material material)
{
    switch (material)
    {
    case Material::Carton: return 1;
    case Material::Plastic: return 2;
    case Material::Metal: return 4;
    }
    return 1;
}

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


