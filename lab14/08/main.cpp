#include <iostream>
#include <vector>
#include <string>

template <typename T>
class numerator {
private:
    int id;
    T value;
public:
    static int count;

    numerator(T v) : id(count++), value(v) {}

    int getid() const {
        return id;
    }

    T getval() const {
        return value;
    }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (const auto &el : v) {
        std::cout << "v " << el.getid() << " " << el.getval() << std::endl;
    }

    numerator<double> d1 = 1.5, d2 = 2.5;
    std::cout << "d1 " << d1.getid() << " " << d1.getval() << std::endl;
    std::cout << "d2 " << d2.getid() << " " << d2.getval() << std::endl;

    numerator<std::string> s1 = std::string("hello"), s2 = std::string("world");
    std::cout << "s1 " << s1.getid() << " " << s1.getval() << std::endl;
    std::cout << "s2 " << s2.getid() << " " << s2.getval() << std::endl;

    std::cout << "count<int>    = " << numerator<int>::count << std::endl;
    std::cout << "count<double> = " << numerator<double>::count << std::endl;
    std::cout << "count<string> = " << numerator<std::string>::count << std::endl;
    return 0;
}
