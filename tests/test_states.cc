#include "catch.hpp"
#include "../src/core/Game.h"
#include "../src/core/State.h"
#include "../src/states/Game_state.h"
#include <SFML/Graphics.hpp>

using namespace std;

TEST_CASE("Game")
{
    SECTION("Initiering")
    {
        Game* game{new Game()};
        CHECK( game->number_of_states() == 0 );
        CHECK_THROWS( game->top_state() );
        delete game;
    }

    SECTION("Push")
    {
        Game* game{new Game()};
        CHECK( game->number_of_states() == 0 );

        State* gs1{new Game_state("test.txt", 1)};
        game->push_state(gs1);
        CHECK( game->number_of_states() == 1 );
        CHECK( game->print_states() == "Game_state" );
        State* gs2{new Game_state("test.txt", 2)};
        game->push_state(gs2);
        CHECK( game->number_of_states() == 2 );
        CHECK( game->print_states() == "Game_state, Game_state" );

        delete game;
    }

    SECTION("Pop")
    {
        Game* game{new Game()};
        CHECK( game->number_of_states() == 0 );

        State* gs1{new Game_state("test.txt", 1)};
        State* gs2{new Game_state("test.txt", 2)};
        game->push_state(gs1);
        game->push_state(gs2);

        CHECK( game->number_of_states() == 2 );
        game->pop_state();
        CHECK( game->number_of_states() == 1 );
        CHECK( game->print_states() == "Game_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 0 );
        CHECK( game->print_states() == "" );

        CHECK_THROWS( game->pop_state() );

        delete game;
    }
}

// TEST_CASE("Game_state")
// {
//     SECTION("handle")
//     {
//         State* gs{new Game_state("test.txt", 1)};
//         delete gs;
//     }

//     SECTION("update")
//     {}

//     SECTION("draw")
//     {}

//     SECTION("is_time_up")
//     {}
// }