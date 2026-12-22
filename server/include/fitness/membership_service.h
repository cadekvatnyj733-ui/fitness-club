#pragma once
#include "fitness/membership.h"
#include "fitness/repository.h"
#include <memory>
#include <vector>

namespace fitness {
class MembershipService {
    Repository<Membership>& repository_;
public:
    explicit MembershipService(Repository<Membership>& repository) : repository_(repository) {}
    void add(std::shared_ptr<Membership> membership) { repository_.add(std::move(membership)); }
    std::shared_ptr<Membership> get(int id) const {
        auto result = repository_.findById(id);
        if (!result) throw NotFoundError("Абонемент не найден");
        return result;
    }
    std::vector<std::shared_ptr<Membership>> all() const { return repository_.all(); }
    void bookVisit(int id, Date today) { get(id)->useVisit(today); }
};
}
