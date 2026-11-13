#include "src/objects/Moving_Objects/Player/Player.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window{sf::VideoMode{320, 180}, "Player-test"};
    window.setFramerateLimit(60);

    sf::Texture texture;   
    if (!texture.loadFromFile("resources/textures/player/mus.png"))
        return 1;

    //sf::Image image;
    //image.create(16, 16, sf::Color::Green); 

    //sf::Texture texture;
    //texture.loadFromImage(image);
    sf::Vector2f position {160.f, 90.f};
    Player player{texture, position, Player_Stats{}};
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