#pragma once

#include "core/json.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>

namespace florr::core {

// Per-spawn-area override keyed by stable map spawn area id (e.g. "ant_hell/4/72").
struct SpawnZoneOverride {
  std::optional<double> density_scale;            // 0.0..50.0 (0 disables spawning)
  std::optional<std::uint32_t> capacity_override; // 0..2000 (exact mob cap)
  std::optional<double> extra_spawn_delay;        // 0.0..3600.0 seconds
  std::optional<double> difficulty_offset;        // -100.0..100.0
  // Optional per-mob spawn weight overrides keyed by mob source_sid (0 disables that mob, >0 sets weight).
  std::map<std::string, double> mob_weights;

  [[nodiscard]] bool operator==(const SpawnZoneOverride&) const = default;
  [[nodiscard]] bool empty() const {
    return !density_scale && !capacity_override && !extra_spawn_delay && !difficulty_offset &&
           mob_weights.empty();
  }
  [[nodiscard]] bool valid() const {
    const auto finite_in = [](double value, double low, double high) {
      return std::isfinite(value) && value >= low && value <= high;
    };
    if (density_scale && !finite_in(*density_scale, 0.0, 50.0)) return false;
    if (capacity_override && *capacity_override > 2000) return false;
    if (extra_spawn_delay && !finite_in(*extra_spawn_delay, 0.0, 3600.0)) return false;
    if (difficulty_offset && !finite_in(*difficulty_offset, -100.0, 100.0)) return false;
    if (mob_weights.size() > 64) return false;
    for (const auto& [sid, weight] : mob_weights) {
      if (sid.empty() || sid.size() > 64 || !finite_in(weight, 0.0, 100000.0)) return false;
    }
    return true;
  }
};

// Live-tunable gameplay & physics parameters editable at runtime from the
// Admin Console and persisted in world_settings.gameplay_tuning (JSON).
struct GameplayTuning {
  // Pharaoh Crown summoned Mummy Beetle rarity (client rarity id: 0=Common..9=Unique, 6=Ultra).
  std::uint32_t crown_summon_rarity{6};
  // Coefficient of restitution for collisions involving a player flower (0 = inelastic, 1 = elastic).
  double player_restitution{0.2};
  // Base outward knockback velocity (units/s) on player-vs-mob contact without Rubber.
  double player_base_kick{60.0};
  // Base outward knockback velocity (units/s) on non-PvP player-vs-player contact.
  double player_player_kick{0.0};
  // Multiplier applied to petal orbit spring acceleration.
  double petal_attraction_scale{1.0};
  // Upper clamp on distance^2/900 in the petal orbit spring (prevents far trailing when running).
  double petal_max_attraction_factor{7.5};
  // Effective mass (density) multipliers relative to radius^2.
  double petal_mass_multiplier{3.0};
  double moon_mass_multiplier{16.0};
  double heavy_mass_multiplier{12.0};
  double mob_mass_multiplier{1.5};
  // Portal-style charge duration (seconds) required to enter a Termite Mound.
  double mound_charge_seconds{1.0};
  // Multiplier applied to non-Eternal mob loot recipient caps.
  double loot_recipient_scale{1.0};
  // Multiplier applied to mob loot minimum damage thresholds (1.0 = current tuned default).
  double loot_damage_threshold_scale{1.0};
  // Whether equipping Unique Corruption (or enabled PvP Corruption) locks its slot while alive.
  bool unique_corruption_locks_slot{true};
  // Whether equipping enabled PvP Corruption or entering a corruption aura immediately cancels Bandage Undead.
  bool unique_corruption_cancels_bandage{true};
  // Per-rarity Corruption PvP enablement outside Hel/Rift (Ultra/Super = direct PvP vs Lv>=min_level;
  // Eternal/Unique = aura + PvP). Defaults preserve historical Unique-only behavior.
  bool ultra_corruption_pvp_enabled{false};
  bool super_corruption_pvp_enabled{false};
  bool eternal_corruption_pvp_enabled{false};
  bool unique_corruption_pvp_enabled{true};
  // Minimum victim level for Ultra/Super direct Corruption PvP outside Hel (vanilla = 20).
  std::uint32_t corruption_pvp_min_level{20};
  // Corruption aura radius for Eternal/Unique Corruption (units).
  double corruption_aura_radius{1200.0};
  // Relic damage-sharing aura radius (units).
  double relic_aura_radius{2000.0};
  // Global size (radius) multiplier for player-summoned mobs (1.0 = vanilla scaling).
  double summon_size_multiplier{1.0};
  // Extra size multiplier for Pharaoh Crown's Mummy Beetles (1.5 = current default).
  double crown_summon_size_multiplier{1.5};
  // Per-tier crafting success probabilities for Common->Unusual (0) through Super->Eternal (7).
  std::array<double, 8> craft_chances{0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001};
  // Custom shop rarity base prices for Common(0) through Unique(9).
  std::array<std::uint32_t, 10> shop_rarity_base_prices{
      1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000};
  // Custom per-petal shop price multipliers (client petal id 1..118 -> f32 multiplier;
  // 0 disables petal in shop, >0 enables and prices all existing rarities).
  std::map<std::uint32_t, double> shop_petal_multipliers;
  // Optional per-(petal, rarity) exact Star price overrides for Common(0)..Unique(9).
  // nullopt inherits rarityBase * multiplier; 0 explicitly disables that rarity tier;
  // >=1 sets the exact base Star price for that (petal, rarity) pair.
  std::map<std::uint32_t, std::array<std::optional<std::uint32_t>, 10>> shop_petal_rarity_prices;
  // Whether non-natively-shoppable petals with custom prices also enter random shop rotations.
  bool custom_priced_petals_in_random_shop{false};
  // Natural spawn anti-face-spawn exclusion radius (units) around living players.
  double spawn_exclusion_radius{500.0};
  // Allow players using Soul Splitter to form, join, merge, auto-join, and remain in squads.
  bool allow_split_squads{true};
  // Count a split player's multiple bodies (2 or 3 parts) as a single squad slot.
  bool split_single_squad_slot{true};
  // Anti-alt controls:
  // Minimum player level required to claim daily login Stars (0 = no minimum).
  std::uint32_t daily_stars_min_level{0};
  // Maximum distinct accounts per IP per UTC+8 day allowed to claim daily login Stars (0 = unlimited).
  std::uint32_t daily_stars_max_per_ip{0};
  // Maximum concurrent non-admin playing accounts per IP (0 = unlimited).
  std::uint32_t max_playing_per_ip{0};
  // Per-zone spawn overrides keyed by stable spawn area id (e.g. "ant_hell/4/72").
  std::map<std::string, SpawnZoneOverride> spawn_zone_overrides;

