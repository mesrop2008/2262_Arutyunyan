#include <iostream>
#include <vector>
#include "../07/package.h"

int main() {
    std::vector<box*> items = {
        new box(2.0, 3.0, 4.0),
        new extbox(5.0, 4.0, 3.0, 0.5),
        new package(10.0, 6.0, 4.0, 0.5, 1000.0, true),
        new box(1.0, 2.0, 3.0),
        new package(8.0, 5.0, 3.0, 0.5, 500.0, false),
        new extbox(6.0, 6.0, 6.0, 1.0)
    };

    int cnt_box = 0;
    int cnt_extbox = 0;
    int cnt_package = 0;

    for (box *item : items) {
        if (dynamic_cast<package*>(item) != nullptr) {
            cnt_package++;
        } else if (dynamic_cast<extbox*>(item) != nullptr) {
            cnt_extbox++;
        } else {
            cnt_box++;
        }
    }

    std::cout << "box:     " << cnt_box << std::endl;
    std::cout << "extbox:  " << cnt_extbox << std::endl;
    std::cout << "package: " << cnt_package << std::endl;

    for (box *item : items) {
        delete item;
    }
    return 0;
}
