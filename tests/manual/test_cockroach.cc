#include "src/objects/Moving_Objects/Enemy/Cockroach/Cockroach.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window{sf::VideoMode{320, 180}, "Cockroach-test"};
    window.setFramerateLimit(60);

    sf::Texture texture;   
    if (!texture.loadFromFile("resources/textures/enemy/kakerlacka.png"))
        return 1;

    Cockroach_Stats stats{};
    stats.gravity = 0.f;
    stats.uses_gravity = false;
    stats.cockroach_velocity = 100.f;
    stats.enemy_health = 1;
    stats.enemy_damage = 1;

    Cockroach cockroach{texture, {160.f, 90.f}, stats};
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt{clock.restart().asSeconds()};
        sf::Event event;
        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed)
                window.close();

        cockroach.update(dt);

        window.clear();
        cockroach.draw(window);
        window.display();
    }
}