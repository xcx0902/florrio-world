#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace florr::core {

// Typed identifiers. A zero value means "unset" and is never allocated. The
// tags exist only to make accidental mixing a compile error.
template <class Tag>
class Id {
 public:
  using tag = Tag;

  constexpr Id() = default;
  explicit constexpr Id(std::uint64_t value) : value_(value) {}

  [[nodiscard]] constexpr std::uint64_t value() const noexcept { return value_; }
  [[nodiscard]] constexpr bool valid() const noexcept { return value_ != 0; }
  constexpr explicit operator bool() const noexcept { return valid(); }

  friend constexpr bool operator==(Id left, Id right) { return left.value_ == right.value_; }
  friend constexpr auto operator<=>(Id left, Id right) { return left.value_ <=> right.value_; }

 private:
  std::uint64_t value_{};
};

struct MapTag;
struct WorldInstanceTag;
struct AccountIdTag;
struct ConnectionIdTag;
struct LifeTag;

using MapId = Id<MapTag>;
using WorldInstanceId = Id<WorldInstanceTag>;
using AccountId = Id<AccountIdTag>;
using ConnectionId = Id<ConnectionIdTag>;
using LifeId = Id<LifeTag>;

inline constexpr std::size_t map_id_bytes = 64;
inline constexpr std::size_t checkpoint_id_bytes = 128;

// Internal entity identity. Ownership is the long-lived world instance, never a
// wave or match ordinal. slot 0 is reserved, and generation is the internal
// generation: it is not the wire handle's generation.
struct EntityId {
  WorldInstanceId world;
  std::uint32_t slot{};
  std::uint32_t generation{};

  [[nodiscard]] bool valid() const {
    return world.valid() && slot != 0 && generation != 0;
  }
  friend constexpr bool operator==(const EntityId&, const EntityId&) = default;
  friend constexpr auto operator<=>(const EntityId&, const EntityId&) = default;
};

// Client-visible handle: the low 15 bits carry the slot and the upper bits
// its per-projection generation. Zero terminates the entity list. The
// mapping from EntityId to WireHandle belongs to each projection and is not an
// identity: the same body may be renumbered after a rebuild.
class WireHandle {
 public:
  static constexpr std::uint32_t slot_bits = 15;
  static constexpr std::uint32_t slot_mask = (1U << slot_bits) - 1;
  static constexpr std::uint32_t max_generation = (std::uint32_t{1} << 17) - 1;

  constexpr WireHandle() = default;
  explicit constexpr WireHandle(std::uint32_t value) : value_(value) {}

  [[nodiscard]] static WireHandle from_parts(std::uint32_t slot, std::uint32_t generation) {
    if (slot == 0 || slot > slot_mask) {
      throw std::invalid_argument("Wire handle slot out of range");
    }
    if (generation == 0 || generation > max_generation) {
      throw std::invalid_argument("Wire handle generation out of range");
    }
    return WireHandle((generation << slot_bits) | slot);
  }

  [[nodiscard]] constexpr std::uint32_t value() const noexcept { return value_; }
  [[nodiscard]] constexpr std::uint32_t slot() const noexcept { return value_ & slot_mask; }
  [[nodiscard]] constexpr std::uint32_t generation() const noexcept {
    return value_ >> slot_bits;
  }
  [[nodiscard]] constexpr bool valid() const noexcept { return value_ != 0 && slot() != 0; }
  constexpr explicit operator bool() const noexcept { return valid(); }

  friend constexpr bool operator==(WireHandle left, WireHandle right) {
    return left.value_ == right.value_;
  }
  friend constexpr auto operator<=>(WireHandle left, WireHandle right) {
    return left.value_ <=> right.value_;
  }

 private:
  std::uint32_t value_{};
};

// Monotonic allocator for typed IDs. It never returns zero; exhaustion is an
// error instead of a wrap that could resurrect an old identity.
template <class Tag>
class IdSequence {
 public:
  explicit IdSequence(std::uint64_t next = 1) : next_(next == 0 ? 1 : next) {}

  [[nodiscard]] Id<Tag> next() {
    if (next_ == 0) {
      throw std::overflow_error("Typed ID sequence exhausted");
    }
    const auto value = next_;
    next_ = value == std::numeric_limits<std::uint64_t>::max() ? 0 : value + 1;
    return Id<Tag>(value);
  }
  // Record an identity restored from persistence without reissuing it. An
  // exhausted sequence stays exhausted.
  void observe(Id<Tag> used) {
    if (!used.valid()) {
      throw std::invalid_argument("Cannot observe an invalid ID");
    }
    if (next_ == 0) {
      throw std::overflow_error("Typed ID sequence exhausted");
    }
    if (used.value() >= next_) {
      next_ = used.value() == std::numeric_limits<std::uint64_t>::max() ? 0 : used.value() + 1;
    }
  }
  [[nodiscard]] std::uint64_t peek() const { return next_; }

 private:
  std::uint64_t next_;
};

}  // namespace florr::core
