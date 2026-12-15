#include "projection.hpp"
#include <iomanip>

int main() try {
    const auto matrix = projection::readProjection();
    const auto point = projection::readVector("Enter the coordinates of the point to project X (x y z t):");
    projection::Vector projected{};
    for (std::size_t i = 0; i < projected.size(); ++i) {
        projected[i] = projection::dot(matrix[i], point);
    }

    // t = 0 alone is valid. Only the zero vector fails to represent a point.
    if (projected == projection::Vector{}) {
        std::cerr << "Error: Projection is undefined at the center of projection.\n";
        return 1;
    }

    std::cout << "\n--- Results ---\nProjected Point X* in homogeneous coordinates:\n[ "
              << std::setprecision(12);
    for (std::size_t i = 0; i < projected.size(); ++i) {
        if (i) std::cout << ", ";
        std::cout << projected[i];
    }
    std::cout << " ]\n";
    return 0;
} catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
}
