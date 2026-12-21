#include "app/world_router.hpp"
#include "core/hash.hpp"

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
#include <thread>
#include <vector>

namespace {
namespace core = florr::core;
namespace w = florr::world;
using Clock = std::chrono::steady_clock;

struct Options {
  std::size_t worlds = 8, threads = 8, background = 2000, honey = 32, ticks = 100, warmup = 10;
  bool callbacks = true;
};

Options options(int argc, char** argv) {
  Options result;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (++i == argc) throw std::invalid_argument("Missing value for " + arg);
    const std::string value = argv[i];
    std::size_t consumed{};
    const auto number = std::stoull(value, &consumed);
    if (consumed != value.size() || value.starts_with('-')) {
      throw std::invalid_argument("Invalid count: " + value);
    }
    if (arg == "--worlds") result.worlds = number;
    else if (arg == "--threads") result.threads = number;
    else if (arg == "--background") result.background = number;
    else if (arg == "--honey") result.honey = number;
    else if (arg == "--ticks") result.ticks = number;
    else if (arg == "--warmup") result.warmup = number;
    else if (arg == "--callbacks" && number <= 1) result.callbacks = number != 0;
    else throw std::invalid_argument("Unknown option or invalid value: " + arg);
  }
  if (result.worlds == 0 || result.worlds > 8 || result.threads > 64 ||
      result.background > 4000 || result.honey == 0 || result.honey > 128 ||
      result.ticks == 0 || result.ticks > 10000 || result.warmup > 1000) {
    throw std::invalid_argument("Workload exceeds fixture bounds");
  }
  return result;
}

w::GardenMap fixture_map(std::size_t index) {
  return w::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":"callback-)" + std::to_string(index) +
      R"(","source":{"sha256":"fixture"},
      "grid":{"width":1024,"height":1024,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":65536,"maxY":65536},
      "playableRegion":{"minX":0,"minY":0,"maxX":65536,"maxY":65536},
      "spawn":[60000,60000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":59000,"y":59000,"width":2000,"height":2000,
      "center":[60000,60000],
      "shape":{"kind":"rectangle","points":[[59000,59000],[61000,59000],[61000,61000],[59000,61000]]}}]})");
}

void freeze(w::WorldInstance& world, core::EntityId entity) {
  auto* value = world.profile(entity);
  value->damage = 0;
  value->status.slow_factor = 0;
  value->status.slow_until = 1e9;
  value->status.invulnerable_until = 1e9;
}

void populate(w::WorldInstance& world, const Options& opts, std::size_t ordinal) {
  for (std::size_t i = 0; i < 2; ++i) {
    const auto account = core::AccountId(ordinal * 2 + i + 1);
    world.enqueue_loadout(account, {});
    world.enqueue_join(account, core::ConnectionId(account.value()));
  }
  world.step(.03);
  // Two enemy-owned summons request the same read-only squad data each tick.
  // Create them first so the callback precedes the expensive Honey pass.
  for (std::size_t i = 0; i < 2; ++i) {
    const auto account = core::AccountId(ordinal * 2 + i + 1);
    const auto* player = world.players().find_account(account);
    if (!player || player->phase != florr::sim::PlayerPhase::alive) {
      throw std::runtime_error("Fixture player failed to join");
    }
    freeze(world, player->body);
    const auto entity = world.spawn_mob(w::Mob::ant_baby, {40000 + 100.0 * i, 20000}, 4, 1e9);
    freeze(world, entity);
    world.profile(entity)->owner = account;
    world.profile(entity)->owner_life = player->life;
  }
  for (std::size_t i = 0; i < opts.background; ++i) {
    const auto entity = world.spawn_mob(w::Mob::ant_baby,
        {1000 + 100.0 * (i % 128), 1000 + 100.0 * (i / 128)}, 4, 1e9);
    freeze(world, entity);
  }
  for (std::size_t i = 0; i < opts.honey; ++i) {
    const auto entity = world.spawn_entity(w::EntityKind::petal, "fixture-honey",
        {40000 + 1000.0 * (i % 16), 30000 + 1000.0 * (i / 16)}, 10, 50);
    auto* value = world.profile(entity);
    value->petal = w::Petal::honey;
    value->effect_radius = 220;
    value->lifetime = 1e9;
  }
  world.step(.03);
}

