#include "Highscore.h"
#include <fstream>
#include <stdexcept>

Highscore::Highscore(std::string const& file_name)
    : file_name{file_name}, entries{}
{
    load();
}

void Highscore::load()
{
    std::ifstream input{file_name};
    if(!input) {return;}

    Score_Entry entry{};
    while (input >> entry.name >> entry.score)
    {
        if(entries.size() < max_entries)
        {
            entries.push_back(entry);
        }
    }
}


bool Highscore::qualifies(int score) const
{
    return entries.size() < max_entries || score > entries.back().score;
}

int Highscore::add(std::string const& name, int score)
{
    if(!qualifies(score))
    {
        return -1;
    }

    std::size_t pos{0};
    while(pos < entries.size() && entries.at(pos).score >= score)
    {++pos;}

    entries.insert(entries.begin() + static_cast<std::ptrdiff_t>(pos), Score_Entry{name, score});
    if (entries.size() > max_entries) {entries.pop_back();}
    return static_cast<int>(pos);
}


void Highscore::save() const
{
    std::ofstream output{file_name};
    if (!output)
    {
        throw std::runtime_error{"Kunde inte spara topplistan"};
    }
    for(Score_Entry const& e :  entries)
    {
        output << e.name << ' ' << e.score << '\n';
    }

}

std::vector<Score_Entry> const& Highscore::get_entries() const
{
    return entries;
}