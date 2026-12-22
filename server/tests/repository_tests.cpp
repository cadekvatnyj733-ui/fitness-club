#include "fitness/membership.h"
#include "fitness/repository.h"
#include <cassert>
#include <memory>

int main() {
    fitness::InMemoryRepository<fitness::Membership> repo;
    auto item = std::make_shared<fitness::Membership>(1, "Анна", "Месяц",
        fitness::Date{2026,1,1}, fitness::Date{2026,12,31}, 12, 12, 3000.0);
    repo.add(item);
    assert(repo.findById(1) == item);
    assert(repo.all().size() == 1);
    assert(repo.remove(1));
    assert(!repo.findById(1));
}
