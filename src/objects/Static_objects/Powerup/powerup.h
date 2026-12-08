#ifndef POWERUP_H
#define POWERUP_H

#include "../static_object.h"
struct Powerup_Stats
{
    float duration{0.f};

};


class Powerup : public Static_Object
{
public:
    Powerup(sf::Texture const& texture, sf::Vector2f position, Powerup_Stats const& stats);
    virtual ~Powerup() = default;

    virtual void activate(Player& player) = 0;
    float get_duration() const;

    void on_collision(Player& player) override;

    bool is_picked_up() const;

protected:
    float duration;
    bool picked_up;
};

class Coffee : public Powerup
{
public: 
    using Powerup::Powerup;
protected:
    void activate(Player& player) override;
};

class Beer : public Powerup
{
public: 
    using Powerup::Powerup;
protected:
    void activate(Player& player) override;
};

class Cheese : public Powerup
{
public: 
    using Powerup::Powerup;
protected:
    void activate(Player& player) override;
};



#endif