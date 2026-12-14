#include "Game_over_state.h"
#include "../Game_state.h"
#include "Main_menu_state.h"
#include "../../data/Highscore.h"
#include <SFML/Graphics.hpp>
#include <string>

static int save_score(int score)
{
    Highscore highscore{"resources/data/highscore.txt"};
    int const place{highscore.add("MUS", score)};
    if (place >= 0)
    {
        highscore.save();
    }
    return place;
}

Game_over_state::Game_over_state(int final_score, Game_state& ended_game)
    : Menu_state{"Game_over_state"}, final_score{final_score}, ended_game{ended_game},
    placement{save_score(final_score)}
{
    add("Play again", [this]() {quit_game(); return new Game_state{"resources/data/maps/", Game_state::get_map()};});
    add("Quit", [this]() {quit_game(); return nullptr;});
}

void Game_over_state::draw(sf::RenderWindow& window)
{
    draw_over(window, ended_game);

    float const center_x{static_cast<float>(window.getSize().x) / 2.f};
    draw_text(window, "GAME OVER", 64, sf::Color::White, {center_x, 80.f}, {0.5f, 0.f});
    draw_text(window, "Score: " + std::to_string(final_score), 32, gold, {center_x, 180.f}, {0.5f, 0.f});
    
    if (placement >= 0)
    {
        draw_text(window, "NEW HIGHSCORE! #" + std::to_string(placement + 1),
                  24, green, {center_x, 230.f}, {0.5f, 0.f});
    }
}

void Game_over_state::quit_game()
{
    finished = true;
    ended_game.quit();
}