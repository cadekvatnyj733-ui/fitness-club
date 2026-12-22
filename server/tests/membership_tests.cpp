#include "fitness/membership.h"

#include <cassert>
#include <stdexcept>

int main() {
    using fitness::Date;
    using fitness::Membership;

    Membership active{1, "Тестовый клиент", "Стандарт",
                      Date{2026, 12, 1}, Date{2026, 12, 31}, 10, 2, 3000.0};
    assert(active.isActive(Date{2026, 12, 22}));
    assert(active.useVisit(Date{2026, 12, 22}));
    assert(active.visitsLeft() == 1);
    assert(active.useVisit(Date{2026, 12, 22}));
    assert(!active.useVisit(Date{2026, 12, 22}));
    assert(!active.isExpired(Date{2026, 12, 31}));
    assert(active.isExpired(Date{2027, 1, 1}));

    Membership notStarted{2, "Другой клиент", "Стандарт",
                          Date{2027, 1, 1}, Date{2027, 1, 31}, 5, 5, 1500.0};
    assert(!notStarted.useVisit(Date{2026, 12, 22}));

    bool rejected = false;
    try {
        Membership invalid{0, "Клиент", "Тариф",
                           Date{2026, 12, 1}, Date{2026, 12, 31}, 5, 5, 1000.0};
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);
    return 0;
}
