#pragma once

#include <string>

/**
 * @brief Абонент компании связи, обслуживаемый по выбранному тарифу
 */
class Subscriber
{
    friend class TelecomCompany; ///< Смену тарифа разрешает только компания

private:
    int id;                  ///< Уникальный идентификатор, выдаётся автоматически
    std::string name;        ///< Имя
    std::string surname;     ///< Фамилия
    std::string patronymic;  ///< Отчество (при наличии)
    int age;                 ///< Возраст в годах
    std::string phoneNumber; ///< Номер телефона (лицевой счёт)
    int tariffId;            ///< Идентификатор тарифа обслуживания
    double balance;          ///< Баланс лицевого счёта, руб.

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

    int getId() const;                         ///< Идентификатор абонента
    const std::string& getName() const;        ///< Имя
    const std::string& getSurname() const;     ///< Фамилия
    const std::string& getPatronymic() const;  ///< Отчество или пустая строка
    int getAge() const;                        ///< Возраст в годах
    const std::string& getPhoneNumber() const; ///< Номер телефона
    int getTariffId() const;                   ///< Идентификатор тарифа
    double getBalance() const;                 ///< Баланс, руб.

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
