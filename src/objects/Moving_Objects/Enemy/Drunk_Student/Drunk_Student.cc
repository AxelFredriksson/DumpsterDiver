#include "Drunk_Student.h"
#include "../../../../world/World.h"
#include "../../Bottle/Bottle.h"

#include <random>

Drunk_Student::Drunk_Student(sf::Texture const& texture, 
                            sf::Vector2f position, 
                            Drunk_Student_Stats const& stats,
                            World& world, sf::Texture const& bottle_texture)
    : Enemy {texture, position, stats}, 
            drunk_student_velocity {stats.drunk_student_velocity},
            throw_chance {stats.throw_chance}, world {world},
            bottle_texture {bottle_texture}
    {
        sprite.setOrigin(8.f, 8.f);
        sprite.setScale(0.05f, 0.05f);
    }

void Drunk_Student::update(float dt)
{

    static std::mt19937 engine{std::random_device{}()};
    std::uniform_real_distribution<float> roll{0.f, 1.f};

    if (roll(engine) < throw_chance * dt)
    {
      drop_bottle();  
    }

    if(sprite.getPosition().x == 160.f)
    {
        velocity.x = drunk_student_velocity;
        sprite.setScale(0.05f, 0.05f);
    }
    if(sprite.getPosition().x <= 20.f)
    {
        velocity.x = drunk_student_velocity;
        sprite.setScale(0.05f, 0.05f);
    }

    if(sprite.getPosition().x >= 300.f)
    {
        velocity.x = -drunk_student_velocity;
        sprite.setScale(-0.05f, 0.05f);
    }
    
    move(dt);
}

void Drunk_Student::drop_bottle()
{
    world.add_object(new Bottle{bottle_texture, sprite.getPosition(), 
                                Bottle_Stats{}});
}