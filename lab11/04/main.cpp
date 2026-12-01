#include <iostream>
#include <cstdint>

int g1[128];
int g2[128];

void print_range(const char *name, int *arr) {
    uintptr_t first = reinterpret_cast<uintptr_t>(&arr[0]);
    uintptr_t last = reinterpret_cast<uintptr_t>(&arr[127]);
    std::cout << name << ": " << &arr[0] << " .. " << &arr[127]
              << " (dec: " << first << " .. " << last << ")" << std::endl;
}

int main() {
    static int s1[128];
    static int s2[128];

    int st1[128];
    int st2[128];

    int *h1 = new int[128];
    int *h2 = new int[128];

    print_range("global 1", g1);
    print_range("global 2", g2);
    print_range("static 1", s1);
    print_range("static 2", s2);
    print_range("stack  1", st1);
    print_range("stack  2", st2);
    print_range("heap   1", h1);
    print_range("heap   2", h2);

    delete[] h1;
    delete[] h2;
    return 0;
}
