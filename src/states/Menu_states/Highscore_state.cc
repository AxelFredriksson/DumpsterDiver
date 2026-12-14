#include "Highscore_state.h"
#include <string>
#include <vector>

Highscore_state::Highscore_state(State& background)
    : Menu_state{"Highscore_state"}, background{background},
    highscore{"resources/data/highscore.txt"}
{}

void Highscore_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed &&
        (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Enter))
    {
        finished = true;
    }
}

void Highscore_state::draw(sf::RenderWindow& window)
{
    sf::FloatRect const content{draw_frame(window, background, "HIGHSCORES", -1, purple, gold)};
    std::vector<Score_Entry> const& entries{highscore.get_entries()};
    if(entries.empty())
    {
        draw_text(window, "No scores yettttt:()", text_size, grey, {content.left, content.top});
        return;
    }

    float y{content.top};
    for (std::size_t i{0}; i < entries.size(); ++i)
    {
        draw_text(window, std::to_string(i + 1) + ". " + entries.at(i).name,
            text_size, gold, {content.left, y});
        draw_text(window, std::to_string(entries.at(i).score),
            text_size, gold, {content.left + content.width, y}, {1.f, 0.f});
        y += row_height;
    }
}