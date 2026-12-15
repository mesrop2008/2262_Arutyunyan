#include <iostream>

class Base {
public:
    virtual void f1() { std::cout << "f1" << std::endl; }
    virtual void f2() { std::cout << "f2" << std::endl; }
    virtual void f3() { std::cout << "f3" << std::endl; }
    virtual ~Base() = default;
};

int main() {
    Base *obj = new Base();
    obj->f1();
    obj->f2();
    obj->f3();
    delete obj;
    return 0;
}
