#include "Library/include/CorporateSubscriber.h"
#include "Library/include/IndividualSubscriber.h"
#include "Library/include/InternetService.h"
#include "Library/include/TelecomCompany.h"
#include "Library/include/TvService.h"
#include "Library/include/VoiceService.h"
#include <iostream>
#include <map>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    TelecomCompany company("СвязьТелеком", "г. Москва, ул. Связи, 12");

    const int internetId = company.addService(std::make_shared<InternetService>(
        "Домашний интернет 100", 100, true, "Безлимитный трафик"));
    const int voiceId = company.addService(std::make_shared<VoiceService>(
        "Звонки по России", CallDirection::Domestic));
    const int tvId = company.addService(std::make_shared<TvService>(
        "Цифровое ТВ", 120, true));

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

    const int ivanId = company.addSubscriber(std::make_shared<IndividualSubscriber>(
        "Иван", "Кузнецов", 34, "+7 900 111-22-33", premiumId, "Петрович", 500.0));
    company.addSubscriber(std::make_shared<IndividualSubscriber>(
        "Пётр", "Соколов", 41, "+7 900 333-44-55", premiumId));
    company.addSubscriber(std::make_shared<IndividualSubscriber>(
        "Мария", "Смирнова", 27, "+7 900 222-33-44", basicId));
    company.addSubscriber(std::make_shared<CorporateSubscriber>(
        "ООО «Ромашка»", "7701234567", "+7 495 100-20-30", businessId, "Анна Орлова", 12000.0));

    std::cout << "=== Компания ===\n" << company.getFullInfo();

    // Коллекция базового типа Service заполнена объектами типов-наследников
    std::cout << "\n=== 1. Список услуг ===\n";
    for (const std::shared_ptr<Service>& service : company.getServices())
        std::cout << service->getFullInfo() << '\n';

    std::cout << "=== 2. Тарифы и цена за единицу услуги ===\n" << company.getTariffsInfo();
    std::cout << "=== 3. Абоненты выбранного тарифа ===\n" << company.getSubscribersByTariffInfo(premiumId);
    std::cout << "=== 4. Самые распространённые тарифы ===\n" << company.getMostPopularTariffsInfo(2);
    std::cout << "=== 5. Процентное распределение тарифов ===\n" << company.getTariffDistributionInfo();

    // Обход абонентов как коллекции базового типа Subscriber
    std::cout << "\n=== Абоненты ===\n";
    for (const std::shared_ptr<Subscriber>& subscriber : company.getSubscribers())
        std::cout << subscriber->getFullInfo() << '\n';

    const std::map<int, double> usage{{internetId, 0.0}, {voiceId, 120.0}, {tvId, 1.0}};
    std::cout << "Стоимость месяца для Кузнецова И.П.: "
              << company.calculateMonthlyCost(ivanId, usage) << " руб.\n";

    company.changeTariff(ivanId, basicId);
    std::cout << "После смены тарифа:\n" << company.getTariffDistributionInfo();

    return 0;
}
