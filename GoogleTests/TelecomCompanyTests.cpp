#include "../Library/include/CorporateSubscriber.h"
#include "../Library/include/IndividualSubscriber.h"
#include "../Library/include/InternetService.h"
#include "../Library/include/TelecomCompany.h"
#include "../Library/include/TvService.h"
#include "../Library/include/VoiceService.h"
#include <gtest/gtest.h>
#include <cmath>
#include <functional>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    /**
     * @brief Идентификаторы объектов демонстрационной компании
     */
    struct DemoIds
    {
        int internet;
        int voice;
        int tv;
        int basic;
        int premium;
        int business;
        int ivan;
        int petr;
        int maria;
        int office;
    };

    /**
     * @brief Заполнить компанию услугами, тарифами и абонентами
     * @param company Компания для заполнения
     * @return Идентификаторы созданных объектов
     */
    DemoIds fillCompany(TelecomCompany& company)
    {
        DemoIds ids{};

        const InternetService internet("Домашний интернет", 100, true);
        const VoiceService voice("Звонки по России", CallDirection::Domestic);
        const TvService tv("Цифровое ТВ", 120, true);
        ids.internet = company.addService(internet);
        ids.voice = company.addService(voice);
        ids.tv = company.addService(tv);

        Tariff basic("Базовый", 300.0);
        basic.addService(ids.voice, 1.5);
        ids.basic = company.addTariff(basic);

        Tariff premium("Всё включено", 900.0);
        premium.addService(ids.internet, 0.0);
        premium.addService(ids.voice, 0.5);
        premium.addService(ids.tv, 2.0);
        ids.premium = company.addTariff(premium);

        Tariff business("Корпоративный", 2500.0);
        business.addService(ids.internet, 10.0);
        business.addService(ids.voice, 0.9);
        ids.business = company.addTariff(business);

        const IndividualSubscriber ivan("Иван", "Кузнецов", 34, "+7 900 111-22-33", ids.premium, "Петрович");
        const IndividualSubscriber petr("Пётр", "Соколов", 41, "+7 900 333-44-55", ids.premium);
        const IndividualSubscriber maria("Мария", "Смирнова", 27, "+7 900 222-33-44", ids.basic);
        const CorporateSubscriber office("ООО «Ромашка»", "7701234567", "+7 495 100-20-30", ids.business, "Анна Орлова");
        ids.ivan = company.addSubscriber(ivan);
        ids.petr = company.addSubscriber(petr);
        ids.maria = company.addSubscriber(maria);
        ids.office = company.addSubscriber(office);
        return ids;
    }
}

/**
* @brief Пустое название и неположительные параметры услуги отклоняются
*/
TEST(ServiceTests, Constructor_InvalidData_Throws)
{
    EXPECT_THROW(InternetService("", 100), std::invalid_argument);
    EXPECT_THROW(InternetService("Интернет", 0), std::invalid_argument);
    EXPECT_THROW(TvService("ТВ", 0), std::invalid_argument);
    EXPECT_THROW(VoiceService("Телефония", CallDirection::Count), std::invalid_argument);
}

/**
* @brief Каждая новая услуга получает свой ID
*/
TEST(ServiceTests, Id_DifferentServices_AreUnique)
{
    const InternetService first("Интернет", 100);
    const InternetService second("Интернет", 100);
    EXPECT_NE(first.getId(), second.getId());
}

/**
* @brief Обход коллекции базового класса вызывает методы наследников
*/
TEST(ServiceTests, Polymorphism_CollectionOfBase_UsesDerivedMethods)
{
    const InternetService internet("Домашний интернет", 100, true);
    const VoiceService voice("Звонки по России", CallDirection::Domestic);
    const TvService tv("Цифровое ТВ", 120, true);

    const std::vector<std::reference_wrapper<const Service>> services{internet, voice, tv};

    EXPECT_EQ("Интернет", services[0].get().getCategory());
    EXPECT_EQ("Телефония", services[1].get().getCategory());
    EXPECT_EQ("Телевидение", services[2].get().getCategory());
    EXPECT_NE(std::string::npos, services[0].get().getFullInfo().find("100 Мбит/с"));
    EXPECT_NE(std::string::npos, services[1].get().getFullInfo().find("По России"));
    EXPECT_NE(std::string::npos, services[2].get().getFullInfo().find("Каналов: 120"));
}

