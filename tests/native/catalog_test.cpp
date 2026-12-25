#include "app/startup.hpp"
#include "catalog/build_info.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"
#include "core/npc_rules.hpp"

#include <cstdlib>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace core = florr::core;
namespace app = florr::app;
namespace w = florr::world;

namespace {
static_assert(!std::is_invocable_v<decltype(&w::WorldCatalog::petal),
                                  const w::WorldCatalog&, const char*>);
static_assert(!std::is_invocable_v<decltype(&w::WorldCatalog::petal),
                                  const w::WorldCatalog&, w::Mob>);
static_assert(!std::is_invocable_v<decltype(&w::WorldCatalog::mob),
                                  const w::WorldCatalog&, unsigned>);

int failures{};
void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL " << message << '\n';
  }
}
template <class F>
void rejects(F&& action, const std::string& message) {
  bool rejected{};
  try {
    action();
  } catch (const std::exception&) {
    rejected = true;
  }
  check(rejected, message);
}

void enum_contracts(const w::WorldCatalog& catalog) {
  check(w::client_petal(w::Petal::basic) == 1 && w::client_petal(w::Petal::rose) == 5 &&
            w::client_petal(w::Petal::magic_leaf) == 85 &&
            w::client_mob(w::Mob::spider_hel) == 58 &&
            w::client_rarity(w::Rarity::unique) == 9,
        "typed identities retain the current client ids, including the mob gap");
  check(!w::petal_from_client(0) && !w::petal_from_client(119) &&
            !w::mob_from_client(57) && !w::mob_from_client(85) &&
            !w::rarity_from_client(-1) && !w::rarity_from_client(10),
        "boundary conversion refuses absent, debug and out-of-range ids");
  check(catalog.petal(w::Petal::leaf).name == catalog.petal(w::Petal::magic_leaf).name &&
            catalog.petal(w::Petal::leaf).kind != catalog.petal(w::Petal::magic_leaf).kind,
        "shared display names cannot alias distinct petal enums");
  check(catalog.mob(w::Mob::centipede_body).role == w::MobRole::segment &&
            catalog.mob(w::Mob::crystal).status == w::CatalogStatus::name_only &&
            !catalog.mob(w::Mob::crystal).rarities[w::Rarity::common] &&
            catalog.petal(w::Petal::basic).rarities[w::Rarity::unique].has_value(),
        "enum lookup preserves name-only mobs and resolves empty Unique deltas");
  rejects([&] { (void)catalog.petal(w::Petal::none); }, "none is not a catalog petal");
  rejects([&] { (void)catalog.mob(static_cast<w::Mob>(57)); },
          "an explicitly cast debug mob enum cannot enter the catalog");
  check(!catalog.mob_behavior(static_cast<w::Mob>(57)).defined &&
            !catalog.mob_behavior(static_cast<w::Mob>(85)).defined &&
            !catalog.petal_behavior(static_cast<w::Petal>(119)).defined,
        "sparse and out-of-range behavior IDs return empty definitions");
  rejects([&] { (void)catalog.petal(w::Petal::basic).rarities[static_cast<w::Rarity>(10)]; },
          "rarity table refuses an explicitly cast out-of-range enum");
}

void behavior_parameters() {
  w::MobBehavior mob;
  const std::string name = "aggroRadius";
  mob.mechanics.set(name, 0);
  mob.mechanics.set("packageExtension", 12);
  check(mob.mechanic("aggroRadius", 1) == 0 && mob.mechanic(name, 1) == 0 &&
            mob.mechanic("chaseSpeed", 2) == 2 && mob.mechanic("packageExtension") == 12,
        "literal and runtime keys distinguish zero, absent and extension values");
  w::PetalBehavior petal;
  petal.params.set("speed", 5);
  check(petal.param("speed") == 5 && petal.param("packageExtension", 7) == 7,
        "petal parameters have their own keys and fallback");
}

