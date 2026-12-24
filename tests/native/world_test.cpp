#include "core/id.hpp"
#include "core/json.hpp"
#include "sim/player_input.hpp"
#include "world/garden_map.hpp"
#include "world/world_instance.hpp"
#include "test_world.hpp"

#include <algorithm>
#include <cmath>
#include <set>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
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
std::string compiled_path() {
  return std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/garden.compiled.json";
}
w::GardenMap garden() { return w::GardenMap::load(compiled_path()); }
std::shared_ptr<const w::WorldCatalog> content_catalog() {
  static const auto catalog = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return catalog;
}

sim::PlayerInput input(std::uint32_t sequence, double angle, double distance,
                       std::uint8_t buttons = sim::input_baseline_bit) {
  return sim::PlayerInput{sequence, buttons, angle, distance, 255, 1.0};
}

void swept_collision() {
  const auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":10,"height":10,"tileWidth":16},
    "bounds":{"minX":0,"minY":0,"maxX":160,"maxY":160},
    "playableRegion":{"minX":0,"minY":0,"maxX":160,"maxY":160},"spawn":[10,20],
    "collision":[[[80.25,0],[80.3,0],[80.3,90],[80.25,90]],
                 [[10,100],[20,101],[19,110],[10,110]],
                 [[60,115],[60,135],[30,135],[30,115]]],
    "spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  const auto point = map.resolve_move({10, 20}, {140, 0}, 0);
  check(point.x <= 80.25 && point.x > 80.24, "point sweep stops at a sub-unit wall");
  for (const double radius : {0.01, 4.0, 18.0}) {
    const auto left = map.resolve_move({20, 20}, {120, 0}, radius);
    const auto right = map.resolve_move({140, 20}, {-120, 0}, radius);
    check(left.x <= 80.25 - radius && left.x > 80.24 - radius && !map.blocked(left, radius),
          "circle sweep stops before the left side of a narrow wall");
    check(right.x >= 80.3 + radius && right.x < 80.31 + radius && !map.blocked(right, radius),
          "circle sweep stops before the right side of a narrow wall");
  }
  const auto tangent = map.resolve_move({60, 95}, {45, 0}, 5);
  check(tangent == core::Vec2{105, 95}, "tangent movement passes a narrow wall corner");
  check(!map.blocked({19.9, 108}, 0), "non-rectangular polygons are not replaced by their bounds");
  // Sewers wall tiles can start at any corner, taking the polygon path.
  const auto slide = map.resolve_mob_move({40, 109}, {1.5, 1.5}, 5);
  check(std::abs(slide.x - 41.5) < 1e-6 && std::abs(slide.y - 110) < 1e-6,
        "short mob steps slide along a flat polygon face");
  const core::Vec2 start{25.8, 112.2}, end{27.2, 110.8};
  const auto grazing = map.resolve_mob_move(start, end - start, 5);
  check(!map.blocked(start, 5) && !map.blocked(end, 5) && (grazing - end).length() > .01 &&
            !map.blocked(grazing, 5),
        "a short sweep can hit a corner even with both endpoints clear");
  const auto large = map.resolve_move({20, 20}, {1e20, 0}, 0.01);
  check(large.x < 80.25 && !map.blocked(large, 0.01), "very large displacement cannot overflow or tunnel");
  const auto vertical_slide = map.resolve_move({75.25, 20}, {20, 40}, 5);
  check(std::abs(vertical_slide.x - 75.25) < 1e-5 &&
            std::abs(vertical_slide.y - 60) < 1e-5 && !map.blocked(vertical_slide, 5),
        "pushing into a vertical wall retains the full tangential movement");
  const auto point_slide = map.resolve_move({80.2499, 20}, {20, 40}, 0);
  check(point_slide.x <= 80.25 && std::abs(point_slide.y - 60) < 1e-5 &&
            !map.blocked(point_slide, 0),
        "zero-radius movement keeps sliding without amplifying contact-normal roundoff");
  const auto boundary_slide = map.resolve_move({10, 5}, {40, -20}, 5);
  check(std::abs(boundary_slide.x - 50) < 1e-5 && boundary_slide.y >= 5 &&
            !map.blocked(boundary_slide, 5),
        "pushing into a horizontal map boundary still moves along it");
  const auto corner = map.resolve_move({5, 5}, {-40, -20}, 5);
  check(corner == core::Vec2{5, 5}, "two blocking corner normals stop motion without crossing walls");

  const auto sloped = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"slope","source":{"sha256":"test"},
    "grid":{"width":10,"height":10,"tileWidth":100},
    "bounds":{"minX":0,"minY":0,"maxX":1000,"maxY":1000},
    "playableRegion":{"minX":0,"minY":0,"maxX":1000,"maxY":1000},"spawn":[50,50],
    "collision":[[[100,100],[800,800],[820,780],[120,80]]],
    "spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  core::Vec2 along_slope{250, 250 + 25 * std::sqrt(2.0) + 1e-4};
  for (int i = 0; i < 5; ++i) {
    const auto next = sloped.resolve_move(along_slope, {40, 0}, 25);
    check(next.x > along_slope.x + 19 && next.y > along_slope.y + 19 &&
              !sloped.blocked(next, 25),
          "horizontal input into a sloped wall continues along the edge on successive ticks");
    along_slope = next;
  }
  const auto point_slope = sloped.resolve_move({250, 250.0001}, {100, 0}, 0);
  check(point_slope.x > 299 && point_slope.y > 299 && !sloped.blocked(point_slope, 0),
        "zero-radius movement remains on the clear side of a sloped wall");
  const auto other_side = sloped.resolve_move({400, 400 - 40 - 25 * std::sqrt(2.0) - 1e-4},
                                               {0, 100}, 25);
  check(other_side.x > 449 && other_side.y > 374 && !sloped.blocked(other_side, 25),
        "vertical input slides along the opposite face of a sloped wall");
}

