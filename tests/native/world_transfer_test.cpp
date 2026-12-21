#include "app/world_router.hpp"
#include "core/json.hpp"
#include "world/world_catalog.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace app = florr::app;
namespace core = florr::core;
namespace sim = florr::sim;
namespace world = florr::world;

namespace {
const std::filesystem::path root = WORLD_SOURCE_ROOT;
void check(bool condition, const std::string& message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

std::shared_ptr<const world::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(root / "data/catalog/catalog.json"));
  return value;
}

struct Fixture {
  world::WorldInstance primary{
      core::WorldInstanceId(1),
      world::GardenMap::load(root / "data/maps/world/garden.compiled.json"), 19, catalog()};
  app::WorldRouter router{primary, catalog()};
  core::AccountId account{17};
  core::ConnectionId connection{23};

  Fixture() { router.load_maps(root / "data/maps/index.json"); }

  void advance(double seconds) {
    while (seconds > 1e-9) {
      const double dt = std::min(0.05, seconds);
      router.step(dt);
      seconds -= dt;
    }
  }

  world::WorldInstance& join(const std::string& map) {
    check(router.restore_map(account, map), "cannot restore enabled map " + map);
    auto& instance = *router.world_for(account);
    instance.enqueue_name(account, "World transfer test");
    instance.enqueue_join(account, connection);
    instance.step(0.0001);
    const auto* player = instance.players().find_account(account);
    check(player && player->phase == sim::PlayerPhase::alive,
          "enabled map has no safe initial spawn: " + map);
    check(!instance.map().blocked(instance.bodies().find(player->body)->position, 25),
          "initial player was placed in a collision: " + map);
    router.remember(account, instance);
    return instance;
  }

  std::size_t active_bodies() const {
    std::size_t count{};
    for (const auto& [name, instance] : router.worlds()) {
      (void)name;
      const auto* player = instance->players().find_account(account);
      if (!player) {
        continue;
      }
      const auto* body = std::as_const(*instance).bodies().find(player->body);
      if (body && body->alive && player->phase == sim::PlayerPhase::alive) {
        ++count;
      }
    }
    return count;
  }
};

void all_enabled_resources_load_and_spawn() {
  const auto index = core::load_json(root / "data/maps/index.json");
  std::size_t enabled{};
  for (const auto& entry : index.at("maps").items()) {
    if (!entry.at("enabled").as_bool()) {
      continue;
    }
    Fixture fixture;
    const auto name = entry.at("mapId").as_string();
    const auto& instance = fixture.join(name);
    check(instance.map().source_sha256() == entry.at("sourceSha256").as_string(),
          "runtime resource source hash differs: " + name);
    check(fixture.active_bodies() == 1, "enabled map spawned duplicate bodies");
    ++enabled;
  }
  check(enabled == 10, "enabled map denominator changed without updating acceptance");
}

void developer_fixtures_stay_clear_of_live_return_warps() {
  for (const std::string name : {"sewers", "factory"}) {
    Fixture fixture;
    auto& source = fixture.join(name);
    const auto before = *source.players().find_account(fixture.account);
    const auto returning =
        std::find_if(source.map().warps().begin(), source.map().warps().end(),
                     [](const auto& warp) {
                       return warp.kind == world::MapWarp::Kind::portal && warp.map == "garden";
                     });
    check(returning != source.map().warps().end() &&
              returning->contains(source.map().spawn_point()),
          name + ": fixture regression requires a spawn inside the return warp");
    // Leave the arrival trigger so normal gameplay arms this life before the
    // dev fixture runs. An already armed player must not be reset into it.
    bool left_arrival{};
    for (const core::Vec2 delta : {core::Vec2{512, 0}, {0, -512}, {-512, 0}, {0, 512}}) {
      const auto point = returning->position + delta;
      if (!source.map().blocked(point, 25) && !returning->contains(point)) {
        source.bodies().find(before.body)->position = point;
        left_arrival = true;
        break;
      }
    }
    check(left_arrival, name + ": no clear point outside arrival for fixture regression");
    fixture.router.step(0.0001);
    for (const std::string scene : {"target", "drop", "target"}) {
      source.enqueue_fixture(scene);
      fixture.router.step(0.0001);
      const auto* player = source.players().find_account(fixture.account);
      check(fixture.router.world_for(fixture.account) == &source && player &&
                player->life == before.life && player->body == before.body &&
                player->phase == sim::PlayerPhase::alive && fixture.active_bodies() == 1,
            name + ": " + scene + " fixture triggered the return portal");
      const auto position = source.bodies().find(player->body)->position;
      check(!source.map().blocked(position, 25) &&
                std::none_of(source.map().warps().begin(), source.map().warps().end(),
                             [&](const auto& warp) {
                               return warp.kind == world::MapWarp::Kind::portal && !warp.map.empty() &&
                                      warp.contains(position);
                             }),
            name + ": fixture put the player in a wall or warp");
      const auto entities = source.visible_entities();
      check(std::any_of(entities.begin(), entities.end(),
                        [&](const auto& entity) {
                          if (scene == "target") {
                            return entity.kind == world::EntityKind::mob &&
                                   entity.mob == world::Mob::rock &&
                                   (entity.position - position - core::Vec2{150, 0}).length() < 1 &&
                                   !source.map().blocked(entity.position, entity.radius);
                          }
                          return entity.kind == world::EntityKind::drop &&
                                 (entity.position - position).length() <= 300.01 &&
                                 !source.map().blocked(entity.position, 0);
                        }),
            name + ": " + scene + " fixture entities did not move with the player scene");
    }
    // The same life must still enter the real return portal normally.
    source.bodies().find(before.body)->position = returning->position;
    fixture.router.step(0.0001);
    fixture.advance(1.0);
    auto* target = fixture.router.world_for(fixture.account);
    check(target->map().map_id() == "garden" &&
              target->players().find_account(fixture.account)->life != before.life &&
              fixture.active_bodies() == 1,
          name + ": fixture placement disabled the live return portal");
  }
}

