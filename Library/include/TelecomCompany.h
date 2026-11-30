#pragma once

#include "Service.h"
#include "Subscriber.h"
#include "Tariff.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

/**
 * @brief Компания по услугам связи: услуги, тарифы и абоненты
 */
class TelecomCompany
{
public:
    /**
     * @brief Сведения о распространённости тарифа среди абонентов
     */
    struct TariffShare
    {
        int tariffId;             ///< Идентификатор тарифа
        std::string tariffName;   ///< Название тарифа
        int subscriberCount;      ///< Количество абонентов на тарифе
        double percent;           ///< Доля абонентов на тарифе, %
    };

    using ServiceList = std::vector<std::shared_ptr<Service>>;       ///< Коллекция услуг базового типа
    using SubscriberList = std::vector<std::shared_ptr<Subscriber>>; ///< Коллекция абонентов базового типа

private:
    std::string name;         ///< Название компании
    std::string address;      ///< Адрес компании
    ServiceList services;     ///< Услуги связи (объекты типов-наследников)
    std::vector<Tariff> tariffs; ///< Тарифы компании
    SubscriberList subscribers;  ///< Абоненты (объекты типов-наследников)

    /**
     * @brief Найти тариф для изменения
     * @param id Идентификатор тарифа
     * @return Ссылка на тариф
     */
    Tariff& findTariff(const int id);

public:
    /**
     * @brief Создать компанию
     * @param name Название (непустое)
     * @param address Адрес (непустой)
     */
    TelecomCompany(const std::string& name, const std::string& address);

    const std::string& getName() const;    ///< Название компании
    const std::string& getAddress() const; ///< Адрес компании

    /**
     * @brief Добавить услугу связи
     * @param service Услуга-наследник базового типа Service; владение передаётся компании
     * @return Идентификатор добавленной услуги
     */
    int addService(const std::shared_ptr<Service>& service);

    /**
     * @brief Добавить тариф (сохраняется копия)
     * @param tariff Тариф; все его услуги должны быть добавлены в компанию
     * @return Идентификатор добавленного тарифа
     */
    int addTariff(const Tariff& tariff);

    /**
     * @brief Добавить абонента
     * @param subscriber Абонент-наследник базового типа Subscriber
     * @return Идентификатор добавленного абонента
     */
    int addSubscriber(const std::shared_ptr<Subscriber>& subscriber);

    const ServiceList& getServices() const;        ///< Все услуги связи
    const std::vector<Tariff>& getTariffs() const; ///< Все тарифы
    const SubscriberList& getSubscribers() const;  ///< Все абоненты

    const Service& getService(const int id) const;      ///< Найти услугу по ID
    const Tariff& getTariff(const int id) const;        ///< Найти тариф по ID
    const Subscriber& getSubscriber(const int id) const;///< Найти абонента по ID

    /**
     * @brief Задание 1: список услуг связи
     * @return Многострочный текст со сведениями обо всех услугах
     */
    std::string getServicesInfo() const;

    /**
     * @brief Задание 2: список тарифов и цена за единицу услуги
     * @return Многострочный текст с тарифами, названиями услуг и ценами за единицу
     */
    std::string getTariffsInfo() const;

    /**
     * @brief Задание 3: абоненты, обслуживаемые по данному тарифу
     * @param tariffId Идентификатор тарифа
     * @return Список абонентов тарифа
     */
    SubscriberList getSubscribersByTariff(const int tariffId) const;

    /**
     * @brief Задание 3: список абонентов тарифа в текстовом виде
     * @param tariffId Идентификатор тарифа
     * @return Многострочный текст со сведениями об абонентах тарифа
     */
    std::string getSubscribersByTariffInfo(const int tariffId) const;

    /**
     * @brief Задание 4: самые распространённые тарифы
     * @param topCount Сколько тарифов вернуть, больше нуля
     * @return Тарифы, отсортированные по убыванию числа абонентов
     */
    std::vector<TariffShare> getMostPopularTariffs(const int topCount = 3) const;

    /**
     * @brief Задание 4: самые распространённые тарифы в текстовом виде
     * @param topCount Сколько тарифов вывести, больше нуля
     * @return Многострочный текст со списком лидеров
     */
    std::string getMostPopularTariffsInfo(const int topCount = 3) const;

    /**
     * @brief Задание 5: процентное распределение тарифов среди абонентов
     * @return Доля абонентов каждого тарифа; сумма долей равна 100 %
     */
    std::vector<TariffShare> getTariffDistribution() const;

    /**
     * @brief Задание 5: процентное распределение тарифов в текстовом виде
     * @return Многострочный текст с долями тарифов
     */
    std::string getTariffDistributionInfo() const;

    /**
     * @brief Сменить тариф абонента
     * @param subscriberId Идентификатор абонента
     * @param tariffId Идентификатор нового тарифа
     * @return true, если тариф изменён; false, если абонент уже на этом тарифе
     */
    bool changeTariff(const int subscriberId, const int tariffId);

    /**
     * @brief Изменить цену за единицу услуги в тарифе
     * @param tariffId Идентификатор тарифа
     * @param serviceId Идентификатор услуги, входящей в тариф
     * @param price Новая цена за единицу услуги, не меньше нуля
     */
    void setTariffPrice(const int tariffId, const int serviceId, const double price);

    /**
     * @brief Рассчитать стоимость месяца для абонента по потреблению
     * @param subscriberId Идентификатор абонента
     * @param usage Потребление: идентификатор услуги -> количество единиц
     * @return Стоимость месяца, руб.
     */
    double calculateMonthlyCost(const int subscriberId, const std::map<int, double>& usage) const;

    /**
     * @brief Найти абонентов по имени, номеру, категории или ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return Найденные абоненты
     */
    SubscriberList searchSubscribers(const std::string& query) const;

    /**
     * @brief Найти услуги по названию, описанию, виду услуги или ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return Найденные услуги
     */
    ServiceList searchServices(const std::string& query) const;

    /**
     * @brief Получить краткую сводку о компании
     * @return Название, адрес и количество услуг, тарифов и абонентов
     */
    std::string getFullInfo() const;
};