void safe_spawn_fallback() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":10,"height":10,"tileWidth":16},
    "bounds":{"minX":0,"minY":0,"maxX":160,"maxY":160},
    "playableRegion":{"minX":0,"minY":0,"maxX":160,"maxY":160},"spawn":[96,96],
    "collision":[[[70,70],[160,70],[160,160],[70,160]]],
    "spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":5,"y":5,"width":60,"height":60,"center":[35,35],
                    "shape":{"kind":"rectangle","points":[[5,5],[65,5],[65,65],[5,65]]}}]
  })");
  w::WorldInstance world(core::WorldInstanceId(1), std::move(map), 1, content_catalog());
  const core::AccountId first(1), second(2);
  const core::ConnectionId first_connection(1), second_connection(2);
  world.enqueue_name(first, "Petal_1");
  world.enqueue_join(first, first_connection);
  world.step(0.05);
  const auto* player = world.players().find_account(first);
  check(player != nullptr, "a blocked primary spawn uses the fallback region");
  if (!player) return;
  const auto life = player->life;
  const auto* body = world.bodies().find(player->body);
  check(body && body->position == core::Vec2{35, 35}, "fallback is inside the designated region");
  const auto* joined_profile = world.profile(player->body);
  check(joined_profile && joined_profile->name == "Petal_1",
        "an enqueued nickname is applied before the join profile is created");

  world.enqueue_join(second, second_connection);
  world.step(0.05);
  const auto* join = world.events().back().get<w::event::JoinRejected>();
  check(!world.players().find_account(second) && join &&
            join->reason == w::event::SpawnRejection::no_safe_spawn,
        "a full map rejects admission without changing active players or throwing");

  world.enqueue_kill(life);
  world.step(0.05);
  world.enqueue_join(second, second_connection);
  world.step(0.05);
  world.enqueue_respawn(first_connection, life);
  world.step(0.05);
  player = world.players().find_account(first);
  const auto* respawn = world.events().back().get<w::event::RespawnRejected>();
  check(player && player->life == life && player->phase == sim::PlayerPhase::dead &&
            respawn && respawn->reason == w::event::SpawnRejection::no_safe_spawn,
        "an unavailable respawn preserves the existing dead life for retry");

  world.enqueue_leave(second_connection, sim::LeaveKind::voluntary);
  world.step(0.05);
  world.enqueue_respawn(first_connection, life);
  world.step(0.05);
  player = world.players().find_account(first);
  check(player && player->life != life && player->phase == sim::PlayerPhase::alive,
        "the next successful respawn allocates a new life");
  const auto* respawned_profile = world.profile(player->body);
  check(respawned_profile && respawned_profile->name == "Petal_1",
        "respawn keeps the permanent nickname");
}

void spawn_area_metrics() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":64,"height":64,"tileWidth":16},
    "bounds":{"minX":0,"minY":0,"maxX":1024,"maxY":1024},
    "playableRegion":{"minX":0,"minY":0,"maxX":1024,"maxY":1024},"spawn":[900,900],
    "collision":[[[330,330],[495,330],[495,495],[330,495]]],
    "spawnAreas":[
      {"id":"rock-a","points":[[160,160],[288,160],[288,288],[160,288]],"mobs":"rock",
       "shape":{"kind":"rectangle","points":[[160,160],[288,160],[288,288],[160,288]]},
       "density":0.25,"difficulty":0,"team":0,"extraSpawnDelay":0},
      {"id":"rock-b","points":[[160,160],[288,160],[288,288],[160,288]],"mobs":"rock",
       "shape":{"kind":"rectangle","points":[[160,160],[288,160],[288,288],[160,288]]},
       "density":0.25,"difficulty":1,"team":0,"extraSpawnDelay":0},
      {"id":"enclosed","points":[[350,350],[478,350],[478,478],[350,478]],"mobs":"rock",
       "shape":{"kind":"rectangle","points":[[350,350],[478,350],[478,478],[350,478]]},
       "density":0.25,"difficulty":0,"team":0,"extraSpawnDelay":0}],
    "checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  w::WorldInstance world(core::WorldInstanceId(1), std::move(map), 43, content_catalog());
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(0.05);
  const auto zones = world.spawn_area_status();
  check(zones.size() == 3, "overlapping spawn areas retain separate counters");
  if (zones.size() != 3) return;
  check(zones[0].population == 1 && zones[1].population == 1 && zones[0].capacity == 1 &&
            zones[1].successful_spawns == 1,
        "each overlapping area fills its own capacity");
  check(zones[2].population == 0 && zones[2].attempted_positions == 32 &&
            zones[2].successful_spawns == 0 && zones[2].next_attempt > world.elapsed(),
        "a blocked zero-delay area accounts for every attempt and backs off before retrying");
  const auto* owner = world.players().find_account(core::AccountId(1));
  check(owner != nullptr, "the fixture has a projectile owner");
  if (!owner) return;
  const auto shot = world.spawn_entity(w::EntityKind::projectile, "Fixture", {405, 100}, 4, 1,
                                       owner->account, owner->life);
  world.profile(shot)->lifetime = 2;
  const auto outside_circle = world.spawn_entity(w::EntityKind::drop, "Fixture", {415, 110}, 2, 1);
  world.step(0.05);
  check(world.spawn_area_status()[2].attempted_positions == 32,
        "a blocked zero-delay area does not retry on the next tick");
  const auto near_shot = world.entities_in_interest({405, 100}, 12);
  std::set<core::EntityId> reference;
  for (const auto& entity : world.visible_entities()) {
    if ((entity.position - core::Vec2{405, 100}).length() <= 12) reference.insert(entity.id);
  }
  reference.insert(owner->body);
  std::set<core::EntityId> projected;
  for (const auto& entity : near_shot) projected.insert(entity.id);
  check(projected == reference && projected.contains(shot) && !projected.contains(outside_circle),
        "indexed interest matches distance filtering and includes a distant projectile owner");
  check(world.entities_in_interest({495, 100}, 12).empty() && world.view(shot).has_value(),
        "querying a different viewport leaves authoritative entities intact");
  world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::voluntary);
  world.step(0.05);
  const auto empty = world.spawn_area_status();
  check(empty[0].population == 1 && empty[1].population == 1,
        "departing players do not remove a zone population");
}