  [[nodiscard]] bool operator==(const GameplayTuning&) const = default;

  // Historical calibration matching older recording replay fixtures.
  [[nodiscard]] static GameplayTuning recorded_vanilla() {
    GameplayTuning tuning;
    tuning.crown_summon_rarity = 5;  // Mythic
    tuning.player_restitution = 1.0;
    tuning.player_base_kick = 200.0;
    tuning.player_player_kick = 200.0;
    tuning.petal_attraction_scale = 1.0;
    tuning.petal_max_attraction_factor = 5.0;
    tuning.petal_mass_multiplier = 1.0;
    tuning.moon_mass_multiplier = 1.0;
    tuning.heavy_mass_multiplier = 1.0;
    tuning.mob_mass_multiplier = 1.0;
    tuning.mound_charge_seconds = 1.0;
    tuning.loot_recipient_scale = 1.0;
    tuning.loot_damage_threshold_scale = 1.0;
    tuning.unique_corruption_locks_slot = true;
    tuning.unique_corruption_cancels_bandage = true;
    tuning.ultra_corruption_pvp_enabled = false;
    tuning.super_corruption_pvp_enabled = false;
    tuning.eternal_corruption_pvp_enabled = false;
    tuning.unique_corruption_pvp_enabled = true;
    tuning.corruption_pvp_min_level = 20;
    tuning.corruption_aura_radius = 1200.0;
    tuning.relic_aura_radius = 2000.0;
    tuning.summon_size_multiplier = 1.0;
    tuning.crown_summon_size_multiplier = 1.5;
    tuning.craft_chances = {0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001};
    tuning.shop_rarity_base_prices = {1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000};
    tuning.shop_petal_multipliers.clear();
    tuning.shop_petal_rarity_prices.clear();
    tuning.custom_priced_petals_in_random_shop = false;
    tuning.spawn_exclusion_radius = 500.0;
    tuning.allow_split_squads = false;
    tuning.split_single_squad_slot = true;
    return tuning;
  }

