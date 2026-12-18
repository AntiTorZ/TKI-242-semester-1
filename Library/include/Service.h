#pragma once

#include "ServiceUnit.h"
#include <string>

/**
 * @brief Базовый класс услуги связи
 */
class Service
{
private:
    /**
     * @brief Уникальный идентификатор, выдаётся автоматически
     */
    int id;

    /**
     * @brief Название услуги
     */
    std::string name;

    /**
     * @brief Единица измерения, в которой тарифицируется услуга
     */
    ServiceUnit unit;

    /**
     * @brief Пояснение к услуге (может быть пустым)
     */
    std::string description;

public:
    /**
     * @brief Создать услугу связи
     * @param name Название услуги (непустое)
     * @param unit Единица измерения услуги
     * @param description Пояснение к услуге (по умолчанию пустая строка)
     * @throw std::invalid_argument Если название пустое или единица измерения указана неверно
     */
    Service(const std::string& name,
            const ServiceUnit unit,
            const std::string& description = "");

    /**
     * @brief Виртуальный деструктор
     */
    virtual ~Service() = default;

    /**
     * @brief Получить идентификатор услуги
     * @return Идентификатор услуги
     */
    int getId() const;

    /**
     * @brief Получить название услуги
     * @return Название услуги
     */
    const std::string& getName() const;

    /**
     * @brief Получить единицу измерения услуги
     * @return Единица измерения услуги
     */
    ServiceUnit getUnit() const;

    /**
     * @brief Получить название единицы измерения
     * @return Название единицы измерения
     */
    std::string getUnitName() const;

    /**
     * @brief Получить вид услуги
     * @return Название вида услуги
     */
    virtual std::string getCategory() const;

    /**
     * @brief Получить полную информацию об услуге
     * @return Многострочный текст с данными услуги
     */
    virtual std::string getFullInfo() const;

    /**
     * @brief Проверить, встречается ли запрос в названии, описании, виде услуги или совпадает с ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден хотя бы в одном поле или равен ID
     */
    virtual bool matches(const std::string& query) const;
};
