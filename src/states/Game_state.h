#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "../core/State.h"
#include "../world/World.h"
#include "../UI/Game_overlay.h"
#include <SFML/Graphics.hpp>
#include <string>

class Game_state : public State
{
public:
    Game_state(std::string const& file_path, int seed);
    ~Game_state() = default;

    void handle(sf::Event const& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    State* get_next_state() override;
    bool is_finished() const override;
    bool update_in_background(float dt) override;
    
    static int get_map();
    void quit();

private:
    World world;
    Game_overlay game_overlay;
    float time_left;
    bool pause_requested;
    bool interact_requested;
    bool game_over;
    bool finished;

    static constexpr int map_count{30};

    std::string get_file(std::string const& file_path, int seed) const;
};

#endif