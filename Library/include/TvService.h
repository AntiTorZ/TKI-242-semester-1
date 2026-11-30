#pragma once

#include "Service.h"

/**
 * @brief Услуга телевидения
 */
class TvService : public Service
{
private:
    int channelCount;     ///< Количество доступных телеканалов
    bool highDefinition;  ///< Признак вещания в высоком разрешении

public:
    /**
     * @brief Создать услугу телевидения
     * @param name Название услуги (непустое)
     * @param channelCount Количество каналов, больше нуля
     * @param highDefinition Признак вещания в HD
     * @param description Пояснение к услуге; пустая строка
     */
    TvService(const std::string& name,
              const int channelCount,
              const bool highDefinition = false,
              const std::string& description = "");

    int getChannelCount() const;   ///< Количество телеканалов
    bool isHighDefinition() const; ///< Есть ли вещание в HD

    std::string getCategory() const override; ///< Вид услуги: «Телевидение»
    std::string getFullInfo() const override; ///< Данные услуги, число каналов и HD
    bool matches(const std::string& query) const override; ///< Поиск и по признаку HD
};
