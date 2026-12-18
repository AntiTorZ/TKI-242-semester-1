#include "../include/CallDirection.h"
#include <stdexcept>

std::string toString(const CallDirection value)
{
    switch (value)
    {
    case CallDirection::Local:         return "Внутри сети";
    case CallDirection::Domestic:      return "По России";
    case CallDirection::International: return "Международные";
    default: throw std::invalid_argument("Неизвестное направление вызовов");
    }
}
