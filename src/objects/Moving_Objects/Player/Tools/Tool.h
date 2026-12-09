#ifndef TOOL_H
#define TOOL_H

#include <SFML/Graphics.hpp>

class Player;
class World;

class Tool
{
public:
    Tool(sf::Texture const& icon, int count);
    virtual ~Tool() = default;

    virtual void use(Player& player, World& world) = 0;
    virtual float cooldown(Player const& player) const = 0;

    sf::Texture const& get_icon() const;
    int get_count() const;
    int is_empty() const;
    void add_count(int n);

protected:
    void consume();
    sf::Texture const& icon;
    int count;
};

class Pickaxe : public Tool
{
public:
    Pickaxe(sf::Texture const& icon);

    void use(Player& player, World& world) override;
    float cooldown(Player const& player) const override;
};

class Bomb_tool : public Tool
{
public:
    using Tool::Tool;
    void use(Player& player, World& world) override;
    float cooldown(Player const& player) const override;

};

class Coffee_tool : public Tool
{
public:
    Coffee_tool(sf::Texture const& icon, int count, float duration);
    void use(Player& player, World& world) override;
    float cooldown(Player const& player) const override;

private:
    float duration;

};

class Beer_tool : public Tool
{
public:
    Beer_tool(sf::Texture const& icon, int count, float duration);
    void use(Player& player, World& world) override;
    float cooldown(Player const& player) const override;

private:
    float duration;

};

#endif