  [[nodiscard]] bool valid() const {
    const auto finite_in = [](double value, double low, double high) {
      return std::isfinite(value) && value >= low && value <= high;
    };
    if (spawn_zone_overrides.size() > 512) return false;
    for (const auto& [id, zone] : spawn_zone_overrides) {
      if (id.empty() || id.size() > 128 || zone.empty() || !zone.valid()) return false;
    }
    for (const double chance : craft_chances) {
      if (!finite_in(chance, 0.0, 1.0)) return false;
    }
    for (const std::uint32_t base_price : shop_rarity_base_prices) {
      if (base_price < 1 || base_price > 1000000000u) return false;
    }
    if (shop_petal_multipliers.size() > 128) return false;
    for (const auto& [type, mult] : shop_petal_multipliers) {
      if (type < 1 || type > 118 || !finite_in(mult, 0.0, 100000.0)) return false;
    }
    if (shop_petal_rarity_prices.size() > 128) return false;
    for (const auto& [type, arr] : shop_petal_rarity_prices) {
      if (type < 1 || type > 118) return false;
      bool any = false;
      for (const auto& p : arr) {
        if (p.has_value()) any = true;
      }
      if (!any) return false;
    }
    return crown_summon_rarity <= 9 &&
           corruption_pvp_min_level >= 1 && corruption_pvp_min_level <= 320 &&
           daily_stars_min_level <= 320 &&
           daily_stars_max_per_ip <= 100 &&
           max_playing_per_ip <= 100 &&
           finite_in(corruption_aura_radius, 100.0, 5000.0) &&
           finite_in(relic_aura_radius, 100.0, 5000.0) &&
           finite_in(summon_size_multiplier, 0.1, 5.0) &&
           finite_in(crown_summon_size_multiplier, 0.1, 5.0) &&
           finite_in(player_restitution, 0.0, 1.5) &&
           finite_in(player_base_kick, 0.0, 1000.0) &&
           finite_in(player_player_kick, 0.0, 1000.0) &&
           finite_in(petal_attraction_scale, 0.2, 10.0) &&
           finite_in(petal_max_attraction_factor, 1.0, 200.0) &&
           finite_in(petal_mass_multiplier, 0.1, 50.0) &&
           finite_in(moon_mass_multiplier, 0.5, 200.0) &&
           finite_in(heavy_mass_multiplier, 0.5, 200.0) &&
           finite_in(mob_mass_multiplier, 0.1, 50.0) &&
           finite_in(mound_charge_seconds, 0.0, 10.0) &&
           finite_in(loot_recipient_scale, 0.25, 20.0) &&
           finite_in(loot_damage_threshold_scale, 0.0, 10.0) &&
           finite_in(spawn_exclusion_radius, 0.0, 3000.0);
  }

  [[nodiscard]] static std::string zone_override_json(const SpawnZoneOverride& zone) {
    const auto num = [](double value) {
      std::ostringstream out;
      out << std::setprecision(12) << value;
      return out.str();
    };
    std::string out = "{";
    auto add_sep = [&] {
      if (out.size() > 1) out += ',';
    };
    if (zone.density_scale) {
      add_sep();
      out += "\"densityScale\":" + num(*zone.density_scale);
    }
    if (zone.capacity_override) {
      add_sep();
      out += "\"capacityOverride\":" + std::to_string(*zone.capacity_override);
    }
    if (zone.extra_spawn_delay) {
      add_sep();
      out += "\"extraSpawnDelay\":" + num(*zone.extra_spawn_delay);
    }
    if (zone.difficulty_offset) {
      add_sep();
      out += "\"difficultyOffset\":" + num(*zone.difficulty_offset);
    }
    if (!zone.mob_weights.empty()) {
      add_sep();
      out += "\"mobWeights\":{";
      bool first = true;
      for (const auto& [sid, weight] : zone.mob_weights) {
        if (!first) out += ',';
        first = false;
        out += quote_json(sid) + ":" + num(weight);
      }
      out += "}";
    }
    return out + "}";
  }

