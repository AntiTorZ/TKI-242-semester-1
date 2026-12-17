#include "../include/Subscriber.h"
#include "../include/TextFormat.h"
#include <stdexcept>

namespace
{
    /**
     * @brief Выдать следующий свободный идентификатор абонента
     * @return Идентификатор: 1, 2, 3...
     */
    int nextId()
    {
        static int counter = 0;
        return ++counter;
    }
}

Subscriber::Subscriber(const std::string& name,
                       const std::string& surname,
                       const int age,
                       const std::string& phoneNumber,
                       const int tariffId,
                       const std::string& patronymic,
                       const double balance)
    : id(nextId()),
      name(name),
      surname(surname),
      patronymic(patronymic),
      age(age),
      phoneNumber(phoneNumber),
      tariffId(tariffId),
      balance(balance)
{
    if (this->name.empty() || this->surname.empty() || age <= 0)
        throw std::invalid_argument("Поля имя, фамилия и возраст обязательны");
    if (this->phoneNumber.empty())
        throw std::invalid_argument("Номер телефона абонента обязателен");
    if (tariffId <= 0)
        throw std::invalid_argument("Абонент должен обслуживаться по выбранному тарифу");
}

int Subscriber::getId() const
{
    return id;
}

const std::string& Subscriber::getName() const
{
    return name;
}

const std::string& Subscriber::getSurname() const
{
    return surname;
}

const std::string& Subscriber::getPatronymic() const
{
    return patronymic;
}

int Subscriber::getAge() const
{
    return age;
}

const std::string& Subscriber::getPhoneNumber() const
{
    return phoneNumber;
}

int Subscriber::getTariffId() const
{
    return tariffId;
}

double Subscriber::getBalance() const
{
    return balance;
}

std::string Subscriber::getFullName() const
{
    return surname + " " + name + (patronymic.empty() ? "" : " " + patronymic);
}

void Subscriber::setTariff(const int newTariffId)
{
    if (newTariffId <= 0)
        throw std::invalid_argument("Идентификатор тарифа должен быть больше нуля");
    tariffId = newTariffId;
}

void Subscriber::topUp(const double amount)
{
    if (amount <= 0.0)
        throw std::invalid_argument("Сумма пополнения должна быть больше нуля");
    balance += amount;
}

std::string Subscriber::getFullInfo() const
{
    return "ID: " + std::to_string(id)
        + "\nАбонент: " + getFullName()
        + "\nВозраст: " + std::to_string(age)
        + "\nНомер: " + phoneNumber
        + "\nТариф ID: " + std::to_string(tariffId)
        + "\nБаланс: " + formatDouble(balance) + " руб.\n";
}

bool Subscriber::matches(const std::string& query) const
{
    if (query.empty())
        return false;
    return getFullName().find(query) != std::string::npos
        || phoneNumber.find(query) != std::string::npos
        || std::to_string(id) == query;
}
