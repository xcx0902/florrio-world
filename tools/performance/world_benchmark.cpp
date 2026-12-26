#include "app/session.hpp"
#include "app/startup.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/hash.hpp"
#include "core/rng.hpp"
#include "wire/identity.hpp"
#include "wire/protocol.hpp"
#include "world/world_event_debug.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace app = florr::app;
namespace core = florr::core;
namespace sim = florr::sim;
namespace wire = florr::wire;
namespace world = florr::world;
namespace command = wire::protocol::client_command;
namespace transport = wire::protocol::transport;
using Clock = std::chrono::steady_clock;
using Nanoseconds = std::chrono::nanoseconds;

namespace {
struct Options {
  std::string map = "all";
  std::size_t players = 0, ticks = 1000, warmup = 200;
  std::size_t world_threads = 0;
  std::size_t drops_per_player = 0;
  std::uint64_t seed = 1;
  std::uint64_t step_ms = 0, publish_ms = 0;
  double minimum_seconds = 0;
  std::string loadout = "starter", pipeline = "serial";
  bool paced = false;
  bool all_worlds = false, moving = false, distribute = false, random_moving = false;
  bool clustered = false, spread = false;
};

std::uint64_t integer(const std::string& value) {
  std::size_t end{};
  if (value.empty() || value.front() == '-') {
    throw std::invalid_argument("Expected a nonnegative integer");
  }
  const auto result = std::stoull(value, &end);
  if (end != value.size()) {
    throw std::invalid_argument("Invalid integer: " + value);
  }
  return result;
}

Options options(int argc, char** argv) {
  Options result;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--paced") {
      result.paced = true;
    } else if (arg == "--all-worlds") {
      result.all_worlds = true;
    } else if (arg == "--distribute") {
      result.distribute = true;
    } else if (arg == "--clustered") {
      result.clustered = true;
    } else if (arg == "--spread") {
      result.spread = true;
    } else if (arg == "--moving") {
      result.moving = true;
    } else if (arg == "--random-moving") {
      result.moving = result.random_moving = true;
    } else {
      if (++i >= argc) {
        throw std::invalid_argument("Missing value for " + arg);
      }
      const std::string value = argv[i];
      if (arg == "--map") {
        result.map = value;
      } else if (arg == "--pipeline") {
        result.pipeline = value;
      } else if (arg == "--loadout") {
        result.loadout = value;
      } else if (arg == "--players") {
        result.players = integer(value);
      } else if (arg == "--drops-per-player") {
        result.drops_per_player = integer(value);
        if (result.drops_per_player > 80) throw std::invalid_argument("Expected 0..80 drops per player");
      } else if (arg == "--ticks") {
        result.ticks = integer(value);
      } else if (arg == "--warmup") {
        result.warmup = integer(value);
      } else if (arg == "--seed") {
        result.seed = integer(value);
      } else if (arg == "--world-threads") {
        result.world_threads = integer(value);
      } else if (arg == "--step-ms") {
        result.step_ms = integer(value);
        if (!result.step_ms || result.step_ms > 1000) {
          throw std::invalid_argument("Step override must be in 1..1000 ms");
        }
      } else if (arg == "--publish-ms") {
        result.publish_ms = integer(value);
        if (!result.publish_ms || result.publish_ms > 1000) {
          throw std::invalid_argument("Publish override must be in 1..1000 ms");
        }
      } else if (arg == "--min-seconds") {
        std::size_t end{};
        result.minimum_seconds = std::stod(value, &end);
        if (end != value.size() || !std::isfinite(result.minimum_seconds) ||
            result.minimum_seconds < 0) {
          throw std::invalid_argument("Invalid minimum duration");
        }
      } else {
        throw std::invalid_argument("Unknown option: " + arg);
      }
    }
  }
  if (result.players > 1024 || result.ticks == 0 || result.ticks > 10'000'000 ||
      (result.drops_per_player && result.warmup < 5) ||
      result.warmup > 1'000'000 || result.minimum_seconds > 3600 || result.world_threads > 64 ||
      (result.all_worlds && result.map == "all") || (result.distribute && !result.all_worlds) ||
      (result.clustered && result.spread) ||
      (result.pipeline != "serial" && result.pipeline != "frozen" && result.pipeline != "overlap") ||
      (result.loadout != "starter" && result.loadout != "mixed")) {
    throw std::invalid_argument(
        "Invalid workload bounds; --all-worlds requires one --map, "
        "--distribute requires --all-worlds, --drops-per-player requires at least 5 warmup ticks, "
        "--loadout is starter|mixed");
  }
  return result;
}

