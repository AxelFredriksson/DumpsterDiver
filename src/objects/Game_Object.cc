#include "Game_Object.h"
#include <SFML/Graphics.hpp>

Game_Object::Game_Object(sf::Texture const& texture, sf::Vector2f position)
    : sprite{texture} 
{
    sprite.setPosition(position);
}

void Game_Object::draw(sf::RenderWindow& window) const
{
    window.draw(sprite);
}

sf::FloatRect Game_Object::get_bounds() const
{
    return sprite.getGlobalBounds();
}