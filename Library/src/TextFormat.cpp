#include "../include/TextFormat.h"
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

std::string formatDouble(const double value, const int precision)
{
    if (precision < 0 || precision > 6)
        throw std::invalid_argument("Точность должна быть от 0 до 6 знаков");

    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.*f", precision, value);
    return std::string(buffer);
}

std::string plural(const int count,
                   const std::string& one,
                   const std::string& few,
                   const std::string& many)
{
    const int lastTwo = std::abs(count) % 100;
    const int last = lastTwo % 10;
    if (lastTwo > 10 && lastTwo < 20)
        return many;
    if (last == 1)
        return one;
    if (last >= 2 && last <= 4)
        return few;
    return many;
}
