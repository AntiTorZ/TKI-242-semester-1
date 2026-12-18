#pragma once

#include <string>

/**
 * @brief Абонент компании связи, обслуживаемый по выбранному тарифу
 */
class Subscriber
{
    /**
     * @brief Смену тарифа разрешает только компания
     */
    friend class TelecomCompany;

private:
    /**
     * @brief Уникальный идентификатор, выдаётся автоматически
     */
    int id;

    /**
     * @brief Имя
     */
    std::string name;

    /**
     * @brief Фамилия
     */
    std::string surname;

    /**
     * @brief Отчество (при наличии)
     */
    std::string patronymic;

    /**
     * @brief Возраст в годах
     */
    int age;

    /**
     * @brief Номер телефона (лицевой счёт)
     */
    std::string phoneNumber;

    /**
     * @brief Идентификатор тарифа обслуживания
     */
    int tariffId;

    /**
     * @brief Баланс лицевого счёта, руб.
     */
    double balance;

    /**
     * @brief Сменить тариф абонента (вызывается компанией после проверки тарифа)
     * @param newTariffId Идентификатор нового тарифа, больше нуля
     */
    void setTariff(const int newTariffId);

public:
    /**
     * @brief Создать абонента
     * @param name Имя (непустое)
     * @param surname Фамилия (непустая)
     * @param age Возраст, больше нуля
     * @param phoneNumber Номер телефона (непустой)
     * @param tariffId Идентификатор тарифа, больше нуля
     * @param patronymic Отчество (при наличии)
     * @param balance Начальный баланс, руб.
     */
    Subscriber(const std::string& name,
               const std::string& surname,
               const int age,
               const std::string& phoneNumber,
               const int tariffId,
               const std::string& patronymic = "",
               const double balance = 0.0);

    /**
     * @brief Получить идентификатор абонента
     * @return Идентификатор абонента
     */
    int getId() const;

    /**
     * @brief Получить идентификатор тарифа
     * @return Идентификатор тарифа
     */
    int getTariffId() const;

    /**
     * @brief Получить баланс лицевого счёта
     * @return Баланс, руб.
     */
    double getBalance() const;

    /**
     * @brief Получить фамилию, имя и отчество одной строкой
     * @return ФИО абонента
     */
    std::string getFullName() const;

    /**
     * @brief Пополнить баланс
     * @param amount Сумма пополнения, больше нуля
     */
    void topUp(const double amount);

    /**
     * @brief Получить полную информацию об абоненте
     * @return Многострочный текст с данными абонента
     */
    std::string getFullInfo() const;

    /**
     * @brief Проверить, встречается ли запрос в ФИО или номере телефона либо совпадает с ID
     * @param query Текст для поиска (подстрока, регистр учитывается)
     * @return true, если непустой запрос найден хотя бы в одном поле или равен ID
     */
    bool matches(const std::string& query) const;
};