void drop_chance_contract(const w::WorldCatalog& catalog) {
  const auto& rock = catalog.mob(w::Mob::rock).drops;
  const auto& stone = rock.at(0);
  const auto& heavy = rock.at(1);
  const auto& moon = rock.at(2);
  // Values observed by calling the frozen client's f1293 with each petal ID.
  check(stone.petal == w::Petal::rock &&
            std::abs(stone.chances[0][0] - 0.4548939922912994) < 1e-9 &&
            std::abs(stone.chances[0][1] - 0.10140069520870065) < 1e-9,
        "baseChance expands into petal-tier chances");
  check(stone.roll(w::Rarity::common, 0.2) == w::Rarity::common &&
            stone.roll(w::Rarity::common, 0.5) == w::Rarity::unusual &&
            !stone.roll(w::Rarity::common, 0.9),
        "a low-rarity roll can return different rewards or no reward");
  check(!heavy.roll(w::Rarity::common, 0.0) && !moon.roll(w::Rarity::epic, 0.0) &&
            moon.roll(w::Rarity::super, 0.01) == w::Rarity::ultra &&
            !moon.roll(w::Rarity::super, 0.03),
        "each petal keeps its actual droppable tier mask");
}

void summon_buff_catalog_contract(const app::StartupIdentity& original) {
  const auto root = std::filesystem::path(WORLD_SOURCE_ROOT) / "data";
  const auto path = root / "catalog/summon-buff.json";
  const auto selected = app::load_identity(root, false, path);
  check(original.catalog_path == root / "catalog/catalog.json" &&
            selected.catalog_path == path && !selected.content->rift_mode(),
        "World keeps its original default and can select the summon-buff catalog");
  check(selected.content->sha256() ==
                core::sha256_hex(core::read_text_file(path, 4 * 1024 * 1024)) &&
            selected.content->sha256() != original.content->sha256(),
        "selected catalog identity hashes its own exact file");
  for (const auto& petal : original.content->petals()) {
    const bool boosted = petal.kind == w::Petal::stick || petal.kind == w::Petal::magic_stick ||
                         petal.kind == w::Petal::beetle_egg || petal.kind == w::Petal::ant_egg;
    for (const auto& tier : w::rarity_registry) {
      const auto& before = petal.rarities[tier.kind];
      const auto& after = selected.content->petal(petal.kind).rarities[tier.kind];
      check(before.has_value() == after.has_value(), "catalog selection preserves rarity support");
      if (!before || !after) continue;
      check(before->health == after->health && before->damage == after->damage &&
                before->reload_seconds == after->reload_seconds,
            "summon-buff preserves petal body and reload stats");
      check(before->attributes.size() == after->attributes.size(),
            "summon-buff preserves the petal attribute set");
      for (const auto& [name, value] : before->attributes) {
        const double scale = boosted && (name == "mob_health" || name == "mob_damage") ? 1.3 : 1;
        check(std::abs(after->attributes.at(name) - value * scale) < 1e-6,
              "only four sources' summon health and damage change across all ten tiers");
      }
    }
  }
  const auto health = core::parse_json(app::health_record(selected));
  check(health.at("catalog").at("sha256").as_string() == selected.content->sha256(),
        "health identifies the selected catalog");
  rejects([&] { (void)app::load_identity(root, true, path); },
          "Rift refuses World catalog overrides");
  rejects([&] { (void)app::load_identity(root, false, root / "catalog/rift.json"); },
          "World refuses a Rift catalog");
  rejects([&] { (void)app::load_identity(root, false, root / "catalog/missing.json"); },
          "a missing override fails instead of silently falling back");
}

