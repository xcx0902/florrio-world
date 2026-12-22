#pragma once

#include "world/catalog_types.hpp"

#include <array>
#include <cmath>

namespace florr::world {

// Common..Super ratios from docs/protocol/evidence/target-dummy-radii.json
// also fit newer recordings with an updated Common radius.
inline constexpr std::array<double, 8> recorded_radius_multipliers{1.0, 1.2, 1.5, 1.9,
                                                                   3.0, 5.0, 8.0, 13.0};

[[nodiscard]] inline double radius_for_rarity(double common_radius, Rarity rarity) {
  const auto tier = client_rarity(rarity);
  if (tier < recorded_radius_multipliers.size()) {
    return common_radius * recorded_radius_multipliers[tier];
  }
  // Eternal/Unique use the configured 18x size; the recording covers Common..Super.
  return common_radius * 18.0;
}

// Player Ant/Beetle recordings fit common radius * cbrt(wild multiplier).
// Crown's Mummy Beetles use the same player-summon size rule.
// Sandstorm preserves its Common 50..75 variation under the same rule.
// Crystal's allied Squares instead fit 30 * sqrt(wild multiplier).
[[nodiscard]] inline double summoned_mob_radius_scale(Mob kind, Rarity rarity) {
  if (kind == Mob::square) return 1.0 / std::sqrt(radius_for_rarity(1.0, rarity));
  if (kind != Mob::ant_soldier && kind != Mob::termite_soldier && kind != Mob::beetle &&
      kind != Mob::beetle_mummy && kind != Mob::sandstorm) {
    return 1.0;
  }
  const double multiplier = radius_for_rarity(1.0, rarity);
  // Rounding the factor to f32 also reproduces Epic Ant/Beetle wire radii.
  const double summoned_multiplier = static_cast<float>(std::cbrt(multiplier));
  return summoned_multiplier / multiplier;
}

}  // namespace florr::world
