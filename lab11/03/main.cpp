#include <iostream>
#include <vector>

void dosome_1(const std::vector<int> &V) {
    int s = 0;
    for (int x : V) s += x;
    std::cout << "dosome_1: addr=" << &V[0] << " sum=" << s << std::endl;
}

void dosome_2(std::vector<int> &V) {
    int s = 0;
    for (int x : V) s += x;
    std::cout << "dosome_2: addr=" << &V[0] << " sum=" << s << std::endl;
}

void dosome_3(const std::vector<int> V) {
    int s = 0;
    for (int x : V) s += x;
    std::cout << "dosome_3: addr=" << &V[0] << " sum=" << s << std::endl;
}

void dosome_4(std::vector<int> V) {
    int s = 0;
    for (int x : V) s += x;
    std::cout << "dosome_4: addr=" << &V[0] << " sum=" << s << std::endl;
}

int main() {
    std::vector<int> v = {1, 2, 3};
    std::cout << "main v:   addr=" << &v[0] << std::endl;

    dosome_1(v);
    dosome_2(v);
    dosome_3(v);
    dosome_4(v);

    dosome_1({1, 2, 3});
    dosome_3({1, 2, 3});
    dosome_4({1, 2, 3});

    return 0;
}
