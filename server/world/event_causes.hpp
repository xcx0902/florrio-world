#pragma once

#include <cstdint>

namespace florr::world {

enum class DamageCause : std::uint8_t {
  unspecified,
  blood_stinger_spawn,
  body_contact,
  cogwheel_contact,
  digger_decay,
  electric_web,
  explode,
  fang_heal,
  laser,
  laser_beam,
  lifesteal,
  lightning,
  mob_contact,
  mob_pollen,
  petal_contact,
  petal_heal,
  petal_heal_aura,
  poison,
  poison_aura,
  pollen_poison,
  privet,
  projectile_contact,
  radiation,
  radiation_aura,
  salt_reflect,
  sponge_destroyed,
  sponge_repayment,
  starfish_regeneration,
  swallowed,
  titan_contact,
};

enum class PetalBreakCause : std::uint8_t {
  battery_charges,
  contact_damage,
  dark_mark,
  health_depleted,
  lightning_contact,
  nazar_charges,
  orb,
  petal_burrow,
  petal_heal,
  petal_launch,
  petal_propel,
  petal_summon,
  powder_flower_damaged,
  powder_mob_rarity,
  sacrifice,
  shell_shield,
  web_landed,
  web_unequipped,
  yggdrasil_rescue,
};

enum class ManaUse : std::uint8_t { petal_spawn, magic_eye, sandstorm_spawn, magic_cotton };

}  // namespace florr::world
