#ifndef DRUNK_STUDENT_H
#define DRUNK_STUDENT_H

#include "../Enemy.h"

struct drunk_student_stats
{
    float drunk_student_velocity {100.f};
    float throw_interval {10.f};
};

class Drunk_Student : public Enemy
{
    public:
    Drunk_Student(sf::Texture const& texture, sf::Vector2f position, 
                  drunk_student_stats const& stats);

    void update(float dt) override;
    void throw_bottle();

    protected:
    float drunk_student_velocity;
    float throw_interval;

}


#endif