void balance_catalog_contract(const app::StartupIdentity& original) {
  const auto root = std::filesystem::path(WORLD_SOURCE_ROOT) / "data";
  const auto selected = app::load_identity(root, false, root / "catalog/balance.json");
  const auto& catalog = *selected.content;
  check(catalog.version().ends_with("-balance") &&
            catalog.sha256() == core::sha256_hex(catalog.json()) &&
            catalog.json() == core::read_text_file(selected.catalog_path, 4 * 1024 * 1024),
        "balance policy retains the complete validated startup package and its identity");
  for (const auto kind : {w::Petal::stick, w::Petal::magic_stick}) {
    for (const auto& tier : w::rarity_registry) {
      const auto& before = original.content->petal(kind).rarities[tier.kind];
      const auto& after = catalog.petal(kind).rarities[tier.kind];
      check(before && after && after->health == before->health && after->damage == before->damage &&
                after->attributes.at("mob_health") == 2 * before->attributes.at("mob_health") &&
                after->attributes.at("mob_damage") == 2 * before->attributes.at("mob_damage"),
            "only the independent balance catalog doubles Stick summons, including Unique");
    }
  }
  for (const auto& tier : w::rarity_registry) {
    const auto& before = original.content->petal(w::Petal::jelly).rarities[tier.kind];
    const auto& jelly = catalog.petal(w::Petal::jelly).rarities[tier.kind];
    const auto& mark = catalog.petal(w::Petal::mark).rarities[tier.kind];
    check(before && jelly && jelly->reload_seconds == 5.0 && before->reload_seconds == 10.0 &&
              jelly->attributes.at("knockback") == 3 * before->attributes.at("knockback"),
          "balance Jelly rules resolve the 5s reload and triple knockback for every rarity");
    check(mark && mark->attributes.at("lock_in_hel") == 300,
          "balance Marks confine for five minutes at every rarity");
  }
  const auto& eternal_mark = original.content->petal(w::Petal::mark).rarities[w::Rarity::eternal];
  check(eternal_mark->attributes.at("lock_in_hel") == 3600,
        "loading balance does not mutate the original catalog or its Mark duration");
}

void rift_catalog_contract(const w::WorldCatalog& world) {
  const auto root = std::filesystem::path(WORLD_SOURCE_ROOT);
  const auto catalog = w::WorldCatalog::load(root / "data/catalog/rift.json",
                                            root / "data/behaviors/behaviors.json");
  check(!world.rift_mode() && catalog.rift_mode(),
        "Rift and World catalogs retain independent mode identities");
  const auto& basic = catalog.petal(w::Petal::basic).rarities[w::Rarity::mythic];
  const auto& rose = catalog.petal(w::Petal::rose).rarities[w::Rarity::mythic];
  const auto& root_petal = catalog.petal(w::Petal::root).rarities[w::Rarity::mythic];
  const auto& bee = catalog.mob(w::Mob::bee).rarities[w::Rarity::mythic];
  check(basic->health == 36 && basic->damage == 36 &&
            rose->attributes.at("heal") == 27 && root_petal->attributes.at("flower_armor") == 9,
        "Rift petal stats come from the client's Rift constructors");
  check(std::abs(bee->health.value() - 1632.9599609375) < 1e-9 &&
            bee->damage == 180 && bee->armor == 3,
        "Rift mob health, damage and armor differ from World");
  const auto& crown = catalog.petal(w::Petal::pharaoh_crown).rarities[w::Rarity::mythic];
  check(crown && !crown->exported && crown->duration_seconds == 6 &&
            crown->activation_seconds == 1,
        "Rift special Mythic rewards resolve sparse native deltas without inventing export flags");
  const auto provenance = core::parse_json(core::read_text_file(
      root / "data/catalog/rift-exports/provenance.json", 1024 * 1024));
  std::size_t compared{};
  for (const auto& witness : provenance.at("petalDropWitness").items()) {
    const auto mob = w::mob_from_client(witness.at("mob").as_integer()).value();
    const auto petal = w::petal_from_client(witness.at("petal").as_integer()).value();
    const auto& drops = catalog.mob(mob).drops;
    const w::MobDropDefinition* drop{};
    for (const auto& candidate : drops) {
      if (candidate.petal == petal) drop = &candidate;
    }
    check(drop && drop->base_chance == witness.at("baseChance").as_number(),
          "Rift drop witness matches its exported mob and base chance");
    if (!drop) continue;
    for (std::size_t mob_tier = 0; mob_tier < w::rarity_count; ++mob_tier) {
      for (std::size_t petal_tier = 0; petal_tier < w::rarity_count; ++petal_tier) {
        const auto expected = witness.at("chances").at(mob_tier).at(petal_tier).as_number();
        check(std::abs(drop->chances[mob_tier][petal_tier] - expected) < 1e-9,
              "Rift drop chances agree with the original petal-specific calculator");
        ++compared;
      }
    }
  }
  check(compared == 800, "Rift witnesses cover eight drops at every mob and petal rarity");
  for (const auto& mob : catalog.mobs()) {
    for (const auto& drop : mob.drops) {
      for (const auto& row : drop.chances) {
        for (std::size_t tier = w::client_rarity(w::Rarity::ultra);
             tier < w::rarity_count; ++tier) {
          check(row[tier] == 0, "ordinary Rift drops are capped at Mythic for every mob rarity");
        }
      }
    }
  }
  const auto& light = catalog.mob(w::Mob::ladybug).drops.at(0);
  check(light.petal == w::Petal::light &&
            light.chances[w::client_rarity(w::Rarity::common)]
                         [w::client_rarity(w::Rarity::mythic)] > 0,
        "even Common Rift mobs can drop Mythic petals");
  const auto& moon = catalog.mob(w::Mob::rock).drops.at(2);
  check(moon.petal == w::Petal::moon && !moon.roll(w::Rarity::common, 0.5) &&
            moon.roll(w::Rarity::common, 0) == w::Rarity::mythic,
        "World Ultra-only Moon becomes a Mythic-only Rift drop");
}

