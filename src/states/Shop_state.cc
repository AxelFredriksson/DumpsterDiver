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
    background.draw(window); // rita spelet
    draw_dim(window); // rita dimmad bakgrund

    window.setView(window.getDefaultView());
    sf::Vector2f win_size{window.getSize()};
    sf::Vector2f panel_size{win_size.x*0.7f, win_size.y*0.7f};
    sf::Color gold{239, 191, 4};
    sf::Color blue{0, 0, 128};

    sf::FloatRect panel{
        (win_size.x - panel_size.x) / 2,
        (win_size.y - panel_size.y) / 2,
        panel_size.x, panel_size.y,
    };
    draw_panel(window, panel, blue, gold); // rita shop-rutan
    
    float const margin{20.f};
    // "SHOP"
    sf::Text shop_text{make_text("SHOP", 32, gold)};    
    shop_text.setPosition(panel.left + margin, panel.top + margin);
    window.draw(shop_text);

    // Pengar
    sf::Text balance_text{make_text(std::to_string(player.get_money()), 32, gold)};
    sf::FloatRect t_size{balance_text.getLocalBounds()};    
    balance_text.setPosition(panel.left + panel.width - t_size.width - t_size.left - margin, panel.top + margin);
    window.draw(balance_text);

    // avdelare
    sf::RectangleShape div{{panel.width - 2*margin, 4.f}};
    sf::FloatRect title_box{shop_text.getGlobalBounds()};
    div.setFillColor(gold);
    div.setPosition(panel.left + margin, title_box.top + title_box.height + margin);
    window.draw(div);

    // alternativ
    float y{div.getPosition().y + margin};
    float const row_height{56.f};
    float const text_size{24.f};
    for (unsigned int i{0}; i < num_entries(); i++)
    {
        bool const selected{i == selected_index()};
        if (selected)
        {
            sf::RectangleShape highlight{{panel.width - 2*margin, row_height}};
            highlight.setPosition(panel.left + margin, y);
            highlight.setFillColor(sf::Color{0, 0, 0, 180});
            window.draw(highlight);

            sf::Text arrow{make_text(">", text_size, gold)};
            arrow.setPosition(panel.left + 2*margin, y + (row_height - text_size) / 2.f);
            window.draw(arrow);
        }

        sf::Text label{make_text(entry_string(i), text_size, gold)};
        label.setPosition(panel.left + 3*margin, y + (row_height - text_size) / 2.f);
        window.draw(label);

        if (prices[i])
        {
            sf::Text price{make_text(std::to_string(prices[i]), text_size, gold)};
            sf::FloatRect price_bounds{price.getLocalBounds()};
            price.setPosition(panel.left + panel.width - price_bounds.width - price_bounds.left - 2*margin, y + (row_height - text_size) / 2.f);
            window.draw(price);
        }

        y += row_height;
    }
}

void Shop_state::add_row(std::string const& label, int price, Action action)
{
    add(label, action);
    prices.push_back(price);
}