#include <iostream>
#include "extbox.h"

int main() {
    box *x = new box(10.0, 6.0, 3.0);
    box *y = new extbox(10.0, 6.0, 3.0, 1.0);

    std::cout << "sizeof(box) = " << sizeof(box) << ", sizeof(extbox) = " << sizeof(extbox) << std::endl;
    x->addr();
    y->addr();
    std::cout << "x->volume() = " << x->volume() << std::endl;
    std::cout << "y->volume() = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