void map_contract() {
  const auto map = garden();
  check(map.map_id() == "garden", "compiled map identity");
  check(map.width() == 121 && map.height() == 121 && map.tile_size() == 512,
        "Garden grid is 121x121 at 512 units per tile");
  check(map.collision_shapes().size() == 3345,
        "compiled Garden keeps every tile-object collision polygon");
  check(map.spawn_areas().size() == 41, "all Garden spawn_polygons are retained");
  check(map.checkpoints().size() == 20, "Garden checkpoints are retained");
  check(map.warps().size() == 8, "Garden warp points are retained");
  check(map.spawn_point() == core::Vec2{20736, 24320},
        "respawn_area center matches the current Garden resource");
  check(!map.blocked(map.spawn_point(), 25), "Garden spawn is walkable");
  // The first water edge polygon north of spawn covers (20736, 22200); this is
  // a direct sample from the compiled tileset objectgroup, not a hand box.
  check(map.blocked({20736, 22200}, 25), "compiled water edge blocks its polygon");
  check(!map.blocked({20736, 23500}, 25), "open ground north of spawn is walkable");

  const auto east = map.resolve_move(map.spawn_point(), {500, 0}, 25);
  check(std::abs(east.x - (map.spawn_point().x + 500)) < 1e-9 &&
            std::abs(east.y - map.spawn_point().y) < 1e-9,
        "open-field movement is linear");

  const auto north = map.resolve_move({20736, 24000}, {0, -3000}, 25);
  check(north.y > 21000 && north.y < 22380 && north.x > 20761,
        "movement reaches the sloping water edge and continues along its shore");
  check(!map.blocked(north, 25), "resolved movement never ends inside a wall");
  check(map.blocked({0, 0}, 25), "map boundary is solid");
  rejects([&] { (void)w::GardenMap::load(compiled_path(), std::string(64, '0')); },
          "compiled map digest mismatch is rejected");
  const auto catalog = content_catalog();
  check(catalog->schema() == "world.content-catalog/1", "content catalog schema");
  check(catalog->petal_count() == 118 && catalog->mob_count() == 83,
        "content catalog holds all 118 petals and 83 mob ids");
  check(catalog->exported_mob_count() == 73 && catalog->gap_mob_count() == 10,
        "mob catalog distinguishes 73 export rows from 10 named gaps");
  check(catalog->find_mob(w::Mob::crystal) != nullptr &&
            w::client_mob(catalog->find_mob(w::Mob::crystal)->kind) == 84,
        "crystal is a normal catalog mob, not a separate extra-name list");
  check(!w::mob_from_sid("dummy"), "debug target dummy stays outside the playable catalog");
  const auto& basic = catalog->petal(w::Petal::basic);
  check(basic.kind == w::Petal::basic && basic.name == "Basic", "basic identity/name come from the current export");
  check(basic.rarities[w::Rarity::common] && basic.rarities[w::Rarity::common]->health == 10 &&
            basic.rarities[w::Rarity::common]->damage == 10,
        "basic common tooltip values are derived");
  const auto& rose = catalog->petal(w::Petal::rose);
  check(rose.kind == w::Petal::rose && catalog->petal_behavior(rose.kind).ability ==
            w::PetalAbility::heal_burst && rose.rarities[w::Rarity::common] &&
            rose.rarities[w::Rarity::common]->heal == 7.5,
        "rose keeps its heal family and tooltip value");
  const auto& rock = catalog->mob(w::Mob::rock);
  check(rock.kind == w::Mob::rock && catalog->mob_behavior(rock.kind).idle ==
            w::MobIdle::stationary && rock.rarities[w::Rarity::common] &&
            rock.rarities[w::Rarity::common]->health == 75,
        "rock keeps its id, stationary behavior and midpoint health");
}