/**
* @brief Услуга Интернета хранит скорость и признак безлимита
*/
TEST(ServiceTests, InternetService_SpeedAndUnlimited)
{
    const InternetService service("Домашний интернет", 500, true);
    EXPECT_EQ(500, service.getSpeedMbps());
    EXPECT_TRUE(service.isUnlimited());
    EXPECT_EQ(ServiceUnit::Gigabyte, service.getUnit());
    EXPECT_EQ("ГБ", service.getUnitName());
}

/**
* @brief Услуга телефонии тарифицируется в минутах и хранит направление
*/
TEST(ServiceTests, VoiceService_DirectionAndUnit)
{
    const VoiceService service("Международные звонки", CallDirection::International);
    EXPECT_EQ(CallDirection::International, service.getDirection());
    EXPECT_EQ("Международные", service.getDirectionName());
    EXPECT_EQ("минута", service.getUnitName());
}

/**
* @brief Услуга телевидения хранит число каналов и признак HD
*/
TEST(ServiceTests, TvService_ChannelsAndHd)
{
    const TvService service("Цифровое ТВ", 120, true);
    EXPECT_EQ(120, service.getChannelCount());
    EXPECT_TRUE(service.isHighDefinition());
    EXPECT_EQ("канал", service.getUnitName());
}

/**
* @brief Значение Count не является ни единицей измерения, ни направлением
*/
TEST(ServiceTests, ToString_Count_Throws)
{
    EXPECT_THROW(toString(ServiceUnit::Count), std::invalid_argument);
    EXPECT_THROW(toString(CallDirection::Count), std::invalid_argument);
}

/**
* @brief Поиск услуги работает по названию, виду услуги и ID
*/
TEST(ServiceTests, Matches_NameCategoryAndId)
{
    const InternetService service("Домашний интернет", 100, true);
    EXPECT_TRUE(service.matches("Домашний"));
    EXPECT_TRUE(service.matches("Интернет"));
    EXPECT_TRUE(service.matches("безлимит"));
    EXPECT_TRUE(service.matches(std::to_string(service.getId())));
    EXPECT_FALSE(service.matches("Телевидение"));
    EXPECT_FALSE(service.matches(""));
}

/**
* @brief Услуга включается в тариф один раз и может быть исключена
*/
TEST(TariffTests, AddAndRemoveService)
{
    Tariff tariff("Базовый", 300.0);
    EXPECT_TRUE(tariff.addService(7, 1.5));
    EXPECT_FALSE(tariff.addService(7, 2.0));
    EXPECT_TRUE(tariff.hasService(7));
    EXPECT_DOUBLE_EQ(1.5, tariff.getPricePerUnit(7));
    EXPECT_EQ(1u, tariff.getServiceIds().size());

    EXPECT_TRUE(tariff.removeService(7));
    EXPECT_FALSE(tariff.removeService(7));
    EXPECT_FALSE(tariff.hasService(7));
}

/**
* @brief Некорректные названия, цены и идентификаторы отклоняются
*/
TEST(TariffTests, Constructor_InvalidData_Throws)
{
    EXPECT_THROW(Tariff("", 300.0), std::invalid_argument);
    EXPECT_THROW(Tariff("Базовый", -1.0), std::invalid_argument);

    Tariff tariff("Базовый");
    EXPECT_THROW(tariff.addService(0, 1.0), std::invalid_argument);
    EXPECT_THROW(tariff.addService(1, -1.0), std::invalid_argument);
}

/**
* @brief Цена услуги, не входящей в тариф, не выдаётся
*/
TEST(TariffTests, GetPricePerUnit_UnknownService_Throws)
{
    const Tariff tariff("Базовый", 300.0);
    EXPECT_THROW(tariff.getPricePerUnit(42), std::invalid_argument);
}

/**
* @brief Стоимость месяца складывается из абонентской платы и потребления
*/
TEST(TariffTests, CalculateCost_FeePlusUsage)
{
    Tariff tariff("Базовый", 300.0);
    tariff.addService(1, 1.5);
    tariff.addService(2, 2.0);
    const std::map<int, double> usage{{1, 100.0}, {2, 10.0}};
    EXPECT_DOUBLE_EQ(470.0, tariff.calculateCost(usage));
    EXPECT_DOUBLE_EQ(300.0, tariff.calculateCost({}));
}

/**
* @brief Потребление услуги вне тарифа и отрицательный объём отклоняются
*/
TEST(TariffTests, CalculateCost_InvalidUsage_Throws)
{
    Tariff tariff("Базовый", 300.0);
    tariff.addService(1, 1.5);
    EXPECT_THROW(tariff.calculateCost({{2, 10.0}}), std::invalid_argument);
    EXPECT_THROW(tariff.calculateCost({{1, -5.0}}), std::invalid_argument);
}

