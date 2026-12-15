#pragma once
#include "box.h"

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double l, double w, double h, double t) : box(l, w, h), thickness(t) {}

    double volume() const override {
        double il = length - 2.0 * thickness;
        double iw = widht - 2.0 * thickness;
        double ih = height - 2.0 * thickness;
        if (il < 0) il = 0;
        if (iw < 0) iw = 0;
        if (ih < 0) ih = 0;
        return il * iw * ih;
    }

    void addr() const override {
        box::addr();
        std::cout << "  &thickness = " << &thickness << std::endl;
    }

    void print() const override {
        box::print();
        std::cout << "  thickness = " << thickness << std::endl;
    }
};
