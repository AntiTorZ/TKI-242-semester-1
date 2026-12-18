#pragma once

#include <map>
#include <string>
#include <vector>

/**
 * @brief Тариф: набор услуг связи и цена за единицу каждой услуги
 */
class Tariff
{
private:
    /**
     * @brief Уникальный идентификатор тарифа
     */
    int id;

    /**
     * @brief Название тарифа
     */
    std::string name;

    /**
     * @brief Абонентская плата за месяц, руб.
     */
    double monthlyFee;

    /**
     * @brief ID услуги -> цена за единицу, руб.
     */
    std::map<int, double> pricePerUnit;

public:
    /**
     * @brief Создать тариф
     * @param name Название тарифа (непустое)
     * @param monthlyFee Абонентская плата, не меньше нуля
     */
    Tariff(const std::string& name, const double monthlyFee = 0.0);

    /**
     * @brief Получить идентификатор тарифа
     * @return Идентификатор тарифа
     */
    int getId() const;

    /**
     * @brief Получить название тарифа
     * @return Название тарифа
     */
    const std::string& getName() const;

    /**
     * @brief Получить абонентскую плату
     * @return Абонентская плата, руб.
     */
    double getMonthlyFee() const;

    /**
     * @brief Включить услугу в тариф
     * @param serviceId Идентификатор услуги, больше нуля
     * @param price Цена за единицу услуги, не меньше нуля
     * @return true, если услуга добавлена; false, если она уже была в тарифе
     */
    bool addService(const int serviceId, const double price);

    /**
     * @brief Исключить услугу из тарифа
     * @param serviceId Идентификатор услуги
     * @return true, если услуга удалена; false, если её не было в тарифе
     */
    bool removeService(const int serviceId);

    /**
     * @brief Проверить, входит ли услуга в тариф
     * @param serviceId Идентификатор услуги
     * @return true, если услуга входит в тариф
     */
    bool hasService(const int serviceId) const;

    /**
     * @brief Получить цену за единицу услуги
     * @param serviceId Идентификатор услуги
     * @return Цена за единицу услуги, руб.
     */
    double getPricePerUnit(const int serviceId) const;

    /**
     * @brief Получить идентификаторы услуг тарифа
     * @return Идентификаторы услуг тарифа
     */
    std::vector<int> getServiceIds() const;

    /**
     * @brief Получить таблицу цен за единицу
     * @return Таблица цен за единицу
     */
    const std::map<int, double>& getPrices() const;

    /**
     * @brief Рассчитать стоимость месяца по потреблению
     * @param usage Потребление: идентификатор услуги -> количество единиц
     * @return Абонентская плата плюс стоимость потреблённых единиц услуг
     */
    double calculateCost(const std::map<int, double>& usage) const;
};
