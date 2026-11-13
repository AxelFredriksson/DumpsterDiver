#include "src/objects/Moving_Objects/Enemy/Enemy.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window{sf::VideoMode{320, 180}, "Enemy-test"};
    window.setFramerateLimit(60);

    sf::Texture texture;   
    if (!texture.loadFromFile("resources/textures/enemy/kakerlacka.png"))
        return 1;

    //sf::Image image;
    //image.create(16, 16, sf::Color::Green); 

    //sf::Texture texture;
    //texture.loadFromImage(image);

    Enemy enemy{texture, 160.f, 90.f, 20, 10};
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt{clock.restart().asSeconds()};
        sf::Event event;
        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed)
                window.close();

        enemy.update(dt);

        window.clear();
        enemy.draw(window);
        window.display();
    }
}