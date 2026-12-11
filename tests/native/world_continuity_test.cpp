#include "world/world_instance.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;
namespace {
int failures{};
void check(bool value, const std::string& message) {
  if (!value) {
    ++failures;
    std::cerr << "FAIL " << message << '\n';
  }
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
w::GardenMap fixture(std::string name = "fixture", bool dummy = false, unsigned rarity = 0) {
  std::string text = R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
    "source":{"sha256":"0000000000000000000000000000000000000000000000000000000000000000"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[256,256],"collision":[],
    "spawnAreas":[
      {"id":"point-a","points":[[3000,3000]],"mobs":"rock","density":0,"difficulty":75,"team":2,"extraSpawnDelay":0,"forceRarity":0},
      {"id":"point-b","points":[[3000,3000]],"mobs":"rock","density":0,"difficulty":75,"team":0,"extraSpawnDelay":0,"maxRarity":0}
    ],
    "checkpoints":[
      {"id":"a","x":768,"y":768,"width":512,"height":512,"center":[1024,1024],"level":2},
      {"id":"b","x":1792,"y":768,"width":512,"height":512,"center":[2048,1024],"level":2},
      {"id":"c","x":2816,"y":768,"width":512,"height":512,"center":[3072,1024],"level":1}
    ],"warps":[],"respawnAreas":[{"x":128,"y":128,"width":512,"height":512,"center":[256,256]}]})";
  if (dummy) {
    for (std::size_t position = 0;
         (position = text.find("\"mobs\":\"rock\"", position)) != std::string::npos;) {
      text.replace(position, 13, "\"mobs\":\"dummy\"");
      position += 14;
    }
    const auto forced = text.find("\"forceRarity\":0");
    text.replace(forced, 15, "\"forceRarity\":" + std::to_string(rarity));
  }
  return w::GardenMap::load_from_text(text);
}
const sim::PlayerRecord& player(const w::WorldInstance& world, std::uint64_t account = 1) {
  const auto* result = world.players().find_account(core::AccountId(account));
  if (!result) {
    throw std::runtime_error("missing fixture player");
  }
  return *result;
}
void move_to(w::WorldInstance& world, core::Vec2 position, std::uint64_t account = 1) {
  world.bodies().find(player(world, account).body)->position = position;
}
std::size_t events(const w::WorldInstance& world, std::string_view kind) {
  return static_cast<std::size_t>(
      std::ranges::count_if(world.events(), [&](const auto& event) { return event.type == kind; }));
}
void all_original_maps_load() {
  const auto directory = std::filesystem::path(WORLD_SOURCE_ROOT) / "data/maps/world";
  std::size_t maps{}, point_spawns{}, spawn_zones{};
  for (const auto& file : std::filesystem::recursive_directory_iterator(directory)) {
    if (file.path().extension() != ".json") {
      continue;
    }
    const auto map = w::GardenMap::load(file.path());
    ++maps;
    for (const auto& area : map.spawn_areas()) {
      check(!area.id.empty(), "every original zone has stable identity");
      check(!area.mobs.empty(), "every original zone resolves mob/pool members");
      if (area.point_spawn) {
        ++point_spawns;
      }
      ++spawn_zones;
    }
    for (const auto& checkpoint : map.checkpoints()) {
      check(!checkpoint.id.empty(), "checkpoint identity retained");
    }
  }
  check(maps == 29, "all 29 original maps load without dropping semantics");
  check(point_spawns == 11, "all 11 zero-density point spawners preserved");
  check(spawn_zones > 250, "complete original spawn zone denominator retained");
}
void ecology_is_continuous() {
  w::WorldInstance first(core::WorldInstanceId(1), fixture(), 123, catalog());
  w::WorldInstance replay(core::WorldInstanceId(1), fixture(), 123, catalog());
  for (int tick = 0; tick < 30; ++tick) {
    first.step(0.05);
    replay.step(0.05);
  }
  check(first.digest() == replay.digest(), "fixed-seed ecology replays without observers");
  const auto status = first.spawn_area_status();
  check(status.size() == 2 && status[0].capacity == 1 && status[1].capacity == 1,
        "same-location point spawners remain distinct with one-mob zero density capacity");
  check(status[0].population == 1 && status[1].population == 0 && status[1].blocked_attempts > 0,
        "point spawns do not overlap and blocked positions are counted");
  const auto mobs = first.visible_entities();
  check(mobs.size() == 1 && mobs[0].rarity == w::Rarity::common,
        "force rarity overrides high difficulty");
  const auto original = mobs[0].id;
  (void)first.entities_in_interest({0, 0}, 10);
  first.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  first.step(0.05);
  first.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::voluntary);
  first.step(0.05);
  check(first.bodies().find(original) != nullptr,
        "AOI/last observer departure does not kill the natural mob");
  check(first.erase_entity(original), "natural death frees exactly its owning population slot");
  for (int tick = 0; tick < 160; ++tick) {
    first.step(0.05);
  }
  check(first.spawn_area_status()[0].population + first.spawn_area_status()[1].population == 1,
        "vacated natural point is repopulated while nobody observes");
}

