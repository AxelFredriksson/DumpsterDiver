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

    unsigned int selected_index() const;
    unsigned int num_entries() const;
    std::string entry_string(int i) const;

    void draw_dim(sf::RenderWindow& window) const;
    void draw_panel(sf::RenderWindow& window, sf::FloatRect area, sf::Color fill, sf::Color border, float border_size) const;
    sf::FloatRect draw_frame(sf::RenderWindow& window, State& background, std::string const& title, int money, sf::Color fill, sf::Color accent);
    sf::Text make_text(std::string const& str, unsigned int size, sf::Color color) const;
    float const margin{20.f};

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