double milliseconds(Clock::duration elapsed) {
  return std::chrono::duration<double, std::milli>(elapsed).count();
}

struct Distribution {
  std::vector<double> values;
  void add(Clock::duration elapsed) { values.push_back(milliseconds(elapsed)); }
  void print(double budget_ms) const {
    auto sorted = values;
    std::sort(sorted.begin(), sorted.end());
    const auto percentile = [&](double fraction) {
      return sorted[static_cast<std::size_t>(std::ceil(fraction * sorted.size())) - 1];
    };
    std::cout << "{\"meanMs\":"
              << std::accumulate(sorted.begin(), sorted.end(), 0.0) / sorted.size()
              << ",\"p50Ms\":" << percentile(0.50) << ",\"p95Ms\":" << percentile(0.95)
              << ",\"p99Ms\":" << percentile(0.99) << ",\"maxMs\":" << sorted.back()
              << ",\"overBudget\":"
              << std::count_if(sorted.begin(), sorted.end(),
                               [&](double value) { return value > budget_ms; })
              << '}';
  }
};

struct SlowTick {
  std::uint64_t tick{};
  double total_ms{}, simulation_ms{}, projection_ms{}, cpu_ms{};
  std::size_t entities{};
  std::map<std::string, std::size_t> events;
};

// Exercise the real session, reliable input, projection codec and cumulative
// receipts. Client codec/header work stays outside the server receive timer.
struct Client {
  app::Session session;
  wire::Codec codec;
  core::RngStreams movement_rng;
  std::uint32_t sequence{}, epoch{}, tick{};
  std::uint64_t bytes{}, frames{};
  std::size_t next_turn{};
  float random_angle{}, random_distance{};
  core::LifeId previous_life;
  core::WorldInstanceId previous_world;
  core::Vec2 previous_position;
  double distance{};
  Nanoseconds receive_elapsed{};

  Client(app::WorldRouter& router, app::Sessions& sessions, florr::store::Guests& guests,
         const std::string& map, const Options& opts, std::size_t index)
      : session(sessions), movement_rng(opts.seed + index * 0x9e3779b97f4a7c15ULL) {
    const auto token = guests.identify("").token;
    guests.ensure_starter(token);
    guests.save_world_progress(token, {.map_id = map});
    if (opts.loadout == "mixed") {
      const std::array kinds{world::Petal::basic, world::Petal::light, world::Petal::missile,
                             world::Petal::pollen, world::Petal::rose};
      std::vector<florr::store::EquipmentEntry> equipment;
      for (std::size_t slot = 0; slot < kinds.size(); ++slot) {
        const auto type = world::client_petal(kinds[slot]);
        const auto key = "benchmark:" + std::to_string(index) + ":" + std::to_string(slot);
        if (!guests.pickup(token, key, type, 0).committed) {
          throw std::runtime_error("Could not seed benchmark equipment");
        }
        guests.acknowledge_pickup(token, key);
        equipment.push_back({static_cast<std::uint32_t>(slot), type, 0});
      }
      if (!guests.change_equipment(token, "benchmark-loadout",
                                   florr::store::equipment_operation::select_loadout,
                                   equipment).success) {
        throw std::runtime_error("Could not equip benchmark loadout");
      }
    }
    if (guests.equipment(token).size() < 5) {
      throw std::runtime_error("Benchmark players require five equipped petals");
    }
    const auto hello = wire::Writer{}
                           .u8(transport::guest_hello)
                           .cstring(wire::identity_build)
                           .cstring(token)
                           .cstring(wire::identity_build)
                           .bytes;
    observe(send(hello));
    acknowledge();
    // A new document only restores main maps. Place distributed benchmark
    // clients on the other active maps before Ready and sync their home state.
    if (opts.distribute && session.active_world() && session.active_world()->map().map_id() != map) {
      if (!router.select_start_map(session.account(), map)) {
        throw std::runtime_error("Could not select benchmark map " + map);
      }
      observe(session.tick());
      acknowledge();
    }
    if (!session.active_world() || session.active_world()->map().map_id() != map) {
      throw std::runtime_error("Benchmark player entered the wrong map");
    }
    if (opts.clustered) {
      // The ordinary spawn grid has only 128 candidates. Nearby reentry
      // points keep 200 observers together while still checking safe placement.
      auto* instance = session.active_world();
      const core::Vec2 offset{70.0 * static_cast<double>(index % 18) - 200,
                              70.0 * static_cast<double>(index / 18) - 200};
      instance->set_reentry_point(session.account(), instance->map().spawn_point() + offset);
    }
    if (opts.spread) {
      auto* instance = session.active_world();
      const auto& bounds = instance->map().bounds();
      // Deterministic stratified candidates use ordinary safe reentry. This
      // avoids measuring rejected Ready requests at a tiny shared entrance.
      bool placed{};
      for (std::size_t attempt = 0; attempt < 4096; ++attempt) {
        const auto sample = index + attempt * 1031 + 1;
        const auto x = std::fmod(static_cast<double>(sample) * 0.6180339887498949, 1.0);
        const auto y = std::fmod(static_cast<double>(sample) * 0.4142135623730950, 1.0);
        const core::Vec2 candidate{std::lerp(bounds.min_x + 32, bounds.max_x - 32, x),
                                   std::lerp(bounds.min_y + 32, bounds.max_y - 32, y)};
        if (const auto point = instance->available_transfer_point(session.account(), candidate)) {
          instance->set_reentry_point(session.account(), *point);
          placed = true;
          break;
        }
      }
      if (!placed) throw std::runtime_error("No safe benchmark position in " + map);
    }
    request(command::ready, {1});
  }

