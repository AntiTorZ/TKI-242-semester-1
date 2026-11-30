#pragma once

#include "Subscriber.h"

/**
 * @brief Абонент — физическое лицо
 */
class IndividualSubscriber : public Subscriber
{
private:
    std::string name;       ///< Имя
    std::string surname;    ///< Фамилия
    std::string patronymic; ///< Отчество (при наличии)
    int age;                ///< Возраст в годах

public:
    /**
     * @brief Создать абонента — физическое лицо
     * @param name Имя (непустое)
     * @param surname Фамилия (непустая)
     * @param age Возраст, больше нуля
     * @param phoneNumber Номер телефона (непустой)
     * @param tariffId Идентификатор тарифа, больше нуля
     * @param patronymic Отчество (при наличии)
     * @param balance Начальный баланс, руб.
     */
    IndividualSubscriber(const std::string& name,
                         const std::string& surname,
                         const int age,
                         const std::string& phoneNumber,
                         const int tariffId,
                         const std::string& patronymic = "",
                         const double balance = 0.0);

    const std::string& getName() const;       ///< Имя
    const std::string& getSurname() const;    ///< Фамилия
    const std::string& getPatronymic() const; ///< Отчество или пустая строка
    int getAge() const;                       ///< Возраст в годах

    std::string getCategory() const override;   ///< «Физическое лицо»
    std::string getDisplayName() const override;///< Фамилия, имя и отчество одной строкой
    std::string getFullInfo() const override;   ///< Данные абонента и возраст
};