void catalog_spawns_every_entity() {
  w::WorldInstance instance(core::WorldInstanceId(5), garden(), 5, content_catalog());
  instance.enqueue_join(core::AccountId(5), core::ConnectionId(50));
  instance.step(0.05);
  const auto life = instance.players().find_connection(core::ConnectionId(50))->life;
  const auto start = instance.spawn_point();
  std::size_t petals{};
  for (const auto& definition : instance.catalog()->petals()) {
    if (!definition.rarities[w::Rarity::common]) {
      continue;
    }
    const auto entity =
        instance.spawn_petal_from_catalog(life, definition.kind, w::Rarity::common, start, 65, 0);
    const auto* profile = instance.profile(entity);
    const bool waiting = definition.kind == w::Petal::mimic ||
        definition.rarities[w::Rarity::common]->spawn_mana_cost.value_or(0) > 0;
    check(waiting ? !entity.valid() && instance.petal_states().back().kind == definition.kind
                  : profile && profile->petal == definition.kind && profile->name == definition.name,
          "catalog petal spawns with its identity and name: " + std::string(w::petal_sid(definition.kind)));
    ++petals;
  }
  std::size_t mobs{};
  for (const auto& definition : instance.catalog()->mobs()) {
    if (!definition.rarities[w::Rarity::common]) {
      continue;
    }
    const auto entity = instance.spawn_mob_from_catalog(
        definition.kind, w::Rarity::common, start + core::Vec2{static_cast<double>(mobs + 1) * 40.0, 0});
    const auto* profile = instance.profile(entity);
    check(profile && profile->mob == definition.kind && profile->name == definition.name,
          "catalog mob spawns with its identity and name: " + std::string(w::mob_sid(definition.kind)));
    ++mobs;
  }
  check(petals == 118, "every one of the 118 petals can be spawned from the catalog");
  check(mobs == 73, "every exported mob can be spawned from the catalog (got " + std::to_string(mobs) + ")");
  const auto unique =
      instance.spawn_petal_from_catalog(life, w::Petal::basic, w::Rarity::unique, start, 65, 0);
  check(instance.profile(unique) && instance.profile(unique)->rarity == w::Rarity::unique,
        "an empty Unique delta inherits the native petal definition");
  const auto before = instance.bodies().size();
  rejects([&] {
    instance.spawn_petal_from_catalog(life, static_cast<w::Petal>(119), w::Rarity::common, start, 65, 0);
  }, "an invalid petal enum cannot spawn a petal");
  rejects([&] {
    instance.spawn_mob_from_catalog(w::Mob::crystal, w::Rarity::common, start);
  }, "a name-only mob cannot fabricate exported rarity values");
  rejects([&] {
    instance.spawn_drop(w::Petal::basic, static_cast<w::Rarity>(10), start);
  }, "an invalid rarity enum cannot spawn a drop");
  check(instance.bodies().size() == before, "rejected enum spawns leave no partial entities");
}

void mob_radii_follow_rarity() {
  constexpr std::array<double, 8> measured_dummy_radii{25, 30, 37.5, 47.5, 75, 125, 200, 325};
  w::WorldInstance instance(core::WorldInstanceId(6), garden(), 6, content_catalog());
  for (const auto kind : {w::Mob::ant_worker, w::Mob::ant_baby, w::Mob::jellyfish}) {
    const auto& definition = instance.catalog()->mob(kind);
    double previous_radius = 0;
    for (const auto& tier : w::rarity_registry) {
      if (!definition.rarities[tier.kind]) {
        continue;
      }
      const auto id = instance.spawn_mob_from_catalog(kind, tier.kind, instance.spawn_point());
      const auto mob = instance.view(id);
      const double expected =
          definition.simulation_radius *
          (tier.client_id < measured_dummy_radii.size()
               ? measured_dummy_radii[tier.client_id] / measured_dummy_radii.front()
               : 18.0);
      check(mob && (tier.kind > w::Rarity::super || mob->radius > previous_radius) &&
                std::abs(mob->radius - expected) < 1e-9 && mob->collision_radius == mob->radius,
            "recorded rarity scales both display and collision radius: " +
                std::string(definition.name) + " / " + std::string(tier.sid));
      if (mob) {
        previous_radius = mob->radius;
      }
    }
  }
}

