#include "app/world_router.hpp"
#include "world/world_event_debug.hpp"
#include "world/world_snapshot.hpp"
#include "world/natural_spawn_rarity.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace app = florr::app;
namespace core = florr::core;
namespace world = florr::world;

namespace {
void check(bool condition, const std::string& message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

std::shared_ptr<const world::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}

world::GardenMap map(const std::string& name, const std::string& mob = "ant_baby", int rarity = 0) {
  return world::GardenMap::load_from_text(R"({"schema":"world.compiled-map/1","mapId":")" + name +
                                          R"(",
    "source":{"sha256":"fixture"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[512,512],"collision":[],
    "spawnAreas":[{"id":"ecology","points":[[2500,2500],[3500,2500],[3500,3500],[2500,3500]],
      "shape":{"kind":"rectangle","points":[[2500,2500],[3500,2500],[3500,3500],[2500,3500]]},
      "mobs":")" + mob + R"(","density":2,"difficulty":0,"team":0,"extraSpawnDelay":0,"forceRarity":)"
      + std::to_string(rarity) + R"(}],
    "checkpoints":[{"id":"checkpoint","x":256,"y":256,"width":512,"height":512,
      "center":[512,512],"level":1,
      "shape":{"kind":"rectangle","points":[[256,256],[768,256],[768,768],[256,768]]}}],
    "warps":[],"respawnAreas":[]})");
}

void natural_super_eternal_conversion() {
  constexpr std::size_t samples = 100000;
  std::size_t promoted = 0;
  for (std::size_t i = 0; i < samples; ++i) {
    const auto result = world::resolve_natural_spawn_rarity(
        world::Rarity::super, true, true, static_cast<double>(i) / samples);
    promoted += result.rarity == world::Rarity::eternal;
    check(result.consumes_super_slot,
          "an Eternal promoted from Super must still consume the Super slot");
  }
  check(promoted == samples / 20,
        "uniform 100000-point ecology samples must promote exactly 5 percent of Supers");
  check(world::resolve_natural_spawn_rarity(world::Rarity::super, true, true, 0.049999).rarity ==
            world::Rarity::eternal &&
            world::resolve_natural_spawn_rarity(world::Rarity::super, true, true, 0.05).rarity ==
                world::Rarity::super,
        "the 5 percent cutoff leaves the remaining 95 percent Super");
  check(world::resolve_natural_spawn_rarity(world::Rarity::rare, true, true, 0.0).rarity ==
            world::Rarity::rare,
        "non-Super natural results cannot be promoted");
  world::MapSpawnArea capped_area;
  capped_area.max_rarity = world::Rarity::super;
  world::MapSpawnArea eternal_area;
  eternal_area.max_rarity = world::Rarity::eternal;
  world::MapSpawnArea forced_super_area;
  forced_super_area.force_rarity = world::Rarity::super;
  check(!world::natural_spawn_area_allows_eternal(capped_area) &&
            world::natural_spawn_area_allows_eternal(eternal_area) &&
            !world::natural_spawn_area_allows_eternal(forced_super_area),
        "area max-rarity and exact forced-rarity rules gate Eternal promotion");
  check(world::resolve_natural_spawn_rarity(world::Rarity::super, false, true, 0.0).rarity ==
            world::Rarity::super &&
            world::resolve_natural_spawn_rarity(world::Rarity::super, true, false, 0.0).rarity ==
                world::Rarity::super,
        "missing Eternal data or a disallowing area must keep a natural Super unchanged");
  const auto promoted_super = world::resolve_natural_spawn_rarity(
      world::Rarity::super, true, true, 0.0);
  check(promoted_super.rarity == world::Rarity::eternal && promoted_super.consumes_super_slot,
        "promoted Eternal remains marked for natural Super cooldown and living tracking");
}

void natural_super_cooldowns(std::size_t threads) {
  world::WorldInstance primary(core::WorldInstanceId(1), map("a", "ant_baby", 7), 1, catalog());
  app::WorldRouter router(primary, catalog(), threads);
  const auto add = [&](const std::string& name, const std::string& mob) {
    router.register_map(std::make_shared<const world::GardenMap>(map(name, mob, 7)));
    return router.admin_world(name);
  };
  auto* other = add("b", "ant_baby");
  auto* independent = add("c", "ant_worker");
  const auto natural = [](const auto& instance) {
    return instance.spawn_area_status().front().successful_spawns;
  };
  const auto manual = [&] {
    return primary.spawn_mobs_at(world::Mob::ant_baby, world::Rarity::super, {800, 2500}, 1);
  };
  check(manual().size() == 1, "initial admin spawn failed");
  const auto manual_id = primary.rare_mobs().at(0).id;
  router.step(1);
  check(natural(primary) == 1 && natural(*other) == 1 && natural(*independent) == 1,
        "same-species Super cooldowns must be independent across concurrent maps");
  primary.set_super_spawn_cooldowns(900, {{world::client_mob(world::Mob::ant_baby), 8}});
  for (int t = 0; t < 9; ++t) router.step(1);
  check(natural(primary) == 1 && natural(*other) == 1 && primary.rare_mobs().size() == 2 &&
            other->super_cooldowns().empty(), "living Supers block duplicates without a timer");
  const auto spawned = other->rare_mobs();
  check(spawned.size() == 1, "expected one natural Super");
  other->profile(spawned.front().id)->health = 0;
  primary.profile(manual_id)->health = 0;
  router.step(1);
  check(primary.super_cooldowns().empty() && other->rare_mobs().empty() &&
            other->super_cooldowns().at(world::Mob::ant_baby) == 8 && manual().size() == 1,
        "only the natural Super's death starts a full cooldown");
  for (int t = 0; t < 4; ++t) router.step(1);
  primary.set_super_spawn_cooldowns(900, {{world::client_mob(world::Mob::ant_baby), 10}});
  check(other->super_cooldowns().at(world::Mob::ant_baby) == 6,
        "live overrides use time elapsed since death");
  primary.set_super_spawn_cooldowns(900, {{world::client_mob(world::Mob::ant_baby), 8}});
  for (int t = 0; t < 3; ++t) router.step(1);
  check(natural(*other) == 1 && other->super_cooldowns().at(world::Mob::ant_baby) == 1,
        "spawn time must not shorten the cooldown");
  router.step(1);
  check(natural(primary) == 1 && natural(*other) == 2 && natural(*independent) == 1 &&
            other->super_cooldowns().empty(), "a new Super is eligible at exact expiry");
  primary.set_super_spawn_cooldowns(0, {});
  for (int t = 0; t < 4; ++t) router.step(1);
  check(natural(*other) == 3 && natural(*independent) == 2,
        "zero disables cooldowns for existing worlds");
}

struct Fixture {
  world::WorldInstance primary{core::WorldInstanceId(1), map("a"), 1, catalog()};
  app::WorldRouter router;
  const std::thread::id owner{std::this_thread::get_id()};
  std::vector<std::string> calls;
  std::map<std::string, unsigned> attempts;
  std::map<std::string, core::AccountId> accounts;
  unsigned defeats{}, pickups{}, checkpoints{};

