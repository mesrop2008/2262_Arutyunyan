#include <iostream>
#include "../02/extbox.h"

int main() {
    box b1(10.0, 6.0, 4.0);
    box b2(5.0, 4.0, 3.0);
    box *bh1 = new box(2.0, 3.0, 4.0);
    box *bh2 = new box(8.0, 2.0, 2.0);

    extbox e1(10.0, 6.0, 4.0, 0.5);
    extbox e2(12.0, 8.0, 5.0, 1.0);
    extbox *eh1 = new extbox(10.0, 6.0, 3.0, 1.0);
    extbox *eh2 = new extbox(7.0, 5.0, 4.0, 0.5);

    std::cout << "sizeof(box) = " << sizeof(box) << ", sizeof(extbox) = " << sizeof(extbox) << std::endl;

    std::cout << "--- stack box b1 ---" << std::endl;
    b1.addr();
    std::cout << "volume = " << b1.volume() << std::endl;

    std::cout << "--- heap box bh1 ---" << std::endl;
    bh1->addr();
    std::cout << "volume = " << bh1->volume() << std::endl;

    std::cout << "--- stack extbox e1 ---" << std::endl;
    e1.addr();
    std::cout << "volume = " << e1.volume() << std::endl;

    std::cout << "--- heap extbox eh1 ---" << std::endl;
    eh1->addr();
    std::cout << "volume = " << eh1->volume() << std::endl;

    delete bh1;
    delete bh2;
    delete eh1;
    delete eh2;
    return 0;
}
