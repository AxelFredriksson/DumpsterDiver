#ifndef BLOCK_H
#define BLOCK_H
#include "../static_object.h"

enum class Material
{
    Carton,
    Plastic,
    Metal
};

struct Block_Stats
{
    int health{1};
};


class Block : public Static_Object
{
public:
    Block(sf::Texture const& texture, sf::Vector2f position, 
            Material material, Block_Stats const& stats);
    
    void hit(int damage);
    bool is_broken() const;
    void on_collision(Player& player) override;

    Material get_material() const;
protected:
    Material material;
    int health;
};




#endif