// The runtime uses a QuadTree. This exhaustive reference uses winding numbers
// and every polygon, so a missed spatial-index candidate cannot hide behind
// the same broad-phase implementation.
bool brute_blocked(const world::GardenMap& map, core::Vec2 point, double radius) {
  const auto& bounds = map.bounds();
  if (point.x - radius < bounds.min_x || point.x + radius > bounds.max_x ||
      point.y - radius < bounds.min_y || point.y + radius > bounds.max_y) {
    return true;
  }
  const auto cross = [](core::Vec2 a, core::Vec2 b) { return a.x * b.y - a.y * b.x; };
  for (const auto& polygon : map.collision_shapes()) {
    int winding{};
    for (std::size_t i = 0; i < polygon.points.size(); ++i) {
      const auto first = polygon.points[i];
      const auto second = polygon.points[(i + 1) % polygon.points.size()];
      const auto edge = second - first;
      const auto relative = point - first;
      if (first.y <= point.y && second.y > point.y && cross(edge, relative) > 0) {
        ++winding;
      }
      if (first.y > point.y && second.y <= point.y && cross(edge, relative) < 0) {
        --winding;
      }
      const double parameter =
          edge.squared_length() > 0
              ? std::clamp(relative.dot(edge) / edge.squared_length(), 0.0, 1.0)
              : 0;
      if ((point - (first + edge * parameter)).squared_length() < radius * radius) {
        return true;
      }
    }
    if (winding != 0) {
      return true;
    }
  }
  return false;
}

void all_enabled_spatial_indices_match_exhaustive_geometry() {
  const auto index = core::load_json(root / "data/maps/index.json");
  std::mt19937_64 random(0x573331);
  for (const auto& entry : index.at("maps").items()) {
    if (!entry.at("enabled").as_bool()) {
      continue;
    }
    const auto map = world::GardenMap::load(root / "data/maps" / entry.at("compiled").as_string(),
                                            entry.at("sha256").as_string());
    for (int sample = 0; sample < 512; ++sample) {
      const auto unit = [&] { return static_cast<double>(random() % 1'000'003) / 1'000'003.0; };
      const core::Vec2 point{unit() * map.bounds().max_x, unit() * map.bounds().max_y};
      for (const auto radius : {0.0, 25.0, 128.0}) {
        check(map.blocked(point, radius) == brute_blocked(map, point, radius),
              map.map_id() + ": spatial index differs from exhaustive geometry at sample " +
                  std::to_string(sample));
      }
    }
  }
}

