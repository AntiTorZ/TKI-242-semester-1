#pragma once

#include <string>

/**
 * @brief Абстрактный базовый класс абонента компании связи
 */
class Subscriber
{
    friend class TelecomCompany; ///< Смену тарифа разрешает только компания

private:
    int id;                  ///< Уникальный идентификатор абонента
    std::string phoneNumber; ///< Номер телефона (лицевой счёт)
    int tariffId;            ///< Идентификатор тарифа обслуживания
    double balance;          ///< Баланс лицевого счёта, руб.

    /**
     * @brief Сменить тариф абонента (вызывается компанией после проверки тарифа)
     * @param newTariffId Идентификатор нового тарифа, больше нуля
     */
    void setTariff(const int newTariffId);

protected:
    /**
     * @brief Создать абонента
     * @param phoneNumber Номер телефона (непустой)
     * @param tariffId Идентификатор тарифа, больше нуля
     * @param balance Начальный баланс, руб.
     */
    Subscriber(const std::string& phoneNumber,
               const int tariffId,
               const double balance = 0.0);

public:
    virtual ~Subscriber() = default; ///< Виртуальный деструктор

    int getId() const;                        ///< Идентификатор абонента
    const std::string& getPhoneNumber() const;///< Номер телефона
    int getTariffId() const;                  ///< Идентификатор тарифа
    double getBalance() const;                ///< Баланс, руб.

    /**
     * @brief Пополнить баланс
     * @param amount Сумма пополнения, больше нуля
     */
    void topUp(const double amount);

    /**
     * @brief Получить категорию абонента
     * @return «Физическое лицо» или «Юридическое лицо»
     */
    virtual std::string getCategory() const = 0;

    /**
     * @brief Получить имя абонента для вывода
     * @return ФИО человека или название организации
     */
    virtual std::string getDisplayName() const = 0;

    /**
     * @brief Получить полную информацию об абоненте
     * @return Многострочный текст с данными абонента
     */
    virtual std::string getFullInfo() const;

    /**
     * @brief Проверить, встречается ли запрос в имени, номере телефона или совпадает с ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден хотя бы в одном поле или равен ID
     */
    virtual bool matches(const std::string& query) const;
};
