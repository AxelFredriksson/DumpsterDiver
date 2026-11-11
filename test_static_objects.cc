#include <iostream>
#include "static_object.h"

class Test_Object : public Static_Object
{
public:
    void on_collision() override
    {
        std::cout << "Test_Object krockade!" << std::endl;
    }
};

int main()
{
    Static_Object* obj = new Test_Object{};
    obj-> on_collision();   // ska skriva ut "Test_Object krockade!"
    delete obj;
}