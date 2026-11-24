#include "Drunk_Student.h"
#include "../../../../world/World.h"
#include "../../Bottle/Bottle.h"

Drunk_Student::Drunk_Student(sf::Texture const& texture, 
                            sf::Vector2f position, 
                            Drunk_Student_Stats const& stats,
                            World& world)
    : Enemy {texture, position, stats}, 
            drunk_student_velocity {stats.drunk_student_velocity},
            throw_interval {stats.throw_interval}, world {world}
    {
        sprite.setOrigin(8.f, 8.f);
        sprite.setScale(0.05f, 0.05f);
    }

void Drunk_Student::update(float dt)
{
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

void Drunk_Student::throw_bottle()
{
    
}