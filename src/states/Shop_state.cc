#include "Shop_state.h"
#include "../core/State.h"
#include "../objects/Moving_Objects/Player/Player.h"
#include "../objects/Static_objects/Building/Shop/shop.h"

Shop_state::Shop_state(Shop& s, Player& p, State& b)
    : Menu_state{"Shop_state"}, shop{s}, player{p}, background{b}
{
    add("Sell", [this]() { shop.sell(player); return nullptr; });
    add("Upgrade backpack", [this]() { shop.upgrade_backpack(player); return nullptr; });
    add("Exit", [this]() { finished=true; return nullptr; });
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
    
    // "SHOP"
    sf::Text shop_text{make_text("SHOP", 32, gold)};    
    shop_text.setPosition(panel.left + 16.f, panel.top + 16.f);
    window.draw(shop_text);

    // Pengar
    sf::Text balance_text{make_text(std::to_string(player.get_money()), 32, gold)};
    sf::FloatRect t_size{balance_text.getLocalBounds()};    
    balance_text.setPosition(panel.left + panel.width - t_size.width - 16.f, panel.top + 16.f);
    window.draw(balance_text);
}