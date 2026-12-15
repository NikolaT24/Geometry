#pragma once

#include <cmath>
#include <istream>
#include <sstream>
#include <string>

// Consume the entire token so that an entry such as "1.5x" cannot pass as 1.5.
template <typename T>
bool parseNumber(const std::string& token, T& value) {
    std::istringstream input(token);
    if (!(input >> value) || !input.eof() || !std::isfinite(value)) return false;
    // Some streams round an out-of-range value to zero without setting failbit.
    // Ignore the exponent digits so that "0e-9" still parses as zero.
    return value != 0 || token.find_first_of("123456789") >= token.find_first_of("eE");
}

template <typename T>
bool readNumber(std::istream& input, T& value) {
    std::string token;
    return (input >> token) && parseNumber(token, value);
}
