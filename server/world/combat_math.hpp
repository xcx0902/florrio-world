#pragma once

#include "core/math.hpp"
#include "world/catalog_types.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace florr::world {

// Shared simulation constants and geometry helpers. They are part of the
// deterministic contract: changing one changes replay digests.
inline constexpr double player_radius = 25;
inline constexpr double mob_radius = 30;
inline constexpr double tau = 6.28318530717958647692;
inline constexpr double velocity_epsilon = 2.220446049250313e-16;
inline constexpr std::size_t maximum_event_log = 2048;
inline constexpr std::size_t maximum_drops = 102400;
inline constexpr std::size_t maximum_entities = 819200;
inline constexpr std::size_t maximum_ecology_mobs = 409600;
inline constexpr double mob_respawn_seconds = 4;
inline constexpr double mob_drop_lifetime = 90;

// Swept circle predicate, independently of broad-phase indexing. Relative
// movement also catches a pursuing mob crossing a stationary petal/body.
inline double segment_fraction(core::Vec2 from, core::Vec2 to, core::Vec2 point) {
  const auto delta = to - from;
  const auto length = delta.squared_length();
  return length > 0 ? std::clamp((point - from).dot(delta) / length, 0.0, 1.0) : 0;
}
inline bool swept_overlap(core::Vec2 from, core::Vec2 to, core::Vec2 target_from,
                          core::Vec2 target_to, double radius) {
  const auto relative_from = from - target_from;
  const auto relative_to = to - target_to;
  const auto fraction = segment_fraction(relative_from, relative_to, {});
  return (relative_from + (relative_to - relative_from) * fraction).squared_length() <
         radius * radius;
}

// Sparse catalog rows use a rarity-based minimum and the nearest lower reward.
inline std::uint32_t mob_experience(const MobDefinition& mob, Rarity rarity) {
  if (mob.role != MobRole::mob && mob.role != MobRole::boss) return 0;
  const auto to_experience = [](double value) {
    return static_cast<std::uint32_t>(std::clamp(
        value, 0.0, static_cast<double>(std::numeric_limits<std::uint32_t>::max())));
  };
  const auto& row = mob.rarities[rarity];
  if (row && row->exp) return to_experience(*row->exp);
  const auto minimum = std::uint32_t{1} << client_rarity(rarity);
  for (auto index = client_rarity(rarity); index > 0; --index) {
    const auto& lower = mob.rarities[*rarity_from_client(index - 1)];
    if (lower && lower->exp) return std::max(minimum, to_experience(*lower->exp));
  }
  return minimum;
}

// Wiki "Move" classes mapped onto the shared base speed. The exact original
// server speeds are not recovered; these are LOCAL-CHOICE multipliers.
inline double speed_class_multiplier(MobSpeedClass value) {
  switch (value) {
    case MobSpeedClass::very_slow:
      return 0.25;
    case MobSpeedClass::slow:
      return 0.5;
    case MobSpeedClass::moderate:
      return 1.0;
    case MobSpeedClass::moderately_fast:
      return 1.3;
    case MobSpeedClass::fast:
      return 1.6;
    case MobSpeedClass::very_fast:
      return 2.0;
    case MobSpeedClass::extreme:
      return 2.6;
  }
  return 1.0;
}

}  // namespace florr::world