  [[nodiscard]] static std::optional<SpawnZoneOverride> parse_zone_override(const JsonValue& obj) {
    if (!obj.is_object()) return std::nullopt;
    SpawnZoneOverride zone;
    try {
      if (const auto* v = obj.find("densityScale"); v && !v->is_null()) {
        zone.density_scale = v->as_number();
      }
      if (const auto* v = obj.find("capacityOverride"); v && !v->is_null()) {
        const auto raw = v->as_integer();
        if (raw < 0 || raw > 2000) return std::nullopt;
        zone.capacity_override = static_cast<std::uint32_t>(raw);
      }
      if (const auto* v = obj.find("extraSpawnDelay"); v && !v->is_null()) {
        zone.extra_spawn_delay = v->as_number();
      }
      if (const auto* v = obj.find("difficultyOffset"); v && !v->is_null()) {
        zone.difficulty_offset = v->as_number();
      }
      if (const auto* v = obj.find("mobWeights"); v && !v->is_null()) {
        if (!v->is_object()) return std::nullopt;
        for (const auto& [sid, raw_w] : v->members()) {
          if (raw_w.is_null()) continue;
          if (sid.empty() || sid.size() > 64) return std::nullopt;
          const double w = raw_w.as_number();
          if (!std::isfinite(w) || w < 0.0 || w > 100000.0) return std::nullopt;
          zone.mob_weights[sid] = w;
        }
      }
    } catch (const std::exception&) {
      return std::nullopt;
    }
    return zone.valid() ? std::optional<SpawnZoneOverride>{zone} : std::nullopt;
  }

