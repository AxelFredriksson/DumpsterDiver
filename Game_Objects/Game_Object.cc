#include "Game_Objects/Game_Object.h"

Game_Object::Game_Object(sf::Texture const& texture, sf::Vector2f position)
    : sprite{texture} 
{
    sprite.setPosition(position);
}

void Game_Object::draw(sf::RenderWindow& window) const
{
    window.draw(sprite);
}