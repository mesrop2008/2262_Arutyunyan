#pragma once
#include "../05/extbox.h"
#include "contents.h"

class package : public extbox, public contents {
public:
    package(double l, double w, double h, double t, double p, bool f)
        : extbox(l, w, h, t), contents(p, f) {}

    double delivery_price() const override {
        double base = contents::delivery_price();
        double vol_fee = length * widht * height * 0.02;
        return base + vol_fee;
    }

    void addr() const override {
        std::cout << "package object: " << this << std::endl;
        extbox::addr();
        contents::addr();
    }
};
