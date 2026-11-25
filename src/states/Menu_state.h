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

    void draw_dim(sf::RenderWindow& window, int opacity = 180) const;
    void draw_panel(sf::RenderWindow& window, sf::FloatRect area, sf::Color fill, sf::Color border, float border_size) const;
    sf::FloatRect draw_frame(sf::RenderWindow& window, State& background, std::string const& title, int money, sf::Color fill, sf::Color accent);
    sf::Text make_text(std::string const& str, unsigned int size, sf::Color color) const;
    void draw_text(sf::RenderWindow& window, std::string const& str, unsigned int size,
                   sf::Color color, sf::Vector2f pos, sf::Vector2f origin_offset = {0.f, 0.f}) const;
    float const margin{24.f};

    bool finished;
    sf::Font font;
    sf::Color const gold{239, 191, 4};
    sf::Color const grey{125, 125, 125};
    sf::Color const shade{0, 0, 0, 80};
    sf::Color const green{12, 220, 42};

    float const entry_text_size{64.f};
    float const entry_gap{24.f};

private:
    struct Entry
    {
        std::string label;
        Action action;
    };
    std::vector<Entry> entries;
    unsigned int selected;
    bool enter_pressed;
};

#endif