void recorded_mob_radii() {
  w::WorldInstance first(core::WorldInstanceId(60), garden(), 921, content_catalog());
  w::WorldInstance replay(core::WorldInstanceId(60), garden(), 921, content_catalog());
  struct Sample { w::Mob kind; w::Rarity rarity; double radius; };
  for (const auto sample : {
           Sample{w::Mob::bee, w::Rarity::rare, 37.5},
           Sample{w::Mob::ant_baby, w::Rarity::mythic, 87.5},
           Sample{w::Mob::ant_worker, w::Rarity::epic, 38},
           Sample{w::Mob::ant_soldier, w::Rarity::legendary, 60},
           Sample{w::Mob::ant_queen, w::Rarity::common, 40},
           Sample{w::Mob::ant_hole, w::Rarity::common, 40},
           // Factory supersedes the earlier 42-unit Unusual Centipede radius.
           Sample{w::Mob::centipede, w::Rarity::unusual, 46.2},
           Sample{w::Mob::spider, w::Rarity::rare, 25.5},
           Sample{w::Mob::ant_egg, w::Rarity::legendary, 90},
           Sample{w::Mob::fire_ant_baby, w::Rarity::unusual, 21},
           Sample{w::Mob::fire_ant_worker, w::Rarity::rare, 30},
           Sample{w::Mob::fire_ant_queen, w::Rarity::epic, 76},
           Sample{w::Mob::fire_ant_egg, w::Rarity::rare, 45},
           Sample{w::Mob::termite_egg, w::Rarity::epic, 57},
           Sample{w::Mob::ladybug_dark, w::Rarity::common, 33.5},
           Sample{w::Mob::digger, w::Rarity::rare, 75},
           Sample{w::Mob::beetle_hel, w::Rarity::common, 40},
           Sample{w::Mob::spider_hel, w::Rarity::rare, 25.5},
           Sample{w::Mob::beetle_mummy, w::Rarity::epic, 76},
           Sample{w::Mob::beetle_pharaoh, w::Rarity::super, 520},
           Sample{w::Mob::tomb, w::Rarity::unusual, 48}}) {
    const auto id = first.spawn_mob_from_catalog(sample.kind, sample.rarity, first.spawn_point());
    const auto entity = first.view(id);
    check(entity && std::abs(entity->radius - sample.radius) < 1e-9 &&
              entity->collision_radius == entity->radius,
          "Current recorded radius drives display and collision: " + std::string(w::mob_sid(sample.kind)));
    replay.spawn_mob_from_catalog(sample.kind, sample.rarity, replay.spawn_point());
  }
  check(first.catalog()->mob(w::Mob::crystal).simulation_radius == 40,
        "name-only Crystal has a Common radius consistent with the Super 520 recording");
  std::set<double> rock_radii;
  for (int sample = 0; sample < 24; ++sample) {
    const auto id = first.spawn_mob_from_catalog(w::Mob::rock, w::Rarity::rare, first.spawn_point());
    const auto again = replay.spawn_mob_from_catalog(w::Mob::rock, w::Rarity::rare, replay.spawn_point());
    const auto entity = first.view(id);
    check(entity && entity->radius >= 37.5 && entity->radius <= 75 &&
              entity->collision_radius == entity->radius &&
              replay.view(again)->radius == entity->radius,
          "Rock samples one seeded radius within the fitted range");
    rock_radii.insert(entity->radius);
  }
  check(rock_radii.size() > 1, "same-rarity Rocks retain individual sizes");
}

void ant_hell_summon_radii() {
  for (const auto kind : {w::Petal::ant_egg, w::Petal::beetle_egg}) {
    w::WorldInstance instance(core::WorldInstanceId(61), garden(), 7, content_catalog());
    instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    instance.enqueue_fixture("empty");
    instance.step(0.05);
    const auto* owner = instance.players().find_account(core::AccountId(1));
    const auto egg = instance.spawn_petal_from_catalog(owner->life, kind, w::Rarity::ultra,
                                                       instance.spawn_point(), 65, 0);
    // Eggs hatch on break. Exercise that production path without depending on
    // a random mob crossing an orbit during the test.
    instance.profile(egg)->health = 0;
    bool found = false;
    for (int tick = 0; tick < 4 && !found; ++tick) {
      instance.step(0.05);
      for (const auto& entity : instance.visible_entities()) {
        const auto* value = instance.profile(entity.id);
        if (!value || entity.kind != w::EntityKind::mob || !value->owner.valid()) continue;
        const double expected = kind == w::Petal::ant_egg ? 40 : 80;
        check(entity.radius == expected && entity.collision_radius == expected,
              "Ultra egg summon matches recorded allied radius");
        found = true;
      }
    }
    check(found, "equipped egg materializes a measured allied mob");
  }
}

void join_move_and_duplicate() {
  w::WorldInstance instance(core::WorldInstanceId(1), garden(), 7, content_catalog());
  check(instance.spawn_area_count() == 41, "world retains all Garden spawn containers");
  instance.enqueue_fixture("empty");
  instance.enqueue_loadout(core::AccountId(1), florr::test::basic_loadout());
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  instance.step(0.05);
  const auto* record = instance.players().find_connection(core::ConnectionId(1));
  check(record != nullptr && record->phase == sim::PlayerPhase::alive,
        "join creates a live player");
  const auto life = record->life;
  const auto body = record->body;
  const auto initial_petals = instance.petal_states();
  check(initial_petals.size() == 5 &&
            std::ranges::all_of(initial_petals, [](const auto& slot) {
              return slot.kind == w::Petal::basic;
            }),
        "initial active loadout contains the five owned Common Basic petals");
  check(instance.view(body).has_value(), "player body is in the world");
  const auto before = instance.bodies().find(body)->position;

  check(instance.enqueue_input(core::ConnectionId(1), life, input(1, 0, 100)), "input queued");
  instance.step(0.05);
  const auto east = instance.bodies().find(body)->position;
  check(east.x > before.x + 5 && std::abs(east.y - before.y) < 1e-9,
        "east input moves the authoritative body");
  check(instance.players().find_connection(core::ConnectionId(1))->attack == false,
        "baseline input does not set attack");

  // A retransmission must not add movement on top of this tick's held input.
  const auto east_before_duplicate = east;
  instance.enqueue_input(core::ConnectionId(1), life, input(1, 0, 100));
  instance.step(0.05);
  check(std::abs(instance.bodies().find(body)->position.x - east_before_duplicate.x -
                 (east.x - before.x)) < 1e-8 &&
            instance.players().find_life(life)->lastInputSequence == 1,
        "duplicate input sequence advances held input exactly once per tick");

  // Joining the same account from a second socket rebinds control; it must not
  // create a second body or a replacement life.
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(2));
  instance.step(0.05);
  check(instance.players().records().size() == 1, "duplicate identity keeps one player");
  check(instance.players().find_life(life) != nullptr, "duplicate identity keeps the LifeId");
  check(instance.players().find_connection(core::ConnectionId(2))->body == body,
        "new connection controls the same body");
  const auto before_superseded = instance.bodies().find(body)->position;
  check(instance.enqueue_input(core::ConnectionId(1), life, input(2, 0, 100)),
        "old connection input is queued then rejected at the tick boundary");
  instance.step(0.05);
  check(instance.bodies().find(body)->position == before_superseded,
        "superseded connection cannot move the shared body");
  check(instance.enqueue_input(core::ConnectionId(2), life, input(3, 0, 100)),
        "new connection accepts a fresh input sequence");
}

