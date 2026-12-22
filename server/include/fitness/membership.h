#pragma once

#include "fitness/club_entity.h"
#include <iosfwd>
#include <string>

namespace fitness {

struct Date {
    int year{};
    int month{};
    int day{};

    [[nodiscard]] bool isValid() const noexcept;
    [[nodiscard]] std::string toString() const;
};

class Membership final : public ClubEntity {
public:
    Membership(int id,
               std::string owner,
               std::string type,
               Date startDate,
               Date endDate,
               int visitsTotal,
               int visitsLeft,
               double price);

    [[nodiscard]] int id() const noexcept override;
    [[nodiscard]] std::string kind() const override;
    [[nodiscard]] const std::string& owner() const noexcept;
    [[nodiscard]] const std::string& type() const noexcept;
    [[nodiscard]] Date startDate() const noexcept;
    [[nodiscard]] Date endDate() const noexcept;
    [[nodiscard]] int visitsTotal() const noexcept;
    [[nodiscard]] int visitsLeft() const noexcept;
    [[nodiscard]] double price() const noexcept;

    [[nodiscard]] bool isExpired(Date today) const;
    [[nodiscard]] bool isActive(Date today) const;
    bool useVisit(Date today);
    bool returnVisit();
    [[nodiscard]] std::string describe() const override;

friend bool operator==(const Membership& lhs, const Membership& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out, const Membership& membership);

private:
    int id_;
    std::string owner_;
    std::string type_;
    Date startDate_;
    Date endDate_;
    int visitsTotal_;
    int visitsLeft_;
    double price_;
};

} // namespace fitness
