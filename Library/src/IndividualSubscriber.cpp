#include "../include/IndividualSubscriber.h"
#include <stdexcept>

IndividualSubscriber::IndividualSubscriber(const std::string& name,
                                           const std::string& surname,
                                           const int age,
                                           const std::string& phoneNumber,
                                           const int tariffId,
                                           const std::string& patronymic,
                                           const double balance)
    : Subscriber(phoneNumber, tariffId, balance),
      name(name),
      surname(surname),
      patronymic(patronymic),
      age(age)
{
    if (this->name.empty() || this->surname.empty() || age <= 0)
        throw std::invalid_argument("Поля имя, фамилия и возраст обязательны");
}

const std::string& IndividualSubscriber::getName() const
{
    return name;
}

const std::string& IndividualSubscriber::getSurname() const
{
    return surname;
}

const std::string& IndividualSubscriber::getPatronymic() const
{
    return patronymic;
}

int IndividualSubscriber::getAge() const
{
    return age;
}

std::string IndividualSubscriber::getCategory() const
{
    return "Физическое лицо";
}

std::string IndividualSubscriber::getDisplayName() const
{
    return surname + " " + name + (patronymic.empty() ? "" : " " + patronymic);
}

std::string IndividualSubscriber::getFullInfo() const
{
    return Subscriber::getFullInfo()
        + "Возраст: " + std::to_string(age) + "\n";
}