void death_respawn_and_leave() {
  w::WorldInstance instance(core::WorldInstanceId(2), garden(), 11, content_catalog());
  instance.enqueue_loadout(core::AccountId(2), florr::test::basic_loadout());
  instance.enqueue_join(core::AccountId(2), core::ConnectionId(10));
  instance.step(0.05);
  const auto* initial = instance.players().find_connection(core::ConnectionId(10));
  const auto old_life = initial->life;
  const auto old_body = initial->body;

  instance.enqueue_kill(old_life);
  instance.step(0.05);
  const auto* dead = instance.players().find_life(old_life);
  check(dead != nullptr && dead->phase == sim::PlayerPhase::dead,
        "kill transitions the player to dead");
  check(!instance.bodies().find(old_body)->alive, "dead body is non-alive");
  check(instance.enqueue_input(core::ConnectionId(10), old_life, input(1, 0, 100)),
        "dead input is queued for the boundary check");
  const auto dead_position = instance.bodies().find(old_body)->position;
  instance.step(0.05);
  check(instance.bodies().find(old_body)->position == dead_position,
        "dead life cannot move its corpse");

  instance.enqueue_respawn(core::ConnectionId(10), old_life);
  instance.step(0.05);
  const auto* respawned = instance.players().find_connection(core::ConnectionId(10));
  check(respawned != nullptr && respawned->phase == sim::PlayerPhase::alive,
        "respawn returns to alive");
  check(respawned->life != old_life, "respawn allocates a new LifeId");
  check(respawned->body != old_body, "respawn allocates a new body generation");
  check(instance.bodies().find(old_body) == nullptr, "old corpse is removed");
  const auto restored_petals = instance.petal_states();
  check(restored_petals.size() == 5 &&
            std::ranges::all_of(restored_petals, [&](const auto& slot) {
              return slot.kind == w::Petal::basic && slot.owner_life == respawned->life;
            }),
        "new life restores the saved five Basic slots");
  check(instance.enqueue_input(core::ConnectionId(10), old_life, input(2, 0, 100)),
        "old-life input is queued");
  const auto respawn_position = instance.bodies().find(respawned->body)->position;
  instance.step(0.05);
  check(instance.bodies().find(respawned->body)->position == respawn_position,
        "old-life input cannot move the new body");
  check(instance.enqueue_input(core::ConnectionId(10), respawned->life, input(3, 0, 100)),
        "new-life input is queued");
  instance.step(0.05);
  check(instance.bodies().find(respawned->body)->position.x > respawn_position.x,
        "new life accepts movement");

  const auto live_body = respawned->body;
  instance.enqueue_leave(core::ConnectionId(10), sim::LeaveKind::voluntary);
  instance.step(0.05);
  check(instance.bodies().find(live_body) == nullptr, "voluntary leave removes the body");
  instance.enqueue_leave(core::ConnectionId(10), sim::LeaveKind::voluntary);
  instance.step(0.05);  // repeated leave is a no-op, not a crash.
  check(instance.players().find_account(core::AccountId(2))->phase == sim::PlayerPhase::departed,
        "repeated leave keeps the departed state");

  instance.enqueue_join(core::AccountId(2), core::ConnectionId(11));
  instance.step(0.05);
  const auto* rejoined = instance.players().find_connection(core::ConnectionId(11));
  check(rejoined != nullptr && rejoined->phase == sim::PlayerPhase::alive &&
            rejoined->life != old_life,
        "joining a departed account creates a fresh life");
}

