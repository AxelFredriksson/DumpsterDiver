#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <cstddef>
#include <string>
#include <vector>

struct Score_Entry
{
    std::string name;
    int score;
};

class Highscore
{
public:
    explicit Highscore(std::string const& file_name);

    bool qualifies(int score) const;
    int add(std::string const& name, int score);
    void save() const;
    std::vector<Score_Entry> const& get_entries() const;

private:
    static constexpr std::size_t max_entries{10};

    std::string file_name;
    std::vector<Score_Entry> entries;

    void load();
};

#endif
