#include "../include/Service.h"
#include <stdexcept>

namespace
{
    /**
     * @brief Выдать следующий свободный идентификатор услуги
     * @return Идентификатор: 1, 2, 3...
     */
    int nextId()
    {
        static int counter = 0;
        return ++counter;
    }
}

Service::Service(const std::string& name,
                 const ServiceUnit unit,
                 const std::string& description)
    : id(0),
      name(name),
      unit(unit),
      description(description)
{
    if (this->name.empty())
        throw std::invalid_argument("Название услуги обязательно");
    if (unit == ServiceUnit::Count)
        throw std::invalid_argument("Единица измерения услуги указана неверно");
    static_cast<void>(toString(unit));
    id = nextId();
}

int Service::getId() const
{
    return id;
}

const std::string& Service::getName() const
{
    return name;
}

ServiceUnit Service::getUnit() const
{
    return unit;
}

std::string Service::getUnitName() const
{
    return toString(unit);
}

std::string Service::getCategory() const
{
    return "Услуга связи";
}

std::string Service::getFullInfo() const
{
    return "ID: " + std::to_string(id)
        + "\nВид: " + getCategory()
        + "\nУслуга: " + name
        + "\nЕдиница измерения: " + getUnitName()
        + "\nОписание: " + (description.empty() ? "не указано" : description)
        + "\n";
}

bool Service::matches(const std::string& query) const
{
    if (query.empty())
        return false;
    return name.find(query) != std::string::npos
        || description.find(query) != std::string::npos
        || getCategory().find(query) != std::string::npos
        || std::to_string(id) == query;
}
