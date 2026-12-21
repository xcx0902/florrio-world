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
  if (result.scenario == "silverfish-carried" &&
      (result.warmup + result.ticks >= 330 || result.minimum_seconds > 0)) {
    throw std::invalid_argument(
        "Keep the carried control below Garbage's first Fly spawn: --warmup 50 --ticks 200");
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
                    "center":[60000,60000],
                    "shape":{"kind":"rectangle","points":[[59000,59000],[61000,59000],[61000,61000],[59000,61000]]}}]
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
  if (scenario == "petal-missile") return w::Petal::missile;
  if (scenario == "petal-stick") return w::Petal::stick;
  if (scenario == "petal-eye-idle" || scenario == "petal-eye-search" ||
      scenario == "petal-eye-chain") return w::Petal::magic_eye;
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
  const bool honey = opts.scenario == "honey-search" || opts.scenario == "honey-idle";
  for (std::size_t i = 0; i < opts.background; ++i) {
    const core::Vec2 position{1000 + static_cast<double>(i % 128) * 100,
                             1000 + static_cast<double>(i / 128) * 100};
    if (honey) {
      // A stationary Rock ignores Honey. Use eligible, immobilized Baby Ants
      // in BOTH arms, far outside every Honey's range, without shocking them.
      const auto entity = world.spawn_mob(w::Mob::ant_baby, position, 4, 1e9);
      freeze(world, entity);
    } else {
      target(world, position);
    }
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
    const bool synchronized = kind == w::Petal::magic_eye || kind == w::Petal::missile ||
                              kind == w::Petal::stick;
    w::Loadout loadout{};
    for (std::size_t slot = 0; slot < 5; ++slot) loadout[slot] = {kind, rarity};
    if (kind == w::Petal::magic_eye) {
      // Magic Eye is non-stackable and requires actual mana. Keep the same
      // one Eye, one regenerating Leaf and three Basics in all three arms.
      for (auto& item : loadout) item = {w::Petal::basic, w::Rarity::common};
      loadout[0] = {kind, rarity};
      loadout[1] = {w::Petal::magic_leaf, w::Rarity::common};
    }
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto account = core::AccountId(i + 2);
      const auto connection = core::ConnectionId(i + 2);
      world.enqueue_loadout(account, synchronized ? w::Loadout{} : loadout);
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
    if (synchronized) {
      for (std::size_t i = 0; i < sources.size(); ++i) {
        world.enqueue_loadout(core::AccountId(i + 2), loadout);
      }
      world.step(.03);
    }
    // Start attack only after all joins, so the initial volley is simultaneous.
    for (std::size_t i = 0; i < sources.size(); ++i) {
      const auto* equipped = world.players().find_account(core::AccountId(i + 2));
      if (opts.scenario == "petal-missile" || opts.scenario == "petal-eye-search" ||
          opts.scenario == "petal-eye-chain") {
        if (!world.enqueue_input(equipped->controller, equipped->life,
                                 {1, florr::sim::input_attack_bit, 0, 0})) {
          throw std::runtime_error("Attack input rejected");
        }
      }
      if (opts.scenario == "petal-eye-chain") {
        for (std::size_t j = 0; j < 7; ++j) {
          target(world, source_point(i) + core::Vec2{200 + 30.0 * j, 0});
        }
      }
    }
  } else if (opts.scenario == "web-sparse" || opts.scenario == "web-dense") {
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto position = source_point(opts.scenario == "web-dense" ? 0 : i);
      const auto entity = world.spawn_entity(w::EntityKind::petal, "fixture-web", position, 60, 1);
      auto* value = world.profile(entity);
      value->petal = w::Petal::electric_web;
      value->native_web = true;
      value->hostile = true;
      value->effect_radius = 60;
      value->lifetime = 1e9;
      sources.push_back(entity);
    }
  } else if (honey) {
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto entity = world.spawn_entity(w::EntityKind::petal, "fixture-honey",
                                             source_point(i), 10, 50);
      auto* value = world.profile(entity);
      value->petal = opts.scenario == "honey-search" ? w::Petal::honey : w::Petal::basic;
      value->effect_radius = 220;
      value->lifetime = 1e9;
      sources.push_back(entity);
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
    } else if (opts.scenario == "silverfish-search" || opts.scenario == "silverfish-carried") {
      kind = w::Mob::silverfish;
    } else if (opts.scenario == "burrow-idle" || opts.scenario == "burrow-shocked") {
      kind = w::Mob::fire_ant_burrow;
    } else {
      throw std::invalid_argument("Unknown ability scenario");
    }
    for (std::size_t i = 0; i < opts.sources; ++i) {
      const auto position = source_point(i);
      const auto entity = world.spawn_mob_from_catalog(kind, w::Rarity::common, position);
      freeze(world, entity, opts.scenario == "burrow-shocked");
      sources.push_back(entity);
      if (opts.scenario == "summon-search") {
        world.profile(entity)->owner = core::AccountId(1);
        world.profile(entity)->owner_life = owner_life;
      }
      if (opts.scenario == "mecha-retained" || opts.scenario == "crab-active") {
        target(world, position + core::Vec2{350, 0},
               opts.scenario == "crab-active" ? owner_life : core::LifeId{});
      }
      if (kind == w::Mob::silverfish) {
        target(world, position + core::Vec2{350, 0}, owner_life);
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
    if (kind == w::Mob::silverfish) {
      for (const auto& body : world.bodies().snapshot()) {
        if (world.profile(body.id)->mob != w::Mob::garbage) continue;
        if (opts.scenario == "silverfish-search") world.erase_entity(body.id);
        else freeze(world, body.id, true);  // Keep bags harmless; their summon timer still runs.
      }
    }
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
  std::size_t minimum_entities = expected_entities, maximum_entities = expected_entities;
  std::size_t action_ticks{}, lightning_arcs{}, launches{}, summons{}, maximum_actions{};
  double action_ms{}, action_cpu_ms{}, maximum_action_ms{};
  do {
    if (opts.scenario == "expire" && (opts.warmup > 0 || !samples.empty())) add_projectiles();
    const auto before_cpu = std::clock();
    const auto before = Clock::now();
    simulate();
    samples.push_back(milliseconds(Clock::now() - before));
    const double step_cpu_ms = 1000.0 * static_cast<double>(std::clock() - before_cpu) / CLOCKS_PER_SEC;
    cpu_ms += step_cpu_ms;
    minimum_entities = std::min(minimum_entities, world.bodies().size());
    maximum_entities = std::max(maximum_entities, world.bodies().size());
    std::size_t actions{};
    for (auto event = world.events().rbegin(); event != world.events().rend() &&
         event->tick == world.tick(); ++event) {
      if (event->is<w::event::LightningArc>()) { ++lightning_arcs; ++actions; }
      if (event->is<w::event::ProjectileLaunched>()) { ++launches; ++actions; }
      if (event->is<w::event::PetalSummon>()) { ++summons; ++actions; }
    }
    if (actions) {
      ++action_ticks;
      action_ms += samples.back();
      action_cpu_ms += step_cpu_ms;
      maximum_action_ms = std::max(maximum_action_ms, samples.back());
      maximum_actions = std::max(maximum_actions, actions);
    }
    if (opts.scenario != "petal-missile" && opts.scenario != "petal-stick" &&
        world.bodies().size() != expected_entities) {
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
    if (event.tick == world.tick() && event.is<w::event::MobLaser>()) ++laser_events;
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
  std::size_t carried_garbage{}, active_eyes{}, placed_honey{};
  world.bodies().for_each([&](const auto& body) {
    const auto* value = world.profile(body.id);
    if (value->mob == w::Mob::garbage && value->projectile_attached) ++carried_garbage;
    if (value->petal == w::Petal::magic_eye) ++active_eyes;
    if (value->petal == w::Petal::honey && !value->orbit) ++placed_honey;
  });
  if (opts.scenario.starts_with("petal-eye-")) {
    if (active_eyes != opts.sources) throw std::runtime_error("Eye fixture has missing active Eyes");
    for (const auto entity : sources) {
      if (!(world.view(entity)->mana > 0)) throw std::runtime_error("Eye fixture has no mana");
    }
    if ((opts.scenario == "petal-eye-chain") != (lightning_arcs > 0)) {
      throw std::runtime_error("Eye fixture discharge does not match scenario");
    }
  }
  if (opts.scenario == "petal-missile" && launches == 0) {
    throw std::runtime_error("Missile fixture did not launch");
  }
  if (opts.scenario == "petal-stick" && maximum_actions != opts.sources * 5) {
    throw std::runtime_error("Stick fixture did not summon a full wave during measurement");
  }
  if ((opts.scenario == "silverfish-carried" && carried_garbage != opts.sources) ||
      (opts.scenario == "silverfish-search" && carried_garbage != 0) ||
      (opts.scenario == "honey-search" && placed_honey != opts.sources)) {
    throw std::runtime_error("Fixture behavior state changed during measurement");
  }
  if (opts.scenario.starts_with("silverfish-")) {
    for (const auto entity : sources) {
      if (!(world.view(entity)->mob_state & 1)) {
        throw std::runtime_error("Silverfish fixture lost its combat target");
      }
    }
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
            << ",\"minEntities\":" << minimum_entities << ",\"maxEntities\":" << maximum_entities
            << ",\"carriedGarbage\":" << carried_garbage << ",\"activeEyes\":" << active_eyes
            << ",\"placedHoney\":" << placed_honey << ",\"lightningArcs\":" << lightning_arcs
            << ",\"launches\":" << launches << ",\"summons\":" << summons
            << ",\"actionTicks\":" << action_ticks
            << ",\"maxActionsPerTick\":" << maximum_actions
            << ",\"actionMeanMs\":" << (action_ticks ? action_ms / action_ticks : 0)
            << ",\"actionCpuMeanMs\":" << (action_ticks ? action_cpu_ms / action_ticks : 0)
            << ",\"actionMaxMs\":" << maximum_action_ms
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
