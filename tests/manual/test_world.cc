#include "src/world/World.h"
#include "src/objects/Moving_Objects/Player/Player.h"



int main()
{
    sf::RenderWindow window{sf::VideoMode{1280, 720}, "World-test"};
    window.setFramerateLimit(60);

    sf::Texture texture;   
    if (!texture.loadFromFile("resources/textures/player/mus.png"))
        return 1;




    sf::Clock clock;
    float camera_y {0};

    World world{"resources/maps/test.txt"};
    Player player{texture, 160.f, 90.f};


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