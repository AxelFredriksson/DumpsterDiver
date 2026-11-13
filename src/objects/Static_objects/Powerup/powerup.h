#ifndef POWERUP_H
#define POWERUP_H

#include "../static_object.h"

class Powerup : public Static_Object
{
public:
    Powerup(float duration);
    virtual ~Powerup() = default;

    virtual void activate(Player& player) = 0;
    float get_duration() const;

    void on_collision(Player& player) override;

protected:
    float duration;
};

class Coffee : public Powerup
{
public: 
    Coffee();
    void activate(Player& player) override;
};

class Beer : public Powerup
{
public: 
    Beer();
    void activate(Player& player) override;
};

class Cheese : public Powerup
{
public: 
    Cheese();
    void activate(Player& player) override;
};



#endif