  [[nodiscard]] std::string to_json() const {
    const auto num = [](double value) {
      std::ostringstream out;
      out << std::setprecision(12) << value;
      return out.str();
    };
    std::string zones = "{";
    for (const auto& [id, zone] : spawn_zone_overrides) {
      if (zone.empty()) continue;
      if (zones.size() > 1) zones += ',';
      zones += quote_json(id) + ":" + zone_override_json(zone);
    }
    zones += "}";
    std::string craft_json = "[";
    for (std::size_t i = 0; i < craft_chances.size(); ++i) {
      if (i) craft_json += ',';
      craft_json += num(craft_chances[i]);
    }
    craft_json += "]";
    std::string shop_base_json = "[";
    for (std::size_t i = 0; i < shop_rarity_base_prices.size(); ++i) {
      if (i) shop_base_json += ',';
      shop_base_json += std::to_string(shop_rarity_base_prices[i]);
    }
    shop_base_json += "]";
    std::string shop_mult_json = "{";
    for (const auto& [type, mult] : shop_petal_multipliers) {
      if (shop_mult_json.size() > 1) shop_mult_json += ',';
      shop_mult_json += quote_json(std::to_string(type)) + ":" + num(mult);
    }
    shop_mult_json += "}";
    std::string shop_rarity_prices_json = "{";
    for (const auto& [type, arr] : shop_petal_rarity_prices) {
      if (shop_rarity_prices_json.size() > 1) shop_rarity_prices_json += ',';
      shop_rarity_prices_json += quote_json(std::to_string(type)) + ":[";
      for (std::size_t s = 0; s < arr.size(); ++s) {
        if (s) shop_rarity_prices_json += ',';
        shop_rarity_prices_json += arr[s] ? std::to_string(*arr[s]) : std::string("null");
      }
      shop_rarity_prices_json += ']';
    }
    shop_rarity_prices_json += "}";
    return std::string{"{\"crownSummonRarity\":"} + std::to_string(crown_summon_rarity) +
           ",\"playerRestitution\":" + num(player_restitution) +
           ",\"playerBaseKick\":" + num(player_base_kick) +
           ",\"playerPlayerKick\":" + num(player_player_kick) +
           ",\"petalAttractionScale\":" + num(petal_attraction_scale) +
           ",\"petalMaxAttractionFactor\":" + num(petal_max_attraction_factor) +
           ",\"petalMassMultiplier\":" + num(petal_mass_multiplier) +
           ",\"moonMassMultiplier\":" + num(moon_mass_multiplier) +
           ",\"heavyMassMultiplier\":" + num(heavy_mass_multiplier) +
           ",\"mobMassMultiplier\":" + num(mob_mass_multiplier) +
           ",\"moundChargeSeconds\":" + num(mound_charge_seconds) +
           ",\"lootRecipientScale\":" + num(loot_recipient_scale) +
           ",\"lootDamageThresholdScale\":" + num(loot_damage_threshold_scale) +
           ",\"uniqueCorruptionLocksSlot\":" + (unique_corruption_locks_slot ? "true" : "false") +
           ",\"uniqueCorruptionCancelsBandage\":" +
           (unique_corruption_cancels_bandage ? "true" : "false") +
           ",\"ultraCorruptionPvpEnabled\":" +
           (ultra_corruption_pvp_enabled ? "true" : "false") +
           ",\"superCorruptionPvpEnabled\":" +
           (super_corruption_pvp_enabled ? "true" : "false") +
           ",\"eternalCorruptionPvpEnabled\":" +
           (eternal_corruption_pvp_enabled ? "true" : "false") +
           ",\"uniqueCorruptionPvpEnabled\":" +
           (unique_corruption_pvp_enabled ? "true" : "false") +
           ",\"corruptionPvpMinLevel\":" + std::to_string(corruption_pvp_min_level) +
           ",\"corruptionAuraRadius\":" + num(corruption_aura_radius) +
           ",\"relicAuraRadius\":" + num(relic_aura_radius) +
           ",\"summonSizeMultiplier\":" + num(summon_size_multiplier) +
           ",\"crownSummonSizeMultiplier\":" + num(crown_summon_size_multiplier) +
           ",\"craftChances\":" + craft_json +
           ",\"shopRarityBasePrices\":" + shop_base_json +
           ",\"shopPetalMultipliers\":" + shop_mult_json +
           ",\"shopPetalRarityPrices\":" + shop_rarity_prices_json +
           ",\"customPricedPetalsInRandomShop\":" +
           (custom_priced_petals_in_random_shop ? "true" : "false") +
           ",\"spawnExclusionRadius\":" + num(spawn_exclusion_radius) +
           ",\"allowSplitSquads\":" + (allow_split_squads ? "true" : "false") +
           ",\"splitSingleSquadSlot\":" + (split_single_squad_slot ? "true" : "false") +
           ",\"dailyStarsMinLevel\":" + std::to_string(daily_stars_min_level) +
           ",\"dailyStarsMaxPerIp\":" + std::to_string(daily_stars_max_per_ip) +
           ",\"maxPlayingPerIp\":" + std::to_string(max_playing_per_ip) +
           ",\"spawnZoneOverrides\":" + zones + "}";
  }

  [[nodiscard]] static std::optional<GameplayTuning> from_json_object(const JsonValue& object) {
    return from_json_object(object, GameplayTuning{});
  }

