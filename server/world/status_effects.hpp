#pragma once

#include "core/id.hpp"
#include "world/catalog_types.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

namespace florr::world {

enum class DamageKind : std::uint8_t {
  physical,
  poison,
  lightning,
  radiation,
  true_damage,
};

struct PoisonEffect {
  double dps{};
  double until{};
  core::EntityId source;
  core::LifeId life;
  core::AccountId owner;
  Mob mob{Mob::none};

  // A flower's poison does not stack with itself. Wild poison stacks across
  // species, but repeated Spiders of one species share their strongest effect.
  [[nodiscard]] auto group() const {
    return std::tuple{owner.valid() ? life : core::LifeId{},
                      owner.valid() ? Mob::none : mob,
                      !owner.valid() && mob == Mob::none ? source : core::EntityId{}};
  }
};

// Per-body status record. Durations are absolute simulation times; a zero
// `until` means the status is inactive. Values are kept separately so the
// display and the authority can diverge later without changing the wire.
struct StatusEffects {
  double poison_dps{};
  double poison_until{};
  double poison_duration{};
  core::EntityId poison_source;
  core::LifeId poison_life;  // source life for kill attribution
  std::vector<PoisonEffect> poison_effects;

  void refresh_poison(double now) {
    std::erase_if(poison_effects, [now](const auto& effect) { return effect.until <= now; });
    poison_dps = 0;
    poison_until = 0;
    poison_source = {};
    poison_life = {};
    if (poison_effects.empty()) {
      poison_duration = 0;
      return;
    }
    std::map<decltype(PoisonEffect{}.group()), const PoisonEffect*> groups;
    for (const auto& effect : poison_effects) {
      auto& best = groups[effect.group()];
      if (!best || effect.dps > best->dps) best = &effect;
      poison_until = std::max(poison_until, effect.until);
    }
    double largest = 0;
    for (const auto& [key, effect] : groups) {
      (void)key;
      poison_dps += effect->dps;
      if (effect->dps > largest) {
        largest = effect->dps;
        poison_source = effect->source;
        poison_life = effect->life;
      }
    }
  }

  double slow_factor{1};
  double slow_until{};
  double slow_duration{};
  Rarity slow_rarity{Rarity::common};
  bool slow_electric{};
  // Ground Web/Electric Web share one strongest-contact channel. Other
  // slowing petals retain their own duration and multiply with this channel.
  double web_slow_factor{1};
  Rarity web_slow_rarity{Rarity::common};
  bool web_slow_electric{};

  double armor_debuff{};
  double armor_debuff_until{};
  double armor_debuff_duration{};
  struct ArmorDebuff {
    double amount{};  // positive reduction; effective armor may become negative
    double until{};
    bool stacks{};
  };
  std::vector<ArmorDebuff> armor_debuffs;

  void refresh_armor_debuffs(double now) {
    std::erase_if(armor_debuffs, [now](const auto& effect) { return effect.until <= now; });
    double strongest = 0;
    armor_debuff = 0;
    armor_debuff_until = 0;
    if (armor_debuffs.empty()) {
      armor_debuff_duration = 0;
      return;
    }
    for (const auto& effect : armor_debuffs) {
      if (effect.stacks) armor_debuff += effect.amount;
      else strongest = std::max(strongest, effect.amount);
      armor_debuff_until = std::max(armor_debuff_until, effect.until);
    }
    armor_debuff += strongest;
  }

  double heal_reduction{};
  double heal_reduction_until{};
  double heal_reduction_duration{};
  std::vector<std::pair<double, double>> healing_debuffs;  // fraction, expiration

  void refresh_healing_debuffs(double now) {
    std::erase_if(healing_debuffs, [now](const auto& effect) { return effect.second <= now; });
    heal_reduction = 0;
    heal_reduction_until = 0;
    if (healing_debuffs.empty()) {
      heal_reduction_duration = 0;
      return;
    }
    for (const auto& [fraction, until] : healing_debuffs) {
      heal_reduction += fraction;
      heal_reduction_until = std::max(heal_reduction_until, until);
    }
    heal_reduction = std::clamp(heal_reduction, 0.0, 1.0);
  }

  double undead_until{};
  double undead_duration{};
  double undead_unrevivable{};
  std::optional<std::size_t> undead_slot;
  double invulnerable_until{};
  double second_chance_until{};
  double shock_until{};
  double burrow_until{};
  double burrow_duration{};
  double corrupted_until{};
  double corrupted_duration{};
  double uranium_radiation_until{};
  double barrel_radiation_until{};
  double monstera_heal_until{};

  double shield{};
  double shield_max{};

  void expire(double now) {
    if (!poison_effects.empty()) refresh_poison(now);
    if (poison_until <= now) {
      poison_dps = 0;
      poison_until = 0;
      poison_duration = 0;
      poison_source = {};
      poison_life = {};
    }
    if (slow_until <= now) {
      slow_factor = 1;
      slow_until = 0;
      slow_duration = 0;
      slow_electric = false;
    }
    if (!armor_debuffs.empty()) refresh_armor_debuffs(now);
    if (armor_debuff_until <= now) {
      armor_debuff = 0;
      armor_debuff_until = 0;
      armor_debuff_duration = 0;
    }
    if (!healing_debuffs.empty()) refresh_healing_debuffs(now);
    if (heal_reduction_until <= now) {
      heal_reduction = 0;
      heal_reduction_until = 0;
      heal_reduction_duration = 0;
    }
    if (undead_until <= now) {
      undead_until = 0;
    }
    if (shock_until <= now) {
      shock_until = 0;
    }
    if (burrow_until <= now) {
      burrow_until = 0;
      burrow_duration = 0;
    }
    if (corrupted_until <= now) {
      corrupted_until = 0;
      corrupted_duration = 0;
    }
    if (uranium_radiation_until <= now) uranium_radiation_until = 0;
    if (barrel_radiation_until <= now) barrel_radiation_until = 0;
    if (monstera_heal_until <= now) monstera_heal_until = 0;
  }

  [[nodiscard]] double movement_scale(double now) const {
    return (slow_until > now ? slow_factor : 1) * web_slow_factor;
  }
  [[nodiscard]] bool poisoned(double now) const { return poison_until > now; }
  [[nodiscard]] bool undead(double now) const { return undead_until > now; }
  [[nodiscard]] bool shocked(double now) const { return shock_until > now; }
};

// Derived flower attributes from equipped petals. Computed每 tick from the
// loadout so equipping or losing a petal takes effect immediately.
struct PlayerStats {
  double speed_multiplier{1};
  double size_delta{};
  double vision_delta{};
  double pickup_multiplier{1};
  double pickup_bonus{};
  double luck{};
  double heal_multiplier{1};
  double aggro_multiplier{1};
  double body_damage{};
  double damage_multiplier{1};
  double reload_multiplier{1};
  double armor{};
  double shield_conversion{};
  double poison_resistance{};
  double poison_negation_per_second{};
  double extra_drop_chance{};
  double mana{};
  double max_mana{};
  double mana_regen{};
  double shield{};
  double evasion{};
  double max_health_bonus{};
  double orbit_speed_multiplier{1};
  double collision_resistance{};
  double petal_attraction{};
  double attack_range_bonus{};
};

}  // namespace florr::world
