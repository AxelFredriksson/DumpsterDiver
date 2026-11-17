#ifndef BLOCK_H
#define BLOCK_H
#include "../static_object.h"

enum class Material
{
    Carton,
    Plastic,
    Metal
};


class Block : public Static_Object
{
public:
    Block(sf::Texture const& texture, sf::Vector2f position, Material material);
    
    void hit(int damage);
    bool is_broken() const;
    void on_collision(Player& player) override;

    Material get_material() const;
protected:
    static int health_for(Material material);
    Material material;
    int health;
};




#endif