void run(const Options& opts) {
  const auto root = std::filesystem::path(WORLD_SOURCE_ROOT);
  const auto catalog = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(root / "data/catalog/catalog.json"));
  w::WorldInstance primary(core::WorldInstanceId(1), fixture_map(0), 1, catalog);
  florr::app::WorldRouter router(primary, catalog, opts.threads);
  for (std::size_t i = 1; i < opts.worlds; ++i) {
    router.register_map(std::make_shared<const w::GardenMap>(fixture_map(i)));
    if (!router.restore_map(core::AccountId(1000 + i), "callback-" + std::to_string(i))) {
      throw std::runtime_error("Could not activate fixture map");
    }
  }
  std::size_t ordinal{}, callback_calls{};
  for (const auto& [name, instance] : router.worlds()) {
    (void)name;
    populate(*instance, opts, ordinal++);
    instance->map().prepare_navigation();
    if (opts.callbacks) {
      instance->set_squad_handler([&](core::AccountId) {
        ++callback_calls;
        return std::vector<core::AccountId>{};
      });
    }
  }
  for (std::size_t i = 0; i < opts.warmup; ++i) router.step(.03);
  std::vector<double> samples;
  double cpu_ms{}, sum{};
  for (std::size_t i = 0; i < opts.ticks; ++i) {
    const auto cpu_start = std::clock();
    const auto start = Clock::now();
    router.step(.03);
    const double ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
    cpu_ms += 1000.0 * static_cast<double>(std::clock() - cpu_start) / CLOCKS_PER_SEC;
    samples.push_back(ms);
    sum += ms;
    for (const auto& [name, instance] : router.worlds()) {
      (void)name;
      if (instance->bodies().size() != opts.background + opts.honey + 4) {
        throw std::runtime_error("Fixture entity count changed");
      }
    }
  }
  // Both AI target validation and the contact pass read each owner's squad.
  const auto expected = opts.callbacks ? 4 * opts.worlds * (opts.warmup + opts.ticks) : 0;
  if (callback_calls != expected) {
    throw std::runtime_error("Unexpected callback count: " + std::to_string(callback_calls) +
                             " != " + std::to_string(expected));
  }
  std::sort(samples.begin(), samples.end());
  std::cout << std::fixed << std::setprecision(6)
            << "{\"worlds\":" << opts.worlds << ",\"threads\":" << router.simulation_threads()
            << ",\"workers\":" << router.worker_threads()
            << ",\"hardwareThreads\":" << std::thread::hardware_concurrency()
            << ",\"callbacks\":" << (opts.callbacks ? "true" : "false")
            << ",\"backgroundPerWorld\":" << opts.background << ",\"honeyPerWorld\":" << opts.honey
            << ",\"ticks\":" << opts.ticks << ",\"warmup\":" << opts.warmup
            << ",\"callbackCalls\":" << callback_calls
            << ",\"meanMs\":" << sum / samples.size() << ",\"cpuMeanMs\":" << cpu_ms / samples.size()
            << ",\"effectiveCores\":" << cpu_ms / sum
            << ",\"p95Ms\":" << samples[static_cast<std::size_t>(std::ceil(.95 * samples.size())) - 1]
            << ",\"maxMs\":" << samples.back() << ",\"worldDigests\":{";
  bool first = true;
  for (const auto& [name, instance] : router.worlds()) {
    if (!first) std::cout << ',';
    first = false;
    std::cout << std::quoted(name) << ':' << std::quoted(core::sha256_hex(instance->digest()));
  }
  std::cout << "}}\n";
}
}  // namespace

int main(int argc, char** argv) {
  try {
    run(options(argc, argv));
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
