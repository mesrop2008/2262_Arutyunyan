#include <iostream>
#include <tuple>
#include <utility>

template <typename Tuple, size_t... Is>
void print_tuple_impl(const Tuple &t, std::index_sequence<Is...>) {
    ((std::cout << (Is == 0 ? "" : " ") << std::get<Is>(t)), ...);
    std::cout << std::endl;
}

template <typename... Args>
void print_tuple(const std::tuple<Args...> &t) {
    print_tuple_impl(t, std::index_sequence_for<Args...>{});
}

int main() {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    print_tuple(t);
    return 0;
}
