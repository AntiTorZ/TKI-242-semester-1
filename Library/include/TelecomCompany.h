#pragma once

#include "InternetService.h"
#include "Service.h"
#include "Subscriber.h"
#include "Tariff.h"
#include "TvService.h"
#include "VoiceService.h"
#include <functional>
#include <map>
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
        /**
         * @brief Идентификатор тарифа
         */
        int tariffId;

        /**
         * @brief Название тарифа
         */
        std::string tariffName;

        /**
         * @brief Количество абонентов на тарифе
         */
        int subscriberCount;

        /**
         * @brief Доля абонентов на тарифе, %
         */
        double percent;
    };

    /**
     * @brief Коллекция ссылок на услуги базового типа
     */
    using ServiceList = std::vector<std::reference_wrapper<const Service>>;

    /**
     * @brief Коллекция ссылок на абонентов
     */
    using SubscriberList = std::vector<std::reference_wrapper<const Subscriber>>;

private:
    /**
     * @brief Название компании
     */
    std::string name;

    /**
     * @brief Адрес компании
     */
    std::string address;

    /**
     * @brief Услуги Интернета
     */
    std::vector<InternetService> internetServices;

    /**
     * @brief Услуги телефонии
     */
    std::vector<VoiceService> voiceServices;

    /**
     * @brief Услуги телевидения
     */
    std::vector<TvService> tvServices;

    /**
     * @brief Тарифы компании
     */
    std::vector<Tariff> tariffs;

    /**
     * @brief Абоненты компании
     */
    std::vector<Subscriber> subscribers;

    /**
     * @brief Проверить, занята ли услуга с таким идентификатором
     * @param id Идентификатор услуги
     * @return true, если услуга с таким ID уже добавлена
     */
    bool hasServiceId(const int id) const;

    /**
     * @brief Найти тариф для изменения
     * @param id Идентификатор тарифа
     * @return Ссылка на тариф
     */
    Tariff& findTariff(const int id);

    /**
     * @brief Найти абонента для изменения
     * @param id Идентификатор абонента
     * @return Ссылка на абонента
     */
    Subscriber& findSubscriber(const int id);

public:
    /**
     * @brief Создать компанию
     * @param name Название (непустое)
     * @param address Адрес (непустой)
     */
    TelecomCompany(const std::string& name, const std::string& address);

    /**
     * @brief Получить название компании
     * @return Название компании
     */
    const std::string& getName() const;

    /**
     * @brief Получить адрес компании
     * @return Адрес компании
     */
    const std::string& getAddress() const;

    /**
     * @brief Добавить услугу Интернета (сохраняется копия)
     * @param service Услуга
     * @return Идентификатор добавленной услуги
     */
    int addService(const InternetService& service);

    /**
     * @brief Добавить услугу телефонии (сохраняется копия)
     * @param service Услуга
     * @return Идентификатор добавленной услуги
     */
    int addService(const VoiceService& service);

    /**
     * @brief Добавить услугу телевидения (сохраняется копия)
     * @param service Услуга
     * @return Идентификатор добавленной услуги
     */
    int addService(const TvService& service);

    /**
     * @brief Добавить тариф (сохраняется копия)
     * @param tariff Тариф; непустой, все его услуги добавлены в компанию
     * @return Идентификатор добавленного тарифа
     */
    int addTariff(const Tariff& tariff);

    /**
     * @brief Добавить абонента (сохраняется копия)
     * @param subscriber Абонент; его тариф должен существовать
     * @return Идентификатор добавленного абонента
     */
    int addSubscriber(const Subscriber& subscriber);

    /**
     * @brief Получить все услуги как коллекцию базового типа
     * @return Ссылки на услуги (действительны до следующего addService)
     */
    ServiceList getServices() const;

    /**
     * @brief Получить услуги Интернета
     * @return Ссылка на список услуг Интернета (действительна до следующего addService)
     */
    const std::vector<InternetService>& getInternetServices() const;

    /**
     * @brief Получить услуги телефонии
     * @return Ссылка на список услуг телефонии (действительна до следующего addService)
     */
    const std::vector<VoiceService>& getVoiceServices() const;

    /**
     * @brief Получить услуги телевидения
     * @return Ссылка на список услуг телевидения (действительна до следующего addService)
     */
    const std::vector<TvService>& getTvServices() const;

    /**
     * @brief Получить все тарифы
     * @return Ссылка на список тарифов (действительна до следующего addTariff)
     */
    const std::vector<Tariff>& getTariffs() const;

    /**
     * @brief Получить всех абонентов
     * @return Ссылка на список абонентов (действительна до следующего addSubscriber)
     */
    const std::vector<Subscriber>& getSubscribers() const;

    /**
     * @brief Найти услугу по идентификатору
     * @param id Идентификатор услуги
     * @return Ссылка на услугу базового типа
     */
    const Service& getService(const int id) const;

    /**
     * @brief Найти тариф по идентификатору
     * @param id Идентификатор тарифа
     * @return Ссылка на тариф
     */
    const Tariff& getTariff(const int id) const;

    /**
     * @brief Найти абонента по идентификатору
     * @param id Идентификатор абонента
     * @return Ссылка на абонента
     */
    const Subscriber& getSubscriber(const int id) const;

    /**
     * @brief Задание 2: список тарифов и цена за единицу услуги
     * @return Многострочный текст с тарифами, названиями услуг и ценами за единицу
     */
    std::string getTariffsInfo() const;

    /**
     * @brief Задание 3: абоненты, обслуживаемые по данному тарифу
     * @param tariffId Идентификатор тарифа
     * @return Ссылки на абонентов тарифа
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
     * @return Тарифы с абонентами, отсортированные по убыванию их числа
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
     * @brief Найти абонентов по ФИО, номеру телефона или ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return Ссылки на найденных абонентов
     */
    SubscriberList searchSubscribers(const std::string& query) const;

    /**
     * @brief Найти услуги по названию, описанию, виду услуги или ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return Ссылки на найденные услуги
     */
    ServiceList searchServices(const std::string& query) const;

    /**
     * @brief Получить краткую сводку о компании
     * @return Название, адрес и количество услуг, тарифов и абонентов
     */
    std::string getFullInfo() const;
};
