#include "app/session.hpp"
#include "app/startup.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/hash.hpp"
#include "core/rng.hpp"
#include "wire/identity.hpp"
#include "wire/protocol.hpp"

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
  std::uint64_t seed = 1;
  std::uint64_t step_ms = 0;
  double minimum_seconds = 0;
  std::string loadout = "starter";
  bool all_worlds = false, moving = false, distribute = false, random_moving = false;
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
    if (arg == "--all-worlds") {
      result.all_worlds = true;
    } else if (arg == "--distribute") {
      result.distribute = true;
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
      } else if (arg == "--loadout") {
        result.loadout = value;
      } else if (arg == "--players") {
        result.players = integer(value);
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
  if (result.players > 256 || result.ticks == 0 || result.ticks > 10'000'000 ||
      result.warmup > 1'000'000 || result.minimum_seconds > 3600 || result.world_threads > 64 ||
      (result.all_worlds && result.map == "all") || (result.distribute && !result.all_worlds) ||
      (result.loadout != "starter" && result.loadout != "mixed")) {
    throw std::invalid_argument(
        "Invalid workload bounds; --all-worlds requires one --map, "
        "--distribute requires --all-worlds, --loadout is starter|mixed");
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
  core::Vec2 previous_position;
  double distance{};
  Nanoseconds receive_elapsed{};

  Client(app::Sessions& sessions, florr::store::Guests& guests, const std::string& map,
         const Options& opts, std::size_t index)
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
    if (!session.active_world() || session.active_world()->map().map_id() != map) {
      throw std::runtime_error("Benchmark player entered the wrong map");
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

  bool sample_movement() {
    const auto* instance = session.active_world();
    const auto* player = instance->players().find_account(session.account());
    const auto* body = player ? instance->bodies().find(player->body) : nullptr;
    if (!body || player->phase != sim::PlayerPhase::alive) {
      previous_life = {};
      return false;
    }
    if (previous_life == player->life) distance += (body->position - previous_position).length();
    previous_life = player->life;
    previous_position = body->position;
    return true;
  }
};

struct WorldLoad {
  std::size_t initial_players{}, min_alive{256};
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
      {"missile_activation", &world::CombatRules::missile_activation},
      {"rose_activation", &world::CombatRules::rose_activation},
      {"rose_heal", &world::CombatRules::rose_heal},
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
    instance.set_pickup_handler(
        [&](auto account, const auto& drop) { return sessions.commit_pickup(account, drop); });
    instance.set_mob_defeat_handler(
        [&](const auto& defeat) { return sessions.commit_mob_defeat(defeat); });
    instance.set_squad_handler([&](auto account) { return sessions.reward_squad(account); });
    instance.set_drop_multiplier_handler(
        [&](auto account) { return sessions.drop_multiplier(account); });
    instance.set_base_drop_multiplier_handler(
        [&] { return guests.world_settings().base_drop_multiplier; });
    instance.set_checkpoint_handler([&](auto account, const auto& progress) {
      return sessions.commit_checkpoint(account, progress);
    });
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
  const double dt = static_cast<double>(step_ns) / 1e9;
  const double budget_ms = dt * 1000;
  const auto simulate = [&] {
    if (opts.all_worlds) {
      router.step(dt);
    } else {
      primary.step(dt);
    }
  };
  const auto first_start = Clock::now();
  simulate();
  const auto first_ms = milliseconds(Clock::now() - first_start);
  std::vector<std::unique_ptr<Client>> clients;
  std::vector<std::string> destinations{map_id};
  if (opts.distribute) {
    destinations.clear();
    for (const auto& [name, instance] : router.worlds()) {
      (void)instance;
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
    clients.push_back(std::make_unique<Client>(sessions, guests, destination, opts, i));
    ++world_loads[router.find_world(destination)->id()].initial_players;
  }
  std::vector<app::Result> projections;
  projections.reserve(opts.players);
  std::uint64_t respawns{}, alive_samples{}, publishes{}, admission_retries{};
  core::Nanoseconds publish_elapsed{};
  Distribution simulation, projection, published_projection, receive, total, cpu;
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
      auto* instance = client.session.active_world();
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
    simulate();
    const auto simulation_end = Clock::now();
    projections.clear();
    publish_elapsed += step_ns;
    const bool publish = publish_elapsed >= identity.intervals.publish;
    if (publish) {
      publish_elapsed %= identity.intervals.publish;
      for (auto& client : clients) {
        projections.push_back(client->session.tick());
      }
    }
    const auto projection_end = Clock::now();
    for (std::size_t i = 0; i < clients.size(); ++i) {
      if (publish) {
        clients[i]->observe(projections[i]);
        clients[i]->acknowledge();
      }
      receive_time += clients[i]->receive_elapsed;
    }
    const auto end = Clock::now();
    const auto cpu_end = std::clock();
    if (measuring) {
      simulation.add(simulation_end - simulation_start);
      projection.add(projection_end - simulation_end);
      receive.add(receive_time);
      total.add(end - start);
      cpu.values.push_back(1000.0 * static_cast<double>(cpu_end - cpu_start) / CLOCKS_PER_SEC);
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
            ++slow.events[name + ":" + event->type];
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
        const auto* instance = client->session.active_world();
        const auto* player = instance->players().find_account(client->session.account());
        if (!player || player->phase == sim::PlayerPhase::departed) {
          const auto admitted = std::count_if(clients.begin(), clients.end(), [](const auto& value) {
            const auto* record =
                value->session.active_world()->players().find_account(value->session.account());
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
        if (client->sample_movement()) {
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
            << ",\"allWorlds\":" << (opts.all_worlds ? "true" : "false")
            << ",\"distributed\":" << (opts.distribute ? "true" : "false")
            << ",\"randomMoving\":" << (opts.random_moving ? "true" : "false")
            << ",\"loadout\":" << std::quoted(opts.loadout)
            << ",\"worlds\":" << router.worlds().size() << ",\"players\":" << opts.players
            << ",\"worldThreads\":" << router.simulation_threads()
            << ",\"workerThreads\":" << router.worker_threads()
            << ",\"moving\":" << (opts.moving ? "true" : "false") << ",\"seed\":" << opts.seed
            << ",\"warmup\":" << opts.warmup << ",\"ticks\":" << measured
            << ",\"rulesVersion\":" << std::quoted(identity.rules.identity().version)
            << ",\"rulesSha256\":" << std::quoted(identity.rules.identity().sha256)
            << ",\"budgetMs\":" << budget_ms
            << ",\"publishMs\":" << static_cast<double>(identity.intervals.publish) / 1e6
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
  std::cout << ",\"cpu\":";
  cpu.print(budget_ms);
  std::cout << ",\"publishedProjection\":";
  if (published_projection.values.empty()) std::cout << "null";
  else published_projection.print(budget_ms);
  std::cout << ",\"worldLoads\":{";
  bool first_load = true;
  for (const auto& [name, instance] : router.worlds()) {
    if (!first_load) std::cout << ',';
    first_load = false;
    const auto& load = world_loads[instance->id()];
    std::size_t end_players{}, equipped_slots{}, petals{}, player_petals{}, moved_clients{};
    double distance{};
    for (const auto& client : clients) {
      if (client->session.active_world() != instance) continue;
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
      std::cout << "world_benchmark [--map all|MAP] [--players 0..256] [--ticks N] "
                   "[--warmup N] [--seed N] [--world-threads 0..64] "
                   "[--step-ms 1..1000] [--min-seconds N] "
                   "[--all-worlds] [--distribute] [--loadout starter|mixed] "
                   "[--moving|--random-moving]\n";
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
