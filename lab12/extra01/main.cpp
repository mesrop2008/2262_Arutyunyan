#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <stdexcept>

class matrix {
private:
    size_t n;
    std::vector<std::vector<double>> data;

public:
    matrix(size_t size, double fill = 0.0) : n(size), data(size, std::vector<double>(size, fill)) {}

    matrix(const std::vector<std::vector<double>> &values) : n(values.size()), data(values) {
        for (size_t i = 0; i < n; ++i) {
            if (data[i].size() != n)
                throw std::invalid_argument("Matrix must be square");
        }
    }

    size_t size() const {
        return n;
    }

    double at(size_t i, size_t j) const {
        return data[i][j];
    }

    void set(size_t i, size_t j, double val) {
        data[i][j] = val;
    }

    matrix add(const matrix &other) const {
        if (n != other.n)
            throw std::invalid_argument("Matrix sizes must match");
        matrix res(n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                res.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return res;
    }

    matrix multiply(double scalar) const {
        matrix res(n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                res.data[i][j] = data[i][j] * scalar;
            }
        }
        return res;
    }

    matrix multiply(const matrix &other) const {
        if (n != other.n)
            throw std::invalid_argument("Matrix sizes must match");
        matrix res(n, 0.0);
        for (size_t i = 0; i < n; ++i) {
            for (size_t k = 0; k < n; ++k) {
                for (size_t j = 0; j < n; ++j) {
                    res.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return res;
    }

    matrix operator+(const matrix &other) const {
        return add(other);
    }

    matrix operator*(double scalar) const {
        return multiply(scalar);
    }

    matrix operator*(const matrix &other) const {
        return multiply(other);
    }

    double determinant() const {
        if (n == 0)
            return 1.0;
        std::vector<std::vector<double>> m = data;
        double det = 1.0;
        for (size_t i = 0; i < n; ++i) {
            size_t pivot = i;
            for (size_t row = i + 1; row < n; ++row) {
                if (std::abs(m[row][i]) > std::abs(m[pivot][i]))
                    pivot = row;
            }
            if (std::abs(m[pivot][i]) < 1e-12)
                return 0.0;
            if (pivot != i) {
                std::swap(m[i], m[pivot]);
                det = -det;
            }
            det *= m[i][i];
            for (size_t row = i + 1; row < n; ++row) {
                double factor = m[row][i] / m[i][i];
                for (size_t col = i; col < n; ++col) {
                    m[row][col] -= factor * m[i][col];
                }
            }
        }
        return det;
    }

    void print() const {
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                std::cout << std::setw(8) << data[i][j];
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    matrix A({
        {2, 1, 3},
        {0, -1, 4},
        {5, 2, 0}
    });

    matrix B({
        {1, 0, -2},
        {3, 4, 1},
        {-1, 2, 5}
    });

    std::cout << "Matrix A:" << std::endl;
    A.print();
    std::cout << "det(A) = " << A.determinant() << std::endl << std::endl;

    std::cout << "Matrix B:" << std::endl;
    B.print();
    std::cout << "det(B) = " << B.determinant() << std::endl << std::endl;

    matrix C = A + B;
    std::cout << "A + B:" << std::endl;
    C.print();
    std::cout << std::endl;

    matrix D = A * B;
    std::cout << "A * B:" << std::endl;
    D.print();
    std::cout << std::endl;

    matrix E = A * 2.5;
    std::cout << "A * 2.5:" << std::endl;
    E.print();

    return 0;
}
