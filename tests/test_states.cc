#include "catch.hpp"
#include "../src/core/Game.h"
#include "../src/core/State.h"
#include "../src/states/Game_state.h"
#include "../src/states/Menu_states/Pause_state.h"
#include "../src/states/Menu_states/Main_menu_state.h"
#include "../src/states/Menu_states/Game_over_state.h"
#include <SFML/Graphics.hpp>

using namespace std;

std::string file_path = "resources/data/maps/";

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
        Game* game{new Game{}};
        CHECK( game->number_of_states() == 0 );

        Game_state* gs1{new Game_state{file_path, 1}};
        game->push_state(gs1);
        CHECK( game->number_of_states() == 1 );
        CHECK( game->print_states() == "Game_state" );
        CHECK( game->top_state() == "Game_state" );
        Game_state* gs2{new Game_state{file_path, 2}};
        game->push_state(gs2);
        CHECK( game->number_of_states() == 2 );
        CHECK( game->print_states() == "Game_state, Game_state" );
        CHECK( game->top_state() == "Game_state" );
        Pause_state* ps1{new Pause_state{*gs2}};
        game->push_state(ps1);
        CHECK( game->number_of_states() == 3 );
        CHECK( game->print_states() == "Pause_state, Game_state, Game_state" );
        CHECK( game->top_state() == "Pause_state" );
        Main_menu_state* ms1{new Main_menu_state{}};
        game->push_state(ms1);
        CHECK( game->number_of_states() == 4 );
        CHECK( game->print_states() == "Main_menu_state, Pause_state, Game_state, Game_state" );
        CHECK( game->top_state() == "Main_menu_state" );

        delete game;
    }

    SECTION("Pop")
    {
        Game* game{new Game{}};
        CHECK( game->number_of_states() == 0 );

        Game_state* gs1{new Game_state{file_path, 1}};
        Game_state* gs2{new Game_state{file_path, 2}};
        Pause_state* ps1{new Pause_state{*gs2}};
        Main_menu_state* ms1{new Main_menu_state{}};
        game->push_state(ms1);
        game->push_state(gs1);
        game->push_state(ps1);
        game->push_state(gs2);

        CHECK( game->number_of_states() == 4 );
        CHECK( game->print_states() == "Game_state, Pause_state, Game_state, Main_menu_state" );
        CHECK( game->top_state() == "Game_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 3 );
        CHECK( game->print_states() == "Pause_state, Game_state, Main_menu_state" );
        CHECK( game->top_state() == "Pause_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 2 );
        CHECK( game->print_states() == "Game_state, Main_menu_state" );
        CHECK( game->top_state() == "Game_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 1 );
        CHECK( game->print_states() == "Main_menu_state" );
        CHECK( game->top_state() == "Main_menu_state" );
        game->pop_state();
        CHECK( game->number_of_states() == 0 );
        CHECK( game->print_states() == "" );
        CHECK_THROWS( game->top_state() );

        CHECK_THROWS( game->pop_state() );

        delete game;
    }
}

TEST_CASE("Game_state")
{
    SECTION("handle")
    {
        Game_state* gs1{new Game_state{file_path, 1}};
        gs1->handle(key_press(sf::Keyboard::Escape));
        State* next{gs1->get_next_state()};
        CHECK( next->get_name() == "Pause_state" );
        delete next;

        Game_state* gs2{new Game_state{file_path, 2}};
        gs2->handle(key_press(sf::Keyboard::W));
        CHECK( gs2->get_next_state() == nullptr );

        delete gs1;
        delete gs2;
    }

    SECTION("update")
    {
        Game_state* gs1{new Game_state{file_path, 1}};
        gs1->update(19.f);
        CHECK_FALSE( gs1->is_finished() );
        gs1->update(2.f);
        CHECK( gs1->is_finished() );

        delete gs1;
    }

    SECTION("end_game")
    {
        Game_state gs1{file_path, 1};
        gs1.end_game();
        CHECK( gs1.is_finished() );
    }
}

TEST_CASE("Pause_state")
{
    SECTION("handle")
    {
        Game_state* gs1{new Game_state{file_path, 1}};
        Pause_state* ps1{new Pause_state{*gs1}};

        SECTION("Resume")
        {
            CHECK( ps1->get_next_state() == nullptr );
    
            ps1->select("Resume");
            ps1->handle(key_press(sf::Keyboard::Enter));
            CHECK( ps1->get_next_state() == nullptr );
            CHECK( ps1->is_finished() );
            CHECK_FALSE( gs1->is_finished() );
        }

        SECTION("Quit")
        {
            ps1->select("Quit");
            ps1->handle(key_press(sf::Keyboard::Enter));
            CHECK( ps1->get_next_state() == nullptr );
            CHECK( ps1->is_finished() );
            CHECK( gs1->is_finished() );
        }

        SECTION("Övrig knapp")
        {
            ps1->handle(key_press(sf::Keyboard::W));
            CHECK( ps1->get_next_state() == nullptr );
            CHECK_FALSE( ps1->is_finished() );
            CHECK_FALSE( gs1->is_finished() );
        }

        delete ps1;
        delete gs1;
    }

    SECTION("update")
    {}

    SECTION("resume")
    {
        Game_state* gs1{new Game_state{file_path, 1}};
        Pause_state* ps1{new Pause_state{*gs1}};

        ps1->resume();
        CHECK( ps1->get_next_state() == nullptr );
        CHECK( ps1->is_finished() );
        CHECK_FALSE( gs1->is_finished() );

        delete ps1;
        delete gs1;
    }

    SECTION("quit")
    {
        Game_state* gs1{new Game_state{file_path, 1}};
        Pause_state* ps1{new Pause_state{*gs1}};

        ps1->quit();
        CHECK( ps1->get_next_state() == nullptr );
        CHECK( ps1->is_finished() );
        CHECK( gs1->is_finished() );

        delete ps1;
        delete gs1;
    }
}

TEST_CASE("Main_menu_state")
{
    SECTION("handle")
    {
        Main_menu_state* ms1{new Main_menu_state{}};

        SECTION("Start game")
        {
            ms1->select("Start Game");
            ms1->handle(key_press(sf::Keyboard::Enter));
            State* next{ms1->get_next_state()};
            CHECK( next->get_name() == "Game_state" );
            CHECK_FALSE( ms1->is_finished() );

            delete next;
        }

        SECTION("Quit")
        {
            ms1->select("Quit");
            ms1->handle(key_press(sf::Keyboard::Enter));
            CHECK( ms1->get_next_state() == nullptr );
            CHECK( ms1->is_finished() );
        }

        SECTION("Övrig knapp")
        {
            ms1->handle(key_press(sf::Keyboard::Escape));
            CHECK( ms1->get_next_state() == nullptr );
            CHECK_FALSE( ms1->is_finished() );
        }

        delete ms1;
    }

    SECTION("update")
    {}
}

TEST_CASE("Game_over_state")
{
    SECTION("Handle")
    {
        Game_state gs{file_path, 1};
        Game_over_state* gos1{new Game_over_state{100, gs}};

        SECTION("Enter")
        {
            gos1->select("Play again");
            gos1->handle(key_press(sf::Keyboard::Enter));
            State* next{gos1->get_next_state()};
            CHECK( next->get_name() == "Game_state" );
            CHECK( gos1->is_finished() );

            delete next;
        }

        SECTION("Quit")
        {
            gos1->select("Quit");
            gos1->handle(key_press(sf::Keyboard::Enter));
            CHECK( gos1->get_next_state() == nullptr );
            CHECK( gos1->is_finished() );
        }

        SECTION("Övrig knapp")
        {
            gos1->handle(key_press(sf::Keyboard::Escape));
            CHECK( gos1->get_next_state() == nullptr );
            CHECK_FALSE( gos1->is_finished() );
        }

        delete gos1;
    }

    SECTION("update")
    {}
}

/*
TEST_CASE("Flöde")
{
    int dt{1};
    Game game{};
    CHECK( game.number_of_states() == 0 );

    SECTION("Starta spel, pausa, återgå, pausa, avsluta")
    {
        State* base_menu{new Main_menu_state{}};
        game.push_state(base_menu);
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Enter));
        game.update(dt);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_state" );
        CHECK( game.print_states() == "Game_state, Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Escape));
        game.update(dt);
        CHECK( game.number_of_states() == 3 );
        CHECK( game.top_state() == "Pause_state" );
        CHECK( game.print_states() == "Pause_state, Game_state, Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Enter));
        game.update(dt);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_state" );
        CHECK( game.print_states() == "Game_state, Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Escape));
        game.update(dt);
        CHECK( game.number_of_states() == 3 );
        CHECK( game.top_state() == "Pause_state" );
        CHECK( game.print_states() == "Pause_state, Game_state, Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Q));
        game.update(dt);
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );
    }

    SECTION("Starta spel, tiden tar slut, gå till meny")
    {
        State* base_menu{new Main_menu_state{}};
        game.push_state(base_menu);
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Enter));
        game.update(dt);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_state" );
        CHECK( game.print_states() == "Game_state, Main_menu_state" );
    
        game.update(400.f);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_over_state" );
        CHECK( game.print_states() == "Game_over_state, Main_menu_state" );

        game.handle(key_press(sf::Keyboard::Q));
        game.update(dt);
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );
    }

    SECTION("Starta spel, tiden tar slut, starta nytt spel")
    {
        State* base_menu{new Main_menu_state{}};
        game.push_state(base_menu);
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );
    
        game.handle(key_press(sf::Keyboard::Enter));
        game.update(dt);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_state" );
        CHECK( game.print_states() == "Game_state, Main_menu_state" );
    
        game.update(400.f);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_over_state" );
        CHECK( game.print_states() == "Game_over_state, Main_menu_state" );

        game.handle(key_press(sf::Keyboard::Enter));
        game.update(dt);
        CHECK( game.number_of_states() == 2 );
        CHECK( game.top_state() == "Game_state" );
        CHECK( game.print_states() == "Game_state, Main_menu_state" );
    }

    SECTION("Navigera i menyn, avsluta spel")
    {
        State* base_menu{new Main_menu_state{}};
        game.push_state(base_menu);
        
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );

        game.handle(key_press(sf::Keyboard::Down));
        game.update(dt);
        CHECK( game.number_of_states() == 1 );
        CHECK( game.top_state() == "Main_menu_state" );
        CHECK( game.print_states() == "Main_menu_state" );

        game.handle(key_press(sf::Keyboard::Enter));
        game.update(dt);
        CHECK( game.number_of_states() == 0 );
    }
}
*/