void player_cleanup_preserves_wild_mobs() {
  for (const std::string action : {"death", "respawn", "leave", "expire", "transfer",
                                  "rescue", "orphan", "disconnect"}) {
    w::WorldInstance world(core::WorldInstanceId(1), fixture(), 123, catalog());
    w::Loadout equipped{};
    equipped[0] = {w::Petal::basic, w::Rarity::common};
    world.enqueue_loadout(core::AccountId(1), equipped);
    world.enqueue_loadout(core::AccountId(2), {});
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.step(.03);
    const auto life = player(world).life;
    const auto rescuer_life = player(world, 2).life;
    std::vector<core::EntityId> wild;
    for (const auto& entity : world.visible_entities())
      if (entity.kind == w::EntityKind::mob) wild.push_back(entity.id);
    check(wild.size() == 1, action + ": fixture has one natural mob");
    const auto natural = wild.front();
    const w::Mob kinds[]{w::Mob::ant_baby, w::Mob::ant_worker, w::Mob::ant_soldier,
                         w::Mob::fire_ant_soldier, w::Mob::fire_ant_burrow,
                         w::Mob::centipede, w::Mob::ant_queen, w::Mob::rock};
    for (std::size_t index = 0; index < std::size(kinds); ++index)
      wild.push_back(world.spawn_mob(kinds[index],
          {1500.0 + 200.0 * (index % 4), 2500.0 + 200.0 * (index / 4)}, 24, 1000));
    std::vector<double> health;
    for (const auto entity : wild) {
      auto* value = world.profile(entity);
      value->speed = value->damage = 0;
      value->status.shock_until = 1000;
      // A stale lifetime must not turn an unowned mob into an expired summon.
      value->lifetime = world.elapsed() + .01;
      health.push_back(value->health);
    }
    const auto summon = world.spawn_mob(w::Mob::ant_soldier, {768, 256}, 24, 1000);
    world.profile(summon)->owner = core::AccountId(1);
    world.profile(summon)->owner_life = life;
    const auto other_summon = world.spawn_mob(w::Mob::ant_soldier, {768, 512}, 24, 1000);
    world.profile(other_summon)->owner = core::AccountId(2);
    world.profile(other_summon)->owner_life = rescuer_life;
    const auto check_wild = [&] {
      for (std::size_t index = 0; index < wild.size(); ++index) {
        const auto* value = world.profile(wild[index]);
        check(world.bodies().find(wild[index]) && value && value->health == health[index],
              action + ": cleanup preserves every unrelated wild mob and its health");
      }
      const auto status = world.spawn_area_status();
      check(world.profile(natural) && status[0].population == 1 &&
                status[0].successful_spawns == 1 && status[1].population == 0,
            action + ": natural mob keeps its identity and population slot");
      check(world.profile(other_summon) != nullptr,
            action + ": cleanup preserves another player's summon");
    };
    if (action == "death" || action == "respawn" || action == "rescue") {
      world.enqueue_kill(life);
      world.step(.03);
      check_wild();
      if (action == "respawn") world.enqueue_respawn(core::ConnectionId(1), life);
      if (action == "rescue")
        world.enqueue_rescue(core::ConnectionId(2), rescuer_life, life);
    } else if (action == "leave" || action == "disconnect") {
      world.enqueue_leave(core::ConnectionId(1), action == "leave" ? sim::LeaveKind::voluntary
                                                                 : sim::LeaveKind::disconnected);
    } else if (action == "expire") {
      world.enqueue_expire(core::AccountId(1));
    } else if (action == "transfer") {
      check(world.detach_transfer(core::AccountId(1), life), "transfer detaches a valid life");
    } else {
      check(world.players().leave(core::ConnectionId(1), sim::LeaveKind::voluntary).ok,
            "orphan fixture removes its player before world cleanup");
    }
    world.step(.03);
    check_wild();
    check((world.profile(summon) != nullptr) == (action == "disconnect"),
          action + ": cleanup applies only to the departing life");
    if (action == "respawn" || action == "rescue")
      check(player(world).phase == sim::PlayerPhase::alive && player(world).life != life,
            action + ": the requested new life was created");
    world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::voluntary);
    world.enqueue_expire(core::AccountId(1));
    world.enqueue_expire(core::AccountId(1));
    world.enqueue_expire(core::AccountId(999));
    world.enqueue_kill(life);
    world.enqueue_respawn(core::ConnectionId(1), life);
    world.step(.03);
    check_wild();
  }
}

