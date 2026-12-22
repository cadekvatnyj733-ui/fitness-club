#pragma once

#include <string>

namespace fitness {

// ЛР2: общий полиморфный интерфейс доменных сущностей клуба.
class ClubEntity {
public:
    virtual ~ClubEntity() = default;
    [[nodiscard]] virtual int id() const noexcept = 0;
    [[nodiscard]] virtual std::string kind() const = 0;
    [[nodiscard]] virtual std::string describe() const = 0;
};

} // namespace fitness
