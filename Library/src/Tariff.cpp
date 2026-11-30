#include "../include/Tariff.h"
#include "../include/TextFormat.h"
#include <stdexcept>

namespace
{
    /**
     * @brief Выдать следующий свободный идентификатор тарифа
     * @return Идентификатор: 1, 2, 3...
     */
    int nextId()
    {
        static int counter = 0;
        return ++counter;
    }
}

Tariff::Tariff(const std::string& name, const double monthlyFee)
    : id(nextId()),
      name(name),
      monthlyFee(monthlyFee)
{
    if (this->name.empty())
        throw std::invalid_argument("Название тарифа обязательно");
    if (monthlyFee < 0.0)
        throw std::invalid_argument("Абонентская плата не может быть отрицательной");
}

int Tariff::getId() const
{
    return id;
}

const std::string& Tariff::getName() const
{
    return name;
}

double Tariff::getMonthlyFee() const
{
    return monthlyFee;
}

bool Tariff::addService(const int serviceId, const double price)
{
    if (serviceId <= 0)
        throw std::invalid_argument("Идентификатор услуги должен быть больше нуля");
    if (price < 0.0)
        throw std::invalid_argument("Цена за единицу услуги не может быть отрицательной");
    if (hasService(serviceId))
        return false;
    pricePerUnit[serviceId] = price;
    return true;
}

bool Tariff::removeService(const int serviceId)
{
    return pricePerUnit.erase(serviceId) != 0;
}

bool Tariff::hasService(const int serviceId) const
{
    return pricePerUnit.find(serviceId) != pricePerUnit.end();
}

double Tariff::getPricePerUnit(const int serviceId) const
{
    const auto found = pricePerUnit.find(serviceId);
    if (found == pricePerUnit.end())
        throw std::invalid_argument("Услуга не входит в тариф: " + std::to_string(serviceId));
    return found->second;
}

std::vector<int> Tariff::getServiceIds() const
{
    std::vector<int> result;
    for (const auto& entry : pricePerUnit)
        result.push_back(entry.first);
    return result;
}

const std::map<int, double>& Tariff::getPrices() const
{
    return pricePerUnit;
}

double Tariff::calculateCost(const std::map<int, double>& usage) const
{
    double total = monthlyFee;
    for (const auto& entry : usage)
    {
        if (entry.second < 0.0)
            throw std::invalid_argument("Потребление не может быть отрицательным");
        total += getPricePerUnit(entry.first) * entry.second;
    }
    return total;
}

std::string Tariff::getFullInfo() const
{
    std::string result = "ID: " + std::to_string(id)
        + "\nТариф: " + name
        + "\nАбонентская плата: " + formatDouble(monthlyFee) + " руб.\n";
    for (const auto& entry : pricePerUnit)
        result += "  Услуга ID " + std::to_string(entry.first)
                + ": " + formatDouble(entry.second) + " руб. за единицу\n";
    return result;
}

bool Tariff::matches(const std::string& query) const
{
    if (query.empty())
        return false;
    return name.find(query) != std::string::npos
        || std::to_string(id) == query;
}