void petal_reload_contract(const w::WorldCatalog& catalog) {
  check(catalog.petal(w::Petal::orange).rarities[w::Rarity::ultra]->num_copies == 3 &&
            catalog.petal(w::Petal::dahlia).rarities[w::Rarity::ultra]->num_copies == 3,
        "whole-row deltas preserve unchanged native multi-petal counts");
  check(catalog.petal(w::Petal::bubble).rarities[w::Rarity::super]->health == 1 &&
            !catalog.petal(w::Petal::root).rarities[w::Rarity::super]->health &&
            !catalog.petal(w::Petal::basil).rarities[w::Rarity::super]->health,
        "missing tooltips inherit while present tooltips replace the entire attribute set");
  check(catalog.petal(w::Petal::rose).rarities[w::Rarity::ultra]->activation_seconds == 1.5,
        "unchanged activationTime survives the client export delta compression");
  const auto selected = core::parse_json(core::read_text_file(
      std::string(WORLD_SOURCE_ROOT) + "/data/client.json", 64 * 1024));
  const auto source = core::read_text_file(
      std::string(WORLD_SOURCE_ROOT) + "/reference/" +
          selected.at("build").as_string().substr(0, 8) + "/exports/petals.jsonl",
      8 * 1024 * 1024);
  std::size_t offset{};
  std::size_t checked{};
  while (offset < source.size()) {
    const auto end = source.find('\n', offset);
    const auto record = core::parse_json(source.substr(offset, end - offset));
    const auto kind = w::petal_from_client(record.at("id").as_integer()).value();
    const auto& definition = catalog.petal(kind);
    std::optional<double> expected;
    for (const auto& identity : w::rarity_registry) {
      const auto& raw = record.at("rarities").at(identity.client_id);
      const auto& rules = definition.rarities[identity.kind];
      if (!rules) continue;
      if (const auto* reload = raw.find("reloadTime")) {
        expected = reload->as_number() / 1000.0;
      }
      check(rules->reload_seconds == expected,
            std::string(w::petal_sid(kind)) + "/" + std::string(identity.sid) +
                " resolves recharge from the latest explicit client reloadTime");
      check(expected.has_value() || definition.passive,
            "only passive petals lack an exported recharge duration");
      if (rules->exported) ++checked;
    }
    if (end == std::string::npos) break;
    offset = end + 1;
  }
  check(checked == 1030, "recharge audit covers every exported petal rarity");
  check(catalog.petal(w::Petal::square).rarities[w::Rarity::rare]->reload_seconds == 60 &&
            catalog.petal(w::Petal::square).rarities[w::Rarity::unique]->reload_seconds == 3600,
        "Square inherits its reload across empty client deltas");
  for (const auto kind : {w::Petal::basic, w::Petal::sawblade}) {
    check(catalog.petal(kind).rarities[w::Rarity::eternal]->reload_seconds == 2.5,
          "Basic and Sawblade both recharge in 2.5 seconds at higher rarities");
  }
  check(catalog.petal(w::Petal::bubble).rarities[w::Rarity::super]->reload_seconds == .25 &&
            catalog.petal(w::Petal::bubble).rarities[w::Rarity::eternal]->reload_seconds == 0,
        "explicit rarity overrides, including zero, replace inherited recharge times");
  check(catalog.petal(w::Petal::ankh).rarities[w::Rarity::common]->reload_seconds == 256 &&
            catalog.petal(w::Petal::ankh).rarities[w::Rarity::eternal]->reload_seconds == 1 &&
            catalog.petal(w::Petal::basic).rarities[w::Rarity::unique]->reload_seconds == 2.5,
        "rarity-specific durations and Unique recharge inheritance remain intact");
}

