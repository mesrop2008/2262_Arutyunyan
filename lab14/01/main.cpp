#include <iostream>
#include <string>
#include <complex>

template <typename T>
T my_abs(T x) {
    return x < 0 ? -x : x;
}

template <typename T>
T my_min(T x, T y) {
    return x < y ? x : y;
}

template <typename T>
int my_sign(T x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

int main() {
    int ai = -5, bi = 3;
    double ad = -2.5, bd = 1.7;
    std::string as = "apple", bs = "banana";
    std::complex<double> ac(3.0, 4.0);

    std::cout << "abs(int): " << my_abs(ai) << std::endl;
    std::cout << "abs(double): " << my_abs(ad) << std::endl;

    std::cout << "min(int): " << my_min(ai, bi) << std::endl;
    std::cout << "min(double): " << my_min(ad, bd) << std::endl;
    std::cout << "min(string): " << my_min(as, bs) << std::endl;

    std::cout << "sign(int): " << my_sign(ai) << ", " << my_sign(0) << ", " << my_sign(bi) << std::endl;
    std::cout << "sign(double): " << my_sign(ad) << ", " << my_sign(0.0) << ", " << my_sign(bd) << std::endl;

    (void)ac;
    return 0;
}
