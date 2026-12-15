#include <iostream>
#include "box.h"

int main() {
    box b(10.0, 6.0, 4.0);
    b.print();
    std::cout << "volume = " << b.volume() << std::endl;
    b.addr();
    std::cout << "sizeof(b) = " << sizeof(b) << std::endl;
    return 0;
}