  explicit Fixture(std::size_t threads) : router(primary, catalog(), threads) {
    configure(primary);
    add("a");
    for (const std::string name : {"b", "c", "d", "e"}) {
      add(name);
    }
  }

  void called(const std::string& name, const std::string& kind) {
    check(std::this_thread::get_id() == owner, "external handler ran on a worker");
    calls.push_back(name + ":" + kind);
  }

  void configure(world::WorldInstance& instance) {
    const auto name = instance.map().map_id();
    instance.set_checkpoint_handler([&, name](auto, const auto&) {
      called(name, "checkpoint");
      ++checkpoints;
      return ++attempts[name + ":checkpoint"] > 1;
    });
    instance.set_pickup_handler([&, name](auto, const auto& drop) {
      called(name, "pickup");
      check(instance.profile(drop.entity) != nullptr, "drop removed before durable commit");
      if (++attempts[drop.key] == 1) {
        throw std::runtime_error("retry pickup");
      }
      ++pickups;
      return true;
    });
    instance.set_squad_handler([&, name](auto) {
      called(name, "squad");
      return std::vector<core::AccountId>{};
    });
    instance.set_drop_multiplier_handler([&, name](auto) {
      called(name, "bonus");
      return 2u;
    });
    instance.set_base_drop_multiplier_handler([&, name] {
      called(name, "base");
      return 1u;
    });
    instance.set_mob_defeat_handler([&, name](const auto&) {
      called(name, "defeat");
      if (++attempts[name + ":defeat"] == 1) {
        return false;
      }
      ++defeats;
      // This destination may be running on a different worker.
      router.enqueue_level(accounts.at("e"), 7);
      return true;
    });
  }

  void add(const std::string& name) {
    if (name != "a") {
      router.register_map(std::make_shared<const world::GardenMap>(map(name)));
    }
    const core::AccountId account(accounts.size() + 1);
    check(router.restore_map(account, name), "could not activate fixture map");
    auto& instance = *router.world_for(account);
    if (name != "a") {
      configure(instance);
    }
    accounts.emplace(name, account);
    instance.enqueue_join(account, core::ConnectionId(account.value()));
  }

