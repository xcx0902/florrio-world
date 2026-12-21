#pragma once

#include "world/catalog_registry.hpp"

#include <cstddef>
#include <optional>
#include <stdexcept>

namespace florr::world {

enum class MobRole {
  mob,
  segment,
  npc,
  boss,
  object
};
enum class CatalogStatus {
  exported,
  name_only,
  empty,
  missing
};

namespace detail {
// Registry identities can have holes (e.g. Mob 57) and need not be sorted.
template <class Kind, std::size_t Size>
consteval std::size_t kind_extent(const std::array<ContentIdentity<Kind>, Size>& registry) {
  std::size_t extent = 0;
  for (const auto& entry : registry) {
    const auto index = static_cast<std::size_t>(entry.kind);
    if (index >= extent) extent = index + 1;
  }
  return extent;
}

template <class Kind, std::size_t Size>
[[nodiscard]] constexpr std::optional<Kind> from_client(
    const std::array<ContentIdentity<Kind>, Size>& registry, std::int64_t id) {
  for (const auto& entry : registry) {
    if (entry.client_id == id) {
      return entry.kind;
    }
  }
  return std::nullopt;
}

template <class Kind, std::size_t Size>
[[nodiscard]] constexpr std::optional<Kind> from_sid(
    const std::array<ContentIdentity<Kind>, Size>& registry, std::string_view sid) {
  for (const auto& entry : registry) {
    if (entry.sid == sid) {
      return entry.kind;
    }
  }
  return std::nullopt;
}

template <class Kind, std::size_t Size>
[[nodiscard]] constexpr const ContentIdentity<Kind>& identity(
    const std::array<ContentIdentity<Kind>, Size>& registry, Kind kind) {
  for (const auto& entry : registry) {
    if (entry.kind == kind) {
      return entry;
    }
  }
  throw std::invalid_argument("Unknown content enum value");
}
}  // namespace detail

// Only package, persistence and protocol boundaries use raw ids or sids.
[[nodiscard]] constexpr auto petal_from_client(std::int64_t id) {
  return detail::from_client(petal_registry, id);
}
[[nodiscard]] constexpr auto mob_from_client(std::int64_t id) {
  return detail::from_client(mob_registry, id);
}
[[nodiscard]] constexpr auto rarity_from_client(std::int64_t id) {
  return detail::from_client(rarity_registry, id);
}
[[nodiscard]] constexpr auto petal_from_sid(std::string_view sid) {
  return detail::from_sid(petal_registry, sid);
}
[[nodiscard]] constexpr auto mob_from_sid(std::string_view sid) {
  return detail::from_sid(mob_registry, sid);
}
[[nodiscard]] constexpr auto rarity_from_sid(std::string_view sid) {
  return detail::from_sid(rarity_registry, sid);
}
[[nodiscard]] constexpr std::string_view petal_sid(Petal kind) {
  return detail::identity(petal_registry, kind).sid;
}
[[nodiscard]] constexpr std::string_view mob_sid(Mob kind) {
  return detail::identity(mob_registry, kind).sid;
}
[[nodiscard]] constexpr std::uint32_t client_petal(Petal kind) {
  return kind == Petal::none ? 0 : detail::identity(petal_registry, kind).client_id;
}
[[nodiscard]] constexpr std::uint32_t client_mob(Mob kind) {
  return kind == Mob::none ? 0 : detail::identity(mob_registry, kind).client_id;
}
[[nodiscard]] constexpr std::uint32_t client_rarity(Rarity rarity) {
  return detail::identity(rarity_registry, rarity).client_id;
}

inline constexpr std::size_t rarity_count = rarity_registry.size();

// Sparse catalog rows are indexed by Rarity, never by an unvalidated integer.
template <class Row>
class RarityTable {
 public:
  [[nodiscard]] const std::optional<Row>& operator[](Rarity rarity) const {
    return rows_.at(client_rarity(rarity));
  }
  [[nodiscard]] std::optional<Row>& operator[](Rarity rarity) {
    return rows_.at(client_rarity(rarity));
  }

 private:
  std::array<std::optional<Row>, rarity_count> rows_{};
};

}  // namespace florr::world