/**
* @brief Абонент без номера, тарифа или имени не создаётся
*/
TEST(SubscriberTests, Constructor_InvalidData_Throws)
{
    EXPECT_THROW(IndividualSubscriber("Иван", "Кузнецов", 34, "", 1), std::invalid_argument);
    EXPECT_THROW(IndividualSubscriber("Иван", "Кузнецов", 34, "+7 900 111-22-33", 0), std::invalid_argument);
    EXPECT_THROW(IndividualSubscriber("", "Кузнецов", 34, "+7 900 111-22-33", 1), std::invalid_argument);
    EXPECT_THROW(IndividualSubscriber("Иван", "Кузнецов", 0, "+7 900 111-22-33", 1), std::invalid_argument);
}

/**
* @brief ИНН организации должен содержать 10 или 12 цифр
*/
TEST(SubscriberTests, Corporate_InvalidInn_Throws)
{
    EXPECT_THROW(CorporateSubscriber("ООО «Ромашка»", "123", "+7 495 100-20-30", 1), std::invalid_argument);
    EXPECT_THROW(CorporateSubscriber("ООО «Ромашка»", "abcdefghij", "+7 495 100-20-30", 1), std::invalid_argument);
    EXPECT_NO_THROW(CorporateSubscriber("ООО «Ромашка»", "7701234567", "+7 495 100-20-30", 1));
}

/**
* @brief Обход коллекции абонентов базового типа вызывает методы наследников
*/
TEST(SubscriberTests, Polymorphism_CollectionOfBase_UsesDerivedMethods)
{
    const IndividualSubscriber ivan("Иван", "Кузнецов", 34, "+7 900 111-22-33", 1, "Петрович");
    const CorporateSubscriber office("ООО «Ромашка»", "7701234567", "+7 495 100-20-30", 1);

    const std::vector<std::reference_wrapper<const Subscriber>> subscribers{ivan, office};

    EXPECT_EQ("Физическое лицо", subscribers[0].get().getCategory());
    EXPECT_EQ("Юридическое лицо", subscribers[1].get().getCategory());
    EXPECT_EQ("Кузнецов Иван Петрович", subscribers[0].get().getDisplayName());
    EXPECT_EQ("ООО «Ромашка»", subscribers[1].get().getDisplayName());
    EXPECT_NE(std::string::npos, subscribers[1].get().getFullInfo().find("7701234567"));
}

/**
* @brief Пополнение увеличивает баланс, некорректная сумма отклоняется
*/
TEST(SubscriberTests, TopUp_IncreasesBalance)
{
    IndividualSubscriber subscriber("Иван", "Кузнецов", 34, "+7 900 111-22-33", 1, "", 100.0);
    subscriber.topUp(250.0);
    EXPECT_DOUBLE_EQ(350.0, subscriber.getBalance());
    EXPECT_THROW(subscriber.topUp(0.0), std::invalid_argument);
    EXPECT_THROW(subscriber.topUp(-100.0), std::invalid_argument);
}

/**
* @brief Организация хранит ИНН, контактное лицо и баланс
*/
TEST(SubscriberTests, Corporate_KeepsRequisites)
{
    const CorporateSubscriber subscriber("ООО «Ромашка»", "7701234567",
        "+7 495 100-20-30", 1, "Анна Орлова", 1500.0);
    EXPECT_EQ("ООО «Ромашка»", subscriber.getCompanyName());
    EXPECT_EQ("7701234567", subscriber.getInn());
    EXPECT_EQ("Анна Орлова", subscriber.getContactPerson());
    EXPECT_DOUBLE_EQ(1500.0, subscriber.getBalance());
}

/**
* @brief Тариф с услугой, которой нет в компании, не добавляется
*/
TEST(TelecomCompanyTests, AddTariff_UnknownService_Throws)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    Tariff tariff("Базовый", 300.0);
    tariff.addService(999, 1.5);
    EXPECT_THROW(company.addTariff(tariff), std::invalid_argument);
}

/**
* @brief Тариф без услуг не добавляется
*/
TEST(TelecomCompanyTests, AddTariff_EmptyTariff_Throws)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    EXPECT_THROW(company.addTariff(Tariff("Пустой", 0.0)), std::invalid_argument);
}

/**
* @brief Абонент с несуществующим тарифом не добавляется
*/
TEST(TelecomCompanyTests, AddSubscriber_UnknownTariff_Throws)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const IndividualSubscriber ivan("Иван", "Кузнецов", 34, "+7 900 111-22-33", 999);
    EXPECT_THROW(company.addSubscriber(ivan), std::invalid_argument);
}

