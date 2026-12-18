#pragma once

#include "CallDirection.h"
#include "Service.h"

/**
 * @brief Услуга голосовой связи (телефонии)
 */
class VoiceService : public Service
{
private:
    /**
     * @brief Направление вызовов, которые покрывает услуга
     */
    CallDirection direction;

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

    /**
     * @brief Получить направление вызовов
     * @return Направление вызовов
     */
    CallDirection getDirection() const;

    /**
     * @brief Получить название направления вызовов
     * @return Название направления вызовов
     */
    std::string getDirectionName() const;

    /**
     * @brief Получить вид услуги
     * @return «Телефония»
     */
    std::string getCategory() const override;

    /**
     * @brief Получить полную информацию об услуге
     * @return Данные услуги и направление вызовов
     */
    std::string getFullInfo() const override;

    /**
     * @brief Проверить, встречается ли запрос в данных услуги или в направлении вызовов
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден хотя бы в одном поле
     */
    bool matches(const std::string& query) const override;
};
