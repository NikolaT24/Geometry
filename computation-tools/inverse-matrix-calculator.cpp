#include "number-input.hpp"
#include <algorithm>
#include <limits>
#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

int main() {
    int n;
    std::cout << "Enter the dimension of the square matrix: ";
    constexpr int maxDimension = 1024;
    if (!readNumber(std::cin, n) || n < 1 || n > maxDimension) {
        std::cerr << "Error: Expected a dimension between 1 and " << maxDimension << ".\n";
        return 1;
    }

    std::vector<std::vector<long double>> matrix(n, std::vector<long double>(2 * n));
    std::vector<long double> scale(n);

    for (int i = 0; i < n; ++i) {
        std::cout << "Row " << i + 1 << ": ";
        for (int j = 0; j < n; ++j) {
            if (!readNumber(std::cin, matrix[i][j])) {
                std::cerr << "Error: Expected a finite entry at row " << i + 1
                          << ", column " << j + 1 << ".\n";
                return 1;
            }
            scale[i] = std::max(scale[i], std::abs(matrix[i][j]));
        }
        if (scale[i] == 0) {
            std::cerr << "Error: The matrix is singular (zero row).\n";
            return 1;
        }
        matrix[i][i + n] = 1.0;
    }

    constexpr auto underflow = "Error: Numerical underflow during inversion. Rescale the matrix.\n";
    for (int i = 0; i < n; ++i) {
        // Scale each pivot candidate relative to its original row.
        int max_row = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(matrix[k][i]) / scale[k] > std::abs(matrix[max_row][i]) / scale[max_row]) {
                max_row = k;
            }
        }

        if (max_row != i) {
            std::swap(matrix[i], matrix[max_row]);
            std::swap(scale[i], scale[max_row]);
        }

        if (std::abs(matrix[i][i]) / scale[i] <= n * std::numeric_limits<long double>::epsilon()) {
            std::cerr << "\nError: The matrix is singular or too ill-conditioned to invert.\n";
            return 1;
        }

        const auto pivot = matrix[i][i];
        for (int j = 0; j < 2 * n; ++j) {
            // A lost entry can be amplified again by a later pivot.
            const auto entry = matrix[i][j];
            matrix[i][j] /= pivot;
            if (entry != 0 && matrix[i][j] == 0) {
                std::cerr << underflow;
                return 1;
            }
        }

        for (int k = 0; k < n; ++k) {
            if (k != i) {
                const auto factor = matrix[k][i];
                for (int j = 0; j < 2 * n; ++j) {
                    const auto product = factor * matrix[i][j];
                    if (product == 0 && factor != 0 && matrix[i][j] != 0) {
                        std::cerr << underflow;
                        return 1;
                    }
                    matrix[k][j] -= product;
                }
            }
        }
    }

    for (const auto& row : matrix) {
        if (!std::all_of(row.begin(), row.end(), [](auto value) { return std::isfinite(value); })) {
            std::cerr << "Error: Numerical overflow during inversion.\n";
            return 1;
        }
    }
    std::cout << "\n--- Inverse Matrix ---\n" << std::setprecision(12);
    for (int i = 0; i < n; ++i) {
        std::cout << "[ ";
        for (int j = n; j < 2 * n; ++j) {
            std::cout << std::setw(10) << matrix[i][j] << " ";
        }
        std::cout << "]\n";
    }

    return 0;
}
