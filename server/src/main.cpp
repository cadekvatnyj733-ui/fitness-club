#include "fitness/membership.h"

#include <iostream>

int main() {
    try {
        const fitness::Date today{2026, 12, 22};
        fitness::Membership membership{
            1, "Иван Петров", "Безлимитный",
            fitness::Date{2026, 12, 1}, fitness::Date{2027, 1, 1},
            30, 30, 4500.0
        };

        std::cout << membership.describe() << '\n';
        if (membership.useVisit(today)) {
            std::cout << "Посещение зарегистрировано. Осталось: "
                      << membership.visitsLeft() << '\n';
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
