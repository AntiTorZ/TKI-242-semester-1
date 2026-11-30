#include "../include/InternetService.h"
#include <stdexcept>

InternetService::InternetService(const std::string& name,
                                 const int speedMbps,
                                 const bool unlimited,
                                 const std::string& description)
    : Service(name, ServiceUnit::Gigabyte, description),
      speedMbps(speedMbps),
      unlimited(unlimited)
{
    if (speedMbps <= 0)
        throw std::invalid_argument("Скорость доступа должна быть больше нуля");
}

int InternetService::getSpeedMbps() const
{
    return speedMbps;
}

bool InternetService::isUnlimited() const
{
    return unlimited;
}

std::string InternetService::getCategory() const
{
    return "Интернет";
}

std::string InternetService::getFullInfo() const
{
    return Service::getFullInfo()
        + "Скорость: " + std::to_string(speedMbps) + " Мбит/с\n"
        + "Безлимит: " + (unlimited ? "да" : "нет") + "\n";
}

bool InternetService::matches(const std::string& query) const
{
    return Service::matches(query)
        || (unlimited && query == "безлимит");
}
