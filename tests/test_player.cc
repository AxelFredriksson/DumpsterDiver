#include "catch.hpp"
#include "../src/objects/Moving_Objects/Player/Player.h"
#include <SFML/Graphics.hpp>
#include <stdexcept>

static sf::Texture make_texture()
{
    sf::Image image;
    image.create(16, 16, sf::Color::Green);
    sf::Texture texture;
    texture.loadFromImage(image);
    return texture;
}


TEST_CASE("Player startar med liv från stats")
{
    Player_Stats stats{};
    stats.lives = 3;
    Player player{make_texture(), {0.f, 0.f}, stats};

    CHECK(player.get_lives() == 3);
}

TEST_CASE("take_damage")
{
    Player_Stats stats{};
    stats.lives = 3;
    Player player{make_texture(), {0.f, 0.f}, stats};

    SECTION("ett i skada drar ett liv")
    {
        player.take_damage(1);
        CHECK(player.get_lives() == 2);
    }

    SECTION("flera träffar summeras")
    {
        player.take_damage(1);
        player.take_damage(1);
        CHECK(player.get_lives() == 1);
    }

    SECTION("noll skada ändrar inget")
    {
        player.take_damage(0);
        CHECK(player.get_lives() == 3);
    }

    SECTION("mer skada än liv går inte under noll")
    {
        player.take_damage(5);
        CHECK(player.get_lives() == 0);
    }
}

TEST_CASE("add_life")
{
    Player_Stats stats{};
    stats.lives = 3;
    Player player{make_texture(), {0.f, 0.f}, stats};

    SECTION("fullt liv ändrar inget")
    {
        player.add_life();
        CHECK(player.get_lives() == 3);
    }

    SECTION("efter skada går det att få tillbaka ett liv")
    {
        player.take_damage(1);
        player.add_life();
        CHECK(player.get_lives() == 3);
    }

    SECTION("två skador, ett liv tillbaka")
    {
        player.take_damage(2);
        player.add_life();
        CHECK(player.get_lives() == 2);
    }
}