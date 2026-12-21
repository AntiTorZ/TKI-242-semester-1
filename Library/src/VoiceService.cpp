#include "../include/VoiceService.h"
#include <stdexcept>

VoiceService::VoiceService(const std::string& name,
                           const CallDirection direction,
                           const std::string& description)
    : Service(name, ServiceUnit::Minute, description),
      direction(direction)
{
    if (direction == CallDirection::Count)
        throw std::invalid_argument("Направление вызовов указано неверно");
}

CallDirection VoiceService::getDirection() const
{
    return direction;
}

std::string VoiceService::getDirectionName() const
{
    return toString(direction);
}

std::string VoiceService::getCategory() const
{
    return "Телефония";
}

std::string VoiceService::getFullInfo() const
{
    return Service::getFullInfo()
        + "Направление: " + getDirectionName() + "\n";
}