void unique_petal_contract(const w::WorldCatalog& catalog) {
  std::size_t inherited{};
  for (const auto& petal : catalog.petals()) {
    const auto& unique = petal.rarities[w::Rarity::unique];
    const auto& eternal = petal.rarities[w::Rarity::eternal];
    if (!eternal || (unique && unique->exported)) continue;
    check(unique.has_value(), std::string(w::petal_sid(petal.kind)) +
                                  " resolves the native empty Unique delta");
    if (!unique) continue;
    ++inherited;
    check(unique->rarity == w::Rarity::unique && !unique->exported &&
              !unique->droppable && !unique->shoppable &&
              !unique->has_droppable && !unique->has_shoppable,
          "resolved Unique rows retain the original export and acquisition flags");
    check(unique->health == eternal->health && unique->damage == eternal->damage &&
              unique->heal == eternal->heal &&
              unique->heal_per_second == eternal->heal_per_second &&
              unique->duration_seconds == eternal->duration_seconds &&
              unique->radius == eternal->radius &&
              unique->reload_seconds == eternal->reload_seconds &&
              unique->activation_seconds == eternal->activation_seconds &&
              unique->num_copies == eternal->num_copies &&
              unique->spawn_mana_cost == eternal->spawn_mana_cost &&
              unique->attributes == eternal->attributes,
          std::string(w::petal_sid(petal.kind)) +
              " inherits the full preceding native rules for an empty Unique delta");
  }
  check(inherited > 100, "Unique inheritance covers the normal petal catalog");
  for (const auto& recipe : core::assembler_recipes) {
    for (const auto& output : recipe.outputs) {
      if (output.count == 0) break;
      const auto kind = w::petal_from_client(output.type).value();
      check(catalog.petal(kind).rarities[w::Rarity::unique].has_value(),
            std::string(w::petal_sid(kind)) + " has an equippable Unique Assembler output");
    }
  }
  const auto& mjolnir = catalog.petal(w::Petal::mjolnir).rarities[w::Rarity::unique];
  check(mjolnir && mjolnir->exported && mjolnir->health == 328050 &&
            mjolnir->reload_seconds == 8 && mjolnir->num_copies == 1 && !mjolnir->damage &&
            mjolnir->attributes.at("damage_lightning") == 328050,
        "explicit Unique Mjolnir stats override the preceding Fragment rules");
  const auto& crown = catalog.petal(w::Petal::champion_crown).rarities[w::Rarity::unique];
  check(crown && !crown->exported && crown->attributes.at("limit") == 25,
        "Rift reward Crown resolves its sole native stat row at Unique rarity");
}

