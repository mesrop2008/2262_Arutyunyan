#include <iostream>
#include <string>

template <typename T1, typename T2, typename T3>
struct triplex {
    T1 first;
    T2 second;
    T3 third;

    triplex() : first(), second(), third() {}
    triplex(const T1 &a, const T2 &b, const T3 &c) : first(a), second(b), third(c) {}

    bool operator==(const triplex &other) const {
        return first == other.first && second == other.second && third == other.third;
    }

    bool operator!=(const triplex &other) const {
        return !(*this == other);
    }

    void print() const {
        std::cout << "(" << first << ", " << second << ", " << third << ")" << std::endl;
    }
};

template <typename T1, typename T2, typename T3>
triplex<T1, T2, T3> make_triplex(const T1 &a, const T2 &b, const T3 &c) {
    return triplex<T1, T2, T3>(a, b, c);
}

int main() {
    triplex<int, double, std::string> t1(1, 2.5, "hello");
    auto t2 = make_triplex(1, 2.5, std::string("hello"));
    triplex<int, double, std::string> t3;

    t1.print();
    t2.print();
    t3.print();

    std::cout << std::boolalpha;
    std::cout << "t1 == t2: " << (t1 == t2) << std::endl;
    std::cout << "t1 == t3: " << (t1 == t3) << std::endl;
    return 0;
}
