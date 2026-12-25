#pragma once

#include "core/shop_rules.hpp"
#include "world/behavior_types.hpp"
#include "world/catalog_types.hpp"

#include <array>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace florr::world {

// One resolved rarity row of a petal. `raw` stays sparse in the JSON package
// for evidence. Omitted top-level scalars inherit their last exported value.
// An omitted tooltip inherits the entire preceding group; an explicit tooltip
// replaces that group, keeping genuinely absent health/damage attributes absent.
// Empty Unique deltas inherit Eternal rules without becoming exported or droppable.
struct PetalRarityRules {
  Rarity rarity{Rarity::common};
  bool exported{};
  bool droppable{};
  bool shoppable{};
  bool has_droppable{};
  bool has_shoppable{};
  std::optional<double> health;
  std::optional<double> damage;
  std::optional<double> damage_alone;
  std::optional<std::array<double, 4>> health4;
  std::optional<std::array<double, 4>> damage4;
  std::optional<std::array<double, 2>> damage_range;
  std::optional<double> heal;
  std::optional<double> heal_per_second;
  std::optional<double> duration_seconds;
  std::optional<double> radius;
  std::optional<double> reload_seconds;
  std::optional<double> activation_seconds;
  std::optional<double> num_copies;
  std::optional<double> spawn_mana_cost;
  // Numeric tooltip attributes exactly as exported (poison, bounces, ...).
  std::map<std::string, double, std::less<>> attributes;
};

struct PetalDefinition {
  Petal kind{Petal::none};
  std::string name;
  double simulation_radius{16};
  std::optional<double> premium_price;
  bool stackable{true};
  bool passive{};
  bool magic{};
  RarityTable<PetalRarityRules> rarities;
};

struct MobRarityRules {
  Rarity rarity{Rarity::common};
  bool exported{};
  std::optional<double> health;
  std::optional<double> health_min;
  std::optional<double> health_max;
  std::optional<double> damage;
  std::optional<double> armor;
  std::optional<double> exp;
  std::map<std::string, double, std::less<>> attributes;
};

struct MobDropDefinition {
  double base_chance{};
  Petal petal{Petal::none};
  std::array<std::array<double, rarity_count>, rarity_count> chances{};
  Petal magic_petal{Petal::none};
  std::optional<Rarity> magic_min_rarity;
  std::array<std::array<std::array<double, rarity_count>, rarity_count>, rarity_count>
      magic_chances{};

  [[nodiscard]] std::optional<Rarity> roll(Rarity mob_rarity, double sample) const;
  [[nodiscard]] std::optional<std::pair<Petal, Rarity>>
  reward(Rarity mob_rarity, double sample, std::optional<Rarity> magic_cap = {}) const;
};

// Accepts either a row pointer or a rarity table entry.
inline double rarity_attribute(const auto& row, std::string_view key, double fallback) {
  if (!row) {
    return fallback;
  }
  const auto found = row->attributes.find(key);
  return found == row->attributes.end() ? fallback : found->second;
}

struct MobDefinition {
  Mob kind{Mob::none};
  std::string name;
  CatalogStatus status{CatalogStatus::name_only};
  MobRole role{MobRole::mob};
  double simulation_radius{30};
  double simulation_radius_min{30};
  double simulation_radius_max{30};
  RarityTable<MobRarityRules> rarities;
  std::vector<MobDropDefinition> drops;
};

// Immutable current-build content catalog loaded from data/catalog/catalog.json.
// The package is evidence-bound by the exact file SHA-256, but behavior fields
// marked LOCAL-CHOICE in the JSON are development choices, not official rules.
//
// `behaviors` is the wiki-derived AI/ability table (data/behaviors/behaviors.json).
// It is required and must cover every content identity. The default path is
// the sibling behaviors/behaviors.json package.
class WorldCatalog {
 public:
  [[nodiscard]] static WorldCatalog load(const std::filesystem::path& path,
                                         const std::filesystem::path& behaviors = {});

  [[nodiscard]] const std::string& schema() const { return schema_; }
  [[nodiscard]] const std::string& version() const { return version_; }
  [[nodiscard]] const std::string& client_build() const { return client_build_; }
  [[nodiscard]] bool rift_mode() const { return rift_mode_; }
  [[nodiscard]] const std::string& sha256() const { return sha256_; }
  // Keep the validated startup package for policy responses without reopening
  // the catalog or rebuilding its JSON for each client.
  [[nodiscard]] const std::string& json() const { return json_; }
  [[nodiscard]] std::size_t petal_count() const { return petals_.size(); }
  [[nodiscard]] std::size_t mob_count() const { return mobs_.size(); }
  [[nodiscard]] std::size_t exported_mob_count() const;
  [[nodiscard]] std::size_t gap_mob_count() const;

  [[nodiscard]] const std::vector<PetalDefinition>& petals() const { return petals_; }
  [[nodiscard]] const std::vector<MobDefinition>& mobs() const { return mobs_; }
  [[nodiscard]] const PetalDefinition* find_petal(Petal kind) const;
  [[nodiscard]] const MobDefinition* find_mob(Mob kind) const;
  [[nodiscard]] const PetalDefinition& petal(Petal kind) const;
  [[nodiscard]] const MobDefinition& mob(Mob kind) const;

  // Invalid/sentinel identities return an empty record.
  [[nodiscard]] const MobBehavior& mob_behavior(Mob kind) const;
  [[nodiscard]] const PetalBehavior& petal_behavior(Petal kind) const;
  [[nodiscard]] std::size_t defined_mob_behaviors() const;
  [[nodiscard]] std::size_t defined_petal_behaviors() const;

  [[nodiscard]] const core::ShopRules& shop_rules() const { return shop_rules_; }

 private:
  void load_behaviors(const std::filesystem::path& path);
  std::string schema_;
  std::string version_;
  std::string client_build_;
  std::string sha256_;
  std::string json_;
  bool rift_mode_{};
  std::vector<PetalDefinition> petals_;
  std::vector<MobDefinition> mobs_;
  // Keep package order for enumeration. Indices survive catalog copies and moves.
  std::array<std::optional<std::size_t>, detail::kind_extent(petal_registry)> petal_by_kind_{};
  std::array<std::optional<std::size_t>, detail::kind_extent(mob_registry)> mob_by_kind_{};
  std::vector<PetalBehavior> petal_behaviors_;
  std::vector<MobBehavior> mob_behaviors_;
  core::ShopRules shop_rules_;
};

}  // namespace florr::world
