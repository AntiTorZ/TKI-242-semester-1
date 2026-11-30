#include "../include/TelecomCompany.h"
#include "../include/TextFormat.h"
#include <algorithm>
#include <stdexcept>

TelecomCompany::TelecomCompany(const std::string& name, const std::string& address)
    : name(name), address(address)
{
    if (this->name.empty() || this->address.empty())
        throw std::invalid_argument("Нужны название и адрес компании");
}

const std::string& TelecomCompany::getName() const
{
    return name;
}

const std::string& TelecomCompany::getAddress() const
{
    return address;
}

int TelecomCompany::addService(const std::shared_ptr<Service>& service)
{
    if (!service)
        throw std::invalid_argument("Услуга не создана");
    for (const auto& existing : services)
        if (existing->getId() == service->getId())
            throw std::invalid_argument("Услуга с этим ID уже добавлена");
    services.push_back(service);
    return service->getId();
}

int TelecomCompany::addTariff(const Tariff& tariff)
{
    for (const Tariff& existing : tariffs)
        if (existing.getId() == tariff.getId())
            throw std::invalid_argument("Тариф с этим ID уже добавлен");
    for (const int serviceId : tariff.getServiceIds())
        getService(serviceId);
    tariffs.push_back(tariff);
    return tariff.getId();
}

int TelecomCompany::addSubscriber(const std::shared_ptr<Subscriber>& subscriber)
{
    if (!subscriber)
        throw std::invalid_argument("Абонент не создан");
    for (const auto& existing : subscribers)
        if (existing->getId() == subscriber->getId())
            throw std::invalid_argument("Абонент с этим ID уже добавлен");
    getTariff(subscriber->getTariffId());
    subscribers.push_back(subscriber);
    return subscriber->getId();
}

const TelecomCompany::ServiceList& TelecomCompany::getServices() const
{
    return services;
}

const std::vector<Tariff>& TelecomCompany::getTariffs() const
{
    return tariffs;
}

const TelecomCompany::SubscriberList& TelecomCompany::getSubscribers() const
{
    return subscribers;
}

const Service& TelecomCompany::getService(const int id) const
{
    for (const auto& service : services)
        if (service->getId() == id)
            return *service;
    throw std::invalid_argument("Услуга не найдена: " + std::to_string(id));
}

const Tariff& TelecomCompany::getTariff(const int id) const
{
    for (const Tariff& tariff : tariffs)
        if (tariff.getId() == id)
            return tariff;
    throw std::invalid_argument("Тариф не найден: " + std::to_string(id));
}

Tariff& TelecomCompany::findTariff(const int id)
{
    for (Tariff& tariff : tariffs)
        if (tariff.getId() == id)
            return tariff;
    throw std::invalid_argument("Тариф не найден: " + std::to_string(id));
}

const Subscriber& TelecomCompany::getSubscriber(const int id) const
{
    for (const auto& subscriber : subscribers)
        if (subscriber->getId() == id)
            return *subscriber;
    throw std::invalid_argument("Абонент не найден: " + std::to_string(id));
}

std::string TelecomCompany::getServicesInfo() const
{
    std::string result = "Услуг связи: " + std::to_string(services.size()) + "\n\n";
    for (const auto& service : services)
        result += service->getFullInfo() + "\n";
    return result;
}

std::string TelecomCompany::getTariffsInfo() const
{
    std::string result = "Тарифов: " + std::to_string(tariffs.size()) + "\n\n";
    for (const Tariff& tariff : tariffs)
    {
        result += "Тариф «" + tariff.getName() + "» (ID: " + std::to_string(tariff.getId()) + ")\n"
                + "Абонентская плата: " + formatDouble(tariff.getMonthlyFee()) + " руб.\n";
        for (const auto& price : tariff.getPrices())
        {
            const Service& service = getService(price.first);
            result += "  " + service.getCategory() + " «" + service.getName() + "»: "
                    + formatDouble(price.second) + " руб. за " + toAccusativeString(service.getUnit()) + "\n";
        }
        result += "\n";
    }
    return result;
}

TelecomCompany::SubscriberList TelecomCompany::getSubscribersByTariff(const int tariffId) const
{
    getTariff(tariffId);
    SubscriberList result;
    for (const auto& subscriber : subscribers)
        if (subscriber->getTariffId() == tariffId)
            result.push_back(subscriber);
    return result;
}

