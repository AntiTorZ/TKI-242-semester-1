#include "../include/TelecomCompany.h"
#include "../include/TextFormat.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
    /**
     * @brief Округлить доли до 0.01 % так, чтобы их сумма была ровно 100 %
     * @param shares Доли тарифов; изменяются на месте
     */
    void roundPercents(std::vector<TelecomCompany::TariffShare>& shares)
    {
        const int unitsIn100Percent = 10000; // 100.00 % = 10000 сотых долей процента
        std::vector<int> units(shares.size());
        std::vector<double> rest(shares.size());
        int given = 0;

        for (std::size_t i = 0; i < shares.size(); ++i)
        {
            const double exact = shares[i].percent * 100.0;
            units[i] = static_cast<int>(std::floor(exact));
            rest[i] = exact - units[i];
            given += units[i];
        }

        std::vector<std::size_t> order(shares.size());
        for (std::size_t i = 0; i < order.size(); ++i)
            order[i] = i;
        std::stable_sort(order.begin(), order.end(),
            [&rest](const std::size_t left, const std::size_t right) { return rest[left] > rest[right]; });

        for (std::size_t k = 0; given < unitsIn100Percent && k < order.size(); ++k, ++given)
            ++units[order[k]];

        for (std::size_t i = 0; i < shares.size(); ++i)
            shares[i].percent = units[i] / 100.0;
    }
}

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

bool TelecomCompany::hasServiceId(const int id) const
{
    for (const InternetService& service : internetServices)
        if (service.getId() == id)
            return true;
    for (const VoiceService& service : voiceServices)
        if (service.getId() == id)
            return true;
    for (const TvService& service : tvServices)
        if (service.getId() == id)
            return true;
    return false;
}

bool TelecomCompany::hasSubscriberId(const int id) const
{
    for (const IndividualSubscriber& subscriber : individualSubscribers)
        if (subscriber.getId() == id)
            return true;
    for (const CorporateSubscriber& subscriber : corporateSubscribers)
        if (subscriber.getId() == id)
            return true;
    return false;
}

int TelecomCompany::addService(const InternetService& service)
{
    if (hasServiceId(service.getId()))
        throw std::invalid_argument("Услуга с этим ID уже добавлена");
    internetServices.push_back(service);
    return service.getId();
}

int TelecomCompany::addService(const VoiceService& service)
{
    if (hasServiceId(service.getId()))
        throw std::invalid_argument("Услуга с этим ID уже добавлена");
    voiceServices.push_back(service);
    return service.getId();
}

int TelecomCompany::addService(const TvService& service)
{
    if (hasServiceId(service.getId()))
        throw std::invalid_argument("Услуга с этим ID уже добавлена");
    tvServices.push_back(service);
    return service.getId();
}

int TelecomCompany::addTariff(const Tariff& tariff)
{
    for (const Tariff& existing : tariffs)
        if (existing.getId() == tariff.getId())
            throw std::invalid_argument("Тариф с этим ID уже добавлен");
    if (tariff.getServiceIds().empty())
        throw std::invalid_argument("Тариф должен содержать хотя бы одну услугу");
    for (const int serviceId : tariff.getServiceIds())
        getService(serviceId);
    tariffs.push_back(tariff);
    return tariff.getId();
}

int TelecomCompany::addSubscriber(const IndividualSubscriber& subscriber)
{
    if (hasSubscriberId(subscriber.getId()))
        throw std::invalid_argument("Абонент с этим ID уже добавлен");
    getTariff(subscriber.getTariffId());
    individualSubscribers.push_back(subscriber);
    return subscriber.getId();
}

int TelecomCompany::addSubscriber(const CorporateSubscriber& subscriber)
{
    if (hasSubscriberId(subscriber.getId()))
        throw std::invalid_argument("Абонент с этим ID уже добавлен");
    getTariff(subscriber.getTariffId());
    corporateSubscribers.push_back(subscriber);
    return subscriber.getId();
}

TelecomCompany::ServiceList TelecomCompany::getServices() const
{
    ServiceList result;
    for (const InternetService& service : internetServices)
        result.push_back(service);
    for (const VoiceService& service : voiceServices)
        result.push_back(service);
    for (const TvService& service : tvServices)
        result.push_back(service);
    return result;
}

const std::vector<Tariff>& TelecomCompany::getTariffs() const
{
    return tariffs;
}

TelecomCompany::SubscriberList TelecomCompany::getSubscribers() const
{
    SubscriberList result;
    for (const IndividualSubscriber& subscriber : individualSubscribers)
        result.push_back(subscriber);
    for (const CorporateSubscriber& subscriber : corporateSubscribers)
        result.push_back(subscriber);
    return result;
}

const Service& TelecomCompany::getService(const int id) const
{
    for (const InternetService& service : internetServices)
        if (service.getId() == id)
            return service;
    for (const VoiceService& service : voiceServices)
        if (service.getId() == id)
            return service;
    for (const TvService& service : tvServices)
        if (service.getId() == id)
            return service;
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
    for (const IndividualSubscriber& subscriber : individualSubscribers)
        if (subscriber.getId() == id)
            return subscriber;
    for (const CorporateSubscriber& subscriber : corporateSubscribers)
        if (subscriber.getId() == id)
            return subscriber;
    throw std::invalid_argument("Абонент не найден: " + std::to_string(id));
}

