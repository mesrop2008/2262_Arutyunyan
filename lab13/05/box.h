#pragma once
#include <iostream>

class box {
protected:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
    virtual ~box() = default;

    virtual double volume() const {
        return length * widht * height;
    }

    virtual void addr() const {
        std::cout << "object: " << this << std::endl;
        std::cout << "  &length = " << &length << std::endl;
        std::cout << "  &widht  = " << &widht << std::endl;
        std::cout << "  &height = " << &height << std::endl;
    }

    virtual void print() const {
        std::cout << "box(" << length << ", " << widht << ", " << height << ")" << std::endl;
    }
};
