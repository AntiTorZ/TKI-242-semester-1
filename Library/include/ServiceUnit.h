#pragma once

#include <string>

/**
 * @brief Единицы измерения услуг связи
 */
enum class ServiceUnit
{
    Minute,   // Минута разговора
    Gigabyte, // Гигабайт трафика
    Channel,  // Телеканал
    Message,  // SMS-сообщение
    Count     // Количество единиц измерения
};

/**
 * @brief Получить название единицы измерения
 * @param value Единица измерения услуги
 * @return Название на русском языке
 */
std::string toString(const ServiceUnit value);

/**
 * @brief Получить название единицы измерения в форме «за что?»
 * @param value Единица измерения услуги
 * @return Название вида «минуту», «ГБ», «канал», «SMS»
 */
std::string toAccusativeString(const ServiceUnit value);
