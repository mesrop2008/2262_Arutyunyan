#include <iostream>
#include "package.h"

int main() {
    package p_stack(10.0, 6.0, 4.0, 0.5, 1000.0, true);
    package *p_heap = new package(12.0, 8.0, 5.0, 1.0, 500.0, false);

    std::cout << "sizeof(package) = " << sizeof(package) << std::endl;
    std::cout << "delivery_price (stack) = " << p_stack.delivery_price() << std::endl;

    std::cout << "--- stack package ---" << std::endl;
    p_stack.addr();

    std::cout << "--- heap package ---" << std::endl;
    p_heap->addr();

    box *pb = p_heap;
    extbox *pe = p_heap;
    contents *pc = p_heap;

    std::cout << "box*      = " << pb << std::endl;
    std::cout << "extbox*   = " << pe << std::endl;
    std::cout << "contents* = " << pc << std::endl;

    delete p_heap;
    return 0;
}
