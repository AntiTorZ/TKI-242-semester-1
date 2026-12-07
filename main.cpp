#include "Library/include/CorporateSubscriber.h"
#include "Library/include/IndividualSubscriber.h"
#include "Library/include/InternetService.h"
#include "Library/include/TelecomCompany.h"
#include "Library/include/TvService.h"
#include "Library/include/VoiceService.h"
#include <functional>
#include <iostream>
#include <map>
#include <vector>

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    TelecomCompany company("СвязьТелеком", "г. Москва, ул. Связи, 12");

    // Объекты типов-наследников создаются на стеке
    const InternetService internet("Домашний интернет 100", 100, true, "Безлимитный трафик");
    const VoiceService voice("Звонки по России", CallDirection::Domestic);
    const TvService tv("Цифровое ТВ", 120, true);

    const int internetId = company.addService(internet);
    const int voiceId = company.addService(voice);
    const int tvId = company.addService(tv);

    Tariff basic("Базовый", 300.0);
    basic.addService(voiceId, 1.5);
    const int basicId = company.addTariff(basic);

    Tariff premium("Всё включено", 900.0);
    premium.addService(internetId, 0.0);
    premium.addService(voiceId, 0.5);
    premium.addService(tvId, 2.0);
    const int premiumId = company.addTariff(premium);

    Tariff business("Корпоративный", 2500.0);
    business.addService(internetId, 10.0);
    business.addService(voiceId, 0.9);
    const int businessId = company.addTariff(business);

    const IndividualSubscriber ivan("Иван", "Кузнецов", 34, "+7 900 111-22-33", premiumId, "Петрович", 500.0);
    const IndividualSubscriber petr("Пётр", "Соколов", 41, "+7 900 333-44-55", premiumId);
    const IndividualSubscriber maria("Мария", "Смирнова", 27, "+7 900 222-33-44", basicId);
    const CorporateSubscriber office("ООО «Ромашка»", "7701234567", "+7 495 100-20-30", businessId, "Анна Орлова", 12000.0);

    const int ivanId = company.addSubscriber(ivan);
    company.addSubscriber(petr);
    company.addSubscriber(maria);
    company.addSubscriber(office);

    // Коллекция базового типа, заполненная объектами типов-наследников
    const std::vector<std::reference_wrapper<const Service>> catalog{internet, voice, tv};

    // Вторая коллекция базового типа: физлица и юрлицо
    const std::vector<std::reference_wrapper<const Subscriber>> clients{ivan, petr, maria, office};

    std::cout << "=== Компания ===\n" << company.getFullInfo();

    // Задание 1: обход коллекции как коллекции базового класса
    std::cout << "\n=== 1. Список услуг ===\n";
    for (const Service& service : catalog)
        std::cout << service.getFullInfo() << '\n';

    std::cout << "=== 2. Тарифы и цена за единицу услуги ===\n" << company.getTariffsInfo();
    std::cout << "=== 3. Абоненты выбранного тарифа ===\n" << company.getSubscribersByTariffInfo(premiumId);
    std::cout << "=== 4. Самые распространённые тарифы ===\n" << company.getMostPopularTariffsInfo(2);
    std::cout << "=== 5. Процентное распределение тарифов ===\n" << company.getTariffDistributionInfo();

    std::cout << "\n=== Абоненты (обход базового типа) ===\n";
    for (const Subscriber& client : clients)
        std::cout << client.getFullInfo() << '\n';

    const std::map<int, double> usage{{internetId, 0.0}, {voiceId, 120.0}, {tvId, 1.0}};
    std::cout << "Стоимость месяца для Кузнецова И.П.: "
              << company.calculateMonthlyCost(ivanId, usage) << " руб.\n";

    company.changeTariff(ivanId, basicId);
    std::cout << "После смены тарифа:\n" << company.getTariffDistributionInfo();

    return 0;
}
