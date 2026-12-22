#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>
#include <algorithm>

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");

    int n = 0;
    in >> n;
    std::string dummy;
    std::getline(in, dummy);

    std::vector<std::tuple<std::string, int, int, int>> cars;
    for (int i = 0; i < n; ++i) {
        std::string brand;
        std::getline(in, brand);
        int year = 0, mileage = 0, price = 0;
        in >> year >> mileage >> price;
        std::getline(in, dummy);
        cars.emplace_back(brand, year, mileage, price);
    }

    std::sort(cars.begin(), cars.end(), [](const auto &a, const auto &b) {
        return std::get<3>(a) < std::get<3>(b);
    });

    out << n << '\n';
    std::cout << n << std::endl;
    for (const auto &car : cars) {
        out << std::get<0>(car) << '\n'
            << std::get<1>(car) << ' ' << std::get<2>(car) << ' ' << std::get<3>(car) << '\n';
        std::cout << std::get<0>(car) << std::endl
                  << std::get<1>(car) << ' ' << std::get<2>(car) << ' ' << std::get<3>(car) << std::endl;
    }

    return 0;
}
