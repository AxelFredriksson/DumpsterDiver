#ifndef MENU_STATE_H
#define MENU_STATE_H

#include "../core/State.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>
#include <vector>

class Menu_state : public State
{
public:
    Menu_state();
    ~Menu_state() = default;

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    State* get_next_state() override;
    bool is_finished() const override;

private:
    using Action = std::function<State*()>;
    struct Entry
    {
        sf::Text text;
        Action action;
    };
    std::vector<Entry> entries;
    unsigned int selected;

    int seed;
    bool enter_pressed;
    bool quit_requested;

    sf::Font font;

    void add(std::string const& text, Action action);
};

#endif