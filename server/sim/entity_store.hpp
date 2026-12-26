#pragma once

#include "core/id.hpp"
#include "core/math.hpp"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <optional>
#include <vector>

namespace florr::sim {

// One simulated body. A body survives connection changes; LifeId names the life
// that currently owns it. Position is simulation space (binary64).
struct Body {
  core::EntityId id;
  core::LifeId life;
  core::Vec2 position;
  core::Vec2 facing{1, 0};
  bool alive{true};
};

// Slot/generation store adapted from florrio-wave server/sim/entity_pool.hpp
// (commit 2794e500). Differences: ownership is a WorldInstanceId instead of a
// match/wave ID, generation is 32-bit with retired-slot protection, and the
// active set is slot-ordered so every iteration is deterministic.
class EntityStore {
 public:
  explicit EntityStore(core::WorldInstanceId world);

  // Allocates a slot (slot 0 is reserved for "invalid") and returns the new
  // identity. The body's `id` and `life` fields are overwritten.
  [[nodiscard]] core::EntityId insert(core::LifeId life, core::Vec2 position);

  // Body addresses survive insertions during summons/projectile updates.
  // Erasing the body invalidates its address.
  [[nodiscard]] Body* find(core::EntityId id) {
    return const_cast<Body*>(static_cast<const EntityStore&>(*this).find(id));
  }
  [[nodiscard]] const Body* find(core::EntityId id) const {
    if (id.world != world_ || id.slot == 0 || id.slot >= slots_.size()) return nullptr;
    const auto& entry = slots_[id.slot];
    return entry.generation == id.generation && entry.body ? &*entry.body : nullptr;
  }
  [[nodiscard]] const Body* find_slot(std::size_t slot) const {
    if (slot == 0 || slot >= slots_.size()) return nullptr;
    const auto& body = slots_[slot].body;
    return body ? &*body : nullptr;
  }
  // Erases only when `id` names the live generation; an old generation is a
  // no-op and cannot delete its successor.
  bool erase(core::EntityId id, bool notify = true);
  void set_erase_handler(std::function<void(core::EntityId)> handler) {
    erase_handler_ = std::move(handler);
  }

  // Copies every body in slot order. Used by digests and replay comparisons.
  [[nodiscard]] std::vector<Body> snapshot() const;

  // Visits bodies in slot order. Visitors may inspect bodies but must not
  // insert or erase slots during the visit.
  template <typename Visitor>
  void for_each(Visitor&& visit) const {
    for (const auto& slot : slots_) {
      if (slot.body) {
        visit(*slot.body);
      }
    }
  }

  [[nodiscard]] std::size_t size() const { return size_; }

 private:
  struct Slot {
    std::uint32_t generation{1};
    std::optional<Body> body;
  };

  core::WorldInstanceId world_;
  std::deque<Slot> slots_;
  std::vector<std::uint32_t> free_;
  std::size_t size_{};
  std::function<void(core::EntityId)> erase_handler_;
};

}  // namespace florr::sim