  void rewards() {
    for (const auto& [name, instance] : router.worlds()) {
      const auto account = accounts.at(name);
      const auto* player = instance->players().find_account(account);
      const auto position = instance->bodies().find(player->body)->position;
      instance->spawn_drop(world::Petal::basic, world::Rarity::common, position, player->account);
      const auto target = position + core::Vec2{160, 0};
      const auto mob = instance->spawn_mob(world::Mob::rock, target, 20, 100);
      instance->profile(mob)->armor = 0;
      instance->profile(mob)->damage = 0;
      const auto shot = instance->spawn_entity(world::EntityKind::projectile, "Parallel test",
                                               target, 1, 1, account, player->life);
      instance->profile(shot)->damage = 100'000;
      instance->profile(shot)->lifetime = instance->elapsed() + 1;
    }
  }
};

void identical_simulation_and_external_effects(std::size_t threads, double dt, bool overlap = false) {
  Fixture serial(1), parallel(threads);
  for (unsigned tick = 0; tick < 80; ++tick) {
    if (tick == 1 || tick == 41) {
      serial.rewards();
      parallel.rewards();
    }
    if (tick == 40) {
      serial.add("f");
      parallel.add("f");
    }
    if (tick == 25) {
      serial.primary.enqueue_kill(serial.primary.players().find_account(core::AccountId(1))->life);
      parallel.primary.enqueue_kill(
          parallel.primary.players().find_account(core::AccountId(1))->life);
    }
    serial.router.step(dt);
    if (overlap) {
      std::vector<std::unique_ptr<world::WorldSnapshot>> snapshots;
      std::vector<std::function<void()>> projections;
      for (const auto& [name, instance] : parallel.router.worlds()) {
        (void)name;
        auto& frozen = snapshots.emplace_back(std::make_unique<world::WorldSnapshot>(*instance, 0));
        const auto expected = instance->interest_ids({700, 700}, core::Vec2{600, 600});
        projections.emplace_back([view = frozen.get(), expected] {
          for (int pass = 0; pass < 16; ++pass) {
            check(view->interest_ids({700, 700}, {600, 600}) == expected,
                  "concurrent publication changed its frozen interest set");
          }
        });
      }
      parallel.router.start_step(dt);
      parallel.router.project(projections, true);
      parallel.router.wait_step();
    } else parallel.router.step(dt);
    check(serial.calls == parallel.calls, "external callback order changed");
    check(serial.attempts == parallel.attempts, "callback retry results changed");
    for (const auto& [name, instance] : serial.router.worlds()) {
      const auto* other = parallel.router.find_world(name);
      check(instance->digest() == other->digest(),
            "serial/parallel digest differs in " + name + " at tick " + std::to_string(tick));
      check(instance->event_cursor() == other->event_cursor(), "event count changed");
      auto first = instance->events().begin();
      for (const auto& event : other->events()) {
        check(world_event_name(*first) == world_event_name(event) && describe_world_event(*first).cause == describe_world_event(event).cause &&
                  describe_world_event(*first).source.account == describe_world_event(event).source.account && describe_world_event(*first).value == describe_world_event(event).value &&
                  first->entity == event.entity && first->tick == event.tick,
              "event content changed");
        ++first;
      }
    }
  }
  check(parallel.router.worker_threads() == (threads == 1 ? 0 : std::min<std::size_t>(threads, 6)),
        "worker count did not follow activated maps and configured limit");
  check(serial.router.worker_threads() == 0, "serial mode created workers");
  check(parallel.defeats > 0 && parallel.pickups > 0 && parallel.checkpoints > 0,
        "reward/checkpoint/pickup callbacks were not exercised");
  check(parallel.router.find_world("e")->player_level(parallel.accounts.at("e")) == 7,
        "deferred cross-map level did not apply");
}

void crowded_world(std::size_t threads) {
  world::WorldInstance serial(core::WorldInstanceId(1), map("a"), 7, catalog());
  world::WorldInstance parallel(core::WorldInstanceId(1), map("a"), 7, catalog());
  app::WorldRouter router(parallel, catalog(), threads);
  for (auto* instance : {&serial, &parallel}) {
    for (unsigned i = 0; i < 48; ++i) {
      const core::AccountId account(i + 1);
      const core::Vec2 position{500.0 + (i % 8) * 100, 500.0 + (i / 8) * 100};
      instance->set_reentry_point(account, position);
      world::Loadout loadout{};
      loadout[0].kind = world::Petal::basic;
      loadout[1].kind = world::Petal::light;
      loadout[2].kind = world::Petal::missile;
      loadout[3].kind = world::Petal::pollen;
      loadout[4].kind = world::Petal::rose;
      instance->enqueue_loadout(account, loadout);
      instance->enqueue_join(account, core::ConnectionId(i + 1));
    }
    for (unsigned i = 0; i < 520; ++i) {
      const core::Vec2 position{450.0 + (i % 26) * 100, 450.0 + (i / 26) * 100};
      instance->spawn_mob(world::Mob::rock, position, 24, 100'000);
    }
  }
  bool contact = false;
  for (unsigned tick = 0; tick < 32; ++tick) {
    for (auto* instance : {&serial, &parallel}) {
      for (const auto& [account, player] : instance->players().records()) {
        const double angle = static_cast<double>(account.value()) * .25;
        check(instance->enqueue_input(player.controller, player.life, {tick, 1, angle, 100}),
              "crowded world input rejected");
      }
    }
    serial.step(.03);
    router.step(.03);
    check(serial.digest() == parallel.digest(), "intra-world simulation diverged");
    check(serial.players().records().size() == 48, "crowded world admission failed");
    auto expected = serial.events().begin();
    check(serial.events().size() == parallel.events().size(), "different event count");
    for (const auto& event : parallel.events()) {
      contact |= event.template is<florr::world::event::Collision>();
      check(expected->sequence == event.sequence && world_event_name(*expected) == world_event_name(event) &&
                expected->entity == event.entity && describe_world_event(*expected).source.entity == describe_world_event(event).source.entity &&
                describe_world_event(*expected).value == describe_world_event(event).value,
            "intra-world event order changed");
      ++expected;
    }
  }
  check(contact && !serial.petal_states().empty(), "missing petal or contact workload");
  check(router.worker_threads() > 1 && router.worker_threads() <= threads,
        "single world did not use a bounded worker pool");
}

void exceptions_join_workers_and_release_dispatchers(bool overlap = false) {
  Fixture fixture(2);
  fixture.router.step(0.06);
  const auto before = fixture.primary.tick();
  for (const double dt : {0.0, -0.1, 2.0, std::numeric_limits<double>::quiet_NaN()}) {
    bool rejected{};
    try {
      fixture.router.step(dt);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    check(rejected && fixture.primary.tick() == before, "invalid step partially advanced worlds");
  }
  auto& primary = fixture.primary;
  const auto account = fixture.accounts.at("a");
  const auto* player = primary.players().find_account(account);
  const core::Vec2 target{1200, 1200};
  const auto mob = primary.spawn_mob(world::Mob::rock, target, 20, 1);
  primary.profile(mob)->armor = 0;
  const auto shot = primary.spawn_entity(world::EntityKind::projectile, "Exception test",
                                         target, 1, 1, account, player->life);
  primary.profile(shot)->damage = 1;
  primary.profile(shot)->lifetime = primary.elapsed() + 1;
  primary.set_base_drop_multiplier_handler([]() -> std::uint32_t { throw 17; });
  bool caught{};
  try {
    if (overlap) {
      fixture.router.start_step(0.06);
      const std::array<std::function<void()>, 1> jobs{[] {}};
      fixture.router.project(jobs, true);
      fixture.router.wait_step();
    } else fixture.router.step(0.06);
  } catch (int value) {
    caught = value == 17;
  }
  check(caught, "worker exception did not reach the caller");
  for (const auto& [name, instance] : fixture.router.worlds()) {
    (void)name;
    check(instance->tick() == before + 1, "exception returned before the other maps finished");
  }
  primary.set_base_drop_multiplier_handler([] { return 1u; });
  // A direct call would deadlock here if the failed batch retained a dispatcher.
  primary.step(0.06);
  fixture.router.step(0.06);
}
}  // namespace

int main() {
  try {
    for (const double dt : {0.03, 0.06}) {
      identical_simulation_and_external_effects(2, dt);
      identical_simulation_and_external_effects(8, dt);
      for (const std::size_t threads : {1, 2, 8}) {
        identical_simulation_and_external_effects(threads, dt, true);
      }
    }
    exceptions_join_workers_and_release_dispatchers();
    exceptions_join_workers_and_release_dispatchers(true);
    crowded_world(4);
    natural_super_eternal_conversion();
    natural_super_cooldowns(1);
    natural_super_cooldowns(3);
    std::cout << "parallel world simulation passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
