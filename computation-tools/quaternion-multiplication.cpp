#include "number-input.hpp"
#include <iomanip>
#include <iostream>

struct Quaternion {
    double w, x, y, z;

    Quaternion(double w = 1.0, double x = 0.0, double y = 0.0, double z = 0.0)
        : w(w), x(x), y(y), z(z) {}

    Quaternion operator*(const Quaternion& q) const {
        return Quaternion(
            w * q.w - x * q.x - y * q.y - z * q.z,
            w * q.x + x * q.w + y * q.z - z * q.y,
            w * q.y - x * q.z + y * q.w + z * q.x,
            w * q.z + x * q.y - y * q.x + z * q.w
        );
    }

    bool isZero() const {
        return w == 0 && x == 0 && y == 0 && z == 0;
    }

    void print() const {
        std::cout << w << (x < 0 ? " - " : " + ") << std::abs(x) << "i"
                       << (y < 0 ? " - " : " + ") << std::abs(y) << "j"
                       << (z < 0 ? " - " : " + ") << std::abs(z) << "k\n";
    }
};

int main(int argc, char* argv[]) {
    Quaternion q1(1.0, 2.0, 3.0, 4.0);
    Quaternion q2(5.0, 6.0, 7.0, 8.0);
    if (argc != 1) {
        if (argc != 9) {
            std::cerr << "Usage: " << argv[0] << " [w1 x1 y1 z1 w2 x2 y2 z2]\n";
            return 1;
        }
        int index = 1;
        for (auto* component : {&q1.w, &q1.x, &q1.y, &q1.z, &q2.w, &q2.x, &q2.y, &q2.z}) {
            if (!parseNumber(argv[index++], *component)) {
                std::cerr << "Error: Expected finite quaternion components.\n";
                return 1;
            }
        }
    }

    const Quaternion result = q1 * q2;
    // The quaternion norm is multiplicative, so nonzero factors cannot give zero.
    if (result.isZero() && !q1.isZero() && !q2.isZero()) {
        std::cerr << "Error: Quaternion multiplication underflowed.\n";
        return 1;
    }
    for (double component : {result.w, result.x, result.y, result.z}) {
        if (!std::isfinite(component)) {
            std::cerr << "Error: Quaternion multiplication overflowed.\n";
            return 1;
        }
    }

    std::cout << std::setprecision(12) << "q1 = ";
    q1.print();
    std::cout << "q2 = ";
    q2.print();
    std::cout << "q1 * q2 = ";
    result.print();
    return 0;
}
