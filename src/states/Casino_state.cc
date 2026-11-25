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
    sf::Color gold{239, 191, 4};
    sf::Color purple{62, 0, 62};
    sf::FloatRect content{draw_frame(window, background, "CASINO", player.get_money(), purple, gold)};

    float y{content.top};
    float mid{content.left + content.width / 2.f};

    sf::Text bet_text{make_text("YOUR BET", 16, sf::Color{125, 125, 125})};
    sf::FloatRect bounds{bet_text.getLocalBounds()};
    bet_text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top);
    bet_text.setPosition(mid, y);
    window.draw(bet_text);
    y += 16.f + margin;

    // del som visar bettet
    sf::Vector2f const box_size{320.f, 80.f};
    sf::RectangleShape bet_background{box_size};
    bet_background.setFillColor(sf::Color{0, 0, 0, 80});
    bounds = bet_background.getLocalBounds();
    bet_background.setOrigin(bounds.left + bounds.width / 2.f, bounds.top);
    bet_background.setPosition(mid, y);
    window.draw(bet_background);

    sf::Text bet{make_text(std::to_string(bet_amount), 48, sf::Color(255, 255, 255))};
    bounds = bet.getLocalBounds();
    bet.setOrigin(bounds.left + bounds.width/2.f, bounds.top + bounds.height/2.f);
    bet.setPosition(mid, y + box_size.y/2.f);
    window.draw(bet);

    sf::Text arrow_l{make_text("<", 32, gold)};
    bounds = arrow_l.getLocalBounds();
    arrow_l.setOrigin(bounds.left, bounds.top + bounds.height / 2.f);
    arrow_l.setPosition(mid - box_size.x/2.f + margin, y + box_size.y/2.f);
    window.draw(arrow_l);

    sf::Text arrow_r{make_text(">", 32, gold)};
    bounds = arrow_r.getLocalBounds();
    arrow_r.setOrigin(bounds.left + bounds.width, bounds.top + bounds.height / 2.f);
    arrow_r.setPosition(mid + box_size.x/2.f - margin, y + box_size.y/2.f);
    window.draw(arrow_r);
    y += box_size.y + margin;

    // myntet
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

    // resultattexten
    if (!spinning && !result_text.empty())
    {
        sf::Text result{make_text(result_text, 24, won ? sf::Color{110, 210, 110} : sf::Color{230, 80, 80})};
        bounds = result.getLocalBounds();
        result.setOrigin(bounds.left + bounds.width / 2, bounds.top);
        result.setPosition(mid, y);
        window.draw(result);
    }

    // genvägar för bet
    float const gap{16.f};
    sf::Vector2f const button_size{112.f, 48.f};
    float const total{5.f * button_size.x + 4.f * gap};
    float const x0{mid - total / 2.f};
    y = content.top + content.height - button_size.y;
    sf::Color const c1{0, 0, 0, 80};
    sf::Color const c2{124, 0, 124};
    std::vector<std::string> button_labels{"+10", "+50", "+100", "x2", "MAX"};
    for (unsigned int i{0}; i < 5; i++)
    {
        float x{x0 + i * (button_size.x + gap)};
        bool selected{last_selected == static_cast<int>(i) && flash_timer > 0.f};
        sf::FloatRect area{x, y, button_size.x, button_size.y};
        draw_panel(window, area, c1, selected ? gold : c2, -4.f);

        sf::Text button_label{make_text(button_labels.at(i), 16, sf::Color{255, 255, 255})};
        sf::FloatRect label_bounds{button_label.getLocalBounds()};
        button_label.setOrigin(label_bounds.left + label_bounds.width / 2, label_bounds.top + label_bounds.height / 2);
        button_label.setPosition(x + button_size.x / 2, y + button_size.y / 2);
        window.draw(button_label);

        sf::Text num_label{make_text(std::to_string(i+1), 16, sf::Color{125, 125, 125})};
        label_bounds = num_label.getLocalBounds();
        num_label.setOrigin(label_bounds.left + label_bounds.width / 2, label_bounds.top);
        num_label.setPosition(x + button_size.x / 2, y - label_bounds.height - 8.f);
        window.draw(num_label);
    }
}