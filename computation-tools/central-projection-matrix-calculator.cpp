#include "projection.hpp"
#include <iomanip>

int main() try {
    const auto matrix = projection::readProjection();
    std::cout << "\n--- Matrix of Central Projection ---\n" << std::setprecision(12);
    for (const auto& row : matrix) {
        std::cout << "[ ";
        for (const auto entry : row) std::cout << std::setw(10) << entry << ' ';
        std::cout << "]\n";
    }
    return 0;
} catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
}
