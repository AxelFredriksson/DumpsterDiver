#ifndef BACKPACK_H
#define BACKPACK_H
#include <string>
#include <vector>


class Backpack
{
public:
    Backpack();

    int get_capacity() const;

private:
    int capacity;
    //vector<Valubles> items;
    
};

#endif