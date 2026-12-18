#include "../include/TvService.h"
#include <stdexcept>

TvService::TvService(const std::string& name,
                     const int channelCount,
                     const bool highDefinition,
                     const std::string& description)
    : Service(name, ServiceUnit::Channel, description),
      channelCount(channelCount),
      highDefinition(highDefinition)
{
    if (channelCount <= 0)
        throw std::invalid_argument("Количество каналов должно быть больше нуля");
}

int TvService::getChannelCount() const
{
    return channelCount;
}

bool TvService::isHighDefinition() const
{
    return highDefinition;
}

std::string TvService::getCategory() const
{
    return "Телевидение";
}

std::string TvService::getFullInfo() const
{
    return Service::getFullInfo()
        + "Каналов: " + std::to_string(channelCount) + "\n"
        + "HD: " + (highDefinition ? "да" : "нет") + "\n";
}

bool TvService::matches(const std::string& query) const
{
    return Service::matches(query)
        || (highDefinition && query == "HD");
}
