#include <iostream>

class Printable {
public:
    virtual void print() const = 0;
    virtual ~Printable() = default;
};

class Scalable {
public:
    virtual void scale(double factor) = 0;
    virtual ~Scalable() = default;
};

class Square : public Printable, public Scalable {
private:
    double side;
public:
    Square(double s) : side(s) {}

    void print() const override {
        std::cout << "Square side=" << side << std::endl;
    }

    void scale(double factor) override {
        side *= factor;
    }
};

int main() {
    Square sq(4.0);
    sq.print();
    sq.scale(2.5);
    sq.print();
    return 0;
}
