#include <iostream>
#include "src/objects/Static_objects/Block/block.h"
#include "src/objects/Static_objects/Building/building.h"
#include "src/core/State.h"


class Player {};   // tillfällig, tills den riktiga finns

class Test_Object : public Static_Object
{
public:

    using Static_Object::Static_Object;

    void on_collision(Player&) override
    {
        std::cout << "Test_Object krockade!" << std::endl;
    }
};

class Test_Building : public Building
{
public:

    using Building::Building;

    void on_collision(Player&) override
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
    sf::Texture texture{};
    sf::Vector2f pos{0.f, 0.f};


    Player p;
    Static_Object* obj = new Test_Object{texture, pos};
    obj->on_collision(p);
    delete obj;

    Static_Object* b = new Test_Building{texture, pos};
    b-> on_collision(p);   // ska skriva ut "Test_Building krockade!"
    delete b;

    Block carton{texture, pos, Material::Carton};
    std::cout << carton.is_broken() << std::endl;  
    carton.hit(1);
    Block metal{texture, pos, Material::Metal};  
    metal.hit(1);
    std::cout << metal.is_broken() << std::endl;  
}