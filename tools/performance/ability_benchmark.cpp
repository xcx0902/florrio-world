#include "world/world_instance.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
namespace core = florr::core;
namespace w = florr::world;
using Clock = std::chrono::steady_clock;

struct Options {
  std::string scenario = "homing";
  std::size_t background = 4000, sources = 64, ticks = 300, warmup = 50;
  std::size_t rarity = 6;
  double minimum_seconds{};
};

Options options(int argc, char** argv) {
  Options result;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (++i == argc) throw std::invalid_argument("Missing value for " + arg);
    const std::string value = argv[i];
    if (arg == "--scenario") result.scenario = value;
    else if (arg == "--min-seconds") result.minimum_seconds = std::stod(value);
    else {
      std::size_t consumed{};
      const auto number = std::stoull(value, &consumed);
      if (consumed != value.size() || value.starts_with('-')) {
        throw std::invalid_argument("Invalid count: " + value);
      }
      if (arg == "--background") result.background = number;
      else if (arg == "--sources") result.sources = number;
      else if (arg == "--ticks") result.ticks = number;
      else if (arg == "--warmup") result.warmup = number;
      else if (arg == "--rarity") result.rarity = number;
      else throw std::invalid_argument("Unknown option: " + arg);
    }
  }
  if (result.background > 16000 || result.sources > 512 || result.sources == 0 ||
      result.ticks == 0 || result.ticks > 100000 || result.warmup > 10000 || result.rarity > 7 ||
      !std::isfinite(result.minimum_seconds) ||
      result.minimum_seconds < 0 || result.minimum_seconds > 120) {
    throw std::invalid_argument("Workload exceeds fixture bounds");
  }
  return result;
}

double milliseconds(Clock::duration duration) {
  return std::chrono::duration<double, std::milli>(duration).count();
}

w::GardenMap fixture_map() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"ability-benchmark",
    "source":{"sha256":"fixture"},
    "grid":{"width":1024,"height":1024,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":65536,"maxY":65536},
    "playableRegion":{"minX":0,"minY":0,"maxX":65536,"maxY":65536},
    "spawn":[60000,60000],"collision":[],"spawnAreas":[],
    "checkpoints":[],"warps":[],
    "respawnAreas":[{"x":59000,"y":59000,"width":2000,"height":2000,
                    "center":[60000,60000]}]
  })");
}

core::Vec2 source_point(std::size_t index) {
  return {40000 + static_cast<double>(index % 16) * 1000,
          20000 + static_cast<double>(index / 16) * 1000};
}

void freeze(w::WorldInstance& world, core::EntityId entity, bool shock = false) {
  auto* value = world.profile(entity);
  if (!value) throw std::runtime_error("Missing fixture entity");
  value->damage = 0;
  value->status.slow_factor = 0;
  value->status.slow_until = 1e9;
  value->status.invulnerable_until = 1e9;
  if (shock) value->status.shock_until = 1e9;
}

core::EntityId target(w::WorldInstance& world, core::Vec2 position,
                      core::LifeId owner_life = {}) {
  const auto entity = world.spawn_mob(w::Mob::rock, position, 4, 1e9);
  freeze(world, entity, true);
  if (owner_life.valid()) {
    world.profile(entity)->owner = core::AccountId(1);
    world.profile(entity)->owner_life = owner_life;
  }
  return entity;
}

w::Petal petal_kind(std::string_view scenario) {
  if (scenario == "petal-basic") return w::Petal::basic;
  if (scenario == "petal-laser") return w::Petal::laser;
  if (scenario == "petal-powder") return w::Petal::powder;
  if (scenario == "petal-compass" || scenario == "petal-compass-super") return w::Petal::compass;
  if (scenario == "petal-clay") return w::Petal::clay;
  if (scenario == "petal-cog") return w::Petal::cog;
  throw std::invalid_argument("Unknown petal scenario");
}

void mound_population(const Options& opts, std::shared_ptr<const w::WorldCatalog> catalog,
                      const std::filesystem::path& root) {
  const int variant = 5 - std::clamp(static_cast<int>(opts.rarity) - 2, 0, 4);
  const auto map = std::make_shared<const w::GardenMap>(w::GardenMap::load(
      root / ("data/maps/world/ant_hole" + std::to_string(variant) + ".compiled.json")));
  std::vector<double> samples;
  std::size_t failures{};
  for (std::size_t i = 0; i < opts.warmup + opts.ticks; ++i) {
    w::WorldInstance world(core::WorldInstanceId(100 + i), map, 100 + i, catalog);
    const auto before = Clock::now();
    const bool success = world.populate_termite_mound(*w::rarity_from_client(opts.rarity));
    const double ms = milliseconds(Clock::now() - before);
    if (i < opts.warmup) continue;
    samples.push_back(ms);
    if (!success) ++failures;
  }
  double sum{};
  for (const double sample : samples) sum += sample;
  std::sort(samples.begin(), samples.end());
  std::cout << std::fixed << std::setprecision(6)
            << "{\"scenario\":\"mound-populate\",\"rarity\":" << opts.rarity
            << ",\"trials\":" << samples.size() << ",\"failures\":" << failures
            << ",\"meanMs\":" << sum / samples.size()
            << ",\"p50Ms\":" << samples[(samples.size() - 1) / 2]
            << ",\"maxMs\":" << samples.back() << "}\n";
  if (failures) throw std::runtime_error("Mound population failed");
}

