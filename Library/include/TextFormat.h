#pragma once

#include <string>

/**
 * @brief Представить число строкой с заданным числом знаков после запятой
 * @param value Число
 * @param precision Количество знаков после запятой, от 0 до 6
 * @return Строка вида «123.45»
 */
std::string formatDouble(const double value, const int precision = 2);

/**
 * @brief Подобрать форму слова для числа (1 абонент, 2 абонента, 5 абонентов)
 * @param count Число
 * @param one Форма для единицы
 * @param few Форма для двух-четырёх
 * @param many Форма для остальных
 * @return Подходящая форма слова
 */
std::string plural(const int count,
                   const std::string& one,
                   const std::string& few,
                   const std::string& many);
