#pragma once

#include "core/id.hpp"

#include <cstddef>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace florr::sim {

// Components of a single world's EntityStore. Only the directory moves on growth.
// A tick can spawn children while holding references to their parent, and must
// visit newly occupied higher slots in the same pass, in EntityId order.
template <typename T>
class EntityTable {
  using Entry = std::pair<const core::EntityId, T>;
  std::vector<std::unique_ptr<Entry>> slots_;

  template <typename Table>
  class Cursor {
   public:
    explicit Cursor(Table& table) : table_(table) { skip_empty(); }
    bool operator==(std::default_sentinel_t) const { return slot_ >= table_.slots_.size(); }
    auto& operator*() const { return table_.entry(slot_); }
    Cursor& operator++() {
      ++slot_;
      skip_empty();
      return *this;
    }

   private:
    void skip_empty() {
      while (slot_ < table_.slots_.size() && !table_.slots_[slot_]) ++slot_;
    }
    Table& table_;
    std::size_t slot_{};
  };

  Entry& entry(std::size_t slot) { return *slots_[slot]; }
  const Entry& entry(std::size_t slot) const { return *slots_[slot]; }

 public:
  auto begin() { return Cursor<EntityTable>(*this); }
  auto begin() const { return Cursor<const EntityTable>(*this); }
  std::default_sentinel_t end() const { return {}; }
  [[nodiscard]] std::size_t slot_count() const { return slots_.size(); }

  // Only for slot scans while insertion and retirement are paused.
  [[nodiscard]] Entry* find_slot(std::size_t slot) {
    return slot < slots_.size() ? slots_[slot].get() : nullptr;
  }

  [[nodiscard]] const T* find(core::EntityId id) const {
    if (id.slot >= slots_.size()) return nullptr;
    const auto& current = slots_[id.slot];
    return current && current->first == id ? &current->second : nullptr;
  }
  [[nodiscard]] T* find(core::EntityId id) {
    return const_cast<T*>(std::as_const(*this).find(id));
  }

  T& at(core::EntityId id) {
    if (auto* value = find(id)) return *value;
    throw std::out_of_range("Missing entity component");
  }

  // Only install IDs freshly issued by the store. Reusing a slot starts with
  // clean state even if the previous life is still awaiting orphan cleanup.
  T& operator[](core::EntityId id) {
    if (!id.valid()) throw std::invalid_argument("Invalid entity component ID");
    if (id.slot >= slots_.size()) slots_.resize(static_cast<std::size_t>(id.slot) + 1);
    auto& current = slots_[id.slot];
    if (!current || current->first != id) {
      current = std::make_unique<Entry>(std::piecewise_construct, std::tie(id), std::tuple<>{});
    }
    return current->second;
  }

  void erase(core::EntityId id) {
    if (find(id)) slots_[id.slot].reset();
  }
};

}  // namespace florr::sim
