#pragma once

#include "fitness/club_entity.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace fitness {

class Training final : public ClubEntity {
public:
    Training(int id, std::string title, std::string coach, int durationMinutes)
        : id_(id), title_(std::move(title)), coach_(std::move(coach)),
          durationMinutes_(durationMinutes) {
        if (id_ <= 0 || title_.empty() || coach_.empty() || durationMinutes_ <= 0)
            throw std::invalid_argument("Invalid training data");
    }

    [[nodiscard]] int id() const noexcept override { return id_; }
    [[nodiscard]] std::string kind() const override { return "Тренировка"; }
    [[nodiscard]] const std::string& title() const noexcept { return title_; }
    [[nodiscard]] const std::string& coach() const noexcept { return coach_; }
    [[nodiscard]] int durationMinutes() const noexcept { return durationMinutes_; }
    [[nodiscard]] std::string describe() const override {
        return "Тренировка #" + std::to_string(id_) + ": " + title_ +
               ", тренер: " + coach_ + ", " + std::to_string(durationMinutes_) + " мин.";
    }

private:
    int id_;
    std::string title_;
    std::string coach_;
    int durationMinutes_;
};

} // namespace fitness
