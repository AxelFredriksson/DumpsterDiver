#include "src/world/World.h"
#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <string>

// Manuellt test för Drunk_Student.
// Laddar en bana med ett 'D', låser kameran på studentens rad och visar
// hur han går fram och tillbaka och släpper flaskor.
// Kör från projektets rotmapp: make manual_drunk_student && ./manual_drunk_student

static std::string const map_file{"resources/data/maps/map1.txt"};

// Returnerar y-koordinaten för mitten av raden där första 'D' står,
// eller -1 om banfilen saknar 'D'.
static float find_student_y(std::string const& file_name)
{
    std::ifstream input{file_name};
    std::string line{};
    int row{0};

    while (std::getline(input, line))
    {
        if (line.find('D') != std::string::npos)
        {
            return static_cast<float>(row * Tile_Map::tile_size + Tile_Map::tile_size / 2);
        }
        ++row;
    }
    return -1.f;
}

int main()
{
    float const student_y{find_student_y(map_file)};
    if (student_y < 0.f)
    {
        std::cerr << "Hittade inget 'D' i " << map_file << '\n';
        return 1;
    }

    sf::RenderWindow window{sf::VideoMode{1280, 720}, "Drunk_Student-test"};
    window.setFramerateLimit(60);

    World world{map_file, Game_Stats{}};
    sf::Clock clock;

    while (window.isOpen())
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

        world.update(dt);

        // Spelaren faller genom blocken (inga kollisioner än) och kameran
        // följer honom i World::update. Lås kameran på studentens rad i stället.
        //world.center_camera_on(student_y);

        window.clear();
        world.draw(window);
        window.display();
    }
}