void run(const Options& opts) {
  const auto root = std::filesystem::path(WORLD_SOURCE_ROOT);
  auto catalog = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(root / "data/catalog/catalog.json"));
  if (opts.scenario == "mound-populate") {
    mound_population(opts, catalog, root);
    return;
  }
  w::WorldInstance world(core::WorldInstanceId(99), fixture_map(), 17, catalog);
  world.enqueue_loadout(core::AccountId(1), {});
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(.03);
  const auto* player = world.players().find_account(core::AccountId(1));
  if (!player || player->phase != florr::sim::PlayerPhase::alive) {
    throw std::runtime_error("Fixture player failed to join");
  }
  const auto owner_life = player->life;
  const auto owner_body = player->body;
  freeze(world, owner_body);
  for (std::size_t i = 0; i < opts.background; ++i) {
    target(world, {1000 + static_cast<double>(i % 128) * 100,
                   1000 + static_cast<double>(i / 128) * 100});
  }

  std::vector<core::EntityId> sources;
  std::unique_ptr<w::WorldInstance> evacuating;
  const auto evacuation_point = source_point(0);
  const auto add_projectiles = [&] {
    sources.clear();
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto entity = world.spawn_entity(w::EntityKind::projectile, "fixture-missile",
                                             source_point(i), 4, 1);
      auto* value = world.profile(entity);
      value->hostile = true;
      value->native_projectile_type = 11;
      value->lifetime = opts.scenario == "expire" ? .001 : 1e9;
      value->homing = opts.scenario == "homing";
      value->effect_radius = 500;
      sources.push_back(entity);
    }
  };
  if (opts.scenario == "mound-evacuate-blocked") {
    const auto blocker = world.spawn_mob(w::Mob::termite_overmind,
                                        evacuation_point, 720, 1e9);
    freeze(world, blocker, true);
    evacuating = std::make_unique<w::WorldInstance>(
        core::WorldInstanceId(98), fixture_map(), 18, catalog);
    for (std::size_t i = 0; i < opts.sources; ++i) {
      sources.push_back(evacuating->spawn_mob_from_catalog(
          w::Mob::termite_baby, w::Rarity::common, source_point(i)));
    }
  } else if (opts.scenario == "homing" || opts.scenario == "projectile" ||
      opts.scenario == "expire") {
    add_projectiles();
  } else if (opts.scenario.starts_with("petal-")) {
    if (opts.sources > 64) throw std::invalid_argument("Petal fixtures allow at most 64 players");
    const auto kind = petal_kind(opts.scenario);
    const auto rarity = opts.scenario == "petal-compass-super" ? w::Rarity::super
        : kind == w::Petal::compass ? w::Rarity::ultra : w::Rarity::common;
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto account = core::AccountId(i + 2);
      const auto connection = core::ConnectionId(i + 2);
      w::Loadout loadout{};
      for (std::size_t slot = 0; slot < 5; ++slot) loadout[slot] = {kind, rarity};
      world.enqueue_loadout(account, loadout);
      world.enqueue_join(account, connection);
      world.step(.03);
      const auto* equipped = world.players().find_account(account);
      if (!equipped || equipped->phase != florr::sim::PlayerPhase::alive) {
        throw std::runtime_error("Petal fixture player failed to join");
      }
      world.bodies().find(equipped->body)->position = source_point(i);
      freeze(world, equipped->body);
      sources.push_back(equipped->body);
    }
  } else {
    w::Mob kind{};
    if (opts.scenario == "mecha-search" || opts.scenario == "mecha-retained") {
      kind = w::Mob::mecha_flower;
    } else if (opts.scenario == "barrel-open" || opts.scenario == "barrel-closed") {
      kind = w::Mob::barrel;
    } else if (opts.scenario == "crab-active" || opts.scenario == "crab-idle") {
      kind = w::Mob::crab_mecha;
    } else if (opts.scenario == "summon-search") {
      kind = w::Mob::ant_baby;
    } else {
      throw std::invalid_argument("Unknown ability scenario");
    }
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto position = source_point(i);
      const auto entity = world.spawn_mob_from_catalog(kind, w::Rarity::common, position);
      freeze(world, entity);
      sources.push_back(entity);
      if (opts.scenario == "summon-search") {
        world.profile(entity)->owner = core::AccountId(1);
        world.profile(entity)->owner_life = owner_life;
      }
      if (opts.scenario == "mecha-retained" || opts.scenario == "crab-active") {
        target(world, position + core::Vec2{350, 0},
               opts.scenario == "crab-active" ? owner_life : core::LifeId{});
      }
      if (opts.scenario == "barrel-open") {
        world.profile(entity)->status.invulnerable_until = 0;
        const auto shot = world.spawn_entity(w::EntityKind::projectile, "fixture-hit",
            position, 1, 1, core::AccountId(1), owner_life);
        world.profile(shot)->damage = 10;
        world.profile(shot)->lifetime = .1;
      }
    }
    world.step(.03);
    for (const auto entity : sources) {
      if (opts.scenario == "barrel-open" &&
          !(world.view(entity)->mob_flags & 2)) {
        throw std::runtime_error("Barrel aura was not activated");
      }
    }
  }
  std::vector<double> samples;
  const auto simulate = [&] {
    if (evacuating) {
      if (evacuating->evacuate_termite_mound(world, evacuation_point, {}) ||
          evacuating->bodies().size() != opts.sources) {
        throw std::runtime_error("Blocked evacuation did not retain every survivor");
      }
    } else {
      world.step(.03);
    }
  };
  const auto measured_at = [&] {
    for (std::size_t i = 0; i < opts.warmup; ++i) {
      if (opts.scenario == "expire" && i > 0) add_projectiles();
      simulate();
    }
    return Clock::now();
  }();
  const auto expected_entities = world.bodies().size() -
      (opts.scenario == "expire" && opts.warmup == 0 ? opts.sources : 0);
  const auto cpu_at = std::clock();
  double cpu_ms{};
  do {
    if (opts.scenario == "expire" && (opts.warmup > 0 || !samples.empty())) add_projectiles();
    const auto before_cpu = std::clock();
    const auto before = Clock::now();
    simulate();
    samples.push_back(milliseconds(Clock::now() - before));
    cpu_ms += 1000.0 * static_cast<double>(std::clock() - before_cpu) / CLOCKS_PER_SEC;
    if (world.bodies().size() != expected_entities) {
      throw std::runtime_error("Fixture entity count changed during measurement");
    }
  } while (samples.size() < opts.ticks ||
           std::chrono::duration<double>(Clock::now() - measured_at).count() <
               opts.minimum_seconds);
  const double loop_cpu_ms = 1000.0 * static_cast<double>(std::clock() - cpu_at) / CLOCKS_PER_SEC;
  double sum{};
  std::size_t over_budget{};
  for (const double sample : samples) {
    sum += sample;
    if (sample > 30) ++over_budget;
  }
  std::sort(samples.begin(), samples.end());
  const auto percentile = [&](double p) {
    return samples[static_cast<std::size_t>(std::ceil(p * samples.size())) - 1];
  };
  std::size_t laser_events{};
  for (const auto& event : world.events()) {
    if (event.tick == world.tick() && event.type == "mob-laser") ++laser_events;
  }
  if (opts.scenario == "crab-active" && laser_events != opts.sources) {
    throw std::runtime_error("Not every Crab was firing during measurement");
  }
  std::size_t active_petals{}, homing_projectiles{}, open_barrels{};
  world.bodies().for_each([&](const auto& body) {
    const auto* value = world.profile(body.id);
    if (value->kind == w::EntityKind::petal) ++active_petals;
    if (value->kind == w::EntityKind::projectile && value->homing) ++homing_projectiles;
    if (value->mob == w::Mob::barrel && (world.view(body.id)->mob_flags & 2)) ++open_barrels;
  });
  if (opts.scenario == "barrel-open" && open_barrels != opts.sources) {
    throw std::runtime_error("Not every Barrel remained open");
  }
  std::cout << std::fixed << std::setprecision(6)
            << "{\"scenario\":\"" << opts.scenario << "\",\"background\":" << opts.background
            << ",\"operation\":\"" << (evacuating ? "evacuate" : "step") << '"'
            << ",\"sources\":" << opts.sources << ",\"ticks\":" << samples.size()
            << ",\"warmup\":" << opts.warmup << ",\"stepMs\":30"
            << ",\"entities\":" << world.bodies().size()
            << ",\"activePetals\":" << active_petals
            << ",\"homingProjectiles\":" << homing_projectiles
            << ",\"openBarrels\":" << open_barrels
            << ",\"lastTickLaserEvents\":" << laser_events
            << ",\"meanMs\":" << sum / samples.size()
            << ",\"p50Ms\":" << percentile(.5) << ",\"p95Ms\":" << percentile(.95)
            << ",\"p99Ms\":" << percentile(.99) << ",\"maxMs\":" << samples.back()
            << ",\"cpuMeanMs\":" << cpu_ms / samples.size()
            << ",\"loopCpuMs\":" << loop_cpu_ms << ",\"over30Ms\":" << over_budget
            << "}\n";
}
}  // namespace

int main(int argc, char** argv) {
  try {
    run(options(argc, argv));
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