void unique_mob_contract(const w::WorldCatalog& catalog) {
  std::size_t inherited{};
  for (const auto& mob : catalog.mobs()) {
    const auto& eternal = mob.rarities[w::Rarity::eternal];
    const auto& unique = mob.rarities[w::Rarity::unique];
    if (!eternal) continue;
    check(unique.has_value(), std::string(w::mob_sid(mob.kind)) + " resolves missing Unique stats");
    if (!unique || unique->exported) continue;
    ++inherited;
    check(unique->rarity == w::Rarity::unique && unique->health == eternal->health &&
              unique->health_min == eternal->health_min && unique->health_max == eternal->health_max &&
              unique->damage == eternal->damage && unique->armor == eternal->armor &&
              unique->exp == eternal->exp && unique->attributes == eternal->attributes,
          std::string(w::mob_sid(mob.kind)) + " copies all missing Unique fields from Eternal");
  }
  check(inherited > 60, "Unique fallback covers the mob catalog");
  const auto& jellyfish = catalog.mob(w::Mob::jellyfish).rarities[w::Rarity::unique];
  const auto& pharaoh = catalog.mob(w::Mob::beetle_pharaoh).rarities[w::Rarity::unique];
  check(jellyfish->attributes.at("bounces") == 20 && pharaoh->attributes.at("undead_duration") == 10,
        "explicit Unique mechanics override their Eternal values");
}

