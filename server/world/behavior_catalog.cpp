#include "world/world_catalog.hpp"

#include "world/catalog_fields.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace florr::world {
using catalog_fields::maximum_catalog_bytes;
using catalog_fields::optional_bool;
using catalog_fields::optional_number;
using catalog_fields::require_string;

namespace {
void reject_unknown_keys(const core::JsonValue& object,
                         std::initializer_list<std::string_view> keys, std::string_view context) {
  for (const auto& [key, value] : object.members()) {
    (void)value;
    if (std::find(keys.begin(), keys.end(), key) == keys.end()) {
      throw core::JsonError("Unknown " + std::string(context) + " field: " + key);
    }
  }
}

std::string behavior_string(const core::JsonValue& object, std::string_view key,
                            std::size_t maximum = 512) {
  const auto& value = object.at(key);
  if (!value.is_string()) {
    throw core::JsonError("Behavior field must be a string: " + std::string(key));
  }
  if (value.as_string().size() > maximum) {
    throw core::JsonError("Behavior field is too long: " + std::string(key));
  }
  return value.as_string();
}

std::string optional_behavior_string(const core::JsonValue& object, std::string_view key,
                                     std::size_t maximum = 512) {
  const auto* value = object.find(key);
  if (value == nullptr || value->is_null()) {
    return {};
  }
  if (!value->is_string()) {
    throw core::JsonError("Behavior field must be a string: " + std::string(key));
  }
  if (value->as_string().size() > maximum) {
    throw core::JsonError("Behavior field is too long: " + std::string(key));
  }
  return value->as_string();
}

std::optional<Rarity> optional_rarity_name(const core::JsonValue& object, std::string_view key) {
  const auto* value = object.find(key);
  if (value == nullptr || value->is_null()) {
    return std::nullopt;
  }
  if (!value->is_string()) {
    throw core::JsonError("Behavior rarity must be a string: " + std::string(key));
  }
  const auto rarity = rarity_from_sid(value->as_string());
  if (!rarity) {
    throw core::JsonError("Unknown behavior rarity: " + value->as_string());
  }
  return rarity;
}

std::vector<std::string> string_array(const core::JsonValue& object, std::string_view key) {
  std::vector<std::string> result;
  const auto* value = object.find(key);
  if (value == nullptr || value->is_null()) {
    return result;
  }
  if (!value->is_array() || value->size() > 256) {
    throw core::JsonError("Behavior field must be a bounded string array: " + std::string(key));
  }
  for (const auto& item : value->items()) {
    if (!item.is_string() || item.as_string().size() > 256) {
      throw core::JsonError("Behavior string array entry is invalid: " + std::string(key));
    }
    result.push_back(item.as_string());
  }
  return result;
}

template <class Enum, std::size_t Size>
Enum require_enum(const core::JsonValue& object, std::string_view key,
                  const std::array<std::pair<std::string_view, Enum>, Size>& table) {
  const auto text = behavior_string(object, key, 64);
  for (const auto& [name, value] : table) {
    if (name == text) {
      return value;
    }
  }
  throw core::JsonError("Unknown behavior value for " + std::string(key) + ": " + text);
}

constexpr std::array<std::pair<std::string_view, MobAggro>, 6> aggro_names{{
    {"passive", MobAggro::passive},
    {"neutral", MobAggro::neutral},
    {"aggressive", MobAggro::aggressive},
    {"ally", MobAggro::ally},
    {"npc", MobAggro::npc},
    {"object", MobAggro::object},
}};
constexpr std::array<std::pair<std::string_view, MobIdle>, 4> idle_names{{
    {"stationary", MobIdle::stationary},
    {"wander", MobIdle::wander},
    {"curve_wander", MobIdle::curve_wander},
    {"drift", MobIdle::drift},
}};
constexpr std::array<std::pair<std::string_view, MobPursuit>, 13> pursuit_names{{
    {"none", MobPursuit::none},
    {"direct", MobPursuit::direct},
    {"sine", MobPursuit::sine},
    {"strafe", MobPursuit::strafe},
    {"strafe_dash", MobPursuit::strafe_dash},
    {"dash", MobPursuit::dash},
    {"burrow", MobPursuit::burrow},
    {"attach", MobPursuit::attach},
    {"segment", MobPursuit::segment},
    {"phase", MobPursuit::phase},
    {"teleport", MobPursuit::teleport},
    {"flee", MobPursuit::flee},
    {"speed_from_health", MobPursuit::speed_from_health},
}};
constexpr std::array<std::pair<std::string_view, MobSpeedClass>, 7> speed_names{{
    {"very_slow", MobSpeedClass::very_slow},
    {"slow", MobSpeedClass::slow},
    {"moderate", MobSpeedClass::moderate},
    {"moderately_fast", MobSpeedClass::moderately_fast},
    {"fast", MobSpeedClass::fast},
    {"very_fast", MobSpeedClass::very_fast},
    {"extreme", MobSpeedClass::extreme},
}};
constexpr std::array<std::pair<std::string_view, MobAbilityKind>, 25> ability_names{{
    {"contact", MobAbilityKind::contact},
    {"missile", MobAbilityKind::missile},
    {"curved_missile", MobAbilityKind::curved_missile},
    {"homing_missile", MobAbilityKind::homing_missile},
    {"shotgun_missile", MobAbilityKind::shotgun_missile},
    {"poison_missile", MobAbilityKind::poison_missile},
    {"pea", MobAbilityKind::pea},
    {"pollen", MobAbilityKind::pollen},
    {"pearl", MobAbilityKind::pearl},
    {"dandelion_missile", MobAbilityKind::dandelion_missile},
    {"lightning_chain", MobAbilityKind::lightning_chain},
    {"lightning_contact", MobAbilityKind::lightning_contact},
    {"laser", MobAbilityKind::laser},
    {"poison_contact", MobAbilityKind::poison_contact},
    {"poison_aura", MobAbilityKind::poison_aura},
    {"radiation_aura", MobAbilityKind::radiation_aura},
    {"web_trail", MobAbilityKind::web_trail},
    {"electric_web_trail", MobAbilityKind::electric_web_trail},
    {"lifesteal", MobAbilityKind::lifesteal},
    {"swallow", MobAbilityKind::swallow},
    {"psionic", MobAbilityKind::psionic},
    {"summon", MobAbilityKind::summon},
    {"undead_revive", MobAbilityKind::undead_revive},
    {"explode_on_death", MobAbilityKind::explode_on_death},
    {"dash", MobAbilityKind::dash},
}};
constexpr std::array<std::pair<std::string_view, MobDefenseKind>, 13> defense_names{{
    {"evasion", MobDefenseKind::evasion},
    {"damage_mitigation", MobDefenseKind::damage_mitigation},
    {"regen", MobDefenseKind::regen},
    {"immune_web", MobDefenseKind::immune_web},
    {"immune_poison", MobDefenseKind::immune_poison},
    {"immune_lightning", MobDefenseKind::immune_lightning},
    {"invisible", MobDefenseKind::invisible},
    {"phase_through", MobDefenseKind::phase_through},
    {"high_armor", MobDefenseKind::high_armor},
    {"speed_from_health", MobDefenseKind::speed_from_health},
    {"pickup_garbage", MobDefenseKind::pickup_garbage},
    {"flee_low_health", MobDefenseKind::flee_low_health},
    {"shield", MobDefenseKind::shield},
}};
constexpr std::array<std::pair<std::string_view, MobTrigger>, 6> trigger_names{{
    {"periodic", MobTrigger::periodic},
    {"on_damage", MobTrigger::on_damage},
    {"on_death", MobTrigger::on_death},
    {"on_surface", MobTrigger::on_surface},
    {"player_nearby", MobTrigger::player_nearby},
    {"on_contact", MobTrigger::on_contact},
}};
constexpr std::array<std::pair<std::string_view, PetalAbility>, 25> petal_ability_names{{
    {"contact", PetalAbility::contact},
    {"heal_burst", PetalAbility::heal_burst},
    {"heal_aura", PetalAbility::heal_aura},
    {"projectile", PetalAbility::projectile},
    {"multi_projectile", PetalAbility::multi_projectile},
    {"bouncing_projectile", PetalAbility::bouncing_projectile},
    {"explode_on_break", PetalAbility::explode_on_break},
    {"web", PetalAbility::web},
    {"lightning", PetalAbility::lightning},
    {"poison", PetalAbility::poison},
    {"radiation", PetalAbility::radiation},
    {"armor", PetalAbility::armor},
    {"absorb", PetalAbility::absorb},
    {"reflect", PetalAbility::reflect},
    {"knockback", PetalAbility::knockback},
    {"summon", PetalAbility::summon},
    {"teleport", PetalAbility::teleport},
    {"revive", PetalAbility::revive},
    {"undead", PetalAbility::undead},
    {"mana", PetalAbility::mana},
    {"buff", PetalAbility::buff},
    {"transform", PetalAbility::transform},
    {"passive", PetalAbility::passive},
    {"debuff_aura", PetalAbility::debuff_aura},
    {"block", PetalAbility::block},
}};
constexpr std::array<std::pair<std::string_view, PetalActivation>, 8> activation_names{{
    {"passive", PetalActivation::passive},
    {"attack", PetalActivation::attack},
    {"defend", PetalActivation::defend},
    {"attack_or_defend", PetalActivation::attack_or_defend},
    {"always", PetalActivation::always},
    {"on_hit", PetalActivation::on_hit},
    {"on_break", PetalActivation::on_break},
    {"on_death", PetalActivation::on_death},
}};

MobAbility parse_ability(const core::JsonValue& object) {
  if (!object.is_object()) {
    throw core::JsonError("Mob ability must be an object");
  }
  reject_unknown_keys(object,
                      {"kind", "trigger", "minRarity", "summon", "interval", "range", "speed",
                       "damage", "duration", "radius", "poisonPerSecond", "count", "maxSummons",
                       "bounces", "homing", "poison", "vector"},
                      "mob ability");
  MobAbility ability;
  ability.kind = require_enum(object, "kind", ability_names);
  if (const auto* trigger = object.find("trigger"); trigger != nullptr) {
    ability.trigger = require_enum(object, "trigger", trigger_names);
  }
  ability.min_rarity = optional_rarity_name(object, "minRarity");
  ability.summon_mob = optional_behavior_string(object, "summon", 64);
  if (!ability.summon_mob.empty()) {
    const auto kind = mob_from_sid(ability.summon_mob);
    if (!kind) {
      throw core::JsonError("Mob ability summons an unknown mob: " + ability.summon_mob);
    }
    ability.summon_kind = *kind;
  }
  ability.interval_seconds = optional_number(object, "interval").value_or(0);
  ability.range = optional_number(object, "range").value_or(0);
  ability.speed = optional_number(object, "speed").value_or(0);
  ability.damage = optional_number(object, "damage").value_or(0);
  ability.duration_seconds = optional_number(object, "duration").value_or(0);
  ability.radius = optional_number(object, "radius").value_or(0);
  ability.poison_per_second = optional_number(object, "poisonPerSecond").value_or(0);
  if (const auto count = optional_number(object, "count"); count.has_value()) {
    if (*count < 1 || *count > 64 || *count != static_cast<int>(*count)) {
      throw core::JsonError("Mob ability count must be an integer in 1..64");
    }
    ability.count = static_cast<int>(*count);
  }
  if (const auto maximum = optional_number(object, "maxSummons"); maximum.has_value()) {
    if (*maximum < 0 || *maximum > 256 || *maximum != static_cast<int>(*maximum)) {
      throw core::JsonError("Mob ability maxSummons must be an integer in 0..256");
    }
    ability.maximum = static_cast<int>(*maximum);
  }
  if (const auto bounces = optional_number(object, "bounces"); bounces.has_value()) {
    if (*bounces < 0 || *bounces > 64 || *bounces != static_cast<int>(*bounces)) {
      throw core::JsonError("Mob ability bounces must be an integer in 0..64");
    }
    ability.bounces = static_cast<int>(*bounces);
  }
  ability.homing = optional_bool(object, "homing").value_or(false);
  ability.poison = optional_bool(object, "poison").value_or(false);
  if (const auto* vector = object.find("vector"); vector != nullptr && !vector->is_null()) {
    if (!vector->is_array() || vector->size() != 2) {
      throw core::JsonError("Mob ability vector must be a two-element array");
    }
    ability.vector =
        std::pair<double, double>{vector->at(0).as_number(), vector->at(1).as_number()};
  }
  return ability;
}

void read_behavior_metadata(const core::JsonValue& object, auto& behavior) {
  behavior.summary = optional_behavior_string(object, "summary", 512);
  behavior.notes = optional_behavior_string(object, "notes", 2048);
  behavior.evidence = string_array(object, "evidence");
  behavior.unknowns = string_array(object, "unknowns");
}

MobBehavior parse_mob_behavior(const core::JsonValue& object) {
  if (!object.is_object()) {
    throw core::JsonError("Mob behavior must be an object");
  }
  reject_unknown_keys(object,
                      {"aggro", "aggroMinRarity", "idle", "pursuit", "speedClass", "abilities",
                       "defenses", "mechanics", "family", "summary", "notes", "evidence",
                       "unknowns", "segments", "carry"},
                      "mob behavior");
  MobBehavior behavior;
  behavior.defined = true;
  behavior.aggro = require_enum(object, "aggro", aggro_names);
  behavior.aggro_min_rarity = optional_rarity_name(object, "aggroMinRarity");
  behavior.idle = require_enum(object, "idle", idle_names);
  behavior.pursuit = require_enum(object, "pursuit", pursuit_names);
  behavior.speed = require_enum(object, "speedClass", speed_names);
  if (const auto* abilities = object.find("abilities");
      abilities != nullptr && !abilities->is_null()) {
    if (!abilities->is_array() || abilities->size() > 32) {
      throw core::JsonError("Mob abilities must be a bounded array");
    }
    for (const auto& entry : abilities->items()) {
      behavior.abilities.push_back(parse_ability(entry));
    }
  }
  if (const auto* defenses = object.find("defenses"); defenses != nullptr && !defenses->is_null()) {
    if (!defenses->is_array() || defenses->size() > 16) {
      throw core::JsonError("Mob defenses must be a bounded array");
    }
    for (const auto& entry : defenses->items()) {
      if (!entry.is_string()) {
        throw core::JsonError("Mob defense must be a string");
      }
      const auto name = entry.as_string();
      const auto found = std::find_if(defense_names.begin(), defense_names.end(),
                                      [&](const auto& pair) { return pair.first == name; });
      if (found == defense_names.end()) {
        throw core::JsonError("Unknown mob defense: " + name);
      }
      behavior.defenses.push_back(found->second);
    }
  }
  if (const auto* mechanics = object.find("mechanics");
      mechanics != nullptr && !mechanics->is_null()) {
    if (!mechanics->is_object() || mechanics->size() > 64) {
      throw core::JsonError("Mob mechanics must be a bounded object");
    }
    for (const auto& [key, value] : mechanics->members()) {
      if (!value.is_number() || !std::isfinite(value.as_number()) ||
          std::abs(value.as_number()) > 1e9) {
        throw core::JsonError("Mob mechanic must be a finite number: " + key);
      }
      behavior.mechanics.set(key, value.as_number());
    }
  }
  if (const auto* carry = object.find("carry"); carry != nullptr && !carry->is_null()) {
    if (!carry->is_object()) {
      throw core::JsonError("Mob carry must be an object");
    }
    const auto carry_sid = optional_behavior_string(*carry, "mobSid", 64);
    if (!carry_sid.empty()) {
      const auto carried = mob_from_sid(carry_sid);
      if (!carried) {
        throw core::JsonError("Mob carry names an unknown mob: " + carry_sid);
      }
      behavior.carry_mob = *carried;
      behavior.carry_flee_seconds = optional_number(*carry, "fleeSeconds").value_or(4.0);
      behavior.carry_seek_radius = optional_number(*carry, "seekRadius").value_or(300);
    }
  }
  if (const auto* segments = object.find("segments"); segments != nullptr && !segments->is_null()) {
    if (!segments->is_object()) {
      throw core::JsonError("Mob segments must be an object");
    }
    const auto body_sid = optional_behavior_string(*segments, "bodySid", 64);
    if (!body_sid.empty()) {
      const auto body = mob_from_sid(body_sid);
      if (!body) {
        throw core::JsonError("Mob segments name an unknown body mob: " + body_sid);
      }
      behavior.segment_body = *body;
      const auto count = optional_number(*segments, "count").value_or(0);
      if (count < 1 || count > 64 || count != static_cast<int>(count)) {
        throw core::JsonError("Mob segment count must be an integer in 1..64");
      }
      behavior.segment_count = static_cast<int>(count);
    }
  }
  behavior.family = optional_behavior_string(object, "family", 64);
  read_behavior_metadata(object, behavior);
  return behavior;
}

PetalBuff parse_buff(const core::JsonValue& object) {
  PetalBuff buff;
  reject_unknown_keys(object,
                      {"speedMultiplier", "sizeDelta", "visionDelta", "pickupMultiplier", "luck",
                       "healMultiplier", "aggroMultiplier", "bodyDamage", "damageMultiplier",
                       "reloadMultiplier", "armor", "shieldConversion", "mana", "poisonResistance",
                       "extraDropChance"},
                      "petal buff");
  buff.speed_multiplier = optional_number(object, "speedMultiplier").value_or(1);
  buff.size_delta = optional_number(object, "sizeDelta").value_or(0);
  buff.vision_delta = optional_number(object, "visionDelta").value_or(0);
  buff.pickup_multiplier = optional_number(object, "pickupMultiplier").value_or(1);
  buff.luck = optional_number(object, "luck").value_or(0);
  buff.heal_multiplier = optional_number(object, "healMultiplier").value_or(1);
  buff.aggro_multiplier = optional_number(object, "aggroMultiplier").value_or(1);
  buff.body_damage = optional_number(object, "bodyDamage").value_or(0);
  buff.damage_multiplier = optional_number(object, "damageMultiplier").value_or(1);
  buff.reload_multiplier = optional_number(object, "reloadMultiplier").value_or(1);
  buff.armor = optional_number(object, "armor").value_or(0);
  buff.shield_conversion = optional_number(object, "shieldConversion").value_or(0);
  buff.mana = optional_number(object, "mana").value_or(0);
  buff.poison_resistance = optional_number(object, "poisonResistance").value_or(0);
  buff.extra_drop_chance = optional_number(object, "extraDropChance").value_or(0);
  return buff;
}

PetalBehavior parse_petal_behavior(const core::JsonValue& object) {
  if (!object.is_object()) {
    throw core::JsonError("Petal behavior must be an object");
  }
  reject_unknown_keys(object,
                      {"ability", "activation", "params", "buff", "summon", "summary", "notes",
                       "evidence", "unknowns"},
                      "petal behavior");
  PetalBehavior behavior;
  behavior.defined = true;
  behavior.ability = require_enum(object, "ability", petal_ability_names);
  behavior.activation = require_enum(object, "activation", activation_names);
  if (const auto* buff = object.find("buff"); buff != nullptr && !buff->is_null()) {
    behavior.buff = parse_buff(*buff);
  }
  behavior.summon_mob = optional_behavior_string(object, "summon", 64);
  if (!behavior.summon_mob.empty()) {
    const auto kind = mob_from_sid(behavior.summon_mob);
    if (!kind) {
      throw core::JsonError("Petal behavior summons an unknown mob: " + behavior.summon_mob);
    }
    behavior.summon_kind = *kind;
  }
  if (const auto* params = object.find("params"); params != nullptr && !params->is_null()) {
    if (!params->is_object() || params->size() > 48) {
      throw core::JsonError("Petal params must be a bounded object");
    }
    for (const auto& [key, value] : params->members()) {
      if (!value.is_number() || !std::isfinite(value.as_number()) ||
          std::abs(value.as_number()) > 1e9) {
        throw core::JsonError("Petal param must be a finite number: " + key);
      }
      behavior.params.set(key, value.as_number());
    }
  }
  read_behavior_metadata(object, behavior);
  return behavior;
}

}  // namespace