std::string TelecomCompany::getSubscribersByTariffInfo(const int tariffId) const
{
    const SubscriberList found = getSubscribersByTariff(tariffId);
    std::string result = "Тариф «" + getTariff(tariffId).getName()
        + "», абонентов: " + std::to_string(found.size()) + "\n\n";
    for (const auto& subscriber : found)
        result += subscriber->getFullInfo() + "\n";
    return result;
}

std::vector<TelecomCompany::TariffShare> TelecomCompany::getTariffDistribution() const
{
    std::vector<TariffShare> result;
    const int total = static_cast<int>(subscribers.size());
    for (const Tariff& tariff : tariffs)
    {
        const int count = static_cast<int>(getSubscribersByTariff(tariff.getId()).size());
        const double percent = total == 0 ? 0.0 : count * 100.0 / total;
        result.push_back(TariffShare{tariff.getId(), tariff.getName(), count, percent});
    }

    std::stable_sort(result.begin(), result.end(),
        [](const TariffShare& left, const TariffShare& right)
        {
            if (left.subscriberCount != right.subscriberCount)
                return left.subscriberCount > right.subscriberCount;
            return left.tariffName < right.tariffName;
        });
    return result;
}

std::vector<TelecomCompany::TariffShare> TelecomCompany::getMostPopularTariffs(const int topCount) const
{
    if (topCount <= 0)
        throw std::invalid_argument("Количество тарифов в списке лидеров должно быть больше нуля");
    std::vector<TariffShare> result = getTariffDistribution();
    if (result.size() > static_cast<std::size_t>(topCount))
        result.resize(static_cast<std::size_t>(topCount));
    return result;
}

std::string TelecomCompany::getMostPopularTariffsInfo(const int topCount) const
{
    const std::vector<TariffShare> leaders = getMostPopularTariffs(topCount);
    std::string result = "Самые распространённые тарифы:\n";
    int place = 0;
    for (const TariffShare& share : leaders)
        result += std::to_string(++place) + ". «" + share.tariffName + "» — абонентов: "
                + std::to_string(share.subscriberCount) + " (" + formatDouble(share.percent) + " %)\n";
    return result;
}

std::string TelecomCompany::getTariffDistributionInfo() const
{
    if (subscribers.empty())
        return "Абонентов нет: распределение тарифов не рассчитано\n";

    const std::vector<TariffShare> shares = getTariffDistribution();
    std::string result = "Распределение тарифов среди " + std::to_string(subscribers.size()) + " абонентов:\n";
    for (const TariffShare& share : shares)
        result += "«" + share.tariffName + "»: " + std::to_string(share.subscriberCount)
                + " " + plural(share.subscriberCount, "абонент", "абонента", "абонентов")
                + " — " + formatDouble(share.percent) + " %\n";
    return result;
}

bool TelecomCompany::changeTariff(const int subscriberId, const int tariffId)
{
    getTariff(tariffId);
    for (const auto& subscriber : subscribers)
        if (subscriber->getId() == subscriberId)
        {
            if (subscriber->getTariffId() == tariffId)
                return false;
            subscriber->setTariff(tariffId);
            return true;
        }
    throw std::invalid_argument("Абонент не найден: " + std::to_string(subscriberId));
}

void TelecomCompany::setTariffPrice(const int tariffId, const int serviceId, const double price)
{
    getService(serviceId);
    Tariff& tariff = findTariff(tariffId);
    if (!tariff.hasService(serviceId))
        throw std::invalid_argument("Услуга не входит в тариф: " + std::to_string(serviceId));
    tariff.removeService(serviceId);
    tariff.addService(serviceId, price);
}

double TelecomCompany::calculateMonthlyCost(const int subscriberId, const std::map<int, double>& usage) const
{
    return getTariff(getSubscriber(subscriberId).getTariffId()).calculateCost(usage);
}

TelecomCompany::SubscriberList TelecomCompany::searchSubscribers(const std::string& query) const
{
    SubscriberList result;
    for (const auto& subscriber : subscribers)
        if (subscriber->matches(query))
            result.push_back(subscriber);
    return result;
}

TelecomCompany::ServiceList TelecomCompany::searchServices(const std::string& query) const
{
    ServiceList result;
    for (const auto& service : services)
        if (service->matches(query))
            result.push_back(service);
    return result;
}

std::string TelecomCompany::getFullInfo() const
{
    return name + "\nАдрес: " + address
        + "\nУслуг: " + std::to_string(services.size())
        + "\nТарифов: " + std::to_string(tariffs.size())
        + "\nАбонентов: " + std::to_string(subscribers.size()) + "\n";
}
