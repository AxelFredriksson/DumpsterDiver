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

TEST_CASE("Backpack: ny ryggsäck är tom med plats för 10")
{
    Backpack backpack{10};
    CHECK(backpack.get_count() == 0);
    CHECK(backpack.get_capacity() == 10);
    CHECK_FALSE(backpack.is_full());
}

TEST_CASE("Backpack: add_item och full ryggsäck")
{
    Backpack backpack{10};
    for (int i{0}; i < 10; ++i)
    {
        CHECK(backpack.add_item(10));
    }
    CHECK(backpack.is_full());
    CHECK_FALSE(backpack.add_item(10));
    CHECK(backpack.get_count() == 10);
}

TEST_CASE("Backpack: remove_all returnerar totalt värde och tömmer")
{
    Backpack backpack{10};
    backpack.add_item(5);
    backpack.add_item(20);
    CHECK(backpack.remove_all() == 25);
    CHECK(backpack.get_count() == 0);
    CHECK(backpack.remove_all() == 0);
}

TEST_CASE("Backpack: upgrade ger fler platser")
{
    Backpack backpack{10};
    backpack.upgrade(2);
    CHECK(backpack.get_capacity() == 12);
    backpack.upgrade(-3);
    CHECK(backpack.get_capacity() == 12);
}

TEST_CASE("Player: pengar")
{
    Player_Stats stats{};
    Player player{make_texture(), {0.f, 0.f}, stats};

    SECTION("börjar med noll")
    {
        CHECK(player.get_money() == 0);
    }

    SECTION("add_money lägger till, negativt ignoreras")
    {
        player.add_money(50);
        CHECK(player.get_money() == 50);
        player.add_money(-20);
        CHECK(player.get_money() == 50);
    }

    SECTION("spend drar pengar om de räcker")
    {
        player.add_money(30);
        CHECK(player.spend(20));
        CHECK(player.get_money() == 10);
        CHECK_FALSE(player.spend(20));
        CHECK(player.get_money() == 10);
        CHECK_FALSE(player.spend(-5));
        CHECK(player.get_money() == 10);
    }
}

TEST_CASE("Player: plocka upp och sälja")
{
    Player_Stats stats{};
    Player player{make_texture(), {0.f, 0.f}, stats};

    CHECK(player.pick_up(5));
    CHECK(player.pick_up(15));
    CHECK(player.get_backpack().get_count() == 2);

    CHECK(player.sell_backpack() == 20);
    CHECK(player.get_money() == 20);
    CHECK(player.get_backpack().get_count() == 0);

    CHECK(player.sell_backpack() == 0);
    CHECK(player.get_money() == 20);
}