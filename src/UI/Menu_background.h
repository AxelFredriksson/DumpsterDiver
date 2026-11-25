#ifndef MENU_BACKGROUND_H
#define MENU_BACKGROUND_H

#include "../world/Tile_Map.h"
#include <SFML/Graphics.hpp>
#include <string>

class Menu_background
{
public:
    Menu_background(std::string const& map_file);
    void update(float dt);
    void draw(sf::RenderWindow& window) const;

private:
    float const view_width{static_cast<float>(Tile_Map::grid_width * Tile_Map::tile_size)}; //
    float const view_height{180.f}; //
    float const sky_height{96.f}; // samma som world.h
    float const speed{0.05f};

    sf::RenderTexture canvas;
    float time;
    float max_scroll;

    void render(std::string const& map_file);
};

#endif