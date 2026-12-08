#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    double volume() {
        return length * widht * height;
    }

    double surface_area() {
        return 2.0 * (length * widht + length * height + widht * height);
    }
};

int main() {
    box *x = new box(2.0, 3.0, 4.0);
    box *y = new box(5.0, 6.0, 7.0);

    std::cout << "x: volume = " << x->volume() << ", surface_area = " << x->surface_area() << std::endl;
    std::cout << "y: volume = " << y->volume() << ", surface_area = " << y->surface_area() << std::endl;

    delete x;
    delete y;
    return 0;
}
