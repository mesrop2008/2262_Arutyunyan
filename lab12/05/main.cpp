#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    void set_length(double l) {
        length = l;
    }

    double volume() {
        return length * widht * height;
    }
};

int main() {
    box *x = new box(1.0, 2.0, 3.0);
    box *y = new box(4.0, 5.0, 6.0);
    std::cout << "Initial: x=" << x << " vol=" << x->volume()
              << ", y=" << y << " vol=" << y->volume() << std::endl;

    *x = *y;
    std::cout << "After *x = *y: x=" << x << " vol=" << x->volume()
              << ", y=" << y << " vol=" << y->volume() << std::endl;

    y->set_length(10.0);
    std::cout << "After y->set_length(10): x vol=" << x->volume()
              << ", y vol=" << y->volume() << std::endl;

    box *old_x = x;
    x = y;
    std::cout << "After x = y: x=" << x << " vol=" << x->volume()
              << ", y=" << y << " vol=" << y->volume() << std::endl;

    y->set_length(20.0);
    std::cout << "After y->set_length(20): x vol=" << x->volume()
              << ", y vol=" << y->volume() << std::endl;

    delete old_x;
    delete y;
    return 0;
}