void every_static_edge_commits_once_and_changes_life() {
  const auto index = core::load_json(root / "data/maps/index.json");
  std::size_t count{};
  for (const auto& edge : index.at("staticWarps").items()) {
    if (!edge.at("enabled").as_bool()) {
      continue;
    }
    Fixture fixture;
    const auto source_name = edge.at("sourceMap").as_string();
    const auto target_name = edge.at("targetMap").as_string();
    const auto point = edge.at("targetName").as_string();
    const auto label = source_name + "/" + edge.at("sourceName").as_string() + " -> " + target_name;
    auto& source = fixture.join(source_name);
    const auto before = *source.players().find_account(fixture.account);
    auto* profile = source.profile(before.body);
    profile->health *= 0.75;
    const auto health = profile->health;
    const auto original_profile_name = profile->name;
    sim::PlayerInput late_input{7, sim::input_baseline_bit, 0, 100};
    check(source.enqueue_input(fixture.connection, before.life, late_input),
          "cannot queue source input");
    const auto result = fixture.router.transfer(fixture.account, fixture.connection, before.life,
                                                target_name, point, "static-edge");
    check(result.committed(), label + ": transfer rejected: " +
                                  app::transfer_reason_name(result.reason));
    check(result.phase == app::TransferPhase::active,
          label + ": transfer closed before destination consumption");
    check(result.source == source_name && result.destination == target_name,
          label + ": wrong operation ownership");
    auto& target = *fixture.router.world_for(fixture.account);
    const auto after = *target.players().find_account(fixture.account);
    check(target.map().map_id() == target_name, label + ": router retained source ownership");
    check(after.life != before.life && after.body != before.body,
          label + ": cross-map life/entity identity was reused");
    check(after.controller == fixture.connection, label + ": controller was lost");
    check(!source.bodies().find(before.body), label + ": source body remains alive");
    check(!source.profile(before.body), label + ": source profile was not removed");
    check(!target.map().blocked(target.bodies().find(after.body)->position, 25),
          label + ": target body overlaps collision");
    check(target.profile(after.body)->health == health &&
              target.profile(after.body)->name == original_profile_name,
          label + ": authoritative health/name changed during transfer");
    check(fixture.active_bodies() == 1, label + ": account has multiple active bodies");
    check(source.players().apply_input(fixture.connection, before.life, late_input, 0.05, 100, 100,
                                       0) == sim::InputApplyStatus::rejected,
          label + ": old source input remains authorized");
    check(target.players().apply_input(fixture.connection, before.life, late_input, 0.05, 100, 100,
                                       0) == sim::InputApplyStatus::rejected,
          label + ": old life controls target body");
    const auto replay = fixture.router.transfer(fixture.account, fixture.connection, before.life,
                                                target_name, point, "static-edge");
    check(replay.committed() && replay.replayed && replay.destination_life == after.life,
          label + ": same operation was not idempotent");
    check(target.players().find_account(fixture.account)->body == after.body &&
              fixture.active_bodies() == 1,
          label + ": replay created a second body");
    const auto conflict = fixture.router.transfer(fixture.account, fixture.connection, after.life,
                                                  source_name, "", "static-edge");
    check(!conflict.committed() && conflict.reason == app::TransferReason::operation_conflict,
          label + ": reused key with another destination was accepted");
    const auto pending = fixture.router.transfer(fixture.account, fixture.connection, after.life,
                                                 source_name, "", "too-early");
    check(!pending.committed() && pending.reason == app::TransferReason::transfer_pending,
          label + ": a second transfer started before destination confirmation");
    fixture.router.confirm_projection(fixture.account, source);
    check(fixture.router.operations().at({fixture.account, "static-edge"}).phase ==
              app::TransferPhase::active,
          label + ": source confirmation closed destination transfer");
    fixture.router.confirm_projection(fixture.account, target);
    check(fixture.router.operations().at({fixture.account, "static-edge"}).phase ==
              app::TransferPhase::completed,
          label + ": destination confirmation did not close transfer");
    ++count;
  }
  check(count == 24, "enabled static-edge denominator changed without acceptance");
}

void completed_history_does_not_replace_pending_confirmations() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  const auto first_life = source.players().find_account(fixture.account)->life;
  const core::AccountId other{18};
  const core::ConnectionId other_connection{24};
  source.enqueue_name(other, "Other transfer test");
  source.enqueue_join(other, other_connection);
  source.step(0.0001);
  const auto* other_player = source.players().find_account(other);
  check(other_player && other_player->phase == sim::PlayerPhase::alive,
        "second transfer account failed to spawn");
  fixture.router.remember(other, source);
  const auto first = fixture.router.transfer(fixture.account, fixture.connection, first_life,
                                             "desert", "", "first");
  const auto concurrent =
      fixture.router.transfer(other, other_connection, other_player->life, "ocean", "", "other");
  check(first.committed() && concurrent.committed(), "independent transfers did not start");
  auto& desert = *fixture.router.world_for(fixture.account);
  auto& ocean = *fixture.router.world_for(other);
  const auto phase = [&](core::AccountId account, const std::string& key) {
    return fixture.router.operations().at({account, key}).phase;
  };

  // Evict terminal history while both active entries must keep their identity.
  for (std::size_t i = 0; i < 3 * app::WorldRouter::transfer_history_limit; ++i) {
    const auto rejected = fixture.router.transfer(fixture.account, fixture.connection, {}, "garden",
                                                  "", "history-" + std::to_string(i));
    check(rejected.phase == app::TransferPhase::rejected && !rejected.replayed,
          "history fixture did not retain a rejected operation");
  }
  fixture.router.confirm_projection(core::AccountId(999), desert);
  fixture.router.confirm_projection(fixture.account, source);
  fixture.router.confirm_projection(fixture.account, ocean);
  check(phase(fixture.account, "first") == app::TransferPhase::active &&
            phase(other, "other") == app::TransferPhase::active,
        "an unrelated receipt completed an active transfer");
  fixture.router.confirm_projection(fixture.account, desert);
  fixture.router.confirm_projection(fixture.account, desert);
  check(phase(fixture.account, "first") == app::TransferPhase::completed &&
            phase(other, "other") == app::TransferPhase::active,
        "destination receipt did not complete only its account's transfer");

  const auto second = fixture.router.transfer(fixture.account, fixture.connection,
                                              desert.players().find_account(fixture.account)->life,
                                              "garden", "", "second");
  check(second.committed(), "completed transfer still blocks the next transfer");
  const auto replay = fixture.router.transfer(fixture.account, fixture.connection, first_life,
                                              "desert", "", "first");
  const auto conflict = fixture.router.transfer(fixture.account, fixture.connection, first_life,
                                                "ocean", "", "first");
  check(replay.replayed && replay.phase == app::TransferPhase::completed &&
            replay.destination_life == first.destination_life && conflict.replayed &&
            conflict.reason == app::TransferReason::operation_conflict,
        "completed result lost its idempotent replay or conflict result");
  const auto pending = fixture.router.transfer(fixture.account, fixture.connection,
                                               source.players().find_account(fixture.account)->life,
                                               "ocean", "", "pending");
  check(pending.reason == app::TransferReason::transfer_pending,
        "historical replay replaced the current transfer");
  fixture.router.confirm_projection(fixture.account, desert);
  fixture.router.confirm_projection(other, ocean);
  check(phase(fixture.account, "second") == app::TransferPhase::active &&
            phase(other, "other") == app::TransferPhase::completed,
        "old or concurrent receipt changed the current transfer");
  fixture.router.confirm_projection(fixture.account, source);
  fixture.router.confirm_projection(fixture.account, source);
  check(phase(fixture.account, "second") == app::TransferPhase::completed &&
            phase(fixture.account, "first") == app::TransferPhase::completed &&
            fixture.active_bodies() == 1,
        "current receipt did not preserve completed history and one owner");
  const auto third = fixture.router.transfer(fixture.account, fixture.connection,
                                             source.players().find_account(fixture.account)->life,
                                             "desert", "", "third");
  check(third.committed(), "completed current transfer retained its pending entry");
}