/**
* @brief Повторное добавление того же объекта отклоняется
*/
TEST(TelecomCompanyTests, AddDuplicate_Throws)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const InternetService internet("Интернет", 100);
    company.addService(internet);
    EXPECT_THROW(company.addService(internet), std::invalid_argument);

    Tariff tariff("Базовый", 300.0);
    tariff.addService(internet.getId(), 1.0);
    company.addTariff(tariff);
    EXPECT_THROW(company.addTariff(tariff), std::invalid_argument);

    const IndividualSubscriber ivan("Иван", "Кузнецов", 34, "+7 900 111-22-33", tariff.getId());
    company.addSubscriber(ivan);
    EXPECT_THROW(company.addSubscriber(ivan), std::invalid_argument);
}

/**
* @brief Выдаются только абоненты выбранного тарифа
*/
TEST(TelecomCompanyTests, SubscribersByTariff_ReturnsOnlyThatTariff)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const DemoIds ids = fillCompany(company);

    EXPECT_EQ(2u, company.getSubscribersByTariff(ids.premium).size());
    EXPECT_EQ(1u, company.getSubscribersByTariff(ids.basic).size());
    EXPECT_EQ(1u, company.getSubscribersByTariff(ids.business).size());
    EXPECT_THROW(company.getSubscribersByTariff(999), std::invalid_argument);
}

/**
* @brief Список лидеров отсортирован по убыванию числа абонентов
*/
TEST(TelecomCompanyTests, MostPopularTariffs_SortedByCount)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const DemoIds ids = fillCompany(company);

    const auto leaders = company.getMostPopularTariffs(2);
    EXPECT_EQ(2u, leaders.size());
    EXPECT_EQ(ids.premium, leaders[0].tariffId);
    EXPECT_EQ(2, leaders[0].subscriberCount);
    EXPECT_DOUBLE_EQ(50.0, leaders[0].percent);
    EXPECT_EQ(1, leaders[1].subscriberCount);
    EXPECT_THROW(company.getMostPopularTariffs(0), std::invalid_argument);
}

/**
* @brief В лидеры не попадают тарифы без абонентов
*/
TEST(TelecomCompanyTests, MostPopularTariffs_SkipsTariffsWithoutSubscribers)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const VoiceService voice("Звонки", CallDirection::Local);
    const int serviceId = company.addService(voice);
    int tariffIds[4];
    const std::string names[4] = {"А", "Б", "В", "Г"};
    for (int i = 0; i < 4; ++i)
    {
        Tariff tariff(names[i], 100.0 * (i + 1));
        tariff.addService(serviceId, 1.0);
        tariffIds[i] = company.addTariff(tariff);
    }
    const IndividualSubscriber ivan("Иван", "Кузнецов", 34, "+7 900 111-22-33", tariffIds[0]);
    company.addSubscriber(ivan);

    const auto leaders = company.getMostPopularTariffs(3);
    EXPECT_EQ(1u, leaders.size());
    EXPECT_EQ(1, leaders[0].subscriberCount);
    EXPECT_DOUBLE_EQ(100.0, leaders[0].percent);
}

/**
* @brief Доли тарифов дают в сумме 100 процентов
*/
TEST(TelecomCompanyTests, TariffDistribution_PercentSumsTo100)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    fillCompany(company);

    double total = 0.0;
    const auto shares = company.getTariffDistribution();
    EXPECT_EQ(3u, shares.size());
    for (const auto& share : shares)
        total += share.percent;
    EXPECT_NEAR(100.0, total, 1e-9);
}

/**
* @brief После округления до 0.01 % сумма долей остаётся ровно 100 %
*/
TEST(TelecomCompanyTests, TariffDistribution_RoundedPercentsSumTo100)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const VoiceService voice("Звонки", CallDirection::Local);
    const int serviceId = company.addService(voice);
    const std::string names[3] = {"А", "Б", "В"};
    for (int i = 0; i < 3; ++i)
    {
        Tariff tariff(names[i], 100.0);
        tariff.addService(serviceId, 1.0);
        const int tariffId = company.addTariff(tariff);
        const IndividualSubscriber subscriber("Имя", "Фамилия", 30,
            "+7 900 000-00-0" + std::to_string(i), tariffId);
        company.addSubscriber(subscriber);
    }

    const auto shares = company.getTariffDistribution();
    double total = 0.0;
    int rounded = 0;
    for (const auto& share : shares)
    {
        total += share.percent;
        if (std::abs(share.percent - 33.34) < 1e-9)
            ++rounded;
    }
    EXPECT_EQ(3u, shares.size());
    EXPECT_NEAR(100.0, total, 1e-9);
    EXPECT_EQ(1, rounded);
}

