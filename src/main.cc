#include "core/Game.h"
#include <SFML/Graphics.hpp>

unsigned const SCREEN_WIDTH{1280};
unsigned const SCREEN_HEIGHT{720};

int main()
{
    Game main_game{};
    sf::RenderWindow window{
        sf::VideoMode{SCREEN_WIDTH, SCREEN_HEIGHT},
        "Test"
    };
    window.setFramerateLimit(60);
    
    main_game.run(window);
}