void garden_ecology() {
  w::WorldInstance world(core::WorldInstanceId(4), garden(), 99, content_catalog());
  const auto& areas = world.map().spawn_areas();
  const auto population = [&](std::size_t area) {
    return std::ranges::count_if(world.visible_entities(), [&](const auto& entity) {
      return world.profile(entity.id)->spawn_area == area;
    });
  };
  const auto delayed = static_cast<std::size_t>(std::ranges::find_if(areas, [](const auto& area) {
    return area.extra_spawn_delay > 0;
  }) - areas.begin());
  check(delayed < areas.size(), "Garden retains a delayed spawn area");

  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(0.05);
  const auto initial_zones = world.spawn_area_status();
  for (std::size_t index = 0; index < areas.size(); ++index) {
    const auto& area = areas[index];
    if (area.area < 1000000 || area.density < 1 || area.density > 2) continue;
    const double density = initial_zones[index].population / (area.area / 1000000);
    check(density >= 1 && density <= 2,
          "Garden area " + std::to_string(index) + " spawns 1 to 2 mobs per million square units");
  }
  std::set<w::Mob> species;
  std::set<w::Rarity> rarities;
  core::EntityId victim;
  core::EntityId segment;
  std::size_t victim_area{};
  for (const auto& entity : world.visible_entities()) {
    if (entity.kind != w::EntityKind::mob) continue;
    const auto* profile = world.profile(entity.id);
    if (profile->segment) {
      segment = entity.id;
      continue;
    }
    if (!profile->spawn_area) {
      check(false, "every production mob belongs to a map area");
      continue;
    }
    const auto& area = areas.at(*profile->spawn_area);
    check(area.contains(entity.position) &&
              !world.map().mob_blocked(entity.position, entity.collision_radius),
          "a production mob is inside its polygon and outside collision");
    check(std::ranges::any_of(area.mobs, [&](const auto& entry) {
            return entry.kind == entity.mob && entry.weight > 0;
          }),
          "a production mob belongs to the local pool");
    species.insert(entity.mob);
    rarities.insert(entity.rarity);
    if (area.difficulty == 0 && !victim.valid()) {
      victim = entity.id;
      victim_area = *profile->spawn_area;
    }
  }
  check(species.size() > 3 && rarities.size() > 3 && victim.valid() && population(delayed) == 0,
        "production population follows diverse map pools, rarity bands and the initial delay");
  check(segment.valid() && world.erase_entity(segment) &&
            std::ranges::equal(initial_zones, world.spawn_area_status(), {},
                               &w::SpawnAreaStatus::population, &w::SpawnAreaStatus::population),
        "removing a mob segment does not free a spawn slot");

  const auto initial = population(victim_area);
  world.erase_entity(victim);
  world.step(0.05);
  check(areas[victim_area].extra_spawn_delay == 0 && population(victim_area) == initial &&
            !world.bodies().find(victim),
        "a depleted zero-delay area replaces a removed mob on the next tick");
  for (int step = 0; step < 60; ++step) world.step(1);
  check(population(delayed) == 1, "the delayed Garden spawner eventually fills");
}

void deterministic_world() {
  auto make = [] {
    auto instance = std::make_unique<w::WorldInstance>(core::WorldInstanceId(3), garden(), 99,
                                                             content_catalog());
    instance->enqueue_join(core::AccountId(3), core::ConnectionId(20));
    instance->step(0.05);
    const auto* record = instance->players().find_connection(core::ConnectionId(20));
    instance->enqueue_input(core::ConnectionId(20), record->life, input(1, 0.25, 80));
    instance->step(0.05);
    return instance;
  };
  const auto first = make();
  const auto second = make();
  check(first->digest() == second->digest(), "same world inputs replay to the same digest");
  check(first->events().size() == second->events().size(), "same world emits the same events");
}

void attack_defend_and_stop() {
  w::WorldInstance instance(core::WorldInstanceId(4), garden(), 3, content_catalog());
  instance.enqueue_join(core::AccountId(4), core::ConnectionId(30));
  instance.step(0.05);
  const auto* record = instance.players().find_connection(core::ConnectionId(30));
  const auto life = record->life;
  const auto body = record->body;
  const auto start = instance.bodies().find(body)->position;

  instance.enqueue_input(core::ConnectionId(30), life,
                         input(1, 0, 100, sim::input_baseline_bit | sim::input_attack_bit));
  instance.step(0.05);
  check(instance.players().find_connection(core::ConnectionId(30))->attack,
        "attack bit is retained by the life state");
  check(instance.players().find_connection(core::ConnectionId(30))->defend == false,
        "attack does not imply defend");
  check(instance.bodies().find(body)->position.x > start.x, "attack input still moves");

  instance.enqueue_input(core::ConnectionId(30), life,
                         input(2, 0, 0, sim::input_baseline_bit | sim::input_defend_bit));
  instance.step(0.05);
  check(instance.players().find_connection(core::ConnectionId(30))->defend,
        "defend bit is retained");
  check(!instance.players().find_connection(core::ConnectionId(30))->attack,
        "defend clears attack");
  const auto stopped = instance.bodies().find(body)->position;
  instance.enqueue_input(core::ConnectionId(30), life, input(3, 0, 0, sim::input_baseline_bit));
  instance.step(0.05);
  check(instance.bodies().find(body)->position == stopped, "zero distance is an explicit stop");
}
void held_input_moves_until_release() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":20,"height":20,"tileWidth":100},
    "bounds":{"minX":0,"minY":0,"maxX":2000,"maxY":2000},
    "playableRegion":{"minX":0,"minY":0,"maxX":2000,"maxY":2000},"spawn":[1000,1000],
    "collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  w::WorldInstance world(core::WorldInstanceId(1), std::move(map), 1, content_catalog());
  const core::AccountId account(1);
  const core::ConnectionId connection(1), replacement(2);
  world.enqueue_join(account, connection);
  world.step(.05);
  const auto* player = world.players().find_account(account);
  const auto life = player->life;
  const auto body = player->body;
  const auto start = world.bodies().find(body)->position;
  world.enqueue_input(connection, life, input(100, 0, 100));
  for (int i = 0; i < 6; ++i) world.step(.05);
  check(std::abs(world.bodies().find(body)->position.x - start.x - 93.75) < 1e-8,
        "holding one unchanged keyboard input continues for six simulation ticks");
  world.enqueue_input(connection, life, input(99, 3.141592653589793, 100));
  world.step(.05);
  check(std::abs(world.bodies().find(body)->position.x - start.x - 109.375) < 1e-8,
        "an old retransmission cannot reverse or pause held movement");
  world.enqueue_input(connection, life, input(101, 0, 0));
  world.step(.05);
  const auto stopped = world.bodies().find(body)->position;
  for (int i = 0; i < 3; ++i) world.step(.05);
  check(world.bodies().find(body)->position == stopped, "key release remains stopped without packets");
  world.enqueue_input(connection, life, input(102, 0, 100));
  world.step(.05);
  world.enqueue_join(account, replacement);
  world.step(.05);
  const auto rebound = world.bodies().find(body)->position;
  world.step(.05);
  check(world.bodies().find(body)->position == rebound,
        "replacing the controller clears the old held direction");
  world.enqueue_input(replacement, life, input(1, 0, 100));
  world.step(.05);
  check(world.bodies().find(body)->position.x > rebound.x,
        "the replacement controller has its own reliable input sequence");
  world.enqueue_kill(life);
  world.step(.05);
  const auto dead = world.bodies().find(body)->position;
  world.step(.05);
  check(world.bodies().find(body)->position == dead, "death cancels held movement");
}

