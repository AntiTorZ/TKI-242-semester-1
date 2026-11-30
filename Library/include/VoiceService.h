#pragma once

#include "CallDirection.h"
#include "Service.h"

/**
 * @brief Услуга голосовой связи (телефонии)
 */
class VoiceService : public Service
{
private:
    CallDirection direction; ///< Направление вызовов, которые покрывает услуга

public:
    /**
     * @brief Создать услугу телефонии
     * @param name Название услуги (непустое)
     * @param direction Направление вызовов
     * @param description Пояснение к услуге; пустая строка
     */
    VoiceService(const std::string& name,
                 const CallDirection direction,
                 const std::string& description = "");

    CallDirection getDirection() const; ///< Направление вызовов
    std::string getDirectionName() const;///< Название направления вызовов

    std::string getCategory() const override; ///< Вид услуги: «Телефония»
    std::string getFullInfo() const override; ///< Данные услуги и направление вызовов
    bool matches(const std::string& query) const override; ///< Поиск и по направлению
};