std::string_view mob_ability_name(MobAbilityKind value) {
  // The same table drives loading and event names. Keep the hot path indexed.
  static_assert([] {
    for (std::size_t i = 0; i < ability_names.size(); ++i) {
      if (static_cast<std::size_t>(ability_names[i].second) != i) {
        return false;
      }
    }
    return true;
  }());
  const auto index = static_cast<std::size_t>(value);
  return index < ability_names.size() ? ability_names[index].first : "contact";
}

void WorldCatalog::load_behaviors(const std::filesystem::path& behavior_path) {
  const auto behavior_text = core::read_text_file(behavior_path, maximum_catalog_bytes);
  const auto behavior_root = core::parse_json(behavior_text);
  if (!behavior_root.is_object()) {
    throw core::JsonError("Behavior package root must be an object");
  }
  if (require_string(behavior_root, "schema", 64) != "world.behaviors/1") {
    throw core::JsonError("Unsupported behavior package schema");
  }
  (void)require_string(behavior_root, "version", 64);
  const auto load_table = [&](std::string_view key, std::string_view kind_name, auto& table,
                              const auto& index, const auto& registry, auto parse) {
    const auto& rows = behavior_root.at(key);
    if (!rows.is_object() || rows.size() != registry.size()) {
      throw core::JsonError("Behavior package " + std::string(key) + " must cover every identity");
    }
    table.resize(index.size());
    for (const auto& [sid, value] : rows.members()) {
      const auto kind = detail::from_sid(registry, sid);
      if (!kind || !index[static_cast<std::size_t>(*kind)]) {
        throw core::JsonError("Behavior package has an unknown " + std::string(kind_name) +
                              (kind ? " identity: " : " sid: ") + sid);
      }
      table[static_cast<std::size_t>(*kind)] = parse(value);
    }
  };
  load_table("mobs", "mob", mob_behaviors_, mob_by_kind_, mob_registry, parse_mob_behavior);
  load_table("petals", "petal", petal_behaviors_, petal_by_kind_, petal_registry,
             parse_petal_behavior);
}

}  // namespace florr::world