void rotation_control_lifecycle() {
  check(sim::PlayerInput{}.orbit_speed_multiplier() == 1,
        "an input without an explicit rotation setting uses native full speed");
  w::WorldInstance world(core::WorldInstanceId(1), garden(), 1, content_catalog());
  world.enqueue_fixture("empty");
  const core::AccountId account(1);
  const core::ConnectionId connection(1), replacement(2);
  world.enqueue_join(account, connection);
  world.step(.05);
  const auto* player = world.players().find_account(account);
  const auto life = player->life;
  check(player->orbit_speed_control == 1, "a new life starts at native full rotation speed");

  auto slow = input(10, 0, 0);
  slow.field3 = 0;
  world.enqueue_input(connection, life, slow);
  world.step(.05);
  for (int tick = 0; tick < 3; ++tick) world.step(.05);
  check(std::abs(player->orbit_speed_control - .3) < 1e-12,
        "zero rotation control retains 30 percent speed across ticks without new input");

  world.enqueue_input(connection, life, input(9, 0, 0));
  world.enqueue_input(replacement, life, input(11, 0, 0));
  world.step(.05);
  check(std::abs(player->orbit_speed_control - .3) < 1e-12 &&
            player->lastInputSequence == 10,
        "stale and unauthorized inputs cannot replace the held rotation setting");

  auto middle = input(11, 0, 0);
  middle.field3 = 128;
  world.enqueue_input(connection, life, middle);
  world.step(.05);
  check(std::abs(player->orbit_speed_control - (.3 + .7 * 128 / 255)) < 1e-12,
        "the rotation byte preserves intermediate native speed settings");
  world.enqueue_input(connection, life, input(12, 0, 0));
  world.step(.05);
  check(player->orbit_speed_control == 1, "255 restores full rotation speed");

  slow.sequence = 13;
  world.enqueue_input(connection, life, slow);
  world.step(.05);
  world.enqueue_join(account, connection);
  world.step(.05);
  check(std::abs(player->orbit_speed_control - .3) < 1e-12,
        "an idempotent join preserves the current controller's rotation setting");
  world.enqueue_join(account, replacement);
  world.step(.05);
  check(player->life == life && player->orbit_speed_control == 1,
        "a replacement controller starts with its native rotation default");

  slow.sequence = 1;
  world.enqueue_input(replacement, life, slow);
  world.step(.05);
  world.enqueue_kill(life);
  world.step(.05);
  world.enqueue_respawn(replacement, life);
  world.step(.05);
  check(player->life != life && player->orbit_speed_control == 1,
        "respawn clears the prior life's held rotation setting");
  slow.sequence = 20;
  world.enqueue_input(replacement, life, slow);
  world.step(.05);
  check(player->orbit_speed_control == 1,
        "a delayed input for the old life cannot change the respawned rotation setting");
}
}  // namespace

int main() {
  try {
    swept_collision();
    safe_spawn_fallback();
    spawn_area_metrics();
    map_contract();
    catalog_spawns_every_entity();
    mob_radii_follow_rarity();
    recorded_mob_radii();
    ant_hell_summon_radii();
    join_move_and_duplicate();
    death_respawn_and_leave();
    garden_ecology();
    deterministic_world();
    attack_defend_and_stop();
    held_input_moves_until_release();
    rotation_control_lifecycle();
  } catch (const std::exception& error) {
    std::cerr << "world test threw: " << error.what() << '\n';
    return 1;
  }
  if (failures != 0) {
    std::cerr << failures << " world failure(s)\n";
    return 1;
  }
  std::cout << "World simulation contracts passed\n";
  return 0;
}
