#include "Backpack.h"

Backpack::Backpack(int capacity) 
    : capacity{capacity}, items{}
{}

int Backpack::get_capacity() const
{
    return capacity;
}

bool Backpack::add_item(int value)
{
    bool added{false};

    if (!is_full())
    {
        items.push_back(value);
        added = true;
    }

    return added;
}

int Backpack::get_count() const
{
    return static_cast<int>(items.size());
}

bool Backpack::is_full() const
{
    return get_count() >=capacity;
}

int Backpack::remove_all()
{
    int total{0};

    for (int value : items)
    {
        total += value;
    }

    items.clear();
    return total;
}

void Backpack::clear()
{
    items.clear();
}

void Backpack::upgrade(int extra_slots)
{
    if (extra_slots > 0)
    {
        capacity += extra_slots;
    }
}