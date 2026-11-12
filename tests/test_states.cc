#include "catch.hpp"
#include "../src/core/Game.h"
#include "../src/core/State.h"
#include "../src/states/Game_state.h"
#include "../src/states/Pause_state.h"
#include "../src/states/Menu_state.h"
#include <SFML/Graphics.hpp>

using namespace std;

// genererad av Claude
sf::Event key_press(sf::Keyboard::Key key)
{
    sf::Event e{};
    e.type = sf::Event::KeyPressed;
    e.key.code = key;
    return e;
}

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
        State* ps1{new Pause_state()};
        game->push_state(ps1);
        CHECK( game->number_of_states() == 3 );
        CHECK( game->print_states() == "Pause_state, Game_state, Game_state" );
        State* ms1{new Menu_state()};
        game->push_state(ms1);
        CHECK( game->number_of_states() == 4 );
        CHECK( game->print_states() == "Menu_state, Pause_state, Game_state, Game_state" );

        delete game;
    }

    SECTION("Pop")
    {
        Game* game{new Game()};
        CHECK( game->number_of_states() == 0 );

        State* gs1{new Game_state("test.txt", 1)};
        State* gs2{new Game_state("test.txt", 2)};
        State* ps1{new Pause_state()};
        State* ms1{new Menu_state()};
        game->push_state(ms1);
        game->push_state(gs1);
        game->push_state(ps1);
        game->push_state(gs2);

        CHECK( game->number_of_states() == 4 );
        CHECK( game->print_states() == "Game_state, Pause_state, Game_state, Menu_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 3 );
        CHECK( game->print_states() == "Pause_state, Game_state, Menu_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 2 );
        CHECK( game->print_states() == "Game_state, Menu_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 1 );
        CHECK( game->print_states() == "Menu_state" );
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