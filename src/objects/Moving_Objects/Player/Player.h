#ifndef PLAYER_H
#define PLAYER_H
#include "../Moving_Object.h"
#include "./Tools/Tool.h"
#include "Toolbar.h"
#include "Backpack.h"
#include <SFML/Graphics.hpp>

class World;

struct Player_Stats : Moving_Stats
{
    float walk_speed{150.f};
    float climb_speed{75.f};
    float ladder_climb_boost{1};
    float jump_speed{60.f};
    int lives{3};
    sf::Vector2f start_pos{100.f,100.f};
    int backpack_capacity{10};
    float climb_time{0.5f};
    float dig_time{0.5f};
    int dig_damage{1};
    float invincible_time{1.5f};
    float lantern_radius{4};
    int max_lives{3};
    float speed_boost{1.3f};
    float dig_boost{1.5};
    float tool_boost{1.3f};
    int max_tool_level{3};
};

class Player : public Moving_Object
{
public:
    Player(sf::Texture const& texture, sf::Vector2f position, Player_Stats const& stats);

    void update(float dt) override;
    void take_damage(int damage);
    bool hit(int damage);
    bool add_life();
    bool add_tool(Tool* tool);
    int get_lives() const;
    int get_max_lives() const;
    sf::Vector2f get_position() const;

    Backpack const& get_backpack() const;
    Toolbar const& get_toolbar() const;

    int get_money() const;
    void add_money(int amount);
    int get_total_earned() const;
    void add_earned(int amount);
    bool spend(int amount);
    bool pick_up(int value);
    int sell_backpack();
    void upgrade_backpack(int extra_slots);

    bool use_request();
    void use_selected_tool(World& world);
    sf::Vector2f get_direction() const;
    int get_dig_damage() const;

    sf::FloatRect get_bounds() const override;

    float get_lantern_radius() const;

    void boost_speed(float duration);
    void boost_dig(float duration);
    bool upgrade_tool();
    
    void play_dig_animation();
    float get_dig_time() const;

    bool add_time(float seconds);
    float take_bonus_time();

    void set_on_ladder(bool ladder);

private:
    void read_input(float dt);

    float walk_speed;
    float climb_speed;
    float ladder_climb_boost;
    float jump_speed;
    int lives;
    int max_lives;
    int money;
    int total_earned{0};
    float invincible_time;
    float invincible_timer{0.f};

    float speed_boost_timer{0.f};
    float dig_boost_timer{0.f};

    float speed_boost;
    float dig_boost;

    int tool_level{0};
    int max_tool_level;
    float tool_boost;

    bool climbing{false};
    float climb_release_time{0.f};
    float climb_time;

    bool diging{false};
    float dig_time;
    int dig_damage;
    float use_cooldown{0.f};
    bool use_requested{false};

    bool on_ladder{false};
    
    float lantern_radius;
    sf::Vector2f start_pos;
    Backpack backpack;
    Toolbar toolbar;

    float bonus_time{0.f};

    //Animation för player
    enum class Animation
    {
    walk = 0,        // värdet = raden i bilden
    climb = 2,
    front = 3,
    dig_side = 4,
    dig_down = 5,
    dig_up = 6
    };

    static constexpr int frame_size{16};
    static constexpr float frame_duration{0.12f};   // sekunder per ruta

    Animation animation{Animation::walk};
    int frame{0};
    float frame_timer{0.f};
    float dig_anim_timer{0.f};
    bool facing_left{false};

    static int frame_count(Animation a);
    void choose_animation();
    void animate(float dt);
    void update_sprite();

};

#endif