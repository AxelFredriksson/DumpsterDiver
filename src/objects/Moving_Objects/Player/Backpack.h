#ifndef BACKPACK_H
#define BACKPACK_H
#include <string>
#include <vector>


class Backpack
{
public:
    explicit Backpack(int capacity);

    int get_capacity() const;
    bool add_item(int value);
    int get_count() const;
    bool is_full() const;
    int remove_all();
    void clear();
    void upgrade(int extra_slots);

private:
    int capacity;
    std::vector<int> items;
    
};

#endif