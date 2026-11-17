#include "catch.hpp"
#include "../src/objects/Static_objects/Building/Casino/casino.h"
#include <SFML/Graphics.hpp>
#include <vector>

static sf::Texture make_building_texture()
{
    sf::Image image;
    image.create(16, 16, sf::Color::Red);
    sf::Texture texture;
    texture.loadFromImage(image);
    return texture;
}

TEST_CASE("Casino: bet med säker vinst dubblar insatsen")
{
    sf::Texture texture{make_building_texture()};
    Casino casino{texture, {0.f, 0.f}, 1.0f, 42};

    CHECK(casino.bet(100) == 200);
    CHECK(casino.bet(1) == 2);
}

TEST_CASE("Casino: bet med säker förlust ger noll")
{
    sf::Texture texture{make_building_texture()};
    Casino casino{texture, {0.f, 0.f}, 0.0f, 42};

    CHECK(casino.bet(100) == 0);
}

TEST_CASE("Casino: insats noll eller negativ ger noll")
{
    sf::Texture texture{make_building_texture()};
    Casino casino{texture, {0.f, 0.f}, 1.0f, 42};

    CHECK(casino.bet(0) == 0);
    CHECK(casino.bet(-50) == 0);
}

TEST_CASE("Casino: samma seed ger samma resultat")
{
    sf::Texture texture{make_building_texture()};
    Casino first{texture, {0.f, 0.f}, 0.5f, 123};
    Casino second{texture, {0.f, 0.f}, 0.5f, 123};

    std::vector<int> first_results{};
    std::vector<int> second_results{};

    for (int i{0}; i < 20; ++i)
    {
        first_results.push_back(first.bet(10));
        second_results.push_back(second.bet(10));
    }

    CHECK(first_results == second_results);
}
