#include "../include/ServiceUnit.h"
#include <stdexcept>

std::string toString(const ServiceUnit value)
{
    switch (value)
    {
    case ServiceUnit::Minute:   return "минута";
    case ServiceUnit::Gigabyte: return "ГБ";
    case ServiceUnit::Channel:  return "канал";
    case ServiceUnit::Message:  return "SMS";
    default: throw std::invalid_argument("Неизвестная единица измерения услуги");
    }
}

std::string toAccusativeString(const ServiceUnit value)
{
    switch (value)
    {
    case ServiceUnit::Minute:   return "минуту";
    case ServiceUnit::Gigabyte: return "ГБ";
    case ServiceUnit::Channel:  return "канал";
    case ServiceUnit::Message:  return "SMS";
    default: throw std::invalid_argument("Неизвестная единица измерения услуги");
    }
}
