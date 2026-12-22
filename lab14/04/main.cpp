#include <iostream>
#include <vector>

int main() {
    std::vector<int> v1(100);
    std::vector<int> v2(100, 0);
    std::vector v3(100, 0);

    std::cout << "v1 size: " << v1.size() << ", v1[0]: " << v1[0] << std::endl;
    std::cout << "v2 size: " << v2.size() << ", v2[0]: " << v2[0] << std::endl;
    std::cout << "v3 size: " << v3.size() << ", v3[0]: " << v3[0] << std::endl;
    return 0;
}
