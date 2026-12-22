#include <iostream>

template <int N, typename T>
constexpr __attribute__((always_inline)) T ipow(T x) {
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int N, T x) {
    if (N == 1)
        return x;
    else if (N % 2 == 0)
        return ipow(N / 2, x * x);
    else
        return ipow(N / 2, x * x) * x;
}

int main() {
    constexpr int a = ipow<10>(2);
    constexpr double b = ipow<5>(1.5);
    int n = 10;
    int c = ipow(n, 2);
    double d = ipow(5, 1.5);

    std::cout << "ipow<10>(2)   = " << a << std::endl;
    std::cout << "ipow<5>(1.5)  = " << b << std::endl;
    std::cout << "ipow(10, 2)   = " << c << std::endl;
    std::cout << "ipow(5, 1.5)  = " << d << std::endl;
    return 0;
}
