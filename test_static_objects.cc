#include <iostream>
#include "static_object.h"
#include "building.h"

class Test_Object : public Static_Object
{
public:
    void on_collision() override
    {
        std::cout << "Test_Object krockade!" << std::endl;
    }
};

class Test_Building : public Building
{
public:
    void on_collision() override
    {
        std::cout << "Test_Building krockade!" << std::endl;
    }

    std::unique_ptr<State> open_menu(Player&) override
    {
        return nullptr;
    }
};

int main()
{
    Static_Object* obj = new Test_Object{};
    obj-> on_collision();   // ska skriva ut "Test_Object krockade!"
    delete obj;

    Static_Object* b = new Test_Building{};
    b-> on_collision();   // ska skriva ut "Test_Building krockade!"
    delete b;
}