  app::Result send(const app::Bytes& body) {
    const auto encoded = codec.encode_client(body);
    const auto start = Clock::now();
    auto result = session.receive(encoded);
    receive_elapsed += Clock::now() - start;
    if (result.close) {
      throw std::runtime_error("Benchmark session closed: " + result.reason);
    }
    return result;
  }

  void observe(const app::Result& result) {
    if (result.close) {
      throw std::runtime_error("Benchmark projection closed: " + result.reason);
    }
    for (const auto& encoded : result.frames) {
      bytes += encoded.size();
      ++frames;
      const auto decoded = codec.decode_server(encoded);
      wire::Reader reader(decoded);
      if (reader.u8() == transport::world_snapshot) {
        epoch = reader.varuint();
        tick = reader.varuint();
      }
    }
  }

  void acknowledge() {
    observe(send(
        wire::Writer{}.u8(transport::client_world_receipt).varuint(epoch).varuint(tick).bytes));
  }

  void request(std::uint32_t id, const app::Bytes& payload) {
    auto body = wire::Writer{}.varuint(++sequence).varuint(id).append(payload).bytes;
    for (std::size_t i = 0; i < body.size(); ++i) {
      body[i] ^= wire::reliable_payload_key[i & 255];
    }
    observe(send(wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes));
  }

  void input(std::size_t step, std::size_t index, const Options& opts) {
    if (opts.random_moving && step >= next_turn) {
      random_angle = static_cast<float>(movement_rng.unit(core::RngStream::effects) *
                                         2 * std::acos(-1.0));
      random_distance = static_cast<float>(80 + 100 * movement_rng.unit(core::RngStream::effects));
      next_turn = step + 10 + movement_rng.below(core::RngStream::effects, 40);
    }
    const float angle = opts.random_moving ? random_angle
        : static_cast<float>(step) * 0.015f + static_cast<float>(index);
    request(command::input, wire::Writer{}
                                .u8(sim::input_baseline_bit | sim::input_attack_bit)
                                .f32(angle)
                                .f32(opts.moving ? (opts.random_moving ? random_distance : 100) : 0)
                                .u8(255)
                                .f32(1)
                                .bytes);
  }

  bool sample_movement(const world::WorldInstance* instance) {
    const auto* player = instance->players().find_account(session.account());
    const auto* body = player ? instance->bodies().find(player->body) : nullptr;
    if (!body || player->phase != sim::PlayerPhase::alive) {
      previous_life = {};
      return false;
    }
    if (previous_world == instance->id() && previous_life == player->life)
      distance += (body->position - previous_position).length();
    previous_world = instance->id();
    previous_life = player->life;
    previous_position = body->position;
    return true;
  }
};

struct WorldLoad {
  std::size_t initial_players{}, min_alive{1024};
  std::uint64_t player_samples{}, alive_samples{};
};

world::CombatRules combat_rules(const app::StartupIdentity& identity) {
  world::CombatRules rules;
  const std::pair<const char*, double world::CombatRules::*> fields[]{
      {"orbit_speed", &world::CombatRules::orbit_speed},
      {"neutral_radius", &world::CombatRules::neutral_radius},
      {"attack_radius", &world::CombatRules::attack_radius},
      {"defend_radius", &world::CombatRules::defend_radius},
      {"pickup_radius", &world::CombatRules::pickup_radius},
      {"mob_speed", &world::CombatRules::mob_speed},
      {"mob_aggro_radius", &world::CombatRules::mob_aggro_radius},
      {"projectile_speed", &world::CombatRules::projectile_speed},
      {"projectile_lifetime", &world::CombatRules::projectile_lifetime},
      {"respawn_protection", &world::CombatRules::respawn_protection},
  };
  for (const auto& [name, member] : fields) {
    rules.*member = identity.rules.numeric_parameter(std::string("combat.") + name);
  }
  return rules;
}

