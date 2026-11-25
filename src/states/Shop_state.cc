#include "Shop_state.h"
#include "../core/State.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Building/Shop/shop.h"

Shop_state::Shop_state(Shop& s, Player& p, State& b)
    : Menu_state{"Shop_state"}, shop{s}, player{p}, background{b}, prices{}
{

    add_row("Sell", 0, [this]() { shop.sell(player); return nullptr; });

    std::vector<Shop::Item> const& items{shop.get_items()};
    for (unsigned int i{0}; i < items.size(); i++)
    {
        Shop::Item const& item{items.at(i)}; 
        add_row(item.label, item.price, [this, i](){ shop.buy(i, player); return nullptr; });
    }

    add_row("Exit", 0, [this](){ finished = true; return nullptr; });
}

void Shop_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        finished = true;
    }
    else
    {
        Menu_state::handle(event);
    }
}

void Shop_state::draw(sf::RenderWindow& window)
{
    sf::FloatRect content{draw_frame(window, background, "SHOP", player.get_money(), blue, gold)};

    // alternativ
    float y{content.top};
    float const text_offset{(row_height - static_cast<float>(text_size)) / 2.f};

    for (unsigned int i{0}; i < num_entries(); i++)
    {
        bool const selected{i == selected_index()};
        float const text_y{y + text_offset};

        if (selected)
        {
            sf::RectangleShape highlight{{content.width, row_height}};
            highlight.setPosition(content.left, y);
            highlight.setFillColor(sf::Color{0, 0, 0, 180});
            window.draw(highlight);

            draw_text(window, ">", text_size, gold, {content.left + margin, text_y}, {0.f, 0.f});
        }

        draw_text(window, entry_string(i), text_size, gold, {content.left + 3 * margin, text_y}, {0.f, 0.f});

        if (prices.at(i) > 0)
        {
            draw_text(window, std::to_string(prices[i]), text_size, gold, {content.left + content.width - margin, text_y}, {1.f, 0.f});
        }

        y += row_height;
    }
}

void Shop_state::add_row(std::string const& label, int price, Action action)
{
    add(label, action);
    prices.push_back(price);
}