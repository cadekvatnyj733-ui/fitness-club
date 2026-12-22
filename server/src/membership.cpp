#include "fitness/membership.h"

#include <iomanip>
#include <ostream>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace fitness {
namespace {

bool isLeapYear(int year) noexcept {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

int daysInMonth(int year, int month) noexcept {
    constexpr int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

bool before(Date lhs, Date rhs) noexcept {
    if (lhs.year != rhs.year) return lhs.year < rhs.year;
    if (lhs.month != rhs.month) return lhs.month < rhs.month;
    return lhs.day < rhs.day;
}

bool after(Date lhs, Date rhs) noexcept {
    return before(rhs, lhs);
}

} // namespace

bool Date::isValid() const noexcept {
    return year >= 1 && month >= 1 && month <= 12 &&
           day >= 1 && day <= daysInMonth(year, month);
}

std::string Date::toString() const {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << day << '.'
        << std::setw(2) << month << '.' << std::setw(4) << year;
    return out.str();
}

Membership::Membership(int id,
                       std::string owner,
                       std::string type,
                       Date startDate,
                       Date endDate,
                       int visitsTotal,
                       int visitsLeft,
                       double price)
    : id_(id),
      owner_(std::move(owner)),
      type_(std::move(type)),
      startDate_(startDate),
      endDate_(endDate),
      visitsTotal_(visitsTotal),
      visitsLeft_(visitsLeft),
      price_(price) {
    if (id_ <= 0) throw std::invalid_argument("Membership id must be positive");
    if (owner_.empty()) throw std::invalid_argument("Membership owner must not be empty");
    if (type_.empty()) throw std::invalid_argument("Membership type must not be empty");
    if (!startDate_.isValid() || !endDate_.isValid())
        throw std::invalid_argument("Membership dates must be valid");
    if (after(startDate_, endDate_))
        throw std::invalid_argument("Membership end date must not precede start date");
    if (visitsTotal_ < 0 || visitsLeft_ < 0 || visitsLeft_ > visitsTotal_)
        throw std::invalid_argument("Invalid membership visit counters");
    if (!std::isfinite(price_) || price_ < 0.0)
        throw std::invalid_argument("Membership price must not be negative");
}

int Membership::id() const noexcept { return id_; }
std::string Membership::kind() const { return "Абонемент"; }
const std::string& Membership::owner() const noexcept { return owner_; }
const std::string& Membership::type() const noexcept { return type_; }
Date Membership::startDate() const noexcept { return startDate_; }
Date Membership::endDate() const noexcept { return endDate_; }
int Membership::visitsTotal() const noexcept { return visitsTotal_; }
int Membership::visitsLeft() const noexcept { return visitsLeft_; }
double Membership::price() const noexcept { return price_; }

bool Membership::isExpired(Date today) const {
    if (!today.isValid()) throw std::invalid_argument("Current date must be valid");
    return after(today, endDate_);
}

bool Membership::isActive(Date today) const {
    if (!today.isValid()) throw std::invalid_argument("Current date must be valid");
    return !before(today, startDate_) && !after(today, endDate_) && visitsLeft_ > 0;
}

bool Membership::useVisit(Date today) {
    if (!isActive(today)) return false;
    --visitsLeft_;
    return true;
}

bool Membership::returnVisit() {
    if (visitsLeft_ >= visitsTotal_) return false;
    ++visitsLeft_;
    return true;
}

std::string Membership::describe() const {
    std::ostringstream out;
    out << "Абонемент #" << id_ << " | Владелец: " << owner_
        << " | Тип: " << type_
        << " | Период: " << startDate_.toString() << " — " << endDate_.toString()
        << " | Посещения: " << visitsLeft_ << '/' << visitsTotal_
        << " | Цена: " << std::fixed << std::setprecision(2) << price_;
    return out.str();
}

bool operator==(const Membership& lhs, const Membership& rhs) noexcept { return lhs.id() == rhs.id(); }

std::ostream& operator<<(std::ostream& out, const Membership& membership) {
    return out << membership.describe();
}

} // namespace fitness