/**
* @brief Без абонентов доли равны нулю
*/
TEST(TelecomCompanyTests, TariffDistribution_NoSubscribers_ZeroPercent)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const VoiceService voice("Звонки", CallDirection::Local);
    const int serviceId = company.addService(voice);
    Tariff tariff("Базовый", 300.0);
    tariff.addService(serviceId, 1.5);
    company.addTariff(tariff);

    const auto shares = company.getTariffDistribution();
    EXPECT_EQ(1u, shares.size());
    EXPECT_EQ(0, shares[0].subscriberCount);
    EXPECT_DOUBLE_EQ(0.0, shares[0].percent);
}

/**
* @brief Смена тарифа меняет распределение и не выполняется повторно
*/
TEST(TelecomCompanyTests, ChangeTariff_UpdatesDistribution)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const DemoIds ids = fillCompany(company);

    EXPECT_TRUE(company.changeTariff(ids.ivan, ids.basic));
    EXPECT_FALSE(company.changeTariff(ids.ivan, ids.basic));
    EXPECT_EQ(ids.basic, company.getSubscriber(ids.ivan).getTariffId());
    EXPECT_EQ(2u, company.getSubscribersByTariff(ids.basic).size());
    EXPECT_EQ(1u, company.getSubscribersByTariff(ids.premium).size());
    EXPECT_THROW(company.changeTariff(ids.ivan, 999), std::invalid_argument);
    EXPECT_THROW(company.changeTariff(999, ids.basic), std::invalid_argument);
}

/**
* @brief Стоимость месяца считается по тарифу абонента
*/
TEST(TelecomCompanyTests, CalculateMonthlyCost_UsesSubscriberTariff)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const DemoIds ids = fillCompany(company);

    const std::map<int, double> usage{{ids.voice, 100.0}};
    EXPECT_DOUBLE_EQ(950.0, company.calculateMonthlyCost(ids.ivan, usage));
    EXPECT_DOUBLE_EQ(450.0, company.calculateMonthlyCost(ids.maria, usage));
}

/**
* @brief Цена за единицу услуги в тарифе изменяется
*/
TEST(TelecomCompanyTests, SetTariffPrice_ChangesPrice)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    const DemoIds ids = fillCompany(company);

    company.setTariffPrice(ids.basic, ids.voice, 2.0);
    EXPECT_DOUBLE_EQ(2.0, company.getTariff(ids.basic).getPricePerUnit(ids.voice));
    EXPECT_THROW(company.setTariffPrice(ids.basic, ids.tv, 1.0), std::invalid_argument);
}

/**
* @brief Поиск находит абонента по фамилии и организацию по ИНН
*/
TEST(TelecomCompanyTests, Search_FindsSubscribersAndServices)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    fillCompany(company);

    EXPECT_EQ(1u, company.searchSubscribers("Кузнецов").size());
    EXPECT_EQ(1u, company.searchSubscribers("7701234567").size());
    EXPECT_EQ(1u, company.searchSubscribers("Юридическое лицо").size());
    EXPECT_TRUE(company.searchSubscribers("Нет такого").empty());
    EXPECT_EQ(1u, company.searchServices("Цифровое ТВ").size());
}

/**
* @brief Компания отдаёт все три коллекции целиком
*/
TEST(TelecomCompanyTests, Collections_ExposeAllEntities)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    fillCompany(company);
    EXPECT_EQ(3u, company.getServices().size());
    EXPECT_EQ(3u, company.getTariffs().size());
    EXPECT_EQ(4u, company.getSubscribers().size());
    EXPECT_EQ("СвязьТелеком", company.getName());
    EXPECT_EQ("ул. Связи, 12", company.getAddress());
}

/**
* @brief Отчёт по тарифам содержит названия услуг и цену за единицу
*/
TEST(TelecomCompanyTests, TariffsInfo_ContainsPricePerUnit)
{
    TelecomCompany company("СвязьТелеком", "ул. Связи, 12");
    fillCompany(company);

    const std::string report = company.getTariffsInfo();
    EXPECT_NE(std::string::npos, report.find("Всё включено"));
    EXPECT_NE(std::string::npos, report.find("Цифровое ТВ"));
    EXPECT_NE(std::string::npos, report.find("2.00 руб. за канал"));
    EXPECT_NE(std::string::npos, report.find("1.50 руб. за минуту"));
}
