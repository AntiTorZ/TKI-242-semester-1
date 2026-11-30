#pragma once

#include <string>

/**
 * @brief Направление вызовов услуги телефонии
 */
enum class CallDirection
{
    Local,         // Внутри сети оператора
    Domestic,      // По России
    International, // Международные вызовы
    Count          // Количество направлений
};

/**
 * @brief Получить название направления вызовов
 * @param value Направление вызовов
 * @return Название на русском языке
 */
std::string toString(const CallDirection value);