void terminal_history_is_bounded_without_blocking_transfers() {
  constexpr auto limit = app::WorldRouter::transfer_history_limit;
  const auto map = [](const std::string& name) {
    return std::make_shared<const world::GardenMap>(world::GardenMap::load_from_text(
        R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
        "source":{"sha256":"test"},"grid":{"width":8,"height":8,"tileWidth":512},
        "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
        "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
        "spawn":[256,256],"collision":[],"spawnAreas":[],"checkpoints":[],
        "warps":[],"respawnAreas":[]})"));
  };
  world::WorldInstance garden(core::WorldInstanceId(1), map("garden"), 1, catalog());
  app::WorldRouter router(garden, catalog(), 1);
  router.register_map(map("desert"));
  const core::AccountId account(17), other(18);
  const core::ConnectionId connection(23), other_connection(24);
  garden.enqueue_join(account, connection);
  garden.enqueue_join(other, other_connection);
  garden.step(.0001);
  const auto pending =
      router.transfer(other, other_connection, garden.players().find_account(other)->life, "desert",
                      "", "unconfirmed");
  check(pending.committed(), "concurrent transfer did not start");
  app::TransferOperation first, last;
  for (unsigned i = 0; i < 17000; ++i) {
    auto* source = router.world_for(account);
    last = router.transfer(account, connection, source->players().find_account(account)->life,
                           source == &garden ? "desert" : "garden", "",
                           "bounded-" + std::to_string(i));
    check(last.committed(), "terminal history blocked a later transfer");
    if (i == 0) {
      first = last;
    }
    router.confirm_projection(account, *router.world_for(account));
    check(router.operations().size() <= limit + 1,
          "terminal history exceeded its bound plus the unconfirmed transfer");
  }
  check(!router.operations().contains({account, first.key}) &&
            router.operations().at({other, pending.key}).phase == app::TransferPhase::active,
        "history pruning retained the oldest result or erased an active transfer");
  const auto replay =
      router.transfer(account, connection, last.source_life, last.destination, "", last.key);
  check(replay.replayed && replay.phase == app::TransferPhase::completed &&
            replay.destination_life == last.destination_life,
        "recent completed transfer lost its idempotent result");
  const auto expired =
      router.transfer(account, connection, first.source_life, first.destination, "", first.key);
  check(!expired.committed() && expired.reason == app::TransferReason::stale_life_or_controller &&
            router.world_for(account)->players().find_account(account)->life ==
                last.destination_life,
        "an expired retry repeated the old ownership mutation");
  router.confirm_projection(other, *router.world_for(other));
  check(router.operations().at({other, pending.key}).phase == app::TransferPhase::completed &&
            router.operations().size() <= limit,
        "pruning broke the outstanding confirmation or terminal history bound");
}

