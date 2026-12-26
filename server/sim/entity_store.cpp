#include "sim/entity_store.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

namespace florr::sim {
namespace {
constexpr std::uint32_t reserved_slot = 0;
constexpr std::uint32_t maximum_generation = std::numeric_limits<std::uint32_t>::max();
}  // namespace

EntityStore::EntityStore(core::WorldInstanceId world) : world_(world) {
  if (!world.valid()) {
    throw std::invalid_argument("EntityStore requires a valid world instance");
  }
  slots_.emplace_back();  // slot 0 is never allocated.
}

core::EntityId EntityStore::insert(core::LifeId life, core::Vec2 position) {
  if (!life.valid()) {
    throw std::invalid_argument("EntityStore requires a valid life");
  }
  if (!position.finite()) {
    throw std::invalid_argument("EntityStore position must be finite");
  }
  std::uint32_t slot = reserved_slot;
  if (!free_.empty()) {
    slot = free_.back();
    free_.pop_back();
  } else {
    if (slots_.size() >= std::numeric_limits<std::uint32_t>::max()) {
      throw std::length_error("EntityStore slot space exhausted");
    }
    slot = static_cast<std::uint32_t>(slots_.size());
    slots_.emplace_back();
  }
  auto& entry = slots_[slot];
  entry.body = Body{core::EntityId{world_, slot, entry.generation}, life, position, {1, 0}, true};
  ++size_;
  return entry.body->id;
}

bool EntityStore::erase(core::EntityId id, bool notify) {
  if (id.world != world_ || id.slot == reserved_slot || id.slot >= slots_.size()) {
    return false;
  }
  auto& entry = slots_[id.slot];
  if (entry.generation != id.generation || !entry.body) {
    return false;
  }
  entry.body.reset();
  --size_;
  if (entry.generation != maximum_generation) {
    ++entry.generation;
    free_.push_back(id.slot);
  }
  // A wrapped generation could alias a stale identity, so the slot retires
  // instead of being reused. Observers still need its last live identity.
  if (notify && erase_handler_) erase_handler_(id);
  return true;
}

std::vector<Body> EntityStore::snapshot() const {
  std::vector<Body> bodies;
  bodies.reserve(size_);
  for_each([&](const Body& body) { bodies.push_back(body); });
  return bodies;
}

}  // namespace florr::sim
