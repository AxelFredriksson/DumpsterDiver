#include "catch.hpp"
#include "../src/core/Game.h"
#include "../src/core/State.h"
#include <SFML/Graphics.hpp>

using namespace std;

TEST_CASE("Game")
{
    SECTION("Initiering")
    {
        Game* main_game{new Game()};
        CHECK( main_game->number_of_states() == 0 );
        CHECK_THROWS( main_game->top_state() );
        delete main_game;
    }

    SECTION("Push")
    {}

    SECTION("Pop")
    {}
}