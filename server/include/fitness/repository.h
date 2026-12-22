#pragma once
#include "fitness/errors.h"
#include <algorithm>
#include <utility>
#include <concepts>
#include <memory>
#include <ranges>
#include <vector>

namespace fitness {
template<class T>
concept Identifiable = requires(const T& value) {
    { value.id() } -> std::convertible_to<int>;
};

template<Identifiable T>
class Repository {
public:
    virtual ~Repository() = default;
    virtual void add(std::shared_ptr<T> item) = 0;
    virtual std::shared_ptr<T> findById(int id) const = 0;
    virtual std::vector<std::shared_ptr<T>> all() const = 0;
    virtual bool remove(int id) = 0;
};

template<Identifiable T>
class InMemoryRepository final : public Repository<T> {
    std::vector<std::shared_ptr<T>> items_;
public:
    void add(std::shared_ptr<T> item) override {
        if (!item) throw ValidationError("Нельзя сохранить пустой объект");
        if (findById(item->id())) throw ConflictError("Объект с таким id уже существует");
        items_.push_back(std::move(item));
    }
    std::shared_ptr<T> findById(int id) const override {
        auto it = std::ranges::find_if(items_,
            [id](const auto& item) { return item->id() == id; });
        return it == items_.end() ? nullptr : *it;
    }
    std::vector<std::shared_ptr<T>> all() const override { return items_; }
    bool remove(int id) override {
        auto old = items_.size();
        auto remaining = std::ranges::remove_if(items_, [id](const auto& item) { return item->id() == id; });
        items_.erase(remaining.begin(), remaining.end());
        return old != items_.size();
    }
};
}
