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

    window.setView(window.getDefaultView());
    sf::Vector2u window_size{window.getSize()};
    sf::RectangleShape dim{{static_cast<float>(window_size.x), static_cast<float>(window_size.y)}};
    dim.setFillColor(sf::Color{0, 0, 0, 180});
    window.draw(dim);

    Menu_state::draw(window);
}