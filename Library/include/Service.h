#pragma once

#include "ServiceUnit.h"
#include <string>

/**
 * @brief Абстрактный базовый класс услуги связи
 */
class Service
{
private:
    int id;                  ///< Уникальный идентификатор, выдаётся автоматически
    std::string name;        ///< Название услуги
    ServiceUnit unit;        ///< Единица измерения, в которой тарифицируется услуга
    std::string description; ///< Пояснение к услуге (может быть пустым)

protected:
    /**
     * @brief Создать услугу связи
     * @param name Название услуги (непустое)
     * @param unit Единица измерения услуги
     * @param description Пояснение к услуге; пустая строка
     */
    Service(const std::string& name,
            const ServiceUnit unit,
            const std::string& description = "");

public:
    virtual ~Service() = default; ///< Виртуальный деструктор

    int getId() const;                        ///< Идентификатор услуги
    const std::string& getName() const;       ///< Название услуги
    ServiceUnit getUnit() const;              ///< Единица измерения услуги
    std::string getUnitName() const;          ///< Название единицы измерения
    const std::string& getDescription() const;///< Пояснение к услуге или пустая строка

    /**
     * @brief Получить вид услуги
     * @return Название вида («Интернет», «Телефония», «Телевидение»)
     */
    virtual std::string getCategory() const = 0;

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