void every_static_source_warp_triggers_and_arrival_is_debounced() {
  const auto index = core::load_json(root / "data/maps/index.json");
  std::size_t count{};
  for (const auto& edge : index.at("staticWarps").items()) {
    if (!edge.at("enabled").as_bool()) {
      continue;
    }
    Fixture fixture;
    const auto source_name = edge.at("sourceMap").as_string();
    const auto target_name = edge.at("targetMap").as_string();
    auto& source = fixture.join(source_name);
    // This enumerates map edges. Natural mobs can now push a stationary
    // flower out of an entrance during its cancelable one-second charge.
    source.enqueue_fixture("empty");
    fixture.router.step(0.0001);
    const auto before = *source.players().find_account(fixture.account);
    const auto label = source_name + "/" + edge.at("sourceName").as_string();
    check(fixture.router.position_at_warp(
              fixture.account, static_cast<std::uint32_t>(edge.at("sourceId").as_integer())),
          label + ": warp trigger has no safe source point");
    fixture.router.step(0.0001);
    check(fixture.router.world_for(fixture.account) == &source &&
              source.view(before.body)->appearance_flags & 32u,
          label + ": entering the portal must first charge in the source world");
    fixture.advance(1.0);
    auto* target = fixture.router.world_for(fixture.account);
    if (target->map().map_id() != target_name) {
      const auto* current = source.players().find_account(fixture.account);
      const auto* body = current ? source.bodies().find(current->body) : nullptr;
      std::string detail = label +
                           ": source trigger did not transfer; actual=" + target->map().map_id() +
                           "; operations=" + std::to_string(fixture.router.operations().size());
      if (current) {
        detail += "; phase=" + std::to_string(static_cast<int>(current->phase));
      }
      if (body) {
        detail += "; position=" + std::to_string(body->position.x) + "," +
                  std::to_string(body->position.y);
        if (const auto* profile = source.profile(body->id)) {
          detail += "; health=" + std::to_string(profile->health);
        }
        for (const auto& warp : source.map().warps()) {
          if (warp.contains(body->position)) {
            detail += "; inside=" + warp.name;
          }
        }
      }
      for (const auto& [identity, operation] : fixture.router.operations()) {
        (void)identity;
        detail += "; " + operation.destination + "/" + operation.destination_point + ":" +
                  app::transfer_reason_name(operation.reason);
      }
      check(false, detail);
    }
    const auto after = *target->players().find_account(fixture.account);
    check(after.life != before.life && fixture.active_bodies() == 1,
          label + ": triggered transfer did not replace unique life");
    fixture.router.step(0.0001);
    check(fixture.router.world_for(fixture.account) == target &&
              target->players().find_account(fixture.account)->life == after.life,
          label + ": arrival instantly retriggered the return warp");
    ++count;
  }
  check(count == 24, "not every enabled static warp was triggered");
}

core::Vec2 outside_portal(const world::WorldInstance& instance, const world::MapWarp& warp) {
  for (const core::Vec2 delta : {core::Vec2{512, 0}, {0, -512}, {-512, 0}, {0, 512}}) {
    const auto point = instance.map().resolve_move(warp.position, delta, 25);
    if (!instance.map().blocked(point, 25) && !warp.contains(point)) return point;
  }
  throw std::runtime_error("Portal has no reachable exterior for cancellation test");
}

const world::MapWarp& portal_to(const world::WorldInstance& instance, const std::string& map) {
  const auto found = std::find_if(instance.map().warps().begin(), instance.map().warps().end(),
      [&](const auto& warp) { return warp.kind == world::MapWarp::Kind::portal && warp.map == map; });
  check(found != instance.map().warps().end(), "Missing test portal to " + map);
  return *found;
}

bool portal_charging(const world::WorldInstance& instance, core::EntityId body) {
  const auto view = instance.view(body);
  return view && (view->appearance_flags & 32u) != 0;
}

void recorded_portal_vortex_matches_battery_tail() {
  const auto recording = core::load_json(root / "tests/recording/fixtures/sewers-portal-motion.json");
  const auto point = [](const core::JsonValue& value) {
    return core::Vec2{value.items()[0].as_number(), value.items()[1].as_number()};
  };
  Fixture fixture;
  auto& source = fixture.join("garden");
  source.enqueue_fixture("empty");
  source.step(.0001);
  const auto flower = source.players().find_account(fixture.account)->body;
  const auto& samples = recording.at("samples").items();
  auto* body = source.bodies().find(flower);
  body->position = point(samples.front().at("position"));
  auto* profile = source.profile(flower);
  profile->knockback = point(recording.at("initialVelocityUnitsPerSecond"));
  profile->portal_center = point(recording.at("portalCenter"));
  profile->portal_charging = true;
  profile->status.invulnerable_until = source.elapsed() + 60;
  // Seed once, then run the actual movement/contact/petal pipeline. Resetting
  // to recorded endpoints per tick would hide integration or velocity errors.
  double previous_time = samples.front().at("serverTimeMs").as_number();
  for (std::size_t index = 1; index < samples.size(); ++index) {
    const auto& sample = samples[index];
    const double time = sample.at("serverTimeMs").as_number();
    source.step((time - previous_time) / 1000);
    const double error = (source.bodies().find(flower)->position - point(sample.at("position"))).length();
    check(error < .01, "Recorded portal vortex diverged at tick " +
          std::to_string(static_cast<unsigned>(sample.at("tick").as_number())) +
          ": error=" + std::to_string(error));
    previous_time = time;
  }
}

void portal_vortex_moves_without_input_and_stops_pulling_after_exit() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  source.enqueue_fixture("empty");
  fixture.router.step(.0001);
  const auto player = *source.players().find_account(fixture.account);
  const auto& entrance = portal_to(source, "sewers");
  const auto initial = entrance.position + core::Vec2{60, 0};
  source.bodies().find(player.body)->position = initial;
  source.profile(player.body)->status.invulnerable_until = source.elapsed() + 60;
  fixture.router.step(.0001);
  fixture.advance(.6);
  const auto offset = source.bodies().find(player.body)->position - entrance.position;
  check((source.bodies().find(player.body)->position - initial).length() > 30 &&
            portal_charging(source, player.body) && source.profile(player.body)->portal_center &&
            offset.length() < 100 && !source.players().find_account(fixture.account)->lastInputSequence,
        "An armed entrance must orbit the real body with no movement requests");
  const auto outside = outside_portal(source, entrance);
  source.bodies().find(player.body)->position = outside;
  source.profile(player.body)->knockback = {};
  fixture.router.step(.05);
  check(!portal_charging(source, player.body) && !source.profile(player.body)->portal_center &&
            source.profile(player.body)->knockback == core::Vec2{},
        "An exited portal kept its force, center, or native spin");
}

