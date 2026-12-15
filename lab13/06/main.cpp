#include <iostream>
#include <vector>
#include <algorithm>
#include "../05/extbox.h"

int main() {
    std::vector<box*> boxes = {
        new box(5.0, 4.0, 3.0),
        new extbox(10.0, 6.0, 3.0, 1.0),
        new box(2.0, 2.0, 2.0),
        new extbox(8.0, 5.0, 4.0, 0.5),
        new box(10.0, 2.0, 3.0),
        new extbox(6.0, 6.0, 6.0, 1.0),
        new box(4.0, 4.0, 4.0),
        new extbox(7.0, 5.0, 3.0, 0.5)
    };

    std::sort(boxes.begin(), boxes.end(), [](const box *a, const box *b) {
        return a->volume() < b->volume();
    });

    for (const box *b : boxes) {
        std::cout << "volume = " << b->volume() << " -> ";
        b->print();
    }

    for (box *b : boxes) {
        delete b;
    }
    return 0;
}
