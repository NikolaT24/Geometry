#pragma once

#include <cmath>
#include <istream>
#include <sstream>
#include <string>

// Consume the entire token so that an entry such as "1.5x" cannot pass as 1.5.
template <typename T>
bool parseNumber(const std::string& token, T& value) {
    std::istringstream input(token);
    return (input >> value) && input.eof() && std::isfinite(value);
}

template <typename T>
bool readNumber(std::istream& input, T& value) {
    std::string token;
    return (input >> token) && parseNumber(token, value);
}
