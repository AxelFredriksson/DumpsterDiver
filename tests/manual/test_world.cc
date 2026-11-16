#include "src/world/World.h"


int main()
{
    sf::RenderWindow window{sf::VideoMode{320, 180}, "World-test"};
    window.setFramerateLimit(60);



    World world{"resources/maps/test.txt"};

    while( window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }
        window.clear();
        world.draw(window);
        window.display();
    }
}