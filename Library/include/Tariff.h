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
    int id;                          ///< Уникальный идентификатор тарифа
    std::string name;                ///< Название тарифа
    double monthlyFee;               ///< Абонентская плата за месяц, руб.
    std::map<int, double> pricePerUnit; ///< ID услуги -> цена за единицу, руб.

public:
    /**
     * @brief Создать тариф
     * @param name Название тарифа (непустое)
     * @param monthlyFee Абонентская плата, не меньше нуля
     */
    Tariff(const std::string& name, const double monthlyFee = 0.0);

    int getId() const;                  ///< Идентификатор тарифа
    const std::string& getName() const; ///< Название тарифа
    double getMonthlyFee() const;       ///< Абонентская плата, руб.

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

    bool hasService(const int serviceId) const; ///< Входит ли услуга в тариф

    /**
     * @brief Получить цену за единицу услуги
     * @param serviceId Идентификатор услуги
     * @return Цена за единицу услуги, руб.
     */
    double getPricePerUnit(const int serviceId) const;

    std::vector<int> getServiceIds() const;           ///< Идентификаторы услуг тарифа
    const std::map<int, double>& getPrices() const;   ///< Таблица цен за единицу

    /**
     * @brief Рассчитать стоимость месяца по потреблению
     * @param usage Потребление: идентификатор услуги -> количество единиц
     * @return Абонентская плата плюс стоимость потреблённых единиц услуг
     */
    double calculateCost(const std::map<int, double>& usage) const;

    /**
     * @brief Получить полную информацию о тарифе
     * @return Название, абонентская плата и цены за единицу услуг
     */
    std::string getFullInfo() const;

    /**
     * @brief Проверить, встречается ли запрос в названии тарифа или совпадает с ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден или равен ID
     */
    bool matches(const std::string& query) const;
};
