#ifndef DRUNK_STUDENT_H
#define DRUNK_STUDENT_H

#include "../Enemy.h"
#include "../../Bottle/Bottle.h"

class World; //Framåtdeklaration

struct Drunk_Student_Stats : Enemy_Stats
{
    float drunk_student_velocity {40.f};
    float throw_chance {0.5};
    float spawn_chance{0.05f};
    float lifetime {15.f};
    Bottle_Stats bottle{};
};

class Drunk_Student : public Enemy
{
    public:
    Drunk_Student(sf::Texture const& texture, sf::Vector2f position, 
                  Drunk_Student_Stats const& stats, World& world,
                    sf::Texture const& bottle_texture);

    void update(float dt) override;
    bool on_map() const;
    

    private:
    void drop_bottle();

    float drunk_student_velocity;
    float throw_chance;
    float lifetime;

    Bottle_Stats bottle_stats;

    World& world;
    sf::Texture const& bottle_texture;

};


#endif