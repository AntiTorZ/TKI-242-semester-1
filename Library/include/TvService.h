#pragma once

#include "Service.h"

/**
 * @brief Услуга телевидения
 */
class TvService : public Service
{
private:
    /**
     * @brief Количество доступных телеканалов
     */
    int channelCount;

    /**
     * @brief Признак вещания в высоком разрешении
     */
    bool highDefinition;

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

    /**
     * @brief Получить количество телеканалов
     * @return Количество телеканалов
     */
    int getChannelCount() const;

    /**
     * @brief Проверить, есть ли вещание в HD
     * @return true, если вещание ведётся в высоком разрешении
     */
    bool isHighDefinition() const;

    /**
     * @brief Получить вид услуги
     * @return «Телевидение»
     */
    std::string getCategory() const override;

    /**
     * @brief Получить полную информацию об услуге
     * @return Данные услуги, количество каналов и признак HD
     */
    std::string getFullInfo() const override;

    /**
     * @brief Проверить, встречается ли запрос в данных услуги или в признаке HD
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден хотя бы в одном поле
     */
    bool matches(const std::string& query) const override;
};
