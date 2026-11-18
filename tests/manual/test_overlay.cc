#include "src/UI/Overlay.h"
#include "src/objects/Moving_Objects/Player/Player.h"
#include <SFML/Graphics.hpp>
#include <stdexcept>

unsigned const SCREEN_WIDTH{1280};
unsigned const SCREEN_HEIGHT{720};

int main()
{
    sf::RenderWindow window{
        sf::VideoMode{SCREEN_WIDTH, SCREEN_HEIGHT},
        "Overlay-test"
    };
    window.setFramerateLimit(60);

    sf::Font font{};
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error("Kan inte öppna filen: resources/fonts/PressStart2P-Regular.ttf");
    }

    sf::Texture texture{};
    if (!texture.loadFromFile("resources/textures/player/mus.png"))
    {
        throw std::runtime_error("Kan inte öppna filen: resources/textures/player/mus.png");
    }

    Player player{texture, {0.f, 0.f}, Player_Stats{}};
    Overlay overlay{font};

    int score{0};
    float time_left{300.f};
    bool paused_time{false};
    
    sf::Clock clock{};
    while (window.isOpen())
    {
        sf::Event event{};
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {window.close();}
            if (event.type == sf::Event::KeyPressed)
            {
                switch (event.key.code)
                {
                    case sf::Keyboard::Up:      score += 1;         break;
                    case sf::Keyboard::Right:   score *= 10;        break;
                    case sf::Keyboard::Down:    score = 0;          break;
                    case sf::Keyboard::Num0:    time_left = 0.f;    break;
                    case sf::Keyboard::Num5:    time_left = 300.f;  break;
                    case sf::Keyboard::Space:   paused_time = !paused_time; break;
                    default:                                        break;
                }
            }
        }

        float dt{clock.restart().asSeconds()};
        if (!paused_time && time_left > 0.f) { time_left -= dt; }

        window.clear();

        overlay.draw(window, player, score, time_left);
        window.display();
    }


}