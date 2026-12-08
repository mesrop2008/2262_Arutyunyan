#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {
        count++;
    }

    void print_addresses(const char *name) {
        std::cout << name << ":" << std::endl;
        std::cout << "  &length = " << &length << std::endl;
        std::cout << "  &widht  = " << &widht << std::endl;
        std::cout << "  &height = " << &height << std::endl;
        std::cout << "  &count  = " << &count << std::endl;
    }
};

int box::count = 0;

int main() {
    box *heap_obj = new box(1.0, 2.0, 3.0);
    static box static_obj(4.0, 5.0, 6.0);
    box stack_obj(7.0, 8.0, 9.0);

    heap_obj->print_addresses("heap_obj");
    static_obj.print_addresses("static_obj");
    stack_obj.print_addresses("stack_obj");

    delete heap_obj;
    return 0;
}
