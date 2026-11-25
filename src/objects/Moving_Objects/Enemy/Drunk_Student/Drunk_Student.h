#ifndef DRUNK_STUDENT_H
#define DRUNK_STUDENT_H

#include "../Enemy.h"
#include "../../Bottle/Bottle.h"

class World; //Framåtdeklaration

struct Drunk_Student_Stats : Enemy_Stats
{
    float drunk_student_velocity {100.f};
    float throw_chance {3};
    Bottle_Stats bottle{};
};

class Drunk_Student : public Enemy
{
    public:
    Drunk_Student(sf::Texture const& texture, sf::Vector2f position, 
                  Drunk_Student_Stats const& stats, World& world,
                    sf::Texture const& bottle_texture);

    void update(float dt) override;

    private:
    void drop_bottle();

    float drunk_student_velocity;
    float throw_chance;

    World& world;
    sf::Texture const& bottle_texture;

};


#endif