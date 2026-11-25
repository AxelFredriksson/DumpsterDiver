#include "../core/State.h"
#include "Menu_state.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

Menu_state::Menu_state(std::string const& name)
    : State{name}, finished{false}, font{}, entries{},
      selected{0}, enter_pressed{false}
{
    if (!font.loadFromFile("resources/fonts/PressStart2P-Regular.ttf"))
    {
        throw std::runtime_error{"Kan inte öppna: resources/fonts/PressStart2P-Regular.ttf"};
    }
}

void Menu_state::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        switch (event.key.code)
        {
            case sf::Keyboard::Up:
                if (selected > 0) {selected--;}
                break;
            case sf::Keyboard::Down:
                if (selected < entries.size() - 1) {selected++;}
                break;
            case sf::Keyboard::Enter:
                enter_pressed = true;
                break;
            default:
                break;
        }
    }
}

void Menu_state::update(float dt)
{}

void Menu_state::draw(sf::RenderWindow& window)
{
    sf::Vector2u window_size{window.getSize()};
    window.setView(sf::View{sf::FloatRect{0.f, 0.f, 
        static_cast<float>(window_size.x), static_cast<float>(window_size.y)}});
    float y{static_cast<float>(window_size.y) / 3};

    for (unsigned int i{0}; i < entries.size(); i++)
    {
        Entry e{entries.at(i)};
        sf::FloatRect bounds{e.text.getLocalBounds()};
        e.text.setPosition((window_size.x - bounds.width) / 2, y);

        y += bounds.height * 2.f;

        e.text.setFillColor(sf::Color::White);
        if (i == selected)
        {
            e.text.setFillColor(sf::Color::Green);
        }
        window.draw(e.text);
    }
}

State* Menu_state::get_next_state()
{
    if (enter_pressed)
    {
        enter_pressed = false;
        return entries.at(selected).action();
    }
    return nullptr;
}

bool Menu_state::is_finished() const
{
    return finished;
}

void Menu_state::select(std::string const& label)
{
    for (unsigned int i{0}; i < entries.size(); i++)
    {
        if (entries.at(i).text.getString() == label)
        {
            selected = i;
            return;
        }
    }
    throw std::logic_error{"Menu_state::select: Invalid argument: '" + label + "'"};
}

void Menu_state::add(std::string const& text, Action action)
{
    entries.push_back({sf::Text{text, font, 64}, action});
}

void Menu_state::draw_over(sf::RenderWindow& window, State& background)
{
    background.draw(window);
    draw_dim(window);
    Menu_state::draw(window);
}

unsigned int Menu_state::selected_index() const
{
    return selected;
}

unsigned int Menu_state::num_entries() const
{
    return entries.size();
}

std::string Menu_state::entry_string(int i) const
{
    return entries.at(i).text.getString();
}

void Menu_state::draw_dim(sf::RenderWindow& window) const
{
    sf::Vector2f size{window.getSize()};
    window.setView(sf::View{sf::FloatRect{0.f, 0.f, size.x, size.y}});
    sf::Vector2u window_size{window.getSize()};
    sf::RectangleShape dim{{static_cast<float>(window_size.x), static_cast<float>(window_size.y)}};
    dim.setFillColor(sf::Color{0, 0, 0, 180});
    window.draw(dim);
}

void Menu_state::draw_panel(sf::RenderWindow& window, sf::FloatRect area, sf::Color fill_color, sf::Color border_color, float border_size) const
{
    sf::Vector2f size{window.getSize()};
    window.setView(sf::View{sf::FloatRect{0.f, 0.f, size.x, size.y}});

    sf::RectangleShape rect{{area.width, area.height}};
    rect.setPosition(area.left, area.top);
    rect.setFillColor(fill_color);
    rect.setOutlineThickness(border_size);
    rect.setOutlineColor(border_color);
    window.draw(rect);
}

sf::FloatRect Menu_state::draw_frame(sf::RenderWindow& window, State& background, std::string const& title, int money, sf::Color fill, sf::Color accent)
{
    background.draw(window); // rita spelet
    draw_dim(window); // rita dimmad bakgrund

    sf::Vector2f size{window.getSize()};
    window.setView(sf::View{sf::FloatRect{0.f, 0.f, size.x, size.y}});
    sf::Vector2f win_size{window.getSize()};
    sf::Vector2f panel_size{win_size.x*0.7f, win_size.y*0.7f};

    sf::FloatRect panel{
        (win_size.x - panel_size.x) / 2,
        (win_size.y - panel_size.y) / 2,
        panel_size.x, panel_size.y,
    };
    draw_panel(window, panel, fill, accent, 4.f); // rita shop-rutan

    // Titel
    sf::Text shop_text{make_text(title, 32, accent)};    
    shop_text.setPosition(panel.left + margin, panel.top + margin);
    window.draw(shop_text);

    // Pengar
    sf::Text balance_text{make_text(std::to_string(money), 32, accent)};
    sf::FloatRect t_size{balance_text.getLocalBounds()};    
    balance_text.setPosition(panel.left + panel.width - t_size.width - t_size.left - margin, panel.top + margin);
    window.draw(balance_text);

    // avdelare
    sf::RectangleShape div{{panel.width - 2*margin, 4.f}};
    sf::FloatRect title_box{shop_text.getGlobalBounds()};
    div.setFillColor(accent);
    div.setPosition(panel.left + margin, title_box.top + title_box.height + margin);
    window.draw(div);

    float const content_top{title_box.top + title_box.height + margin + 4.f + margin};
    return sf::FloatRect{
        panel.left + margin,
        content_top,
        panel.width - 2*margin,
        panel.top + panel.height - margin - content_top
    };
}

sf::Text Menu_state::make_text(std::string const& str, unsigned int size, sf::Color color) const
{
    sf::Text text{str, font, size};
    text.setFillColor(color);
    return text;
}

void Menu_state::draw_text(sf::RenderWindow& window, std::string const& str, unsigned int size, 
                           sf::Color color, sf::Vector2f pos, sf::Vector2f origin_offset) const
{
    sf::Text text{make_text(str, size, color)};
    sf::FloatRect bounds{text.getLocalBounds()};
    text.setOrigin(bounds.left + origin_offset.x * bounds.width,
                   bounds.top + origin_offset.y * bounds.height);
    text.setPosition(pos.x, pos.y);
    window.draw(text);
}
