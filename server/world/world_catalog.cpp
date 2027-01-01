#include "world/world_catalog.hpp"

#include "core/hash.hpp"
#include "world/catalog_fields.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>

namespace florr::world {
using catalog_fields::maximum_catalog_bytes;
using catalog_fields::optional_bool;
using catalog_fields::optional_number;
using catalog_fields::require_string;

namespace {
constexpr std::size_t expected_petals = petal_registry.size();
constexpr std::size_t expected_mobs = mob_registry.size();
constexpr std::size_t expected_rarities = rarity_count;

Rarity require_rarity(const core::JsonValue& object, Rarity expected) {
  const auto& value = object.at("rarity");
  if (!value.is_number()) {
    throw core::JsonError("Catalog rarity index must be a number");
  }
  const auto index = value.as_integer();
  const auto rarity = rarity_from_client(index);
  if (!rarity || *rarity != expected) {
    throw core::JsonError("Catalog rarity rows must be ordered 0..9");
  }
  return *rarity;
}

CatalogStatus parse_status(const core::JsonValue& object) {
  const auto text = require_string(object, "status", 32);
  if (text == "exported") {
    return CatalogStatus::exported;
  }
  if (text == "name-only") {
    return CatalogStatus::name_only;
  }
  if (text == "empty") {
    return CatalogStatus::empty;
  }
  if (text == "missing") {
    return CatalogStatus::missing;
  }
  throw core::JsonError("Unknown catalog status: " + text);
}

MobRole parse_role(const core::JsonValue& object) {
  const auto text = require_string(object, "role", 32);
  if (text == "mob") {
    return MobRole::mob;
  }
  if (text == "segment") {
    return MobRole::segment;
  }
  if (text == "npc") {
    return MobRole::npc;
  }
  if (text == "boss") {
    return MobRole::boss;
  }
  if (text == "object") {
    return MobRole::object;
  }
  throw core::JsonError("Unknown catalog mob role: " + text);
}

void read_derived_stats(const core::JsonValue& derived, auto& rules) {
  rules.health = optional_number(derived, "health");
  rules.damage = optional_number(derived, "damage");
  if (const auto* attributes = derived.find("attributes");
      attributes != nullptr && attributes->is_object()) {
    for (const auto& [key, value] : attributes->members()) {
      if (value.is_number()) {
        rules.attributes.emplace(key, value.as_number());
      }
    }
  }
}

PetalRarityRules parse_petal_rarity(const core::JsonValue& object, Rarity expected) {
  PetalRarityRules rules;
  rules.rarity = require_rarity(object, expected);
  const auto status = parse_status(object);
  if (status != CatalogStatus::exported && status != CatalogStatus::empty) {
    throw core::JsonError("Invalid catalog petal rarity status");
  }
  rules.exported = status == CatalogStatus::exported;
  const auto* raw = object.find("raw");
  if (raw != nullptr) {
    if (!raw->is_object()) {
      throw core::JsonError("Catalog rarity raw payload must be an object");
    }
    if (const auto value = optional_bool(*raw, "droppable"); value.has_value()) {
      rules.has_droppable = true;
      rules.droppable = *value;
    }
    if (const auto value = optional_bool(*raw, "shoppable"); value.has_value()) {
      rules.has_shoppable = true;
      rules.shoppable = *value;
    }
  }
  const auto* derived = object.find("derived");
  if (derived == nullptr) {
    return rules;
  }
  if (!derived->is_object()) {
    throw core::JsonError("Catalog derived rarity payload must be an object");
  }
  read_derived_stats(*derived, rules);
  if (const auto* attributes = derived->find("attributes")) {
    const auto suits = [&](std::string_view name) -> std::optional<std::array<double, 4>> {
      const auto* values = attributes->find(name);
      if (!values) return std::nullopt;
      if (!values->is_array() || values->size() != 4) {
        throw core::JsonError("Card suit stats must have four values");
      }
      std::array<double, 4> result{};
      for (std::size_t i = 0; i < result.size(); ++i) result[i] = values->at(i).as_number();
      return result;
    };
    rules.health4 = suits("health4");
    rules.damage4 = suits("damage4");
    if (const auto* range = attributes->find("damage_range")) {
      if (!range->is_array() || range->size() != 2) {
        throw core::JsonError("Petal damage range must have two values");
      }
      rules.damage_range = std::array{range->at(0).as_number(), range->at(1).as_number()};
    }
    if (const auto* damage = attributes->find("damage2")) {
      if (!damage->is_array() || damage->size() != 2) {
        throw core::JsonError("Damage2 must have two damage values");
      }
      rules.damage = damage->at(0).as_number();
      rules.damage_alone = damage->at(1).as_number();
      if (*rules.damage <= 0 || *rules.damage_alone <= 0) {
        throw core::JsonError("Damage2 values must be positive");
      }
    }
  }
  rules.heal = optional_number(*derived, "heal");
  rules.heal_per_second = optional_number(*derived, "healPerSecond");
  rules.duration_seconds = optional_number(*derived, "durationSeconds");
  rules.radius = optional_number(*derived, "radius");
  rules.num_copies = optional_number(*derived, "numCopies");
  rules.spawn_mana_cost = optional_number(*derived, "spawnManaCost");
  if (const auto reload = optional_number(*derived, "reloadMs"); reload.has_value()) {
    rules.reload_seconds = *reload / 1000.0;
  }
  if (const auto activation = optional_number(*derived, "activationMs"); activation.has_value()) {
    rules.activation_seconds = *activation / 1000.0;
  }
  return rules;
}

MobRarityRules parse_mob_rarity(const core::JsonValue& object, Rarity expected) {
  MobRarityRules rules;
  rules.rarity = require_rarity(object, expected);
  const auto status = parse_status(object);
  if (status == CatalogStatus::name_only) {
    throw core::JsonError("Invalid catalog mob rarity status");
  }
  rules.exported = status == CatalogStatus::exported;
  const auto* derived = object.find("derived");
  if (derived == nullptr) {
    return rules;
  }
  if (!derived->is_object()) {
    throw core::JsonError("Catalog derived mob payload must be an object");
  }
  read_derived_stats(*derived, rules);
  rules.health_min = optional_number(*derived, "healthMin");
  rules.health_max = optional_number(*derived, "healthMax");
  rules.armor = optional_number(*derived, "armor");
  rules.exp = optional_number(*derived, "exp");
  return rules;
}

// Thresholds and mob weights used by the frozen client's f1293. The
// rarity export emits a droppable flag whenever it changes between tiers.
constexpr std::array<double, rarity_count> drop_thresholds{0,
                                                           0.8589559816476333,
                                                           0.9963889387112547,
                                                           0.9998247626378451,
                                                           0.9999965538341747,
                                                           0.9999999896581012,
                                                           0.999999999965573,
                                                           0.9999999999999313,
                                                           0.9999999999999656,
                                                           0.9999999999999656};
constexpr std::array<double, rarity_count> mob_drop_weights{
    60000, 15000, 1500, 100, 5, 0.1, 0.000675, 0.0000025, 0.0000025, 0.0000025};
constexpr std::array<double, rarity_count> rift_drop_thresholds{
    0, 0.9333333330177174, 0.9955555552188986, 0.999703703365644,
    0.9999802465754271, 0.9999986827894126, 0.999999911870345,
    0.9999999938090738, 0.9999999992716557, 0.9999999996358279};
constexpr std::array<double, rarity_count> rift_mob_drop_weights{
    60000, 15000, 3750, 1000, 250, 60, 15, 1, 1, 1};

Petal magic_variant(Petal petal) {
  switch (petal) {
    case Petal::rose:
      return Petal::orb;
    case Petal::peas:
    case Petal::grapes:
      return Petal::blueberries;
    case Petal::cotton:
      return Petal::magic_cotton;
    case Petal::stinger:
    case Petal::blood_stinger:
      return Petal::magic_stinger;
    case Petal::leaf:
    case Petal::golden_leaf:
    case Petal::dead_leaf:
      return Petal::magic_leaf;
    case Petal::cactus:
      return Petal::magic_cactus;
    case Petal::third_eye:
      return Petal::magic_eye;
    case Petal::missile:
    case Petal::mecha_missile:
      return Petal::magic_missile;
    case Petal::stick:
      return Petal::magic_stick;
    case Petal::bubble:
      return Petal::magic_bubble;
    default:
      return Petal::none;
  }
}

void derive_drop_chances(MobDropDefinition& drop, const PetalDefinition& petal, Mob mob,
                         bool rift,
                         const PetalDefinition* magic = nullptr,
                         Rarity magic_cap = Rarity::unique) {
  // The default-context Orb roll is available from Magic Firefly.
  if (petal.kind == Petal::orb && mob != Mob::firefly_magic) {
    return;
  }
  std::array<bool, rarity_count> droppable{};
  std::array<bool, rarity_count> present{};
  bool ordinary_enabled = false;
  bool magic_enabled = false;
  for (const auto& tier : rarity_registry) {
    const auto& rules = petal.rarities[tier.kind];
    if (rules && rules->has_droppable) {
      ordinary_enabled = rules->droppable;
    }
    if (magic) {
      const auto& converted = magic->rarities[tier.kind];
      if (converted && converted->has_droppable) {
        magic_enabled = converted->droppable;
      }
    }
    const bool convert = magic && tier.kind <= magic_cap;
    droppable[tier.client_id] = convert ? magic_enabled : ordinary_enabled;
    present[tier.client_id] = convert ? magic->rarities[tier.kind].has_value() : rules.has_value();
  }
  if (rift && std::none_of(droppable.begin(), droppable.begin() + 6, [](bool value) {
        return value;
      })) {
    droppable.fill(false);
    droppable[client_rarity(Rarity::mythic)] = true;
  }
  const auto& weights = rift ? rift_mob_drop_weights : mob_drop_weights;
  const auto& thresholds = rift ? rift_drop_thresholds : drop_thresholds;
  for (std::size_t mob_tier = 0; mob_tier < rarity_count; ++mob_tier) {
    const auto cap = rift ? client_rarity(Rarity::mythic)
                         : mob_tier <= client_rarity(Rarity::ultra)
                               ? std::max(std::size_t{1}, mob_tier) : rarity_count - 1;
    const double exponent = (weights[0] / weights[mob_tier]) * 5;
    double upper = 1;
    for (std::size_t tier = cap + 1; tier-- > 0;) {
      if (!droppable[tier]) {
        continue;
      }
      // Wasm rounds the multiplication separately before adding. Contracting
      // them loses agreement after the large exponents at higher rarities.
      const volatile double scaled_threshold = thresholds[tier] * drop.base_chance;
      const double lower = std::pow(1 - drop.base_chance + scaled_threshold, exponent);
      if (present[tier]) {
        drop.chances[mob_tier][tier] = upper - lower;
      }
      upper = lower;
    }
  }
}
}  // namespace

std::optional<Rarity> MobDropDefinition::roll(Rarity mob_rarity, double sample) const {
  const auto& row = chances.at(client_rarity(mob_rarity));
  for (const auto& tier : rarity_registry) {
    const double chance = row[tier.client_id];
    if (sample < chance) {
      return tier.kind;
    }
    sample -= chance;
  }
  return std::nullopt;
}

std::optional<std::pair<Petal, Rarity>>
MobDropDefinition::reward(Rarity mob_rarity, double sample, std::optional<Rarity> magic_cap) const {
  if (!magic_cap || !magic_min_rarity || *magic_cap < *magic_min_rarity) {
    if (const auto rarity = roll(mob_rarity, sample)) {
      return std::pair{petal, *rarity};
    }
    return {};
  }
  const auto& row = magic_chances.at(client_rarity(*magic_cap)).at(client_rarity(mob_rarity));
  for (const auto& tier : rarity_registry) {
    const double chance = row[tier.client_id];
    if (sample < chance) {
      return std::pair{tier.kind <= *magic_cap ? magic_petal : petal, tier.kind};
    }
    sample -= chance;
  }
  return {};
}

WorldCatalog WorldCatalog::load(const std::filesystem::path& path,
                                const std::filesystem::path& behaviors) {
  auto text = core::read_text_file(path, maximum_catalog_bytes);
  const auto root = core::parse_json(text);
  if (!root.is_object()) {
    throw core::JsonError("Content catalog root must be an object");
  }
  WorldCatalog result;
  result.schema_ = require_string(root, "schema", 64);
  if (result.schema_ != "world.content-catalog/1") {
    throw core::JsonError("Unsupported content catalog schema: " + result.schema_);
  }
  result.version_ = require_string(root, "version", 64);
  result.client_build_ = require_string(root, "clientBuild", 64);
  result.sha256_ = core::sha256_hex(text);
  result.json_ = std::move(text);
  if (const auto* mode = root.find("mode")) {
    if (!mode->is_string() || (mode->as_string() != "world" && mode->as_string() != "rift")) {
      throw core::JsonError("Unsupported content catalog mode");
    }
    result.rift_mode_ = mode->as_string() == "rift";
  }

  const auto& rarity_rows = root.at("rarities");
  if (!rarity_rows.is_array() || rarity_rows.size() != rarity_count) {
    throw core::JsonError("Catalog must declare all 10 rarity identities");
  }
  for (const auto& identity : rarity_registry) {
    const auto& row = rarity_rows.at(identity.client_id);
    if (rarity_from_client(row.at("id").as_integer()) != identity.kind ||
        require_string(row, "key", 32) != identity.sid) {
      throw core::JsonError("Catalog rarity identity does not match the registry");
    }
  }

  const auto& coverage = root.at("coverage");
  const auto& petal_coverage = coverage.at("petals");
  const auto& mob_coverage = coverage.at("mobs");
  if (petal_coverage.at("records").as_integer() != static_cast<std::int64_t>(expected_petals) ||
      mob_coverage.at("records").as_integer() != static_cast<std::int64_t>(expected_mobs) ||
      mob_coverage.at("exported").as_integer() != 73 ||
      mob_coverage.at("gaps").as_integer() != 10) {
    throw core::JsonError("Content catalog coverage does not declare 118 petals / 83 mobs "
                          "(73 exported + 10 gaps)");
  }

  const auto& petals = root.at("petals");
  if (!petals.is_array() || petals.size() != expected_petals) {
    throw core::JsonError("Content catalog must contain exactly 118 petals");
  }
  result.petals_.reserve(petals.size());
  for (const auto& entry : petals.items()) {
    if (!entry.is_object()) {
      throw core::JsonError("Catalog petal entry must be an object");
    }
    PetalDefinition petal;
    const auto kind = petal_from_client(entry.at("id").as_integer());
    if (!kind || require_string(entry, "sid", 64) != petal_sid(*kind)) {
      throw core::JsonError("Catalog petal id/sid does not match the registry");
    }
    petal.kind = *kind;
    petal.name = require_string(entry, "name", 128);
    const auto& simulation = entry.at("simulation");
    if (!simulation.is_object()) {
      throw core::JsonError("Catalog petal simulation payload must be an object");
    }
    petal.simulation_radius = simulation.at("radius").as_number();
    if (!(petal.simulation_radius > 0)) {
      throw core::JsonError("Catalog petal radius must be positive");
    }
    petal.premium_price = optional_number(entry, "premiumPrice");
    if (const auto value = optional_bool(entry, "isStackable"); value.has_value()) {
      petal.stackable = *value;
    }
    if (const auto value = optional_bool(entry, "isPassive"); value.has_value()) {
      petal.passive = *value;
    }
    if (const auto value = optional_bool(entry, "magicPetal"); value.has_value()) {
      petal.magic = *value;
    }
    const auto& rarities = entry.at("rarities");
    if (!rarities.is_array() || rarities.size() != expected_rarities) {
      throw core::JsonError("Catalog petal rarity array must have exactly 10 rows");
    }
    std::optional<double> reload_seconds;
    std::optional<double> activation_seconds;
    std::optional<double> num_copies;
    std::optional<double> spawn_mana_cost;
    PetalRarityRules previous_tooltip;
    for (const auto& identity : rarity_registry) {
      auto parsed = parse_petal_rarity(rarities.at(identity.client_id), identity.kind);
      // Crystal records allied Squares at tiers with an empty client delta.
      // They inherit the preceding reload and have no petal tooltip.
      // Rift can reduce special Ultra/Unique drops to Mythic, so its empty
      // delta rows must also resolve, retaining their original source flags.
      const bool inherited_unique = identity.kind == Rarity::unique &&
                                    (petal.rarities[Rarity::eternal].has_value() ||
                                     petal.kind == Petal::champion_crown);
      if (parsed.exported || inherited_unique || result.rift_mode_ ||
          (petal.kind == Petal::square && reload_seconds)) {
        // The native export delta-compresses whole top-level JSON values. A missing
        // tooltip reuses the previous complete tooltip; a present one replaces
        // it, including the absence of health on indestructible petals.
        const auto* raw = rarities.at(identity.client_id).find("raw");
        if (raw && !raw->find("tooltip")) {
          parsed.health = previous_tooltip.health;
          parsed.damage = previous_tooltip.damage;
          parsed.damage_alone = previous_tooltip.damage_alone;
          parsed.health4 = previous_tooltip.health4;
          parsed.damage4 = previous_tooltip.damage4;
          parsed.damage_range = previous_tooltip.damage_range;
          parsed.heal = previous_tooltip.heal;
          parsed.heal_per_second = previous_tooltip.heal_per_second;
          parsed.duration_seconds = previous_tooltip.duration_seconds;
          parsed.radius = previous_tooltip.radius;
          parsed.attributes = previous_tooltip.attributes;
        }
        previous_tooltip = parsed;
        // Unique Mjolnir uses a different native class from Fragment. Its
        // default one copy is omitted by the export after Fragment's three.
        if (petal.kind == Petal::mjolnir && identity.kind == Rarity::unique) {
          parsed.num_copies = 1;
        }
        // The client export emits these fields only when they change between tiers.
        // An explicit zero overrides the preceding duration just like any other value.
        if (parsed.reload_seconds.has_value()) {
          reload_seconds = parsed.reload_seconds;
        }
        if (parsed.activation_seconds.has_value()) {
          activation_seconds = parsed.activation_seconds;
        }
        if (parsed.num_copies.has_value()) {
          num_copies = parsed.num_copies;
        }
        if (parsed.spawn_mana_cost.has_value()) {
          spawn_mana_cost = parsed.spawn_mana_cost;
        }
        parsed.reload_seconds = reload_seconds;
        parsed.activation_seconds = activation_seconds;
        parsed.num_copies = num_copies;
        parsed.spawn_mana_cost = spawn_mana_cost;
        petal.rarities[identity.kind] = std::move(parsed);
      }
    }
    core::ShopPetalRules shop;
    shop.magic = petal.magic;
    bool shoppable{};
    constexpr std::array<double, core::shop_rarity_count> shop_prices{
        1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000};
    if (petal.premium_price.has_value() && *petal.premium_price > 0.0) {
      const double mult = static_cast<double>(static_cast<float>(*petal.premium_price));
      for (int tier = 0; tier < static_cast<int>(core::shop_rarity_count); ++tier) {
        const auto& row = petal.rarities[static_cast<Rarity>(tier)];
        if (row && row->has_shoppable) shoppable = row->shoppable;
        if (!row) continue;
        if (tier >= 4 && tier <= 7 && !shoppable) continue;
        const auto price = std::floor(shop_prices[static_cast<std::size_t>(tier)] * mult);
        if (price > 0 && price <= std::numeric_limits<std::uint32_t>::max()) {
          shop.prices[static_cast<std::size_t>(tier)] = static_cast<std::uint32_t>(price);
          if (tier >= 4 && tier <= 7 && shoppable) {
            shop.random_eligible[static_cast<std::size_t>(tier - 4)] = true;
          }
        }
      }
    }
    result.shop_rules_.emplace(client_petal(petal.kind), shop);
    auto& index = result.petal_by_kind_[static_cast<std::size_t>(petal.kind)];
    if (index) {
      throw core::JsonError("Duplicate catalog petal identity");
    }
    index = result.petals_.size();
    result.petals_.push_back(std::move(petal));
  }

  const auto& mobs = root.at("mobs");
  if (!mobs.is_array() || mobs.size() != expected_mobs) {
    throw core::JsonError("Content catalog must contain exactly 83 mobs");
  }
  result.mobs_.reserve(mobs.size());
  for (const auto& entry : mobs.items()) {
    if (!entry.is_object()) {
      throw core::JsonError("Catalog mob entry must be an object");
    }
    MobDefinition mob;
    const auto kind = mob_from_client(entry.at("id").as_integer());
    if (!kind || require_string(entry, "sid", 64) != mob_sid(*kind)) {
      throw core::JsonError("Catalog mob id/sid does not match the registry");
    }
    mob.kind = *kind;
    mob.name = require_string(entry, "name", 128);
    mob.status = parse_status(entry);
    if (mob.status != CatalogStatus::exported && mob.status != CatalogStatus::name_only) {
      throw core::JsonError("Invalid catalog mob status");
    }
    mob.role = parse_role(entry);
    const auto& simulation = entry.at("simulation");
    if (!simulation.is_object()) {
      throw core::JsonError("Catalog mob simulation payload must be an object");
    }
    mob.simulation_radius = simulation.at("radius").as_number();
    if (!(mob.simulation_radius > 0)) {
      throw core::JsonError("Catalog mob radius must be positive");
    }
    mob.simulation_radius_min =
        optional_number(simulation, "radiusMin").value_or(mob.simulation_radius);
    mob.simulation_radius_max =
        optional_number(simulation, "radiusMax").value_or(mob.simulation_radius);
    if (!(mob.simulation_radius_min > 0 && mob.simulation_radius_min <= mob.simulation_radius &&
          mob.simulation_radius <= mob.simulation_radius_max)) {
      throw core::JsonError("Catalog mob radius range must contain its positive radius");
    }
    const auto& drops = entry.at("drops");
    if (!drops.is_array()) {
      throw core::JsonError("Catalog mob drops must be an array");
    }
    for (const auto& drop : drops.items()) {
      if (!drop.is_object()) {
        throw core::JsonError("Catalog mob drop must be an object");
      }
      MobDropDefinition parsed;
      parsed.base_chance = drop.at("baseChance").as_number();
      const auto petal = petal_from_client(drop.at("type").as_integer());
      if (!petal) {
        throw core::JsonError("Catalog mob drop names an unknown petal id");
      }
      if (!(parsed.base_chance >= 0 && parsed.base_chance <= 1)) {
        throw core::JsonError("Catalog mob drop baseChance must be in [0, 1]");
      }
      parsed.petal = *petal;
      derive_drop_chances(parsed, result.petal(*petal), mob.kind, result.rift_mode_);
      parsed.magic_petal = magic_variant(*petal);
      if (parsed.magic_petal != Petal::none) {
        const auto& variant = result.petal(parsed.magic_petal);
        bool droppable = false;
        for (const auto& tier : rarity_registry) {
          if (const auto& rules = variant.rarities[tier.kind]; rules && rules->has_droppable) {
            droppable = rules->droppable;
          }
          if (droppable && !parsed.magic_min_rarity) {
            parsed.magic_min_rarity = tier.kind;
          }
        }
        for (const auto& cap : rarity_registry) {
          MobDropDefinition converted;
          converted.base_chance = parsed.base_chance;
          derive_drop_chances(converted, result.petal(*petal), mob.kind, result.rift_mode_,
                              &variant, cap.kind);
          parsed.magic_chances[cap.client_id] = converted.chances;
        }
      }
      mob.drops.push_back(parsed);
    }
    const auto& rarities = entry.at("rarities");
    if (!rarities.is_array() || rarities.size() != expected_rarities) {
      throw core::JsonError("Catalog mob rarity array must have exactly 10 rows");
    }
    for (const auto& identity : rarity_registry) {
      auto parsed = parse_mob_rarity(rarities.at(identity.client_id), identity.kind);
      const auto& super_tier = mob.rarities[Rarity::super];
      const bool synthesized_eternal =
          identity.kind == Rarity::eternal && !parsed.exported && super_tier.has_value() &&
          (mob.kind == Mob::termite_mound || mob.kind == Mob::fire_ant_burrow);
      if (synthesized_eternal) {
        if (!parsed.health) parsed.health = super_tier->health;
        if (!parsed.health_min) parsed.health_min = super_tier->health_min;
        if (!parsed.health_max) parsed.health_max = super_tier->health_max;
        if (!parsed.damage) parsed.damage = super_tier->damage;
        if (!parsed.armor) parsed.armor = super_tier->armor;
        if (!parsed.exp && super_tier->exp) {
          constexpr double kMoundEternalExpScale = 60.0;
          parsed.exp = static_cast<std::int64_t>(
              std::min<double>(static_cast<double>(std::numeric_limits<std::int64_t>::max() / 4),
                               static_cast<double>(*super_tier->exp) * kMoundEternalExpScale));
        }
        for (const auto& [key, value] : super_tier->attributes) {
          parsed.attributes.try_emplace(key, value);
        }
      }
      const auto& eternal = mob.rarities[Rarity::eternal];
      const bool inherited_unique = identity.kind == Rarity::unique && eternal.has_value();
      if (inherited_unique) {
        if (!parsed.health) parsed.health = eternal->health;
        if (!parsed.health_min) parsed.health_min = eternal->health_min;
        if (!parsed.health_max) parsed.health_max = eternal->health_max;
        if (!parsed.damage) parsed.damage = eternal->damage;
        if (!parsed.armor) parsed.armor = eternal->armor;
        if (!parsed.exp) parsed.exp = eternal->exp;
        for (const auto& [key, value] : eternal->attributes) {
          parsed.attributes.try_emplace(key, value);
        }
      }
      if (parsed.exported || synthesized_eternal || inherited_unique) {
        mob.rarities[identity.kind] = std::move(parsed);
      }
    }
    auto& index = result.mob_by_kind_[static_cast<std::size_t>(mob.kind)];
    if (index) {
      throw core::JsonError("Duplicate catalog mob identity");
    }
    index = result.mobs_.size();
    result.mobs_.push_back(std::move(mob));
  }

  std::filesystem::path behavior_path = behaviors;
  if (behavior_path.empty()) {
    behavior_path = path.parent_path().parent_path() / "behaviors" / "behaviors.json";
  }
  result.load_behaviors(behavior_path);
  return result;
}

std::size_t WorldCatalog::exported_mob_count() const {
  return static_cast<std::size_t>(std::count_if(mobs_.begin(), mobs_.end(), [](const auto& mob) {
    return mob.status == CatalogStatus::exported;
  }));
}

std::size_t WorldCatalog::gap_mob_count() const {
  return mobs_.size() - exported_mob_count();
}

core::ShopRules WorldCatalog::effective_shop_rules(const core::GameplayTuning& tuning) const {
  core::ShopRules rules;
  for (const auto& petal : petals_) {
    const auto type = client_petal(petal.kind);
    core::ShopPetalRules shop;
    shop.magic = petal.magic;
    std::array<bool, 4> native_shoppable{};
    bool running_shoppable{};
    const bool has_default_price = petal.premium_price.has_value() && *petal.premium_price > 0.0;
    for (int tier = 0; tier <= 7; ++tier) {
      const auto& row = petal.rarities[static_cast<Rarity>(tier)];
      if (row && row->has_shoppable) running_shoppable = row->shoppable;
      if (tier >= 4 && row && running_shoppable && has_default_price) {
        native_shoppable[static_cast<std::size_t>(tier - 4)] = true;
      }
    }
    const auto custom = tuning.shop_petal_multipliers.find(type);
    const bool has_custom = custom != tuning.shop_petal_multipliers.end();
    const auto rarity_override = tuning.shop_petal_rarity_prices.find(type);
    const bool has_rarity_override = rarity_override != tuning.shop_petal_rarity_prices.end();
    const float multiplier =
        has_custom ? static_cast<float>(custom->second)
                   : static_cast<float>(petal.premium_price.value_or(0.0));
    for (int tier = 0; tier < static_cast<int>(core::shop_rarity_count); ++tier) {
      const auto r_idx = static_cast<std::size_t>(tier);
      const auto& row = petal.rarities[static_cast<Rarity>(tier)];
      if (!row) continue;
      const bool is_random_tier = tier >= 4 && tier <= 7;
      const auto random_slot = is_random_tier ? static_cast<std::size_t>(tier - 4) : 0u;
      if (has_rarity_override && rarity_override->second[r_idx].has_value()) {
        const std::uint32_t exact = *rarity_override->second[r_idx];
        if (exact >= 1) {
          shop.prices[r_idx] = exact;
          if (is_random_tier) {
            shop.random_eligible[random_slot] =
                native_shoppable[random_slot] || tuning.custom_priced_petals_in_random_shop;
          }
        }
        continue;
      }
      if (multiplier <= 0.0f) continue;
      if (is_random_tier && !has_custom && !native_shoppable[random_slot]) continue;
      const double raw = std::floor(
          static_cast<double>(tuning.shop_rarity_base_prices[r_idx]) *
          static_cast<double>(multiplier));
      if (raw >= 1.0 && raw <= static_cast<double>(std::numeric_limits<std::uint32_t>::max())) {
        shop.prices[r_idx] = static_cast<std::uint32_t>(raw);
        if (is_random_tier) {
          shop.random_eligible[random_slot] =
              native_shoppable[random_slot] ||
              (has_custom && tuning.custom_priced_petals_in_random_shop);
        }
      }
    }
    rules.emplace(type, shop);
  }
  return rules;
}

std::shared_ptr<const core::ShopRules> WorldCatalog::cached_effective_shop_rules(
    std::uint64_t cache_id, const core::GameplayTuning& tuning) const {
  if (cache_id != 0 && effective_shop_cache_) {
    std::lock_guard lock(effective_shop_cache_->mutex);
    if (effective_shop_cache_->cache_id == cache_id && effective_shop_cache_->rules) {
      return effective_shop_cache_->rules;
    }
  }
  auto computed = std::make_shared<const core::ShopRules>(effective_shop_rules(tuning));
  if (cache_id != 0 && effective_shop_cache_) {
    std::lock_guard lock(effective_shop_cache_->mutex);
    effective_shop_cache_->cache_id = cache_id;
    effective_shop_cache_->rules = computed;
  }
  return computed;
}

const PetalDefinition* WorldCatalog::find_petal(Petal kind) const {
  const auto index = static_cast<std::size_t>(kind);
  if (index >= petal_by_kind_.size() || !petal_by_kind_[index]) {
    return nullptr;
  }
  return &petals_[*petal_by_kind_[index]];
}

const MobDefinition* WorldCatalog::find_mob(Mob kind) const {
  const auto index = static_cast<std::size_t>(kind);
  if (index >= mob_by_kind_.size() || !mob_by_kind_[index]) {
    return nullptr;
  }
  return &mobs_[*mob_by_kind_[index]];
}

const PetalDefinition& WorldCatalog::petal(Petal kind) const {
  const auto* value = find_petal(kind);
  if (value == nullptr) {
    throw std::invalid_argument("Unknown catalog petal enum");
  }
  return *value;
}

const MobDefinition& WorldCatalog::mob(Mob kind) const {
  const auto* value = find_mob(kind);
  if (value == nullptr) {
    throw std::invalid_argument("Unknown catalog mob enum");
  }
  return *value;
}

const MobBehavior& WorldCatalog::mob_behavior(Mob kind) const {
  static const MobBehavior empty{};
  const auto index = static_cast<std::size_t>(kind);
  return index < mob_behaviors_.size() ? mob_behaviors_[index] : empty;
}

const PetalBehavior& WorldCatalog::petal_behavior(Petal kind) const {
  static const PetalBehavior empty{};
  const auto index = static_cast<std::size_t>(kind);
  return index < petal_behaviors_.size() ? petal_behaviors_[index] : empty;
}

std::size_t WorldCatalog::defined_mob_behaviors() const {
  return static_cast<std::size_t>(std::count_if(mob_behaviors_.begin(), mob_behaviors_.end(),
                                                [](const auto& entry) { return entry.defined; }));
}

std::size_t WorldCatalog::defined_petal_behaviors() const {
  return static_cast<std::size_t>(std::count_if(petal_behaviors_.begin(), petal_behaviors_.end(),
                                                [](const auto& entry) { return entry.defined; }));
}

}  // namespace florr::world