Subscriber& TelecomCompany::findSubscriber(const int id)
{
    for (IndividualSubscriber& subscriber : individualSubscribers)
        if (subscriber.getId() == id)
            return subscriber;
    for (CorporateSubscriber& subscriber : corporateSubscribers)
        if (subscriber.getId() == id)
            return subscriber;
    throw std::invalid_argument("Абонент не найден: " + std::to_string(id));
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
    for (const IndividualSubscriber& subscriber : individualSubscribers)
        if (subscriber.getTariffId() == tariffId)
            result.push_back(subscriber);
    for (const CorporateSubscriber& subscriber : corporateSubscribers)
        if (subscriber.getTariffId() == tariffId)
            result.push_back(subscriber);
    return result;
}

std::string TelecomCompany::getSubscribersByTariffInfo(const int tariffId) const
{
    const SubscriberList found = getSubscribersByTariff(tariffId);
    std::string result = "Тариф «" + getTariff(tariffId).getName()
        + "», абонентов: " + std::to_string(found.size()) + "\n\n";
    for (const Subscriber& subscriber : found)
        result += subscriber.getFullInfo() + "\n";
    return result;
}

std::vector<TelecomCompany::TariffShare> TelecomCompany::getTariffDistribution() const
{
    std::vector<TariffShare> result;
    const int total = static_cast<int>(individualSubscribers.size() + corporateSubscribers.size());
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

    if (total != 0)
        roundPercents(result);
    return result;
}

std::vector<TelecomCompany::TariffShare> TelecomCompany::getMostPopularTariffs(const int topCount) const
{
    if (topCount <= 0)
        throw std::invalid_argument("Количество тарифов в списке лидеров должно быть больше нуля");

    std::vector<TariffShare> result;
    for (const TariffShare& share : getTariffDistribution())
        if (share.subscriberCount > 0)
            result.push_back(share);

    if (result.size() > static_cast<std::size_t>(topCount))
        result.resize(static_cast<std::size_t>(topCount));
    return result;
}

std::string TelecomCompany::getMostPopularTariffsInfo(const int topCount) const
{
    const std::vector<TariffShare> leaders = getMostPopularTariffs(topCount);
    if (leaders.empty())
        return "Самые распространённые тарифы: абонентов нет\n";

    std::string result = "Самые распространённые тарифы:\n";
    int place = 0;
    for (const TariffShare& share : leaders)
        result += std::to_string(++place) + ". «" + share.tariffName + "» — абонентов: "
                + std::to_string(share.subscriberCount) + " (" + formatDouble(share.percent) + " %)\n";
    return result;
}

std::string TelecomCompany::getTariffDistributionInfo() const
{
    const int total = static_cast<int>(individualSubscribers.size() + corporateSubscribers.size());
    if (total == 0)
        return "Абонентов нет: распределение тарифов не рассчитано\n";

    const std::vector<TariffShare> shares = getTariffDistribution();
    std::string result = "Распределение тарифов среди " + std::to_string(total) + " абонентов:\n";
    for (const TariffShare& share : shares)
        result += "«" + share.tariffName + "»: " + std::to_string(share.subscriberCount)
                + " " + plural(share.subscriberCount, "абонент", "абонента", "абонентов")
                + " — " + formatDouble(share.percent) + " %\n";
    return result;
}

bool TelecomCompany::changeTariff(const int subscriberId, const int tariffId)
{
    getTariff(tariffId);
    Subscriber& subscriber = findSubscriber(subscriberId);
    if (subscriber.getTariffId() == tariffId)
        return false;
    subscriber.setTariff(tariffId);
    return true;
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
    for (const IndividualSubscriber& subscriber : individualSubscribers)
        if (subscriber.matches(query))
            result.push_back(subscriber);
    for (const CorporateSubscriber& subscriber : corporateSubscribers)
        if (subscriber.matches(query))
            result.push_back(subscriber);
    return result;
}

TelecomCompany::ServiceList TelecomCompany::searchServices(const std::string& query) const
{
    ServiceList result;
    for (const InternetService& service : internetServices)
        if (service.matches(query))
            result.push_back(service);
    for (const VoiceService& service : voiceServices)
        if (service.matches(query))
            result.push_back(service);
    for (const TvService& service : tvServices)
        if (service.matches(query))
            result.push_back(service);
    return result;
}

std::string TelecomCompany::getFullInfo() const
{
    return name + "\nАдрес: " + address
        + "\nУслуг: " + std::to_string(internetServices.size() + voiceServices.size() + tvServices.size())
        + "\nТарифов: " + std::to_string(tariffs.size())
        + "\nАбонентов: " + std::to_string(individualSubscribers.size() + corporateSubscribers.size()) + "\n";
}
