#pragma once

#include "Subscriber.h"

/**
 * @brief Абонент — юридическое лицо
 */
class CorporateSubscriber : public Subscriber
{
private:
    std::string companyName;   ///< Название организации
    std::string inn;           ///< ИНН организации: 10 или 12 цифр
    std::string contactPerson; ///< Контактное лицо (при наличии)

public:
    /**
     * @brief Создать абонента — юридическое лицо
     * @param companyName Название организации (непустое)
     * @param inn ИНН: 10 или 12 цифр
     * @param phoneNumber Номер телефона (непустой)
     * @param tariffId Идентификатор тарифа, больше нуля
     * @param contactPerson Контактное лицо (при наличии)
     * @param balance Начальный баланс, руб.
     */
    CorporateSubscriber(const std::string& companyName,
                        const std::string& inn,
                        const std::string& phoneNumber,
                        const int tariffId,
                        const std::string& contactPerson = "",
                        const double balance = 0.0);

    const std::string& getCompanyName() const;  ///< Название организации
    const std::string& getInn() const;          ///< ИНН организации
    const std::string& getContactPerson() const;///< Контактное лицо или пустая строка

    std::string getCategory() const override;   ///< «Юридическое лицо»
    std::string getDisplayName() const override;///< Название организации
    std::string getFullInfo() const override;   ///< Данные абонента, ИНН и контактное лицо
    bool matches(const std::string& query) const override; ///< Поиск и по ИНН
};
