#include "fitness/client.h"
#include "fitness/membership.h"
#include "fitness/training.h"

#include <exception>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    try {
        const fitness::Date today{2026, 12, 22};
        std::vector<std::unique_ptr<fitness::ClubEntity>> entities;
        entities.push_back(std::make_unique<fitness::Membership>(
            1, "Иван Петров", "Безлимитный",
            fitness::Date{2026, 12, 1}, fitness::Date{2027, 1, 1},
            30, 30, 4500.0));
        entities.push_back(std::make_unique<fitness::Client>(
            2, "Анна Смирнова", "+7 900 000-00-00"));
        entities.push_back(std::make_unique<fitness::Training>(
            3, "Функциональный тренинг", "Алексей", 55));

        // ЛР2: единый контейнер базовых указателей демонстрирует полиморфизм.
        for (const auto& entity : entities) {
            std::cout << '[' << entity->kind() << "] "
                      << entity->describe() << '\n';
        }

        auto* membership = dynamic_cast<fitness::Membership*>(entities.front().get());
        if (membership && membership->useVisit(today)) {
            std::cout << "Посещение зарегистрировано. Осталось: "
                      << membership->visitsLeft() << '\n';
        } else {
            std::cout << "Посещение недоступно: абонемент неактивен "
                         "или закончились посещения.\n";
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
