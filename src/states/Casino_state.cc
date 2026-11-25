#include "Casino_state.h"
#include "../core/State.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Building/Casino/casino.h"

#include <string>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <vector>

Casino_state::Casino_state(Casino& c, Player& p, State& b)
    : Menu_state{"Casino_state"}, casino{c}, player{p}, background{b}, bet_amount{10},
      spinning{false}, spin_timer{0.f}, result_text{}, spin_time{3.f}, pending_payout{0}, won{false},
      coin_texture{}, last_selected{-1}, flash_timer{0.f}
{
    if (!coin_texture.loadFromFile("resources/textures/items/coin.png"))
    {
        throw std::runtime_error("Kunde inte öppna filen: resources/textures/items/coin.png");
    }
}

void Casino_state::handle(sf::Event const& event)
{
    if (spinning) return;
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            finished = true;
        }
        else if (event.key.code == sf::Keyboard::Left)
        {
            bet_amount -= 1;
            if (bet_amount < 0) bet_amount = 0;
        }
        else if (event.key.code == sf::Keyboard::Right)
        {
            bet_amount += 1;
            if (bet_amount > player.get_money()) bet_amount = player.get_money();
        }
        else if (event.key.code == sf::Keyboard::Num1)
        {
            bet_amount = std::min(bet_amount + 10, player.get_money());
            last_selected = 0;
        }
        else if (event.key.code == sf::Keyboard::Num2)
        {
            bet_amount = std::min(bet_amount + 50, player.get_money());
            last_selected = 1;
        }
        else if (event.key.code == sf::Keyboard::Num3)
        {
            bet_amount = std::min(bet_amount + 100, player.get_money());
            last_selected = 2;
        }
        else if (event.key.code == sf::Keyboard::Num4)
        {
            bet_amount = std::min(bet_amount * 2, player.get_money());
            last_selected = 3;
        }
        else if (event.key.code == sf::Keyboard::Num5)
        {
            bet_amount = player.get_money();
            last_selected = 4;
        }
        else if (event.key.code == sf::Keyboard::Enter)
        {
            spin_timer = 0.f;
            spinning = true;
            pending_payout = casino.play(player, bet_amount);
            won = pending_payout > 0;
        }
    }
}

void Casino_state::update(float dt)
{
    // logik för att hantera att spelet tar slut när man spelar på kasinot
    if (!background.update_in_background(dt))
    {
        if (spinning) { player.add_money(pending_payout); }
        finished = true;
        return;
    }

    spin_timer += dt;
    if (spinning && spin_timer >= spin_time)
    {
        spinning = false;
        player.add_money(pending_payout);
        if (won) { result_text = "YOU WON " + std::to_string(pending_payout/2) + "!"; }
        else { result_text = "YOU LOST!"; }
    }

    if (last_selected >= 0) { flash_timer += dt; }
    if (flash_timer > 0.1f) { flash_timer = 0; last_selected = -1; }
}

void Casino_state::draw(sf::RenderWindow& window)
{
    sf::FloatRect content{draw_frame(window, background, "CASINO", player.get_money(), purple, gold)};

    float y{content.top};
    float mid{content.left + content.width / 2.f};

    y = draw_betbox(window, mid, y);
    y = draw_coin(window, mid, y);
    draw_result(window, mid, y);
    draw_buttons(window, mid, content.top + content.height);
}

int Casino_state::draw_betbox(sf::RenderWindow& window, float mid, float y) const
{
    draw_text(window, "YOUR BET", 16, grey, {mid, y}, {0.5f, 0.f});
    y += 16.f + margin;

    sf::RectangleShape bet_background{box_size};
    bet_background.setFillColor(shade);
    sf::FloatRect bounds{bet_background.getLocalBounds()};
    bet_background.setOrigin(bounds.left + bounds.width / 2.f, bounds.top);
    bet_background.setPosition(mid, y);
    window.draw(bet_background);

    draw_text(window, std::to_string(bet_amount), 48, sf::Color::White, {mid, y + box_size.y / 2.f}, {0.5f, 0.5f});
    draw_text(window, "<", 32, gold, {mid - box_size.x / 2.f + margin, y + box_size.y / 2.f}, {0.f, 0.5f});
    draw_text(window, ">", 32, gold, {mid + box_size.x / 2.f - margin, y + box_size.y / 2.f}, {1.f, 0.5f});
    y += box_size.y + margin;
    return y;
}

int Casino_state::draw_coin(sf::RenderWindow& window, float mid, float y) const
{
    float const coin_scale{6.f};
    float const coin_size{16.f * coin_scale};
    sf::Sprite coin{coin_texture};
    coin.setOrigin(8.f, 8.f);
    coin.setPosition(mid, y + coin_size/2.f);

    float scale_x{1.f};
    if (spinning || !result_text.empty())
    {
        float const pi{3.14159265f};
        float const p{std::min(spin_timer / spin_time, 1.f)};
        float const end_angle{6.f * 2.f * pi + (won ? 0.f : pi)};
        float const angle{end_angle * (1.f - std::pow(1.f - p, 3.f))};
        scale_x = std::cos(angle);
    }

    coin.setScale(scale_x * coin_scale, coin_scale);
    coin.setColor(scale_x >= 0.f ? sf::Color::White : sf::Color{150, 60, 60});
    window.draw(coin);
    y += coin_size + margin;
    return y;
}

void Casino_state::draw_result(sf::RenderWindow& window, float mid, float y) const
{
    // resultattexten
    if (!spinning && !result_text.empty())
    {
        draw_text(window, result_text, 24, 
                  won ? sf::Color{110, 210, 100} : sf::Color{230, 80, 80},
                  {mid, y}, {0.5f, 0.f});
    }
}

void Casino_state::draw_buttons(sf::RenderWindow& window, float mid, float bottom) const
{
    // genvägar för bet
    float const n{static_cast<float>(button_labels.size())};
    float const total{n * button_size.x + (n - 1) * button_gap};
    float const x0{mid - total / 2.f};
    float const y{bottom - button_size.y};
    sf::Color light_purple{124, 0, 124};

    for (unsigned int i{0}; i < 5; i++)
    {
        float x{x0 + i * (button_size.x + button_gap)};
        bool selected{last_selected == static_cast<int>(i) && flash_timer > 0.f};
        sf::FloatRect area{x, y, button_size.x, button_size.y};
        draw_panel(window, area, shade, selected ? gold : light_purple, -4.f);

        draw_text(window, button_labels.at(i), 16, sf::Color::White, {x + button_size.x / 2, y + button_size.y / 2}, {0.5f, 0.5f});
        draw_text(window, std::to_string(i + 1), 16, grey, {x + button_size.x / 2, y - 8.f}, {0.5f, 1.f});
    }
}