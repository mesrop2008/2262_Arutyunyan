#include <iostream>
#include "../02/extbox.h"

int main() {
    box *x = new box(10.0, 6.0, 3.0);
    box *y = new extbox(10.0, 6.0, 3.0, 1.0);

    std::cout << "x->volume() = " << x->volume() << std::endl;
    std::cout << "y->volume() = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
