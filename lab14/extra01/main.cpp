#include <iostream>
#include <string>

template <typename T>
struct comparator {
    static bool is_equal(const T &a, const T &b) {
        return a == b;
    }
};

template <typename T>
struct comparator<T*> {
    static bool is_equal(T *const &a, T *const &b) {
        if (a == nullptr && b == nullptr) return true;
        if (a == nullptr || b == nullptr) return false;
        return *a == *b;
    }
};

int main() {
    int a = 10, b = 10, c = 20;
    std::string s1 = "abc", s2 = "abc";
    int *p1 = &a, *p2 = &b, *p3 = &c;
    int *np1 = nullptr, *np2 = nullptr;

    std::cout << std::boolalpha;
    std::cout << "int (10, 10):        " << comparator<int>::is_equal(a, b) << std::endl;
    std::cout << "int (10, 20):        " << comparator<int>::is_equal(a, c) << std::endl;
    std::cout << "string (abc, abc):   " << comparator<std::string>::is_equal(s1, s2) << std::endl;
    std::cout << "int* (&a, &b):       " << comparator<int*>::is_equal(p1, p2) << std::endl;
    std::cout << "int* (&a, &c):       " << comparator<int*>::is_equal(p1, p3) << std::endl;
    std::cout << "int* (null, null):   " << comparator<int*>::is_equal(np1, np2) << std::endl;
    std::cout << "int* (&a, null):     " << comparator<int*>::is_equal(p1, np1) << std::endl;
    std::cout << "int* (null, &c):     " << comparator<int*>::is_equal(np1, p3) << std::endl;
    return 0;
}
