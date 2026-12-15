#include <iostream>

class Base {
public:
    int a = 1;
};

class Left : virtual public Base {
public:
    int b = 2;
};

class Right : virtual public Base {
public:
    int c = 3;
};

class Derived : public Left, public Right {
public:
    int d = 4;
};

int main() {
    Derived obj;
    std::cout << "sizeof(Derived) = " << sizeof(Derived) << std::endl;
    std::cout << "&obj = " << &obj << std::endl;
    std::cout << "&a   = " << &obj.a << std::endl;
    std::cout << "&b   = " << &obj.b << std::endl;
    std::cout << "&c   = " << &obj.c << std::endl;
    std::cout << "&d   = " << &obj.d << std::endl;
    return 0;
}
