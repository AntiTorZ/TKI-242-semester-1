#pragma once

#include "Service.h"

/**
 * @brief Услуга доступа в Интернет
 */
class InternetService : public Service
{
private:
    /**
     * @brief Скорость доступа, Мбит/с
     */
    int speedMbps;

    /**
     * @brief Признак безлимитного трафика
     */
    bool unlimited;

public:
    /**
     * @brief Создать услугу доступа в Интернет
     * @param name Название услуги (непустое)
     * @param speedMbps Скорость доступа, больше нуля
     * @param unlimited Признак безлимитного трафика
     * @param description Пояснение к услуге; пустая строка
     */
    InternetService(const std::string& name,
                    const int speedMbps,
                    const bool unlimited = false,
                    const std::string& description = "");

    /**
     * @brief Получить скорость доступа в Мбит/с
     * @return Скорость доступа в Мбит/с
     */
    int getSpeedMbps() const;

    /**
     * @brief Проверить, безлимитный ли трафик
     * @return true, если трафик безлимитный
     */
    bool isUnlimited() const;

    /**
     * @brief Получить вид услуги
     * @return «Интернет»
     */
    std::string getCategory() const override;

    /**
     * @brief Получить полную информацию об услуге
     * @return Данные услуги, скорость доступа и признак безлимита
     */
    std::string getFullInfo() const override;

    /**
     * @brief Проверить, встречается ли запрос в данных услуги или в признаке безлимита
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден хотя бы в одном поле
     */
    bool matches(const std::string& query) const override;
};
