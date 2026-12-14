#include "Tile_Map.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

Tile_Map::Tile_Map()
    : tiles(grid_width * grid_height), ground_level{0}
{
    ladder_texture.loadFromFile("resources/textures/tiles/ladder.png");
    background_texture.loadFromFile("resources/textures/tiles/container_bg_galler2.png");
    background_texture.setRepeated(true);
}

bool Tile_Map::is_inside(int row, int col) const
{
    return row >= 0 && row < grid_height && col >= 0 && col < grid_width;
}

sf::Vector2i Tile_Map::tile_at(sf::Vector2f const &position) const
{
    float x{std::floor(position.x / tile_size)};
    float y{std::floor((position.y - ground_level) / tile_size)};

    return sf::Vector2i(static_cast<int>(x), static_cast<int>(y));
}

sf::Vector2f Tile_Map::position_of(int row, int col) const
{
    float x{static_cast<float>(col) * tile_size};
    float y{ground_level + static_cast<float>(row) * tile_size};

    return sf::Vector2f(x, y);
}

int Tile_Map::index(int row, int col) const
{
    return (row * grid_width + col);
}

bool Tile_Map::has_ladder(int row, int col) const
{
    if (!is_inside(row, col))
    {
        return false;
    }
    int i{index(row, col)};

    return tiles[i].background_type == Background_type::ladder;
}

void Tile_Map::set_ladder(int row, int col)
{
    if (!is_inside(row, col))
    {
        throw std::out_of_range{"Vald ruta ligger utanför kartan."};
    }
    int i{index(row, col)};

    tiles[i].background_type = Background_type::ladder;
}

bool Tile_Map::is_solid(int row, int col) const
{
    if (col < 0 || col >= grid_width)
    {
        return true;
    }

    if (row < 0)
    {
        return false;
    }

    if (row >= grid_height)
    {
        return true;
    }

    int i{index(row, col)};

    if (tiles[i].block != nullptr)
    {
        return true;
    }
    return false;
}

void Tile_Map::draw(sf::RenderWindow &window) const
{
    
    sf::Sprite ladder {ladder_texture};
    sf::Sprite background {background_texture};
    background.setTextureRect(sf::IntRect{0, 0, ( grid_width * tile_size ), ( grid_height * tile_size )});
    background.setPosition(position_of(0, 0));
    window.draw(background);

    

    for (int row{0}; row < grid_height; ++row)
    {
        for (int col{0}; col < grid_width; ++col)
        {
            if (has_ladder(row, col))
            {
                ladder.setPosition(position_of(row, col));
                window.draw(ladder);
            }
        }
    }
}

void Tile_Map::set_block(int row, int col, Block* block)
{
    if (!is_inside(row, col))
    {
        throw std::out_of_range{"Vald ruta ligger utanför kartan."};
    }
    int i{index(row, col)};

    tiles[i].block = block;
}

// För dig-logik 
// Kollar vilket block som finns på en viss plats, returnerar det
Block* Tile_Map::block_at(int row, int col) const
{
    if(!is_inside(row, col))
    {
        return nullptr;
    }
    return tiles[index(row, col)].block;
    
}

void Tile_Map::update_light()
{
    for (Tile& tile : tiles)
    {
        tile.light = 0.f;
    }
    bool changed_light {false};
    do
    {
        changed_light = false;

        for (int row{0}; row < grid_height; ++row)
        {
            for (int col{0}; col < grid_width; ++col)
            {
                float candidate {std::max( brightest_neighbour(row, col) - light_cost(row, col), 0.f)};

                if (tiles[index(row, col)].light < candidate)
                {
                    tiles[index(row, col)].light = candidate;
                    changed_light = true;
                }
            }
        }

    } while (changed_light);

}

float Tile_Map::light_at(int row, int col) const
{
    if (row < 0)
    {
        return 1.f;
    }

    else if (!is_inside(row, col))
    {
        return 0.f;
    }

    return tiles[index(row, col)].light;
}

float Tile_Map::light_cost(int row, int col) const
{
    if (is_solid(row, col))
    {
        return block_light_cost;
    }

    return air_light_cost;
}

float Tile_Map::brightest_neighbour(int row, int col) const
{
    float best_light {0.f};

    best_light = std::max(best_light, light_at(row - 1, col));
    best_light = std::max(best_light, light_at(row + 1, col));
    best_light = std::max(best_light, light_at(row, col - 1));
    best_light = std::max(best_light, light_at(row, col + 1));

    return best_light;




}