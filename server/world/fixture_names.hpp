#pragma once

#include <array>
#include <optional>
#include <string_view>

namespace florr::world::fixtures {

enum class Kind {
  default_fixture,
  empty,
  target,
  orbit,
  death,
  drop,
  wall,
  flower_mobs,
  recorded_native,
  recorded_dandelion,
  recorded_dandelion_death,
  recorded_ocean_jungle,
  recorded_leech,
  termite_mound,
  recorded_sewers_battery,
  recorded_poison_contact,
  recorded_worm,
  disabled_petals,
  target_dummy,
  bandage_undead,
  disabled_bandage,
  pyramid_map,
  pyramid_shift,
  pyramid_bulb,
  pyramid_light,
};

struct Entry {
  Kind kind;
  std::string_view name;
};

inline constexpr std::array entries{
    Entry{Kind::default_fixture, "default"},
    Entry{Kind::empty, "empty"},
    Entry{Kind::target, "target"},
    Entry{Kind::orbit, "orbit"},
    Entry{Kind::death, "death"},
    Entry{Kind::drop, "drop"},
    Entry{Kind::wall, "wall"},
    Entry{Kind::flower_mobs, "flower-mobs"},
    Entry{Kind::recorded_native, "recorded-native"},
    Entry{Kind::recorded_dandelion, "recorded-dandelion"},
    Entry{Kind::recorded_dandelion_death, "recorded-dandelion-death"},
    Entry{Kind::recorded_ocean_jungle, "recorded-ocean-jungle"},
    Entry{Kind::recorded_leech, "recorded-leech"},
    Entry{Kind::termite_mound, "termite-mound"},
    Entry{Kind::recorded_sewers_battery, "recorded-sewers-battery"},
    Entry{Kind::recorded_poison_contact, "recorded-poison-contact"},
    Entry{Kind::recorded_worm, "recorded-worm"},
    Entry{Kind::disabled_petals, "disabled-petals"},
    Entry{Kind::target_dummy, "target-dummy"},
    Entry{Kind::bandage_undead, "bandage-undead"},
    Entry{Kind::disabled_bandage, "disabled-bandage"},
    Entry{Kind::pyramid_map, "pyramid-map"},
    Entry{Kind::pyramid_shift, "pyramid-shift"},
    Entry{Kind::pyramid_bulb, "pyramid-bulb"},
    Entry{Kind::pyramid_light, "pyramid-light"},
};

[[nodiscard]] constexpr std::optional<Kind> parse(std::string_view value) {
  for (const auto& entry : entries) {
    if (entry.name == value) return entry.kind;
  }
  return std::nullopt;
}

[[nodiscard]] constexpr std::string_view name(Kind kind) {
  for (const auto& entry : entries) {
    if (entry.kind == kind) return entry.name;
  }
  return {};
}

}  // namespace florr::world::fixtures
