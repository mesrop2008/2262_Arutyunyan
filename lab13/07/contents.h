#pragma once
#include <iostream>

class contents {
protected:
    double price;
    bool fragility;
public:
    contents(double p, bool f) : price(p), fragility(f) {}
    virtual ~contents() = default;

    virtual double delivery_price() const {
        return price * (fragility ? 0.1 : 0.05);
    }

    virtual void addr() const {
        std::cout << "contents object: " << this << std::endl;
        std::cout << "  &price     = " << &price << std::endl;
        std::cout << "  &fragility = " << &fragility << std::endl;
    }
};