void run(const Options& opts, const app::StartupIdentity& identity, const core::JsonValue& entry) {
  const auto map_id = entry.at("mapId").as_string();
  auto map = std::make_shared<world::GardenMap>(world::GardenMap::load(
      identity.world_index_path.parent_path() / entry.at("compiled").as_string(),
      entry.at("sha256").as_string()));
  map->prepare_navigation();
  world::WorldInstance primary(core::WorldInstanceId(1), map, opts.seed, identity.content);
  florr::store::Guests guests(":memory:");
  app::WorldRouter router(primary, identity.content, opts.world_threads);
  app::Sessions sessions(guests, &primary, identity.rules.identity().version, &router);
  const auto rules = combat_rules(identity);
  const auto configure = [&](world::WorldInstance& instance) {
    instance.set_combat_rules(rules);
    sessions.configure_rewards(instance);
  };
  configure(primary);
  if (opts.all_worlds) {
    router.load_maps(identity.world_index_path);
    router.set_initializer(configure);
    std::uint64_t account = 1'000'000;
    for (const auto& [name, resource] : router.maps()) {
      (void)resource;
      if (!router.restore_map(core::AccountId(account++), name)) {
        throw std::runtime_error("Could not activate map " + name);
      }
    }
  }
  const auto step_ns = opts.step_ms ? core::milliseconds(static_cast<std::int64_t>(opts.step_ms))
                                    : identity.intervals.simulation_step;
  const auto publish_ns = opts.publish_ms
      ? core::milliseconds(static_cast<std::int64_t>(opts.publish_ms)) : identity.intervals.publish;
  const double dt = static_cast<double>(step_ns) / 1e9;
  const double budget_ms = dt * 1000;
  const auto simulate = [&] {
    sessions.prepare_squads();
    router.step(dt);
  };
  const auto first_start = Clock::now();
  simulate();
  const auto first_ms = milliseconds(Clock::now() - first_start);
  std::vector<std::unique_ptr<Client>> clients;
  std::vector<std::string> destinations{map_id};
  if (opts.distribute) {
    destinations.clear();
    for (const auto& [name, instance] : router.worlds()) {
      // Account-specific routes cannot be selected by other benchmark guests.
      if (name != instance->map().map_id()) continue;
      destinations.push_back(name);
    }
  }
  std::map<core::WorldInstanceId, WorldLoad> world_loads;
  for (const auto& [name, instance] : router.worlds()) {
    (void)name;
    world_loads[instance->id()] = {};
  }
  for (std::size_t i = 0; i < opts.players; ++i) {
    const auto& destination = destinations[i % destinations.size()];
    clients.push_back(std::make_unique<Client>(router, sessions, guests, destination, opts, i));
    ++world_loads[router.find_world(destination)->id()].initial_players;
  }
  std::vector<app::Publication> projections;
  projections.reserve(opts.players);
  std::uint64_t respawns{}, alive_samples{}, publishes{}, admission_retries{};
  core::Nanoseconds publish_elapsed{};
  Distribution simulation, projection, published_projection, receive, total, cpu;
  Distribution published_control, profile_read, world_projection, before_dispatch;
  Distribution dispatch_intervals;
  Clock::time_point deadline;
  Distribution simulation_cpu, projection_cpu;
  Distribution freeze, release, control, callback_wait, join_wait, overlap, snapshot_age, storage, frozen_entities, frozen_views;
  const bool pipelined = opts.pipeline == "overlap";
  const bool frozen = opts.pipeline != "serial";
  std::vector<SlowTick> slowest;
  const auto entity_count = [&] {
    std::size_t count{};
    for (const auto& [name, instance] : router.worlds()) {
      (void)name;
      count += std::as_const(*instance).bodies().size();
    }
    return count;
  };
  std::size_t begin_entities{}, max_entities{}, measured{};
  Clock::time_point measurement_start;
  for (std::size_t step = 0;; ++step) {
    if (opts.drops_per_player && step + 4 == opts.warmup) {
      // Seed once, outside the timed interval. Space private cards beyond
      // merge range and let normal pickup, motion and expiry continue.
      for (const auto& client : clients) {
        const auto account = client->session.account();
        auto* instance = router.world_for(account);
        const auto* player = instance->players().find_account(account);
        const auto* body = player ? std::as_const(*instance).bodies().find(player->body) : nullptr;
        if (!body) throw std::runtime_error("Benchmark drop owner has not joined");
        for (std::size_t i = 0; i < opts.drops_per_player; ++i) {
          const core::Vec2 offset{(static_cast<double>(i % 10) - 4.5) * 165,
                                  (static_cast<double>(i / 10) - 3.5) * 165};
          instance->spawn_drop(world::Petal::basic, world::Rarity::common,
                               body->position + offset, account);
        }
      }
    }
    if (step == opts.warmup) {
      measurement_start = Clock::now();
      begin_entities = entity_count();
      for (auto& client : clients) {
        client->bytes = client->frames = 0;
        client->distance = 0;
      }
      respawns = 0;
      std::cerr << "measuring map=" << map_id << " players=" << opts.players
                << " worlds=" << router.worlds().size() << " entities=" << begin_entities << '\n';
    }
    const bool measuring = step >= opts.warmup;
    const auto cpu_start = std::clock();
    const auto start = Clock::now();
    Nanoseconds receive_time{};
    for (std::size_t i = 0; i < clients.size(); ++i) {
      auto& client = *clients[i];
      client.receive_elapsed = Nanoseconds::zero();
      auto* instance = router.world_for(client.session.account());
      const auto* player = instance->players().find_account(client.session.account());
      // Ready is consumed even when a crowded spawn rejects the join. Retry
      // through the ordinary leave/Ready flow while earlier players move away.
      if (step > 0 && step < opts.warmup && step % 10 == 0 &&
          (!player || player->phase == sim::PlayerPhase::departed)) {
        client.request(command::leave_run, {});
        client.request(command::ready, {1});
        ++admission_retries;
      }
      client.input(step, i, opts);
      // Keep the requested number of active lives without altering health or
      // combat rules. Respawns use the ordinary world respawn queue.
      if (player && player->phase == sim::PlayerPhase::dead) {
        instance->enqueue_respawn(player->controller, player->life);
        ++respawns;
      }
    }
    const auto simulation_start = Clock::now();
    const auto simulation_cpu_start = std::clock();
    if (!pipelined || step == 0) simulate();
    const auto published_step = router.last_step();
    if (step == 0) deadline = published_step.started;
    const auto launch = [&] {
      sessions.prepare_squads();
      deadline = opts.paced ? core::next_step_deadline(deadline, Clock::now(), step_ns,
                                                       identity.max_catch_up_steps)
                            : Clock::now();
      router.start_step(dt, {}, deadline);
    };
    sessions.phases = {};
    const auto simulation_cpu_end = std::clock();
    const auto simulation_end = Clock::now();
    projections.clear();
    publish_elapsed += step_ns;
    const bool publish = publish_elapsed >= publish_ns;
    if (publish) {
      publish_elapsed %= publish_ns;
      for (auto& client : clients) {
        projections.push_back({&client->session});
      }
      sessions.publish(projections, {frozen, pipelined ? std::function<void()>(launch)
                                                       : std::function<void()>{}});
    }
    const auto projection_cpu_end = std::clock();
    const auto projection_end = Clock::now();
    const auto join_start = Clock::now();
    if (pipelined) {
      if (!publish) launch();
      router.wait_step();
    }
    const auto join_end = Clock::now();
    const auto simulated_step = router.last_step();
    for (std::size_t i = 0; i < clients.size(); ++i) {
      if (publish) {
        if (projections[i].error) std::rethrow_exception(projections[i].error);
        clients[i]->observe(projections[i].result);
        clients[i]->acknowledge();
      }
      receive_time += clients[i]->receive_elapsed;
    }
    if (opts.paced && !pipelined) {
      std::this_thread::sleep_until(published_step.started + Nanoseconds(step_ns));
    }
    const auto end = Clock::now();
    const auto cpu_end = std::clock();
    if (measuring) {
      if (pipelined) dispatch_intervals.add(simulated_step.started - published_step.started);
      const auto simulation_duration = pipelined
          ? simulated_step.finished - simulated_step.started : simulation_end - simulation_start;
      simulation.add(simulation_duration);
      if (publish) {
        freeze.add(sessions.phases.freeze);
        published_control.add(sessions.phases.publish_control);
        profile_read.add(sessions.phases.profile_read);
        world_projection.add(sessions.phases.world_projection);
        before_dispatch.add(sessions.phases.publish_control + sessions.phases.freeze);
      }
      release.add(sessions.phases.snapshot_release);
      control.add(sessions.phases.publish_control);
      callback_wait.add(simulated_step.callback_wait);
      join_wait.add(join_end - join_start);
      overlap.add(pipelined ? std::max(Clock::duration::zero(),
          std::min(simulated_step.finished, projection_end) -
          std::max(simulated_step.started, simulation_end + sessions.phases.publish_control +
                                                       sessions.phases.freeze))
                            : Clock::duration::zero());
      if (publish) snapshot_age.add(projection_end - published_step.started);
      storage.values.push_back(static_cast<double>(sessions.snapshot_storage.bytes));
      frozen_entities.values.push_back(static_cast<double>(sessions.snapshot_storage.entities));
      frozen_views.values.push_back(static_cast<double>(sessions.snapshot_storage.views));
      projection.add(projection_end - simulation_end);
      receive.add(receive_time);
      total.add(end - start);
      cpu.values.push_back(1000.0 * static_cast<double>(cpu_end - cpu_start) / CLOCKS_PER_SEC);
      simulation_cpu.values.push_back(
          1000.0 * static_cast<double>(simulation_cpu_end - simulation_cpu_start) / CLOCKS_PER_SEC);
      projection_cpu.values.push_back(
          1000.0 * static_cast<double>(projection_cpu_end - simulation_cpu_end) / CLOCKS_PER_SEC);
      if (publish) published_projection.add(projection_end - simulation_end);
      max_entities = std::max(max_entities, entity_count());
      if (slowest.size() < 5 || total.values.back() > slowest.back().total_ms) {
        SlowTick slow;
        slow.tick = primary.tick();
        slow.total_ms = total.values.back();
        slow.simulation_ms = simulation.values.back();
        slow.projection_ms = projection.values.back();
        slow.cpu_ms = 1000.0 * static_cast<double>(cpu_end - cpu_start) / CLOCKS_PER_SEC;
        slow.entities = entity_count();
        for (const auto& [name, instance] : router.worlds()) {
          for (auto event = instance->events().rbegin();
               event != instance->events().rend() && event->tick == instance->tick(); ++event) {
            ++slow.events[name + ":" + std::string(world::world_event_name(*event))];
          }
        }
        slowest.push_back(std::move(slow));
        std::sort(slowest.begin(), slowest.end(),
                  [](const auto& a, const auto& b) { return a.total_ms > b.total_ms; });
        if (slowest.size() > 5) {
          slowest.pop_back();
        }
      }
      std::map<core::WorldInstanceId, std::size_t> alive_by_map;
      for (auto& client : clients) {
        // A completed warp changes authority before the next publication
        // updates the observer's source-world projection.
        const auto* instance = router.world_for(client->session.account());
        const auto* player = instance->players().find_account(client->session.account());
        if (!player || player->phase == sim::PlayerPhase::departed) {
          const auto admitted = std::count_if(clients.begin(), clients.end(), [&](const auto& value) {
            const auto account = value->session.account();
            const auto* record = router.world_for(account)->players().find_account(account);
            return record && record->phase != sim::PlayerPhase::departed;
          });
          throw std::runtime_error("Incomplete benchmark admission in " + instance->map().map_id() +
                                   ": " + std::to_string(admitted) + "/" +
                                   std::to_string(opts.players) + " admitted after " +
                                   std::to_string(admission_retries) +
                                   " Ready retries; increase --warmup or reduce --players");
        }
        if (measured == 0) {
          const auto* equipped = instance->loadout(client->session.account());
          if (!equipped || std::count_if(equipped->begin(), equipped->begin() + 5,
                                        [](const auto& slot) {
                                          return slot.kind != world::Petal::none;
                                        }) != 5) {
            throw std::runtime_error("Benchmark player is missing equipped petals");
          }
        }
        auto& load = world_loads[instance->id()];
        ++load.player_samples;
        if (client->sample_movement(instance)) {
          ++alive_samples;
          ++load.alive_samples;
          ++alive_by_map[instance->id()];
        }
      }
      for (auto& [instance, load] : world_loads) {
        load.min_alive = std::min(load.min_alive, alive_by_map[instance]);
      }
      ++measured;
      publishes += publish;
      if (measured >= opts.ticks &&
          std::chrono::duration<double>(end - measurement_start).count() >= opts.minimum_seconds) {
        break;
      }
    }
  }
  std::uint64_t bytes{}, frames{};
  for (const auto& client : clients) {
    bytes += client->bytes;
    frames += client->frames;
  }
  const auto moved_clients = std::count_if(clients.begin(), clients.end(),
                                          [](const auto& client) { return client->distance > 0; });
  if (opts.moving && measured >= 10 && moved_clients != static_cast<std::ptrdiff_t>(opts.players)) {
    throw std::runtime_error("Incomplete benchmark movement: " + std::to_string(moved_clients) +
                             "/" + std::to_string(opts.players) + " players moved");
  }
  std::cout << std::fixed << std::setprecision(6) << "{\"map\":" << std::quoted(map_id)
            << ",\"pipeline\":" << std::quoted(opts.pipeline)
            << ",\"paced\":" << (opts.paced ? "true" : "false")
            << ",\"allWorlds\":" << (opts.all_worlds ? "true" : "false")
            << ",\"distributed\":" << (opts.distribute ? "true" : "false")
            << ",\"clustered\":" << (opts.clustered ? "true" : "false")
            << ",\"spread\":" << (opts.spread ? "true" : "false")
            << ",\"randomMoving\":" << (opts.random_moving ? "true" : "false")
            << ",\"loadout\":" << std::quoted(opts.loadout)
            << ",\"dropsPerPlayer\":" << opts.drops_per_player
            << ",\"worlds\":" << router.worlds().size() << ",\"players\":" << opts.players
            << ",\"worldThreads\":" << router.simulation_threads()
            << ",\"workerThreads\":" << router.worker_threads()
            << ",\"moving\":" << (opts.moving ? "true" : "false") << ",\"seed\":" << opts.seed
            << ",\"warmup\":" << opts.warmup << ",\"ticks\":" << measured
            << ",\"rulesVersion\":" << std::quoted(identity.rules.identity().version)
            << ",\"rulesSha256\":" << std::quoted(identity.rules.identity().sha256)
            << ",\"budgetMs\":" << budget_ms
            << ",\"publishMs\":" << static_cast<double>(publish_ns) / 1e6
            << ",\"publishes\":" << publishes << ",\"firstStepMs\":" << first_ms
            << ",\"beginEntities\":" << begin_entities << ",\"endEntities\":" << entity_count()
            << ",\"maxEntities\":" << max_entities << ",\"respawns\":" << respawns
            << ",\"admissionRetries\":" << admission_retries << ",\"movedClients\":" << moved_clients
            << ",\"aliveFraction\":"
            << (opts.players ? static_cast<double>(alive_samples) / measured / opts.players : 1)
            << ",\"bytes\":" << bytes << ",\"frames\":" << frames << ",\"simulation\":";
  simulation.print(budget_ms);
  std::cout << ",\"projection\":";
  projection.print(budget_ms);
  std::cout << ",\"receive\":";
  receive.print(budget_ms);
  std::cout << ",\"total\":";
  total.print(budget_ms);
  if (pipelined) {
    const auto& samples = dispatch_intervals.values;
    const double elapsed_ms = std::accumulate(samples.begin(), samples.end(), 0.0);
    std::cout << ",\"dispatchHz\":" << 1000.0 * samples.size() / elapsed_ms
              << ",\"dispatchInterval\":";
    dispatch_intervals.print(budget_ms);
  }
  std::cout << ",\"cpu\":";
  cpu.print(budget_ms);
  std::cout << ",\"simulationCpu\":";
  if (pipelined) std::cout << "null"; else simulation_cpu.print(budget_ms);
  std::cout << ",\"projectionCpu\":";
  if (pipelined) std::cout << "null"; else projection_cpu.print(budget_ms);
  std::cout << ",\"publishedProjection\":";
  if (published_projection.values.empty()) std::cout << "null";
  else published_projection.print(budget_ms);
  const auto print_phase = [&](const char* name, const Distribution& samples) {
    std::cout << ",\"" << name << "\":";
    if (samples.values.empty()) std::cout << "null";
    else samples.print(budget_ms);
  };
  print_phase("publishedControl", published_control);
  print_phase("profileRead", profile_read);
  print_phase("worldProjection", world_projection);
  print_phase("controlAndFreeze", before_dispatch);
  std::cout << ",\"freeze\":";
  if (freeze.values.empty()) std::cout << "null"; else freeze.print(budget_ms);
  std::cout << ",\"snapshotRelease\":"; release.print(budget_ms);
  std::cout << ",\"control\":"; control.print(budget_ms);
  std::cout << ",\"callbackWait\":"; callback_wait.print(budget_ms);
  std::cout << ",\"joinWait\":"; join_wait.print(budget_ms);
  std::cout << ",\"overlap\":"; overlap.print(budget_ms);
  std::cout << ",\"snapshotAge\":";
  if (snapshot_age.values.empty()) std::cout << "null"; else snapshot_age.print(budget_ms);
  std::cout << ",\"snapshotBytesMean\":" <<
      std::accumulate(storage.values.begin(), storage.values.end(), 0.0) / storage.values.size();
  std::cout << ",\"snapshotBytesMax\":" << *std::max_element(storage.values.begin(), storage.values.end());
  std::cout << ",\"frozenEntitiesMean\":" <<
      std::accumulate(frozen_entities.values.begin(), frozen_entities.values.end(), 0.0) / frozen_entities.values.size();
  std::cout << ",\"frozenViewsMean\":" <<
      std::accumulate(frozen_views.values.begin(), frozen_views.values.end(), 0.0) / frozen_views.values.size();
  std::cout << ",\"worldLoads\":{";
  bool first_load = true;
  for (const auto& [name, instance] : router.worlds()) {
    if (!first_load) std::cout << ',';
    first_load = false;
    const auto& load = world_loads[instance->id()];
    std::size_t end_players{}, equipped_slots{}, petals{}, player_petals{}, moved_clients{};
    double distance{};
    for (const auto& client : clients) {
      if (router.world_for(client->session.account()) != instance) continue;
      ++end_players;
      distance += client->distance;
      moved_clients += client->distance > 0;
      if (const auto* equipped = instance->loadout(client->session.account())) {
        for (std::size_t slot = 0; slot < instance->talent_stats(client->session.account()).slots;
             ++slot) {
          equipped_slots += (*equipped)[slot].kind != world::Petal::none;
        }
      }
    }
    std::as_const(*instance).bodies().for_each([&](const auto& body) {
      const auto* value = instance->profile(body.id);
      petals += value && value->kind == world::EntityKind::petal && value->health > 0;
      player_petals += value && value->kind == world::EntityKind::petal && value->health > 0 &&
                       value->owner.valid();
    });
    std::cout << std::quoted(name) << ":{\"initialPlayers\":" << load.initial_players
              << ",\"endPlayers\":" << end_players << ",\"minAlive\":" << load.min_alive
              << ",\"aliveFraction\":"
              << (load.player_samples ? static_cast<double>(load.alive_samples) / load.player_samples : 1)
              << ",\"equippedSlots\":" << equipped_slots << ",\"endPetals\":" << petals
              << ",\"endPlayerPetals\":" << player_petals
              << ",\"movedClients\":" << moved_clients << ",\"distance\":" << distance << '}';
  }
  std::cout << '}';
  std::cout << ",\"slowestTicks\":[";
  bool first = true;
  for (const auto& slow : slowest) {
    if (!first) {
      std::cout << ',';
    }
    first = false;
    std::cout << "{\"tick\":" << slow.tick << ",\"totalMs\":" << slow.total_ms
              << ",\"simulationMs\":" << slow.simulation_ms
              << ",\"projectionMs\":" << slow.projection_ms << ",\"cpuMs\":" << slow.cpu_ms
              << ",\"entities\":" << slow.entities << ",\"events\":{";
    bool first_event = true;
    for (const auto& [name, count] : slow.events) {
      if (!first_event) {
        std::cout << ',';
      }
      first_event = false;
      std::cout << std::quoted(name) << ':' << count;
    }
    std::cout << "}}";
  }
  std::cout << "],\"worldDigests\":{";
  bool first_world = true;
  for (const auto& [name, instance] : router.worlds()) {
    if (!first_world) {
      std::cout << ',';
    }
    first_world = false;
    std::cout << std::quoted(name) << ':' << std::quoted(core::sha256_hex(instance->digest()));
  }
  std::cout << "}}\n" << std::flush;
}
}  // namespace

int main(int argc, char** argv) {
  try {
    if (argc == 2 && std::string(argv[1]) == "--help") {
      std::cout << "world_benchmark [--map all|MAP] [--players 0..1024] [--ticks N] "
                   "[--warmup N] [--seed N] [--world-threads 0..64] [--drops-per-player 0..80] "
                   "[--step-ms 1..1000] [--publish-ms 1..1000] [--min-seconds N] "
                   "[--all-worlds] [--distribute] [--clustered|--spread] [--loadout starter|mixed] "
                   "[--moving|--random-moving] [--pipeline serial|frozen|overlap] [--paced]\n";
      return 0;
    }
    const auto opts = options(argc, argv);
    const auto identity = app::load_identity(std::filesystem::path(WORLD_SOURCE_ROOT) / "data");
    const auto index = core::load_json(identity.world_index_path, 8 * 1024 * 1024);
    bool matched = false;
    for (const auto& entry : index.at("maps").items()) {
      if (entry.at("enabled").as_bool() &&
          (opts.map == "all" || opts.map == entry.at("mapId").as_string())) {
        matched = true;
        run(opts, identity, entry);
      }
    }
    if (!matched) {
      throw std::invalid_argument("Map is not enabled: " + opts.map);
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
