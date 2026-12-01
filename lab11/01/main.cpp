#include <iostream>

int bar(int x);

int foo(int x) {
    return bar(x);
}
int bar(int x) {
    return x + 1;
}
int main() {
    std::cout << foo(0) << std::endl;
    return 0;
}
