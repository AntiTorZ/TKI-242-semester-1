#pragma once

#include "Service.h"

/**
 * @brief Услуга доступа в Интернет
 */
class InternetService : public Service
{
private:
    int speedMbps; ///< Скорость доступа, Мбит/с
    bool unlimited;///< Признак безлимитного трафика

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

    int getSpeedMbps() const; ///< Скорость доступа в Мбит/с
    bool isUnlimited() const; ///< Безлимитный ли трафик

    std::string getCategory() const override; ///< Вид услуги: «Интернет»
    std::string getFullInfo() const override; ///< Данные услуги, скорость и безлимит
    bool matches(const std::string& query) const override; ///< Поиск и по признаку безлимита
};
