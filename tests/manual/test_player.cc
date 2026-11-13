#include "src/objects/Moving_Objects/Player/Player.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window{sf::VideoMode{320, 180}, "Player-test"};
    window.setFramerateLimit(60);

    sf::Texture texture;   
    if (!texture.loadFromFile("resources/textures/player/mus.png"))
        return 1;

    sf::Vector2f position {160.f, 90.f};

    // ansätter värden manuelt för statsen för spelaren
    Player_Stats stats{};
    stats.gravity = 100.f;    
    stats.uses_gravity = true;     
    stats.walk_speed = 150.f;
    stats.climb_speed = 75.f;
    stats.lives = 3;

    Player player{texture, position, stats};
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt{clock.restart().asSeconds()};
        sf::Event event;
        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed)
                window.close();

        player.update(dt);

        window.clear();
        player.draw(window);
        window.display();
    }
}