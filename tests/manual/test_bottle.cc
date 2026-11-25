#include "src/objects/Moving_Objects/Bottle/Bottle.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window{sf::VideoMode{320, 180}, "Cockroach-test"};
    window.setFramerateLimit(60);

    sf::Texture texture;   
    if (!texture.loadFromFile("resources/textures/enemy/bottle.png"))
        return 1;

    Bottle_Stats stats{};
    stats.uses_gravity = true;
    stats.damage = 1;
    stats.lifetime = 100.f;

    Bottle bottle{texture, {160.f, 20.f}, stats};
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt{clock.restart().asSeconds()};
        sf::Event event;
        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed)
                window.close();

        bottle.update(dt);

        window.clear();
        bottle.draw(window);
        window.display();
    }
}