void malformed_enum_packages() {
  struct TemporaryDirectory {
    std::filesystem::path path =
        std::filesystem::temp_directory_path() /
        ("world-catalog-enums-" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    TemporaryDirectory() { std::filesystem::create_directory(path); }
    ~TemporaryDirectory() {
      std::error_code ignored;
      std::filesystem::remove_all(path, ignored);
    }
  } temporary;
  const auto original = core::read_text_file(
      std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json", 8 * 1024 * 1024);
  const auto path = temporary.path / "catalog.json";
  const auto behavior_path = std::filesystem::path(WORLD_SOURCE_ROOT) / "data/behaviors/behaviors.json";
  const auto reject_edit = [&](const std::string& before, const std::string& after,
                               const std::string& message) {
    auto text = original;
    const auto offset = text.find(before);
    if (offset == std::string::npos) throw std::runtime_error("Missing catalog test anchor");
    text.replace(offset, before.size(), after);
    {
      std::ofstream file(path);
      file << text;
      if (!file) throw std::runtime_error("Cannot write malformed catalog fixture");
    }
    rejects([&] { (void)w::WorldCatalog::load(path, behavior_path); }, message);
  };
  reject_edit("\"sid\": \"basic\"", "\"sid\": \"rose\"",
              "petal sid/id mismatch is rejected");
  reject_edit("\"id\": 2,\n      \"sid\": \"light\"",
              "\"id\": 1,\n      \"sid\": \"basic\"",
              "duplicate typed petal identity is rejected even with matching coverage counts");
  reject_edit("\"id\": 58,\n      \"sid\": \"spider_hel\"",
              "\"id\": 57,\n      \"sid\": \"dummy\"",
              "debug mob 57 cannot replace a real registry entry");
  reject_edit("\"type\": 1", "\"type\": 119", "unknown drop petal id is rejected");
  reject_edit("\"key\": \"common\"", "\"key\": \"unknown\"",
              "rarity declaration must match the enum registry");
  reject_edit("\"rarity\": 0", "\"rarity\": 10", "out-of-range rarity row is rejected");
  reject_edit("\"role\": \"mob\"", "\"role\": \"unknown\"",
              "unknown role enum is rejected");
  reject_edit("\"status\": \"exported\"", "\"status\": \"unknown\"",
              "unknown catalog status enum is rejected");
  reject_edit("\"schema\": \"world.content-catalog/1\"",
              "\"schema\": \"world.content-catalog/1\", \"mode\": \"unknown\"",
              "unknown catalog mode is rejected");
  std::ofstream(path) << original;
  rejects([&] { (void)w::WorldCatalog::load(path); }, "missing behavior package is rejected");
  const auto incomplete = temporary.path / "behaviors.json";
  std::ofstream(incomplete) << R"({"schema":"world.behaviors/1","version":"test","mobs":{},"petals":{}})";
  rejects([&] { (void)w::WorldCatalog::load(path, incomplete); },
          "incomplete behavior package is rejected");
}

void compiled_map_requires_object_identity_and_shape() {
  const auto load = [](std::string_view id, std::string_view shape) {
    return w::GardenMap::load_from_text(std::string(R"({
      "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
      "grid":{"width":1,"height":1,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":512,"maxY":512},
      "playableRegion":{"minX":0,"minY":0,"maxX":512,"maxY":512},
      "spawn":[256,256],"collision":[],"spawnAreas":[],"checkpoints":[],"respawnAreas":[],
      "warps":[{"name":"entry","kind":"warp_destination","x":300,"y":300)") +
      std::string(id) + std::string(shape) + "}]}");
  };
  constexpr std::string_view id = R"(,"id":"fixture/1/1")";
  constexpr std::string_view shape = R"(,"shape":{"kind":"point","points":[[300,300]]})";
  check(load(id, shape).warps().front().shape.contains({300, 300}, 0),
        "compiled point uses the supplied geometry");
  rejects([&] { (void)load("", shape); }, "missing object id is rejected");
  rejects([&] { (void)load(id, ""); }, "missing object shape is rejected");
}

}  // namespace

int main() {
  try {
    const auto root = std::string(WORLD_SOURCE_ROOT) + "/data";
    const auto identity = app::load_identity(root);
    check(identity.client.build.size() == 40, "client build identity is a 40-hex build");
    check(identity.client.manifest_sha256.size() == 64, "manifest digest is a full SHA-256");
    check(identity.rules.identity().id == "world-rules", "rules package id");
    check(identity.rules.identity().sha256.size() == 64, "rules digest is a full SHA-256");
    check(identity.garden && identity.garden->map_id() == "garden", "Garden identity from current index");
    check(identity.runtime_map_sha256.size() == 64 && !identity.garden_path.empty(),
          "compiled map asset is recorded");
    check(identity.garden && identity.garden->collision_shapes().size() == 3345,
          "compiled Garden collision is loaded");
    check(identity.garden->source_sha256() ==
              "798fd4992eb4b2889904cc51da754e9f7c573966803e0142c882fa4f9d163184",
          "Garden source digest matches the frozen TMJ");
    check(identity.content && identity.content->petal_count() == 118 &&
              identity.content->mob_count() == 83,
          "content catalog carries all 118 petals and 83 mob ids");
    check(identity.content->exported_mob_count() == 73 &&
              identity.content->gap_mob_count() == 10,
          "content catalog keeps 73 exported mobs plus 10 named gaps");
    check(identity.content->petal(w::Petal::basic).kind == w::Petal::basic &&
              identity.content->mob(w::Mob::rock).kind == w::Mob::rock,
          "content catalog resolves typed petal/mob identities");
    check(identity.content->find_mob(w::Mob::crystal) != nullptr &&
              !w::mob_from_sid("dummy") && !w::mob_from_client(57),
          "crystal is counted as a mob while the debug dummy is excluded");
    check(identity.content->sha256().size() == 64,
          "content catalog identity hashes the exact catalog file");
    enum_contracts(*identity.content);
    behavior_parameters();
    drop_chance_contract(*identity.content);
    summon_buff_catalog_contract(identity);
    balance_catalog_contract(identity);
    rift_catalog_contract(*identity.content);
    petal_reload_contract(*identity.content);
    unique_petal_contract(*identity.content);
    unique_mob_contract(*identity.content);
    malformed_enum_packages();
    compiled_map_requires_object_identity_and_shape();

    // The rules package must declare every cadence it is used for, and unknown
    // values must stay explicitly absent instead of becoming zero.
    check(identity.intervals.simulation_step == core::milliseconds(30),
          "simulation step from rules");
    check(identity.intervals.publish == core::milliseconds(30), "publish cadence from rules");
    check(identity.rules.numeric_parameter("combat.attack_radius") == 130,
          "host rules retain the calibrated Desert attack radius");
    check(identity.max_catch_up_steps == 8, "catch-up cap from rules");
    check(identity.rules.parameter("coordinates.tileToSimulationUnits").value.has_value() &&
              *identity.rules.parameter("coordinates.tileToSimulationUnits").value == 512.0,
          "Garden tile scale is measured");
    check(identity.rules.parameter("coordinates.tileToSimulationUnits").status == "MEASURED",
          "Garden tile scale cites its measurement");
    check(!identity.rules.unknowns().empty(), "rules package lists residual unknowns");
    const auto mapping = identity.rules.coordinate_mapping();
    check(mapping.tile_to_sim_scale.status == core::ScaleStatus::measured,
          "coordinate mapping carries the measured tile scale");
    check(mapping.tile_to_sim(core::TilePosition{1, 1}) == core::Vec2{512, 512},
          "tile conversion uses the TMJ 512-unit grid");

    // A LOCAL-CHOICE parameter must explain itself; a MEASURED one must cite
    // evidence. Both rules are enforced at load time.
    check(identity.rules.parameter("simulation.stepMs").status == "LOCAL-CHOICE",
          "development cadence is labelled LOCAL-CHOICE");
    check(!identity.rules.parameter("simulation.stepMs").note.empty(),
          "LOCAL-CHOICE cadence carries a rationale");

    // Startup and health records are real JSON with the identity the host logs.
    const auto startup = core::parse_json(app::startup_record(identity));
    check(startup.at("event").as_string() == "startup", "startup record event");
    check(startup.at("build").as_string() == identity.client.build, "startup record build");
    check(!startup.at("revision").as_string().empty(), "startup record revision");
    check(startup.at("rules").at("sha256").as_string() == identity.rules.identity().sha256,
          "startup record rules digest");
    check(startup.at("map").at("sha256").as_string() == identity.runtime_map_sha256,
          "startup record map digest");
    check(startup.at("map").at("status").as_string() == "compiled",
          "startup record map status");
    check(startup.at("map").at("collisionPolygons").as_integer() == 3345,
          "startup record collision count");
    check(startup.at("coordinateScale").at("tileToSimulation").as_string() == "MEASURED",
          "startup record records the measured coordinate scale");
    check(startup.at("simulation").at("stepMs").as_integer() == 30 &&
              startup.at("simulation").at("publishMs").as_integer() == 30,
          "startup record simulation and publish cadence");
    check(startup.at("client").at("manifestSha256").as_string() ==
              identity.client.manifest_sha256,
          "startup record client manifest digest");
    check(startup.at("catalog").at("petals").as_integer() == 118 &&
              startup.at("catalog").at("mobs").as_integer() == 83,
          "startup record exposes catalog coverage");

    const auto health = core::parse_json(app::health_record(identity));
    check(health.at("build").as_string() == identity.client.build, "health record build");
    check(health.at("rules").at("id").as_string() == "world-rules", "health record rules id");
    check(!health.find("connections"), "health record exposes no session internals");

    // Package identity is the digest of the exact bytes, so an edit anywhere
    // changes it. Loading the same file twice must be stable.
    const auto again = app::load_identity(root);
    check(again.rules.identity().sha256 == identity.rules.identity().sha256,
          "rules identity is stable across loads");
    const auto rules_text = core::read_text_file(root + "/rules/rules.json");
    check(core::sha256_hex(rules_text) == identity.rules.identity().sha256,
          "rules identity hashes the exact file bytes");

    // Broken packages are rejected instead of starting with partial identity.
    rejects([&] { app::load_identity(root + "/missing"); }, "missing data root refused");
    rejects([] { core::parse_json("{,}"); }, "malformed JSON refused");

    check(identity.world_index_sha256.size() == 64 && identity.enabled_map_count == 11,
          "current map index identity includes dynamically generated maps");
    check(!health.find("stage"), "health does not expose historical milestone labels");

    check(!florr::catalog::build_info().revision.empty(), "build info revision is rendered");
    check(!florr::catalog::build_info().build_type.empty(), "build info build type is rendered");
  } catch (const std::exception& error) {
    std::cerr << "catalog test threw: " << error.what() << '\n';
    return 1;
  }
  if (failures != 0) {
    std::cerr << failures << " catalog failure(s)\n";
    return 1;
  }
  std::cout << "catalog contracts passed\n";
  return 0;
}
