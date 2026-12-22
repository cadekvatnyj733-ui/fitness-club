#pragma once

#include "fitness/club_entity.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace fitness {

class Client final : public ClubEntity {
public:
    Client(int id, std::string fullName, std::string phone)
        : id_(id), fullName_(std::move(fullName)), phone_(std::move(phone)) {
        if (id_ <= 0 || fullName_.empty()) throw std::invalid_argument("Invalid client data");
    }

    [[nodiscard]] int id() const noexcept override { return id_; }
    [[nodiscard]] std::string kind() const override { return "Клиент"; }
    [[nodiscard]] const std::string& fullName() const noexcept { return fullName_; }
    [[nodiscard]] const std::string& phone() const noexcept { return phone_; }
    [[nodiscard]] std::string describe() const override {
        return "Клиент #" + std::to_string(id_) + ": " + fullName_ + " (" + phone_ + ")";
    }

private:
    int id_;
    std::string fullName_;
    std::string phone_;
};

} // namespace fitness
