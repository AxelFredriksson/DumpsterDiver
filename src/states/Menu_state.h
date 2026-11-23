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
    Menu_state(std::string const& name);
    ~Menu_state() = default;

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    State* get_next_state() override;
    bool is_finished() const override;

    void select(std::string const& label);

protected:
    using Action = std::function<State*()>;
    void add(std::string const& text, Action action);
    void draw_over(sf::RenderWindow& window, State& background);

    bool finished;
    sf::Font font;

private:
    struct Entry
    {
        sf::Text text;
        Action action;
    };
    std::vector<Entry> entries;
    unsigned int selected;
    bool enter_pressed;
};

#endif