void portal_charge_keeps_movement_and_cancels_on_exit() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  source.enqueue_fixture("empty");
  fixture.router.step(0.0001);  // Outside the entrance, so this life is armed.
  const auto before = *source.players().find_account(fixture.account);
  const auto& entrance = portal_to(source, "sewers");
  const auto outside = outside_portal(source, entrance);
  source.bodies().find(before.body)->position = entrance.position;
  source.profile(before.body)->status.invulnerable_until = source.elapsed() + 60;
  fixture.router.step(0.0001);
  fixture.advance(0.4);
  check(fixture.router.world_for(fixture.account) == &source &&
            portal_charging(source, before.body) && fixture.active_bodies() == 1,
        "Entrance charge must retain source authority, life and native spin");
  sim::PlayerInput movement{1, 0, std::atan2(outside.y - entrance.position.y,
                                          outside.x - entrance.position.x), 100};
  check(source.enqueue_input(fixture.connection, before.life, movement),
        "Source charge refused a current movement input");
  fixture.router.step(0.05);
  const auto moved_position = source.bodies().find(before.body)->position;
  check((moved_position - entrance.position).length() > 0.001 &&
            entrance.contains(moved_position) && portal_charging(source, before.body),
        "Player movement froze while charging inside the entrance");
  movement.sequence = 2;
  movement.distance = 0;
  source.enqueue_input(fixture.connection, before.life, movement);
  source.bodies().find(before.body)->position = outside;
  fixture.router.step(0.05);
  check(!portal_charging(source, before.body), "Leaving entrance did not clear native spin");
  fixture.advance(0.8);
  check(fixture.router.world_for(fixture.account) == &source &&
            fixture.router.operations().empty(),
        "Canceled entrance timer transferred the player after leaving");
  source.bodies().find(before.body)->position = entrance.position;
  fixture.router.step(0.0001);
  fixture.advance(0.95);
  check(fixture.router.world_for(fixture.account) == &source &&
            source.players().find_account(fixture.account)->life == before.life &&
            portal_charging(source, before.body),
        "Reentering reused elapsed time from a canceled charge");
  fixture.advance(0.05);
  auto* target = fixture.router.world_for(fixture.account);
  check(target->map().map_id() == "sewers" && fixture.active_bodies() == 1 &&
            fixture.router.operations().begin()->second.source_spin_completed,
        "A full one-second entrance did not commit exactly one charged transfer");

  fixture.router.confirm_projection(fixture.account, *target);
  const auto arrival = *target->players().find_account(fixture.account);
  target->profile(arrival.body)->status.invulnerable_until = target->elapsed() + 60;
  fixture.advance(1.2);
  check(fixture.router.world_for(fixture.account) == target &&
            !portal_charging(*target, arrival.body),
        "Arrival retriggered the destination return entrance without leaving it");
  const auto& returning = portal_to(*target, "garden");
  target->bodies().find(arrival.body)->position = outside_portal(*target, returning);
  fixture.router.step(0.0001);
  target->bodies().find(arrival.body)->position = returning.position;
  fixture.router.step(0.0001);
  fixture.advance(1.0);
  check(fixture.router.world_for(fixture.account) == &source && fixture.active_bodies() == 1,
        "An old map's departed record canceled the active return entrance timer");
}

void portal_charge_cancels_on_controller_loss_and_new_life() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  source.enqueue_fixture("empty");
  fixture.router.step(0.0001);
  const auto before = *source.players().find_account(fixture.account);
  const auto& entrance = portal_to(source, "sewers");
  source.bodies().find(before.body)->position = entrance.position;
  fixture.router.step(0.0001);
  fixture.advance(0.75);
  source.enqueue_leave(fixture.connection, sim::LeaveKind::disconnected);
  fixture.router.step(0.05);
  check(!portal_charging(source, before.body) && fixture.router.operations().empty(),
        "Losing the controller did not cancel the source charge");
  const core::ConnectionId replacement(24);
  source.enqueue_join(fixture.account, replacement);
  fixture.router.step(0.05);
  fixture.advance(0.95);
  check(fixture.router.world_for(fixture.account) == &source &&
            source.players().find_account(fixture.account)->life == before.life &&
            portal_charging(source, before.body),
        "Reconnect reused the disconnected entrance timer or replaced its life");
  source.enqueue_kill(before.life);
  fixture.router.step(0.0001);
  check(source.players().find_account(fixture.account)->phase == sim::PlayerPhase::dead &&
            !portal_charging(source, before.body) && fixture.router.operations().empty(),
        "Dying during entrance charge committed a transfer or retained its spin");
  source.enqueue_respawn(replacement, before.life);
  fixture.router.step(0.05);
  const auto after = *source.players().find_account(fixture.account);
  check(after.life != before.life && after.phase == sim::PlayerPhase::alive,
        "Entrance life reset test did not respawn");
  source.bodies().find(after.body)->position = entrance.position;
  fixture.router.step(0.0001);
  fixture.advance(0.95);
  check(fixture.router.world_for(fixture.account) == &source &&
            portal_charging(source, after.body),
        "New life inherited the dead life's nearly complete entrance charge");
  fixture.advance(0.05);
  check(fixture.router.world_for(fixture.account)->map().map_id() == "sewers" &&
            fixture.active_bodies() == 1,
        "New life could not complete its own one-second entrance charge");
}

