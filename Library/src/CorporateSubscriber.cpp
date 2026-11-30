#include "../include/CorporateSubscriber.h"
#include <algorithm>
#include <stdexcept>

CorporateSubscriber::CorporateSubscriber(const std::string& companyName,
                                         const std::string& inn,
                                         const std::string& phoneNumber,
                                         const int tariffId,
                                         const std::string& contactPerson,
                                         const double balance)
    : Subscriber(phoneNumber, tariffId, balance),
      companyName(companyName),
      inn(inn),
      contactPerson(contactPerson)
{
    if (this->companyName.empty())
        throw std::invalid_argument("Название организации обязательно");

    const bool digitsOnly = std::all_of(this->inn.begin(), this->inn.end(),
        [](const char symbol) { return symbol >= '0' && symbol <= '9'; });
    if (!digitsOnly || (this->inn.size() != 10 && this->inn.size() != 12))
        throw std::invalid_argument("ИНН должен содержать 10 или 12 цифр");
}

const std::string& CorporateSubscriber::getCompanyName() const
{
    return companyName;
}

const std::string& CorporateSubscriber::getInn() const
{
    return inn;
}

const std::string& CorporateSubscriber::getContactPerson() const
{
    return contactPerson;
}

std::string CorporateSubscriber::getCategory() const
{
    return "Юридическое лицо";
}

std::string CorporateSubscriber::getDisplayName() const
{
    return companyName;
}

std::string CorporateSubscriber::getFullInfo() const
{
    return Subscriber::getFullInfo()
        + "ИНН: " + inn + "\n"
        + "Контактное лицо: " + (contactPerson.empty() ? "не указано" : contactPerson) + "\n";
}

bool CorporateSubscriber::matches(const std::string& query) const
{
    return Subscriber::matches(query)
        || inn.find(query) != std::string::npos
        || contactPerson.find(query) != std::string::npos;
}
