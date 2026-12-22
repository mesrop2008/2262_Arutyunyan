#include <iostream>
#include <vector>
#include <string>

template <typename T, typename P>
std::vector<T> filter(const std::vector<T> &V, P pred) {
    std::vector<T> res;
    for (const T &x : V) {
        if (pred(x)) {
            res.push_back(x);
        }
    }
    return res;
}

bool is_even(int x) {
    return x % 2 == 0;
}

struct GreaterThan {
    double threshold;
    bool operator()(double x) const {
        return x > threshold;
    }
};

int main() {
    std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8};
    auto evens = filter(nums, is_even);
    std::cout << "evens:";
    for (int x : evens) std::cout << ' ' << x;
    std::cout << std::endl;

    std::vector<double> vals = {0.5, 2.3, 4.1, 1.8, 5.9, 3.0};
    auto big = filter(vals, GreaterThan{2.5});
    std::cout << "vals > 2.5:";
    for (double x : big) std::cout << ' ' << x;
    std::cout << std::endl;

    std::vector<std::string> words = {"cat", "elephant", "dog", "giraffe", "ant"};
    auto long_words = filter(words, [](const std::string &s) { return s.size() > 3; });
    std::cout << "len > 3:";
    for (const auto &w : long_words) std::cout << ' ' << w;
    std::cout << std::endl;

    return 0;
}