void failure_and_reconnect_keep_one_authoritative_source() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  const auto before = *source.players().find_account(fixture.account);
  const auto reject = [&](const std::string& map, const std::string& point, core::LifeId life,
                          core::ConnectionId connection, const std::string& key) {
    const auto result = fixture.router.transfer(fixture.account, connection, life, map, point, key);
    check(!result.committed(), "invalid transfer committed: " + key);
    check(fixture.router.world_for(fixture.account) == &source &&
              source.players().find_account(fixture.account)->body == before.body &&
              source.players().find_account(fixture.account)->life == before.life &&
              fixture.active_bodies() == 1,
          "transfer failure changed authoritative source: " + key);
    return result;
  };
  reject("missing-map", "", before.life, fixture.connection, "missing");
  reject("pvp1", "", before.life, fixture.connection, "disabled-map");
  reject("br/pyramid", "to_desert", before.life, fixture.connection, "dynamic");
  reject("desert", "missing-point", before.life, fixture.connection, "missing-point");
  reject("desert", "to_garden", core::LifeId(before.life.value() + 1), fixture.connection,
         "stale-life");
  reject("desert", "to_garden", before.life, core::ConnectionId(999), "wrong-controller");
  const auto repeated = reject("missing-map", "", before.life, fixture.connection, "missing");
  check(repeated.replayed, "failed operation did not have a stable retry result");

  const core::AccountId blocker(200);
  const core::ConnectionId blocker_connection(201);
  check(fixture.router.restore_map(blocker, "desert"), "cannot create target for blocked test");
  auto& target = *fixture.router.world_for(blocker);
  target.enqueue_join(blocker, blocker_connection);
  target.step(0.0001);
  const auto* blocker_player = target.players().find_account(blocker);
  check(blocker_player && blocker_player->phase == sim::PlayerPhase::alive,
        "blocker failed to spawn");
  const auto landing = std::find_if(target.map().warps().begin(), target.map().warps().end(),
                                    [](const auto& warp) { return warp.name == "to_garden"; });
  check(landing != target.map().warps().end(), "desert target name missing");
  target.bodies().find(blocker_player->body)->position = landing->position;
  // A fully occupied landing neighborhood must reject; one ordinary body now
  // allows a safe adjacent landing instead of overlapping or blocking the warp.
  target.profile(blocker_player->body)->radius = 1000;
  const auto blocked = reject("desert", "to_garden", before.life, fixture.connection, "occupied");
  check(blocked.reason == app::TransferReason::destination_blocked,
        "occupied target failed for an unrelated reason");

  source.enqueue_leave(fixture.connection, sim::LeaveKind::disconnected);
  source.step(0.0001);
  const core::ConnectionId replacement(24);
  source.enqueue_join(fixture.account, replacement);
  source.step(0.0001);
  check(source.players().find_account(fixture.account)->life == before.life,
        "physical reconnect duplicated the source life");
  reject("ocean", "to_garden", before.life, fixture.connection, "old-physical-controller");
  const auto result = fixture.router.transfer(fixture.account, replacement, before.life, "ocean",
                                              "to_garden", "after-reconnect");
  check(result.committed() && fixture.active_bodies() == 1,
        "replacement controller could not transfer exactly once");
}
void refused_attachment_restores_the_source() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  const auto before = *source.players().find_account(fixture.account);
  source.profile(before.body)->health = 42;
  const core::AccountId blocker(200);
  check(fixture.router.restore_map(blocker, "desert"), "cannot prepare attachment refusal");
  auto& target = *fixture.router.world_for(blocker);
  // Simulate a destination reservation that cannot bind the incoming control
  // connection. Geometry and account reservation succeed before detach.
  target.enqueue_join(blocker, fixture.connection);
  target.step(0.0001);
  const auto result = fixture.router.transfer(fixture.account, fixture.connection, before.life,
                                              "desert", "to_garden", "refused-attachment");
  check(result.phase == app::TransferPhase::rolled_back &&
            result.reason == app::TransferReason::destination_refused,
        "destination refusal did not run source rollback");
  const auto* restored = source.players().find_account(fixture.account);
  check(fixture.router.world_for(fixture.account) == &source && restored &&
            restored->phase == sim::PlayerPhase::alive && fixture.active_bodies() == 1 &&
            restored->life != before.life && restored->controller == fixture.connection &&
            source.profile(restored->body)->health == 42,
        "rollback did not restore one authoritative source life and its state");
  check(!source.bodies().find(before.body), "rollback revived the stale source body identity");
  check(!target.players().find_account(fixture.account),
        "refusal left a second destination player");
  const auto replay = fixture.router.transfer(fixture.account, fixture.connection, before.life,
                                              "desert", "to_garden", "refused-attachment");
  check(replay.phase == app::TransferPhase::rolled_back && replay.replayed &&
            source.players().find_account(fixture.account)->life == restored->life,
        "rollback retry repeated the handoff");
  for (std::size_t i = 0; i < 2 * app::WorldRouter::transfer_history_limit; ++i) {
    fixture.router.transfer(fixture.account, fixture.connection, {}, "desert", "",
                            "rejected-" + std::to_string(i));
  }
  check(!fixture.router.operations().contains({fixture.account, result.key}) &&
            fixture.router.operations().size() <= app::WorldRouter::transfer_history_limit,
        "rejected and rolled-back transfers must share the bounded terminal history");
}
void crystal_rooms_are_private_and_released_after_projection() {
  Fixture fixture;
  auto& source = fixture.join("garden");
  const auto before = *source.players().find_account(fixture.account);
  const auto entered = fixture.router.transfer(fixture.account, fixture.connection, before.life,
                                                "crystal_room", "", "crystal-enter");
  check(entered.committed(), "the Garden can enter Crystal Room");
  auto* first = fixture.router.world_for(fixture.account);
  first->step(.0001);
  check(first->map().map_id() == "crystal_room" &&
            fixture.router.persistent_map(fixture.account) == "garden",
        "private Crystal Room retains the Garden as the saved main map");
  check(fixture.router.admin_world("crystal_room") == nullptr &&
            fixture.router.admin_world("crystal_room:17") == nullptr &&
            !fixture.router.restore_map(core::AccountId(99), "crystal_room:17"),
        "a private route cannot be selected or mutated through a public route");
  const core::AccountId other(18);
  check(fixture.router.restore_map(other, "crystal_room"), "second account can enter its room");
  auto* second = fixture.router.world_for(other);
  second->enqueue_join(other, core::ConnectionId(24));
  second->step(.0001);
  check(first != second && first->id() != second->id() && &first->map() == &second->map(),
        "Crystal rooms share immutable geometry while isolating simulation state");
  check(!first->players().find_account(other) &&
            !second->players().find_account(fixture.account),
        "Crystal Room contains only its owner's player");
  const auto first_npc = first->nearby_npc(fixture.account, world::MapObjectKind::crystal);
  const auto second_npc = second->nearby_npc(other, world::MapObjectKind::crystal);
  check(first_npc && second_npc && first_npc->id != second_npc->id &&
            first_npc->rarity == world::Rarity::super && first_npc->invulnerable &&
            (first_npc->position - core::Vec2{1536, 1536}).length() < 1e-9,
        "each private room has its own invulnerable Super Crystal at the original point");
  fixture.router.confirm_projection(fixture.account, *first);
  const auto returned = fixture.router.transfer(
      fixture.account, fixture.connection, first->players().find_account(fixture.account)->life,
      "garden", "", "crystal-return");
  check(returned.committed() && returned.source == "crystal_room",
        "Crystal return records the resource identity");
  fixture.router.step(.0001);
  check(fixture.router.find_world("crystal_room:17") == first,
        "return retains the private source until the destination baseline is consumed");
  fixture.router.confirm_projection(fixture.account, source);
  fixture.router.step(.0001);
  check(!fixture.router.find_world("crystal_room:17") &&
            fixture.router.world_for(other) == second,
        "completed return reclaims only the departed account's private simulation");
  fixture.router.reset_document(other, "garden");
  fixture.router.step(.0001);
  check(!fixture.router.find_world("crystal_room:18"),
        "a document reset releases an abandoned private room");

  Fixture refused;
  auto& refused_source = refused.join("garden");
  const auto rejected = refused.router.transfer(
      refused.account, refused.connection, refused_source.players().find_account(refused.account)->life,
      "crystal_room", "missing-point", "crystal-refused");
  check(!rejected.committed(), "a missing Crystal Room landing is rejected");
  refused.router.step(.0001);
  check(!refused.router.find_world("crystal_room:17") &&
            refused.router.world_for(refused.account) == &refused_source,
        "a refused transfer does not retain an unowned private simulation");
}
}  // namespace

int main() {
  try {
    developer_fixtures_stay_clear_of_live_return_warps();
    all_enabled_resources_load_and_spawn();
    all_enabled_spatial_indices_match_exhaustive_geometry();
    every_static_edge_commits_once_and_changes_life();
    completed_history_does_not_replace_pending_confirmations();
    terminal_history_is_bounded_without_blocking_transfers();
    every_static_source_warp_triggers_and_arrival_is_debounced();
    recorded_portal_vortex_matches_battery_tail();
    portal_vortex_moves_without_input_and_stops_pulling_after_exit();
    portal_charge_keeps_movement_and_cancels_on_exit();
    portal_charge_cancels_on_controller_loss_and_new_life();
    failure_and_reconnect_keep_one_authoritative_source();
    refused_attachment_restores_the_source();
    crystal_rooms_are_private_and_released_after_projection();
    std::cout
        << "World transfers: 9 map spawns, 24 edges, private Crystal rooms, failures and reconnect passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
