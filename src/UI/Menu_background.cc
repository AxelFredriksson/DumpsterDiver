#include "Menu_background.h"
#include "../world/Tile_Map.h"

#include <string>
#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <fstream>
#include <cmath>

static sf::Texture load_texture(std::string const& filename)
{
    sf::Texture t;
    if (!t.loadFromFile(filename))
    {
        throw std::runtime_error("Kunde inte öppna filen: " + filename);
    }
    return t;
}

Menu_background::Menu_background(std::string const& map_file)
    : canvas{}, time{0.f}, max_scroll{0.f}
{
    int const ts{Tile_Map::tile_size};
    unsigned int const w{Tile_Map::grid_width * ts};
    unsigned int const h{static_cast<unsigned>(sky_height) + Tile_Map::grid_height * ts};

    if (!canvas.create(w, h))
    {
        throw std::runtime_error("Kunde inte skapa menybakgrund");
    }

    max_scroll = static_cast<float>(h) - view_height;
    render(map_file);
}

void Menu_background::update(float dt)
{
    time += dt;
}

void Menu_background::draw(sf::RenderWindow& window) const
{
    // använder en formel med cos för att få mjukare vändningar
    float const y{max_scroll * 0.5f * (1.f - std::cos(time * speed))};
    window.setView(sf::View{sf::FloatRect{0.f, y, view_width, view_height}});
    window.draw(sf::Sprite{canvas.getTexture()});
}

void Menu_background::render(std::string const& map_file)
{
    int const ts{Tile_Map::tile_size};

    sf::Texture sky{load_texture("resources/textures/surface/sky.png")};
    sf::Texture shop{load_texture("resources/textures/surface/shop.png")};
    sf::Texture casino{load_texture("resources/textures/surface/casino.png")};
    sf::Texture bg{load_texture("resources/textures/tiles/container_bg_galler2.png")};
    sf::Texture carton{load_texture("resources/textures/tiles/carton.png")};
    sf::Texture plastic{load_texture("resources/textures/tiles/plastic2.png")};
    sf::Texture metal{load_texture("resources/textures/tiles/metal.png")};
    sf::Texture ladder{load_texture("resources/textures/tiles/ladder.png")};
    bg.setRepeated(true);

    canvas.clear();

    canvas.draw(sf::Sprite{sky});

    sf::Sprite s{shop};
    s.setPosition(8.f, sky_height - static_cast<float>(shop.getSize().y));
    canvas.draw(s);

    sf::Sprite c{casino};
    c.setPosition(view_width - static_cast<float>(shop.getSize().x) - 8.f, sky_height - static_cast<float>(shop.getSize().y));
    canvas.draw(c);

    sf::Sprite background{bg, sf::IntRect{0, 0, Tile_Map::grid_width * ts, Tile_Map::grid_height * ts}};
    background.setPosition(0.f, sky_height);
    canvas.draw(background);

    std::ifstream input_file{map_file};
    if (!input_file)
    {
        throw std::runtime_error("Kunde inte ladda in filen: " + map_file);
    }

    std::string line{};
    int row{0};
    while (row < Tile_Map::grid_height && std::getline(input_file, line))
    {
        for (int col{0}; col < Tile_Map::grid_width; col++)
        {
            sf::Texture* block_texture{nullptr};
            switch (line[col])
            {
                case 'K': block_texture = &carton;     break;
                case 'P': block_texture = &plastic;    break;
                case 'M': block_texture = &metal;      break;
                case 'G': block_texture = &ladder;     break;
                default: break; // rita bara block
            }
            if (block_texture)
            {
                sf::Sprite tile{*block_texture};
                tile.setPosition(static_cast<float>(col * ts), sky_height + static_cast<float>(row * ts));
                canvas.draw(tile);
            }
        }
        row++;
    }

    canvas.display();
}