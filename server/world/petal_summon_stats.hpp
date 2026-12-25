#pragma once

#include "world/catalog_registry.hpp"

namespace florr::world {

inline constexpr double summoned_petal_stat_multiplier = 1.3;

[[nodiscard]] inline constexpr double summoned_petal_stat_scale(Petal source) {
  switch (source) {
    case Petal::stick:
    case Petal::magic_stick:
    case Petal::beetle_egg:
    case Petal::ant_egg:
      return summoned_petal_stat_multiplier;
    default:
      return 1.0;
  }
}

}  // namespace florr::world
