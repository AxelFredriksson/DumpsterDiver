#include <iostream>
#include "static_object.h"

class Player {};   // tillfällig, tills den riktiga finns

class Test_Object : public Static_Object
{
public:
    void on_collision(Player& player) override
    {
        std::cout << "Test_Object krockade!" << std::endl;
    }
};

int main()
{
    Player p;
    Static_Object* obj = new Test_Object{};
    obj->on_collision(p);
    delete obj;
}