  [[nodiscard]] static std::optional<GameplayTuning> from_json_object(
      const JsonValue& object, GameplayTuning base) {
    if (!object.is_object()) return std::nullopt;
    try {
      if (const auto* v = object.find("crownSummonRarity")) {
        const auto raw = v->as_integer();
        if (raw < 0 || raw > 9) return std::nullopt;
        base.crown_summon_rarity = static_cast<std::uint32_t>(raw);
      }
      if (const auto* v = object.find("playerRestitution")) base.player_restitution = v->as_number();
      if (const auto* v = object.find("playerBaseKick")) base.player_base_kick = v->as_number();
      if (const auto* v = object.find("playerPlayerKick")) base.player_player_kick = v->as_number();
      if (const auto* v = object.find("petalAttractionScale")) {
        base.petal_attraction_scale = v->as_number();
      }
      if (const auto* v = object.find("petalMaxAttractionFactor")) {
        base.petal_max_attraction_factor = v->as_number();
      }
      if (const auto* v = object.find("petalMassMultiplier")) {
        base.petal_mass_multiplier = v->as_number();
      }
      if (const auto* v = object.find("moonMassMultiplier")) {
        base.moon_mass_multiplier = v->as_number();
      }
      if (const auto* v = object.find("heavyMassMultiplier")) {
        base.heavy_mass_multiplier = v->as_number();
      }
      if (const auto* v = object.find("mobMassMultiplier")) {
        base.mob_mass_multiplier = v->as_number();
      }
      if (const auto* v = object.find("moundChargeSeconds")) {
        base.mound_charge_seconds = v->as_number();
      }
      if (const auto* v = object.find("lootRecipientScale")) {
        base.loot_recipient_scale = v->as_number();
      }
      if (const auto* v = object.find("lootDamageThresholdScale")) {
        base.loot_damage_threshold_scale = v->as_number();
      }
      if (const auto* v = object.find("uniqueCorruptionLocksSlot")) {
        base.unique_corruption_locks_slot = v->as_bool();
      }
      if (const auto* v = object.find("uniqueCorruptionCancelsBandage")) {
        base.unique_corruption_cancels_bandage = v->as_bool();
      }
      if (const auto* v = object.find("ultraCorruptionPvpEnabled")) {
        base.ultra_corruption_pvp_enabled = v->as_bool();
      }
      if (const auto* v = object.find("superCorruptionPvpEnabled")) {
        base.super_corruption_pvp_enabled = v->as_bool();
      }
      if (const auto* v = object.find("eternalCorruptionPvpEnabled")) {
        base.eternal_corruption_pvp_enabled = v->as_bool();
      }
      if (const auto* v = object.find("uniqueCorruptionPvpEnabled")) {
        base.unique_corruption_pvp_enabled = v->as_bool();
      }
      if (const auto* v = object.find("corruptionPvpMinLevel")) {
        const auto raw = v->as_integer();
        if (raw < 1 || raw > 320) return std::nullopt;
        base.corruption_pvp_min_level = static_cast<std::uint32_t>(raw);
      }
      if (const auto* v = object.find("corruptionAuraRadius")) {
        base.corruption_aura_radius = v->as_number();
      }
      if (const auto* v = object.find("relicAuraRadius")) {
        base.relic_aura_radius = v->as_number();
      }
      if (const auto* v = object.find("summonSizeMultiplier")) {
        base.summon_size_multiplier = v->as_number();
      }
      if (const auto* v = object.find("crownSummonSizeMultiplier")) {
        base.crown_summon_size_multiplier = v->as_number();
      }
      if (const auto* v = object.find("craftChances")) {
        if (!v->is_array() || v->items().size() != base.craft_chances.size()) return std::nullopt;
        for (std::size_t i = 0; i < base.craft_chances.size(); ++i) {
          base.craft_chances[i] = v->items()[i].as_number();
        }
      }
      if (const auto* v = object.find("shopRarityBasePrices")) {
        if (!v->is_array() || (v->items().size() != 4 && v->items().size() != 10)) {
          return std::nullopt;
        }
        const std::size_t offset = v->items().size() == 4 ? 4 : 0;
        for (std::size_t i = 0; i < v->items().size(); ++i) {
          const auto raw = v->items()[i].as_integer();
          if (raw < 1 || raw > 1000000000) return std::nullopt;
          base.shop_rarity_base_prices[offset + i] = static_cast<std::uint32_t>(raw);
        }
      }
      if (const auto* v = object.find("shopPetalMultipliers")) {
        if (!v->is_object()) return std::nullopt;
        std::map<std::uint32_t, double> parsed;
        for (const auto& [key, val] : v->members()) {
          if (key.empty() || key.size() > 8) return std::nullopt;
          std::uint64_t type{};
          for (const char ch : key) {
            if (ch < '0' || ch > '9') return std::nullopt;
            type = type * 10 + static_cast<std::uint64_t>(ch - '0');
          }
          if (type < 1 || type > 118) return std::nullopt;
          const double raw = val.as_number();
          if (!std::isfinite(raw) || raw < 0.0 || raw > 100000.0) return std::nullopt;
          // Store float32-rounded value so server and native client f2092/f1036 match bit-for-bit.
          parsed[static_cast<std::uint32_t>(type)] =
              static_cast<double>(static_cast<float>(raw));
        }
        base.shop_petal_multipliers = std::move(parsed);
      }
      if (const auto* v = object.find("shopPetalRarityPrices")) {
        if (!v->is_object()) return std::nullopt;
        std::map<std::uint32_t, std::array<std::optional<std::uint32_t>, 10>> parsed;
        for (const auto& [key, val] : v->members()) {
          if (key.empty() || key.size() > 8) return std::nullopt;
          std::uint64_t type{};
          for (const char ch : key) {
            if (ch < '0' || ch > '9') return std::nullopt;
            type = type * 10 + static_cast<std::uint64_t>(ch - '0');
          }
          if (type < 1 || type > 118) return std::nullopt;
          if (val.is_null()) continue;
          if (!val.is_array() || (val.items().size() != 4 && val.items().size() != 10)) {
            return std::nullopt;
          }
          std::array<std::optional<std::uint32_t>, 10> arr{};
          const std::size_t offset = val.items().size() == 4 ? 4 : 0;
          bool any = false;
          for (std::size_t s = 0; s < val.items().size(); ++s) {
            const auto& item = val.items()[s];
            if (item.is_null()) continue;
            const auto raw = item.as_integer();
            if (raw < 0 || raw > 4294967294LL) return std::nullopt;
            arr[offset + s] = static_cast<std::uint32_t>(raw);
            any = true;
          }
          if (any) parsed[static_cast<std::uint32_t>(type)] = arr;
        }
        base.shop_petal_rarity_prices = std::move(parsed);
      }
      if (const auto* v = object.find("customPricedPetalsInRandomShop")) {
        base.custom_priced_petals_in_random_shop = v->as_bool();
      }
      if (const auto* v = object.find("spawnExclusionRadius")) {
        base.spawn_exclusion_radius = v->as_number();
      }
      if (const auto* v = object.find("allowSplitSquads")) {
        base.allow_split_squads = v->as_bool();
      }
      if (const auto* v = object.find("splitSingleSquadSlot")) {
        base.split_single_squad_slot = v->as_bool();
      }
      if (const auto* v = object.find("dailyStarsMinLevel")) {
        const auto raw = v->as_integer();
        if (raw < 0 || raw > 320) return std::nullopt;
        base.daily_stars_min_level = static_cast<std::uint32_t>(raw);
      }
      if (const auto* v = object.find("dailyStarsMaxPerIp")) {
        const auto raw = v->as_integer();
        if (raw < 0 || raw > 100) return std::nullopt;
        base.daily_stars_max_per_ip = static_cast<std::uint32_t>(raw);
      }
      if (const auto* v = object.find("maxPlayingPerIp")) {
        const auto raw = v->as_integer();
        if (raw < 0 || raw > 100) return std::nullopt;
        base.max_playing_per_ip = static_cast<std::uint32_t>(raw);
      }
      if (const auto* v = object.find("spawnZoneOverrides")) {
        if (!v->is_object()) return std::nullopt;
        std::map<std::string, SpawnZoneOverride> parsed_zones;
        for (const auto& [id, raw_zone] : v->members()) {
          if (id.empty() || id.size() > 128) return std::nullopt;
          const auto zone = parse_zone_override(raw_zone);
          if (!zone) return std::nullopt;
          if (!zone->empty()) {
            parsed_zones.emplace(id, *zone);
          }
        }
        base.spawn_zone_overrides = std::move(parsed_zones);
      }
    } catch (const std::exception&) {
      return std::nullopt;
    }
    return base.valid() ? std::optional<GameplayTuning>{base} : std::nullopt;
  }

  [[nodiscard]] static GameplayTuning parse_persisted_json(std::string_view text) {
    if (text.empty()) return {};
    try {
      const auto parsed = parse_json(text);
      if (const auto decoded = from_json_object(parsed)) return *decoded;
    } catch (const std::exception&) {
    }
    return {};
  }
};

}  // namespace florr::core
