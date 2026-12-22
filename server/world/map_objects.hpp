#pragma once

#include "world/rarity_radius.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string_view>

namespace florr::world {

// Special map entities have independent simulation rules. Target Dummy is
// outside the Mob registry; the NPC render identities also exist in that registry.
// Frozen client export: Target Dummy is render kind 57, sid "dummy". Health,
// damage, armor, regeneration and immovability follow local English wiki
// Target_Dummy.md. Jungle-2 and Glass record Legendary 79.5, updating the
// earlier Target-Dummy base from 25 to 26.5 at the same rarity scaling.
enum class MapObjectKind : std::uint8_t {
  none,
  target_dummy,
  trader,
  oracle,
  titan,
  assembler,
  crystal
};
struct MapObjectDefinition {
  MapObjectKind kind;
  std::uint32_t client_id;
  std::string_view sid;
  std::string_view name;
  double radius;
  double health;
  double damage;
};
inline constexpr double titan_size_multiplier = 15;
inline constexpr std::array map_object_registry{
    MapObjectDefinition{MapObjectKind::target_dummy, 57, "dummy", "Target Dummy", 26.5,
                        10'000'000'000, 10},
    MapObjectDefinition{MapObjectKind::trader, 62, "trader", "Trader", 30, 1, 0},
    MapObjectDefinition{MapObjectKind::oracle, 64, "oracle", "Oracle", 70, 1, 0},
    MapObjectDefinition{MapObjectKind::titan, 66, "titan", "Titan", 30 * titan_size_multiplier, 1, 0},
    MapObjectDefinition{MapObjectKind::assembler, 75, "assembler", "Assembler", 40, 1, 0},
    MapObjectDefinition{MapObjectKind::crystal, 84, "crystal", "Crystal", 40, 1, 0}};
[[nodiscard]] constexpr bool is_npc(MapObjectKind kind) {
  return kind != MapObjectKind::none && kind != MapObjectKind::target_dummy;
}
inline constexpr std::array<double, 10> target_dummy_armor{1,   2,   7,   22,  65,
                                                           194, 583, 583, 583, 583};
[[nodiscard]] constexpr std::optional<MapObjectKind> map_object_from_sid(std::string_view sid) {
  for (const auto& entry : map_object_registry) {
    if (entry.sid == sid) {
      return entry.kind;
    }
  }
  return std::nullopt;
}
[[nodiscard]] constexpr const MapObjectDefinition& map_object_definition(MapObjectKind kind) {
  for (const auto& entry : map_object_registry) {
    if (entry.kind == kind) {
      return entry;
    }
  }
  throw std::invalid_argument("Unknown map-only object");
}
[[nodiscard]] constexpr std::uint32_t client_map_object(MapObjectKind kind) {
  return kind == MapObjectKind::none ? 0 : map_object_definition(kind).client_id;
}

[[nodiscard]] inline double map_object_radius_for_rarity(MapObjectKind kind, Rarity rarity) {
  const double common_radius = map_object_definition(kind).radius;
  const auto tier = client_rarity(rarity);
  if (kind == MapObjectKind::trader || kind == MapObjectKind::oracle ||
      kind == MapObjectKind::titan) return common_radius;
  return tier < recorded_radius_multipliers.size()
             ? common_radius * recorded_radius_multipliers[tier]
             : common_radius;
}

}  // namespace florr::world