void ecology_indexes_segments() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"segments","source":{"sha256":"test"},
    "grid":{"width":4,"height":4,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":2048,"maxY":2048},
    "playableRegion":{"minX":0,"minY":0,"maxX":2048,"maxY":2048},
    "spawn":[256,256],"collision":[],
    "spawnAreas":[
      {"id":"head","points":[[1000,1000]],"mobs":"centipede","density":0,
       "difficulty":0,"team":0,"extraSpawnDelay":0,"forceRarity":0},
      {"id":"tail","points":[[930,1000]],"mobs":"rock","density":0,
       "difficulty":0,"team":0,"extraSpawnDelay":0,"forceRarity":0}
    ],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  w::WorldInstance world(core::WorldInstanceId(1), std::move(map), 123, catalog());
  world.step(0.05);
  const auto status = world.spawn_area_status();
  check(events(world, "mob-segment") > 0, "ecology creates centipede segments");
  check(status[0].population == 1 && status[1].population == 0 && status[1].blocked_attempts == 1,
        "a new segment blocks the next spawn area in the same tick");
}

void map_only_targets() {
  check(w::mob_registry.size() == 83 && !w::mob_from_client(57),
        "map-only target keeps the normal mob denominator unchanged");
  w::WorldInstance world(core::WorldInstanceId(9), fixture("dummy", true), 123, catalog());
  world.step(0.05);
  const auto entities = world.visible_entities();
  check(entities.size() == 1 && entities.front().map_object == w::MapObjectKind::target_dummy,
        "original dummy source spawns a real map-only training target");
  if (entities.empty()) {
    return;
  }
  const auto target = entities.front();
  check(w::client_entity_type(target.kind, target.petal, target.mob, target.map_object) == 57,
        "training target uses frozen client render kind 57");
  check(world.spawn_area_status().front().unsupported_spawns == 0,
        "training target is represented instead of discarded as unsupported");
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(0.05);
  const auto projectile =
      world.spawn_entity(w::EntityKind::projectile, "training-test", target.position, 5, 1,
                         core::AccountId(1), player(world).life);
  world.profile(projectile)->damage = 1000;
  world.profile(projectile)->lifetime = 1;
  world.step(0.05);
  check(world.profile(target.id) && world.profile(target.id)->health < 10'000'000'000,
        "training projectile deals real damage to the map-only target");
  world.step(0.05);
  check(world.profile(target.id) && world.profile(target.id)->health == 10'000'000'000 &&
            (world.bodies().find(target.id)->position - target.position).length() < 1e-9,
        "training target heals every tick and remains fixed at its original point");
  const auto extreme =
      world.spawn_entity(w::EntityKind::projectile, "training-overflow-test", target.position, 5, 1,
                         core::AccountId(1), player(world).life);
  world.profile(extreme)->damage = 100'000'000'000;
  world.profile(extreme)->lifetime = 1;
  world.step(0.05);
  check(!world.bodies().find(target.id) && events(world, "map-object-destroyed") == 1 &&
            events(world, "drop-created") == 0 && events(world, "reward-contribution") == 0,
        "extreme test damage cannot grant catalogue mob rewards from a map-only target");
}

