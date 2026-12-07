#include "app/startup.hpp"
#include "catalog/build_info.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"

#include <cstdlib>
#include <chrono>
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
            !catalog.petal(w::Petal::basic).rarities[w::Rarity::unique],
        "enum lookup preserves name-only mobs and sparse rarity slots");
  check(catalog.starting_petals() == std::vector(5, w::Petal::basic),
        "package sids become typed loadout entries");
  rejects([&] { (void)catalog.petal(w::Petal::none); }, "none is not a catalog petal");
  rejects([&] { (void)catalog.mob(static_cast<w::Mob>(57)); },
          "an explicitly cast debug mob enum cannot enter the catalog");
  rejects([&] { (void)catalog.petal(w::Petal::basic).rarities[static_cast<w::Rarity>(10)]; },
          "rarity table refuses an explicitly cast out-of-range enum");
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
      ++checked;
    }
    if (end == std::string::npos) break;
    offset = end + 1;
  }
  check(checked == 1030, "recharge audit covers every exported petal rarity");
  for (const auto kind : {w::Petal::basic, w::Petal::sawblade}) {
    check(catalog.petal(kind).rarities[w::Rarity::eternal]->reload_seconds == 2.5,
          "Basic and Sawblade both recharge in 2.5 seconds at higher rarities");
  }
  check(catalog.petal(w::Petal::bubble).rarities[w::Rarity::super]->reload_seconds == .25 &&
            catalog.petal(w::Petal::bubble).rarities[w::Rarity::eternal]->reload_seconds == 0,
        "explicit rarity overrides, including zero, replace inherited recharge times");
  check(catalog.petal(w::Petal::ankh).rarities[w::Rarity::common]->reload_seconds == 256 &&
            catalog.petal(w::Petal::ankh).rarities[w::Rarity::eternal]->reload_seconds == 1 &&
            !catalog.petal(w::Petal::basic).rarities[w::Rarity::unique],
        "rarity-specific durations and absent rarity rows remain intact");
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
    rejects([&] { (void)w::WorldCatalog::load(path); }, message);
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
  reject_edit("\"effect\": \"contact\"", "\"effect\": \"unknown\"",
              "unknown effect enum is rejected");
  reject_edit("\"ai\": \"stationary\"", "\"ai\": \"unknown\"",
              "unknown ai enum is rejected");
  reject_edit("\"role\": \"mob\"", "\"role\": \"unknown\"",
              "unknown role enum is rejected");
  reject_edit("\"status\": \"exported\"", "\"status\": \"unknown\"",
              "unknown catalog status enum is rejected");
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
    check(identity.map.identity.id == "garden", "map package id");
    check(identity.map.status == "compiled", "Garden map is compiled");
    check(identity.map.compiled_sha256 && identity.map.compiled_path, "compiled map asset is recorded");
    check(identity.garden && identity.garden->collision_shapes().size() == 3345,
          "compiled Garden collision is loaded");
    check(identity.map.source_sha256 ==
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
    drop_chance_contract(*identity.content);
    petal_reload_contract(*identity.content);
    malformed_enum_packages();

    // The rules package must declare every cadence it is used for, and unknown
    // values must stay explicitly absent instead of becoming zero.
    check(identity.intervals.simulation_step == core::milliseconds(30),
          "simulation step from rules");
    check(identity.intervals.publish == core::milliseconds(30), "publish cadence from rules");
    check(identity.rules.numeric_parameter("combat.attack_radius") == 130,
          "host rules retain the calibrated Desert attack radius");
    check(identity.intervals.save_batch == core::milliseconds(5000), "save cadence from rules");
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
    check(startup.at("map").at("sha256").as_string() == identity.map.identity.sha256,
          "startup record map digest");
    check(startup.at("map").at("status").as_string() == "compiled",
          "startup record map status");
    check(startup.at("map").at("collisionPolygons").as_integer() == 3345,
          "startup record collision count");
    check(startup.at("coordinateScale").at("tileToSimulation").as_string() == "MEASURED",
          "startup record records the measured coordinate scale");
    check(startup.at("simulation").at("stepMs").as_integer() == 30,
          "startup record cadence");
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

    check(identity.map.compiled_sha256.has_value(), "compiled map digest is present");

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
