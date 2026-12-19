#pragma once

#include "number-input.hpp"
#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace projection {

using Vector = std::array<long double, 4>;
using Matrix = std::array<Vector, 4>;

inline Vector readVector(const char* prompt) {
    std::cout << prompt << '\n';
    Vector values{};
    for (auto& value : values) {
        if (!readNumber(std::cin, value)) {
            throw std::invalid_argument("Expected four finite numbers.");
        }
    }
    if (values == Vector{}) {
        throw std::invalid_argument("A homogeneous point or plane cannot be the zero vector.");
    }
    return values;
}

// In homogeneous coordinates a zero final component changes a finite
// point into a direction. A nonzero product rounded to zero is unsafe.
inline long double checkedProduct(long double a, long double b) {
    const auto product = a * b;
    if (!std::isfinite(product)) {
        throw std::overflow_error("Rescale the homogeneous coordinates.");
    }
    if (product == 0 && a != 0 && b != 0) {
        throw std::underflow_error("Rescale the homogeneous coordinates.");
    }
    return product;
}

inline long double dot(const Vector& a, const Vector& b) {
    long double sum = 0, magnitude = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto term = checkedProduct(a[i], b[i]);
        sum += term;
        magnitude += std::abs(term);
    }
    if (!std::isfinite(magnitude)) {
        throw std::overflow_error("Rescale the homogeneous coordinates.");
    }
    // A fixed absolute threshold would change the result when a point is rescaled.
    return std::abs(sum) <= 8 * std::numeric_limits<long double>::epsilon() * magnitude ? 0 : sum;
}

inline Matrix readProjection() {
    const auto center = readVector("Enter the coordinates for the center of projection S (x y z t):");
    const auto plane = readVector("Enter the coefficients of the projection plane pi (A B C D):");
    if (dot(plane, center) == 0) {
        throw std::invalid_argument("The center of projection lies on the projection plane.");
    }

    // M = (pi · S) I - S pi^T
    Matrix matrix{};
    for (std::size_t i = 0; i < matrix.size(); ++i) {
        // Sum the other terms directly to avoid subtracting two nearly equal values.
        auto otherTerms = plane;
        otherTerms[i] = 0;
        matrix[i][i] = dot(otherTerms, center);
        for (std::size_t j = 0; j < matrix[i].size(); ++j) {
            if (i == j || center[i] == 0 || plane[j] == 0) continue;
            matrix[i][j] = checkedProduct(-center[i], plane[j]);
        }
    }
    return matrix;
}

} // namespace projection