void recorded_training_radii() {
  constexpr std::array<double, 8> radii{25, 30, 37.5, 47.5, 75, 125, 200, 325};
  for (unsigned rarity = 0; rarity < radii.size(); ++rarity) {
    w::WorldInstance world(core::WorldInstanceId(10), fixture("dummy-radius", true, rarity), 123,
                           catalog());
    world.step(0.05);
    bool observed = false;
    for (const auto& entity : world.visible_entities()) {
      if (entity.map_object != w::MapObjectKind::target_dummy ||
          w::client_rarity(entity.rarity) != rarity) {
        continue;
      }
      observed = true;
      check(std::abs(entity.radius - radii[rarity]) < 1e-9 &&
                entity.collision_radius == entity.radius &&
                world.profile(entity.id)->radius == entity.radius,
            "dummy point spawns use recorded display and collision radius");
      check(!world.map().blocked(entity.position, entity.collision_radius),
            "recorded-radius dummy is placed using its actual collision bounds");
    }
    check(observed, "each recorded dummy rarity spawns through the map-only ecology path");
  }
  for (const auto rarity : {w::Rarity::eternal, w::Rarity::unique}) {
    check(w::map_object_radius_for_rarity(w::MapObjectKind::target_dummy, rarity) == 25,
          "unrecorded map-only rarities retain their existing local radius");
  }
}
void ecology_sampling() {
  const auto map = std::make_shared<const w::GardenMap>(w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"sampling",
    "source":{"sha256":"0000000000000000000000000000000000000000000000000000000000000000"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[256,256],"collision":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "spawnAreas":[{"id":"weighted","points":[[1024,1024],[3024,1024],[3024,3024],[1024,3024]],
      "mobs":"rock:1;ladybug:3;","density":2,"difficulty":10,"team":0,"extraSpawnDelay":0}]
  })"));
  std::size_t samples{}, ladybugs{};
  std::array<std::size_t, 10> rarities{};
  for (std::uint64_t seed = 1; seed <= 512; ++seed) {
    w::WorldInstance world(core::WorldInstanceId(10), map, seed, catalog());
    world.step(0.05);
    check(world.spawn_area_status().front().capacity == 8,
          "area and density yield the documented local population capacity");
    for (const auto& entity : world.visible_entities()) {
      ++samples;
      ladybugs += entity.mob == w::Mob::ladybug;
      ++rarities.at(w::client_rarity(entity.rarity));
    }
  }
  check(samples == 4096, "sampling reaches the expected population without observers");
  const auto fraction = [samples](std::size_t count) { return double(count) / double(samples); };
  check(fraction(ladybugs) > 0.72 && fraction(ladybugs) < 0.78,
        "4096 local samples preserve explicit 1:3 species weights");
  check(fraction(rarities[0]) > 0.01 && fraction(rarities[0]) < 0.05 &&
            fraction(rarities[1]) > 0.7 && fraction(rarities[1]) < 0.86 &&
            fraction(rarities[2]) > 0.12 && fraction(rarities[2]) < 0.24,
        "local difficulty10 distribution stays within its declared broad sampling bounds");
  std::cout << "Local ecology samples=" << samples << " ladybugs=" << ladybugs
            << " common=" << rarities[0] << " unusual=" << rarities[1] << " rare=" << rarities[2]
            << '\n';
}
void checkpoint_lifecycle() {
  w::WorldInstance world(core::WorldInstanceId(2), fixture(), 7, catalog());
  world.enqueue_fixture("empty");
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(0.05);
  std::size_t commits{};
  bool accept = true;
  world.set_checkpoint_handler([&](auto, const auto&) {
    ++commits;
    return accept;
  });
  move_to(world, {1024, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "a",
        "touch records exact original checkpoint id");
  const auto once = commits;
  world.step(0.05);
  check(commits == once, "repeated touch is idempotent");
  move_to(world, {2048, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "same-tier point can replace earlier point");
  move_to(world, {3072, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "local no-regression policy retains higher-tier checkpoint");
  for (int cycle = 0; cycle < 2; ++cycle) {
    const auto old_life = player(world).life;
    world.enqueue_kill(old_life);
    world.step(0.05);
    world.enqueue_respawn(core::ConnectionId(1), old_life);
    world.step(0.05);
    const auto* body = world.bodies().find(player(world).body);
    check(player(world).life != old_life &&
              (body->position - core::Vec2{2048, 1024}).length() < 257,
          "consecutive deaths spawn a new life at the last eligible checkpoint");
    world.enqueue_input(core::ConnectionId(1), old_life,
                        {900, sim::input_baseline_bit, 0, 100, 255, 1});
    const auto before = body->position;
    world.step(0.05);
    check((world.bodies().find(player(world).body)->position - before).length() < 1e-9,
          "old-life input never controls the replacement body");
  }
  check(world.checkpoint_progress(core::AccountId(1))->death_count == 2,
        "deaths recorded once per committed death");
  const auto life = player(world).life;
  world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::disconnected);
  world.step(0.05);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(9));
  world.step(0.05);
  check(player(world).life == life &&
            world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "physical reconnect rebinds the same life and checkpoint");
  accept = false;
  move_to(world, {1024, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "failed durable commit leaves checkpoint unchanged");
  auto stale = *world.checkpoint_progress(core::AccountId(1));
  stale.checkpoint_id = "map-generation-no-longer-present";
  world.restore_checkpoint(core::AccountId(1), stale);
  world.enqueue_kill(player(world).life);
  world.step(0.05);
  world.enqueue_respawn(core::ConnectionId(9), player(world).life);
  world.step(0.05);
  check((world.bodies().find(player(world).body)->position - world.spawn_point()).length() < 1,
        "removed checkpoint falls back to a safe ordinary spawn");
}
void transfer_ownership() {
  w::WorldInstance source(core::WorldInstanceId(3), fixture("source"), 1, catalog());
  w::WorldInstance destination(core::WorldInstanceId(4), fixture("destination"), 1, catalog());
  source.enqueue_fixture("empty");
  destination.enqueue_fixture("empty");
  source.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  source.step(0.05);
  destination.step(0.05);
  move_to(source, {1024, 1024});
  source.step(0.05);
  source.profile(player(source).body)->health = 42;
  const auto snapshot = source.transfer_snapshot(core::AccountId(1));
  check(snapshot.has_value() && snapshot->checkpoint.has_value(),
        "snapshot contains authoritative life and checkpoint");
  check(!destination.can_receive_transfer(core::AccountId(1), {-10, -10}),
        "blocked destination fails before source detach");
  check(source.players().live_count() == 1, "failed reservation leaves source alive");
  const auto old_life = snapshot->life;
  check(source.detach_transfer(snapshot->account, old_life), "source ownership detached once");
  check(!source.detach_transfer(snapshot->account, old_life),
        "duplicate detach has no side effects");
  check(destination.accept_transfer(*snapshot, {1024, 1024}),
        "destination accepts reserved player");
  check(!destination.accept_transfer(*snapshot, {1024, 1024}),
        "duplicate transfer cannot create another player");
  check(source.players().live_count() == 0 && destination.players().live_count() == 1,
        "only destination owns a live body");
  check(player(destination).life != old_life &&
            destination.profile(player(destination).body)->health == 42,
        "new cross-world life preserves health and does not reuse source identity");
  check(destination.checkpoint_progress(core::AccountId(1))->map_id == "source",
        "cross-map checkpoint is carried without converting it into a destination checkpoint");
  destination.enqueue_input(core::ConnectionId(1), old_life,
                            {10, sim::input_baseline_bit, 0, 100, 255, 1});
  destination.step(0.05);
  check((destination.bodies().find(player(destination).body)->position - core::Vec2{1024, 1024})
                .length() < 1e-9,
        "late source input cannot move the destination life");
}
void yggdrasil_rescue() {
  w::WorldInstance world(core::WorldInstanceId(5), fixture(), 1, catalog());
  world.enqueue_fixture("empty");
  w::Loadout equipped{};
  equipped[0] = {w::Petal::yggdrasil, w::Rarity::legendary};
  world.enqueue_loadout(core::AccountId(1), equipped);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world.step(0.05);
  move_to(world, {1000, 1000});
  move_to(world, {1070, 1000}, 2);
  const auto old_life = player(world, 2).life;
  world.enqueue_kill(old_life);
  world.step(0.05);
  for (int tick = 0; tick < 150 && player(world, 2).phase != sim::PlayerPhase::alive; ++tick) {
    world.step(0.05);
  }
  check(player(world, 2).phase == sim::PlayerPhase::alive && player(world, 2).life != old_life,
        "equipped Yggdrasil autonomously rescues a nearby corpse through the petal pipeline");
  check(events(world, "rescue") == 1 && events(world, "pickup") == 0,
        "rescue creates one new life and grants no economic reward");
  check(world.profile(player(world, 2).body)->health ==
            world.profile(player(world, 2).body)->max_health,
        "rescued player receives full health");
  const auto next_life = player(world, 2).life;
  world.enqueue_kill(next_life);
  world.step(0.05);
  world.enqueue_rescue(core::ConnectionId(1), player(world).life, next_life);
  world.step(0.05);
  check(player(world, 2).phase == sim::PlayerPhase::dead && events(world, "rescue") == 1,
        "catalog unrevivable duration rejects repeated rescue");
  const auto rescuer_life = player(world).life;
  world.enqueue_kill(rescuer_life);
  world.step(0.05);
  check(player(world).phase == sim::PlayerPhase::dead,
        "carrying Yggdrasil does not cancel its owner's death");
}
}
int main() {
  try {
    all_original_maps_load();
    ecology_is_continuous();
    player_cleanup_preserves_wild_mobs();
    ecology_indexes_segments();
    ecology_sampling();
    map_only_targets();
    recorded_training_radii();
    checkpoint_lifecycle();
    transfer_ownership();
    yggdrasil_rescue();
  } catch (const std::exception& error) {
    ++failures;
    std::cerr << error.what() << '\n';
  }
  if (failures) {
    return 1;
  }
  std::cout << "World continuity, ecology, checkpoint, transfer and Yggdrasil invariants passed\n";
}
