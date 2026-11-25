#include "src/world/World.h"
#include "src/objects/Moving_Objects/Player/Player.h"



int main()
{
    sf::RenderWindow window{sf::VideoMode{1280, 720}, "World-test"};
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
    float camera_y {0};

    World world{"resources/data/maps/map1.txt"};


    while( window.isOpen())
    {
        float dt{clock.restart().asSeconds()};
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        {
            camera_y -= 300 * dt;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        {
            camera_y += 300 * dt;
        }

        player.update(dt);

        window.clear();
        world.center_camera_on(camera_y);
        world.draw(window);
        player.draw(window);
        window.display();
    }
}