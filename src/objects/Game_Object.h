#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H
#include <SFML/Graphics.hpp>

class Game_Object 
{
public:
    Game_Object(sf::Texture const& texture, sf::Vector2f position);
    virtual ~Game_Object() = default;

    virtual void update(float dt) = 0;
    void draw(sf::RenderWindow& window) const;
    virtual sf::FloatRect get_bounds() const;

protected:
    sf::Sprite sprite;

};

#endif
