#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include <stdexcept>

template <typename Tkey, typename Tvalue>
class dictionary {
private:
    std::vector<std::pair<Tkey, Tvalue>> data;
public:
    void add(const Tkey &k, const Tvalue &v) {
        for (auto &item : data) {
            if (item.first == k) {
                item.second = v;
                return;
            }
        }
        data.emplace_back(k, v);
    }

    Tvalue &find(const Tkey &k) {
        for (auto &item : data) {
            if (item.first == k) {
                return item.second;
            }
        }
        throw std::out_of_range("Key not found");
    }

    const Tvalue &find(const Tkey &k) const {
        for (const auto &item : data) {
            if (item.first == k) {
                return item.second;
            }
        }
        throw std::out_of_range("Key not found");
    }
};

template <typename Tvalue>
class dictionary<int, Tvalue> {
private:
    std::vector<Tvalue> data;
    std::vector<bool> used;
public:
    void add(int k, const Tvalue &v) {
        if (k < 0)
            throw std::out_of_range("Negative key not allowed");
        if (static_cast<size_t>(k) >= data.size()) {
            data.resize(k + 1);
            used.resize(k + 1, false);
        }
        data[k] = v;
        used[k] = true;
    }

    Tvalue &find(int k) {
        if (k < 0 || static_cast<size_t>(k) >= data.size() || !used[k])
            throw std::out_of_range("Key not found");
        return data[k];
    }

    const Tvalue &find(int k) const {
        if (k < 0 || static_cast<size_t>(k) >= data.size() || !used[k])
            throw std::out_of_range("Key not found");
        return data[k];
    }
};

int main() {
    dictionary<std::string, int> d_str;
    d_str.add("one", 1);
    d_str.add("two", 2);
    d_str.add("three", 3);
    d_str.add("two", 22);

    std::cout << "dictionary<string, int>:" << std::endl;
    std::cout << "  one   -> " << d_str.find("one") << std::endl;
    std::cout << "  two   -> " << d_str.find("two") << std::endl;
    std::cout << "  three -> " << d_str.find("three") << std::endl;

    dictionary<int, std::string> d_int;
    d_int.add(0, "zero");
    d_int.add(5, "five");
    d_int.add(2, "two");
    d_int.add(5, "FIVE");

    std::cout << "dictionary<int, string>:" << std::endl;
    std::cout << "  0 -> " << d_int.find(0) << std::endl;
    std::cout << "  2 -> " << d_int.find(2) << std::endl;
    std::cout << "  5 -> " << d_int.find(5) << std::endl;

    return 0;
}
