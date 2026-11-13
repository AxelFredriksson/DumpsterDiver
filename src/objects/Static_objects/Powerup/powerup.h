#ifndef POWERUP_H
#define POWERUP_H

#include "../static_object.h"

class Powerup : public Static_Object
{
public:
    Powerup(sf::Texture const& texture, sf::Vector2f position, float duration);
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
    Coffee(sf::Texture const& texture, sf::Vector2f position);
    void activate(Player& player) override;
};

class Beer : public Powerup
{
public: 
    Beer(sf::Texture const& texture, sf::Vector2f position);
    void activate(Player& player) override;
};

class Cheese : public Powerup
{
public: 
    Cheese(sf::Texture const& texture, sf::Vector2f position);
    void activate(Player& player) override;
};



#endif