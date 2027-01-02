#include "world/world_instance.hpp"
#include "wire/projection.hpp"
#include "wire/protocol.hpp"
#include "wire/reader.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace core = florr::core;
namespace w = florr::world;
namespace protocol = florr::wire::protocol;

namespace {
void check(bool value, const char* message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}

w::GardenMap map() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":16,"height":12,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":1024,"maxY":768},
    "playableRegion":{"minX":0,"minY":0,"maxX":1024,"maxY":768},"spawn":[100,100],
    "collision":[[[700,400],[900,400],[900,420],[700,420]],
                 [[700,600],[900,600],[900,620],[700,620]],
                 [[700,400],[720,400],[720,620],[700,620]],
                 [[880,400],[900,400],[900,620],[880,620]]],
    "spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
}

std::unique_ptr<w::WorldInstance> world() {
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(1), map(), 7, catalog());
  result->enqueue_fixture("empty");
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->step(0.05);
  return result;
}

void check_geometry(const w::WorldInstance& instance, bool check_overlaps = true) {
  const auto bodies = instance.visible_entities();
  for (std::size_t i = 0; i < bodies.size(); ++i) {
    const auto& first = bodies[i];
    if (!first.alive || (first.kind != w::EntityKind::mob && first.kind != w::EntityKind::player)) {
      continue;
    }
    const bool blocked = first.kind == w::EntityKind::mob
                             ? instance.map().mob_blocked(first.position, first.collision_radius)
                             : instance.map().blocked(first.position, first.collision_radius);
    check(!blocked,
          "body is in a wall or outside the map");
    check(instance.map().reachable(first.position), "body is inaccessible to a flower");
    for (std::size_t j = i + 1; check_overlaps && j < bodies.size(); ++j) {
      const auto& second = bodies[j];
      if (first.mob == w::Mob::ant_hole || second.mob == w::Mob::ant_hole) {
        continue;
      }
      if (!second.alive ||
          (second.kind != w::EntityKind::mob && second.kind != w::EntityKind::player)) {
        continue;
      }
      if (first.segment_leader == second.id || second.segment_leader == first.id) continue;
      const double distance = (first.position - second.position).length();
      const double radii = first.collision_radius + second.collision_radius;
      // Binary32 contact admission can leave residuals below 0.001 units after
      // relaxing a long row, even though positions are stored as binary64.
      constexpr double tolerance = 1e-3;
      if (distance + tolerance < radii) {
        throw std::runtime_error("solid bodies overlap at tick " + std::to_string(instance.tick()) +
                                 ": " + first.name + " slot " + std::to_string(first.id.slot) +
                                 " and " + second.name + " slot " + std::to_string(second.id.slot) +
                                 ", distance " + std::to_string(distance) + ", radii " +
                                 std::to_string(first.collision_radius + second.collision_radius));
      }
    }
  }
}

void navigation() {
  auto level = map();
  check(level.reachable({400, 500}), "open ground is reachable");
  check(!level.reachable({800, 500}), "sealed wall pocket must not spawn entities");
  check(!level.reachable({710, 500}), "wall is unreachable");
  check(!level.reachable({-50, 100}), "outside map is unreachable");
}

void administrative_spawning() {
  auto instance = world();
  const auto before = instance->visible_entities().size();
  const auto points = instance->spawn_mobs_at(w::Mob::ant_soldier, w::Rarity::rare, {400, 300}, 8);
  check(points.size() == 8, "administrative spawn must create the requested mob count");
  check(points.front() == core::Vec2{400, 300}, "first administrative mob must use the chosen point");
  for (const auto p : points) {
    check((p - core::Vec2{400, 300}).length() <= 25.0,
          "administrative multi-spawn must cluster tightly at the chosen point before bursting outward");
  }
  check(instance->visible_entities().size() == before + 8, "spawn must enter the live entity store");
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind != w::EntityKind::mob) continue;
    check(entity.mob == w::Mob::ant_soldier && entity.rarity == w::Rarity::rare,
          "administrative spawn must preserve the requested kind and rarity");
    check(entity.health == catalog()->mob(w::Mob::ant_soldier).rarities[w::Rarity::rare]->health,
          "administrative mob must use catalog health");
    instance->profile(entity.id)->status.shock_until = instance->elapsed() + 100;
  }
  check_geometry(*instance, false);
  for (int tick = 0; tick < 30; ++tick) {
    instance->step(0.05);
    check_geometry(*instance, false);
  }
  check_geometry(*instance, true);
  // Spawning right next to a wall must stay strictly on the chosen side of the wall.
  const auto near_wall =
      instance->spawn_mobs_at(w::Mob::ant_soldier, w::Rarity::common, {665, 500}, 6);
  check(near_wall.size() == 6, "near-wall administrative spawn must create all requested mobs");
  for (const auto p : near_wall) {
    check(p.x < 700.0 && instance->map().has_line_of_sight({665, 500}, p),
          "near-wall administrative spawn must never jump across a wall");
  }
  const auto populated = instance->visible_entities().size();
  for (const auto point : {core::Vec2{710, 500}, core::Vec2{800, 500}, core::Vec2{-50, 100}}) {
    bool rejected = false;
    try {
      (void)instance->spawn_mobs_at(w::Mob::ant_soldier, w::Rarity::common, point, 1);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    check(rejected, "administrative spawn must reject walls, sealed pockets and map boundaries");
  }
  for (const std::size_t count : {0u, 101u}) {
    bool rejected = false;
    try {
      (void)instance->spawn_mobs_at(w::Mob::ant_soldier, w::Rarity::common, {400, 300}, count);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    check(rejected, "administrative spawn must bound each batch");
  }
  check(instance->visible_entities().size() == populated, "invalid spawns must not create entities");
}

void crowds_and_walls() {
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  instance->enqueue_loadout(owner->account, {});
  instance->step(0.05);
  instance->bodies().find(owner->body)->position = {500, 700};
  std::vector<core::EntityId> crowd;
  for (int i = 0; i < 18; ++i) {
    const auto id = instance->spawn_mob(w::Mob::ant_soldier, {35, 35}, 25, 1000000);
    instance->profile(id)->damage = 0;
    instance->profile(id)->status.shock_until = instance->elapsed() + 100;
    crowd.push_back(id);
  }
  instance->spawn_mob(w::Mob::rock, {-50, 200}, 25, 1000000);
  instance->spawn_mob(w::Mob::rock, {710, 500}, 25, 1000000);
  instance->spawn_mob(w::Mob::rock, {800, 500}, 25, 1000000);
  // One legacy pair pass relaxes a packed row over successive ticks.
  for (int tick = 0; tick < 1600; ++tick) {
    instance->step(0.05);
    for (const auto id : crowd)
      check(instance->bodies().find(id), "contact response removes a living mob");
    check_geometry(*instance, false);
  }
  check_geometry(*instance);
}

void crowded_placement_keeps_living_mobs() {
  for (const bool previously_reachable : {false, true}) {
    auto level = w::GardenMap::load_from_text(R"({
      "schema":"world.compiled-map/1","mapId":"crowded","source":{"sha256":"test"},
      "grid":{"width":20,"height":3,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":1280,"maxY":160},
      "playableRegion":{"minX":0,"minY":0,"maxX":1280,"maxY":160},"spawn":[80,80],
      "collision":[],"spawnAreas":[
        {"id":"crowded-ant","points":[[400,80]],"shape":{"kind":"point","points":[[400,80]]},
         "mobs":"ant_soldier","density":0,
         "difficulty":0,"team":0,"extraSpawnDelay":0,"forceRarity":0}
      ],"checkpoints":[],"warps":[],"respawnAreas":[]
    })");
    w::WorldInstance instance(core::WorldInstanceId(1), std::move(level), 7, catalog());
    instance.step(.03);
    const auto spawned = instance.visible_entities();
    check(spawned.size() == 1, "crowded fixture creates one natural mob");
    const auto mob = spawned.front().id;
    const auto health = spawned.front().health;
    instance.profile(mob)->status.shock_until = 1000;
    if (previously_reachable) instance.step(.03);
    // Fixed bodies fill the corridor, leaving valid terrain but no vacant disc.
    for (double x = 80; x <= 1250; x += 130)
      instance.spawn_mob(w::Mob::rock, {x, 80}, 75, 1000);
    instance.bodies().find(mob)->position = {400, -50};
    for (int tick = 0; tick < 100; ++tick) {
      instance.step(.03);
      const auto restored = instance.view(mob);
      check(restored.has_value(), "crowded placement repair must not erase a living mob");
      check(restored->health == health, "placement repair must preserve the mob's health");
      check(instance.map().reachable(restored->position, restored->collision_radius),
            "crowded placement repair must restore reachable terrain");
      check(instance.drops().empty(), "placement repair must not create death rewards");
    }
    const auto status = instance.spawn_area_status().front();
    check(status.population == 1 && status.successful_spawns == 1,
          "placement repair must retain the natural population slot without a replacement");
  }
}

void body_contact_response() {
  for (const auto kind : {w::Mob::rock, w::Mob::cactus, w::Mob::ant_hole}) {
    auto instance = world();
    const auto fixed = instance->spawn_mob(kind, {300, 300}, 30, 1000000);
    const auto moving = instance->spawn_mob(w::Mob::ant_soldier, {340, 300}, 30, 1000000);
    instance->profile(fixed)->status.shock_until = instance->elapsed() + 100;
    instance->profile(moving)->status.shock_until = instance->elapsed() + 100;
    instance->step(0.05);
    check(instance->bodies().find(fixed)->position == core::Vec2{300, 300} &&
              instance->profile(fixed)->knockback == core::Vec2{},
          "legacy static body receives collision response");
    check(instance->bodies().find(moving)->position ==
                  core::Vec2{kind == w::Mob::ant_hole ? 340.0 : 360.0, 300} &&
              instance->profile(moving)->knockback == core::Vec2{},
          "Ant Hole allows overlap; other fixed bodies separate resting contacts without impulse");
  }
  for (const double speed : {100.0, -100.0}) {
    auto instance = world();
    const auto first = instance->spawn_mob(w::Mob::ant_soldier, {300, 300}, 10, 1000000);
    const auto second = instance->spawn_mob(w::Mob::ant_soldier, {325, 300}, 20, 1000000);
    instance->profile(first)->status.shock_until = instance->elapsed() + 100;
    instance->profile(second)->status.shock_until = instance->elapsed() + 100;
    instance->profile(first)->knockback = {speed, 0};
    instance->step(0.05);
    const double before = speed * std::pow(0.992, 50);
    const auto after_a = instance->profile(first)->knockback;
    const auto after_b = instance->profile(second)->knockback;
    if (speed > 0) {
      check(after_a.x < 0 && after_b.x > 0 && after_a.y == 0 && after_b.y == 0,
            "incoming contact exchanges normal velocity");
    } else {
      check(after_a == core::Vec2{before, 0} && after_b == core::Vec2{},
            "separating overlap must preserve outgoing velocity rather than reflect it inward");
    }
    check(std::abs(100 * after_a.x + 400 * after_b.x - 100 * before) < 1e-8,
          "collision does not conserve radius-squared weighted momentum");
    check(std::abs(100 * after_a.squared_length() + 400 * after_b.squared_length() -
                   100 * before * before) < 1e-6,
          "collision adds or removes kinetic energy");
    check(std::abs((instance->bodies().find(second)->position -
                    instance->bodies().find(first)->position).length() - 30) < 1e-8,
          "single legacy contact does not remove the complete overlap");
  }
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  instance->enqueue_loadout(owner->account, {});
  instance->step(0.05);
  const auto fixed = instance->spawn_mob(w::Mob::rock, {140, 100}, 25, 1000000);
  instance->profile(fixed)->damage = 0;
  instance->step(0.05);
  const double expected_kick = instance->gameplay_tuning().player_base_kick;
  check(instance->bodies().find(owner->body)->position == core::Vec2{90, 100} &&
            instance->profile(owner->body)->knockback == core::Vec2{-expected_kick, 0},
        "flower does not receive configured player_base_kick normal impulse");
  const auto at_contact = instance->bodies().find(owner->body)->position;
  instance->step(0.05);
  check(instance->bodies().find(owner->body)->position.x < at_contact.x &&
            instance->bodies().find(fixed)->position == core::Vec2{140, 100},
        "legacy impulse does not continue through the movement integrator");
}

void summon_body_contacts() {
  const auto ready = [] {
    auto instance = world();
    instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    instance->step(.001);
    instance->enqueue_loadout(core::AccountId(1), {});
    instance->enqueue_loadout(core::AccountId(2), {});
    instance->step(.001);
    for (const auto account : {core::AccountId(1), core::AccountId(2)}) {
      const auto* player = instance->players().find_account(account);
      instance->bodies().find(player->body)->position = {100, account.value() == 1 ? 100.0 : 600.0};
      instance->profile(player->body)->knockback = {};
    }
    return instance;
  };
  const auto add = [](w::WorldInstance& instance, w::Mob kind, core::Vec2 position,
                      double radius, core::AccountId account) {
    const auto entity = instance.spawn_mob(kind, position, radius, 1000000);
    auto* profile = instance.profile(entity);
    profile->owner = account;
    if (account.valid()) {
      profile->owner_life = instance.players().find_account(account)->life;
    }
    profile->damage = 0;
    profile->status.shock_until = instance.elapsed() + 100;
    return entity;
  };
  // Ordinary siblings meet at their collision radii in Garden-3 and Ant-Hell.
  // The native changelog exempts mobs belonging to other squad members.
  for (const double dt : {.015, .03, .05, .06}) {
    for (const auto kind : {w::Mob::beetle, w::Mob::ant_soldier, w::Mob::square}) {
      for (int relation = 0; relation < 4; ++relation) {
        auto instance = ready();
        const auto other_owner = relation == 0 ? core::AccountId(1)
                                 : relation == 3 ? core::AccountId{} : core::AccountId(2);
        if (relation == 2) {
          instance->set_squad_handler([](core::AccountId) {
            return std::vector{core::AccountId(1), core::AccountId(2)};
          });
        }
        const auto first = add(*instance, w::Mob::beetle, {300, 300}, 10, core::AccountId(1));
        const auto second = add(*instance, kind, {325, 300}, 20, other_owner);
        instance->profile(first)->knockback = {100, 0};
        instance->step(dt);
        const double retained = 100 * std::pow(.992, 1000 * dt);
        const auto a = instance->profile(first)->knockback;
        const auto b = instance->profile(second)->knockback;
        if (relation == 2) {
          check((instance->bodies().find(first)->position -
                 core::Vec2{300 + .125 * (100 - retained), 300}).length() < 1e-8 &&
                    instance->bodies().find(second)->position == core::Vec2{325, 300} &&
                    (a - core::Vec2{retained, 0}).length() < 1e-8 && b == core::Vec2{},
                "other squad members' summons must phase without exchanging velocity");
        } else {
          check(std::abs((instance->bodies().find(second)->position -
                          instance->bodies().find(first)->position).length() - 30) < 1e-8 &&
                    a.x < 0 && b.x > 0 && a.y == 0 && b.y == 0,
                "ordinary summons must separate from siblings, other owners and wild mobs");
          check(std::abs(100 * a.x + 400 * b.x - 100 * retained) < 1e-8 &&
                    std::abs(100 * a.squared_length() + 400 * b.squared_length() -
                             100 * retained * retained) < 1e-6,
                "summon impacts must preserve radius-squared momentum and energy");
        }
      }
    }
  }
  for (const auto kind :
       {w::Mob::beetle, w::Mob::ant_soldier, w::Mob::square, w::Mob::sandstorm}) {
    for (int relation = 0; relation < 3; ++relation) {
      auto instance = ready();
      if (relation == 1) {
        instance->set_squad_handler([](core::AccountId) {
          return std::vector{core::AccountId(1), core::AccountId(2)};
        });
      }
      const auto* flower = instance->players().find_account(
          core::AccountId(relation == 0 ? 1 : 2));
      const auto origin = instance->bodies().find(flower->body)->position;
      const auto summon = add(*instance, kind, origin + core::Vec2{10, 0}, 30,
                              core::AccountId(1));
      instance->profile(summon)->knockback = {100, 0};
      instance->step(.03);
      const double retained = 100 * std::pow(.992, 30);
      check(instance->bodies().find(flower->body)->position == origin &&
                instance->profile(flower->body)->knockback == core::Vec2{} &&
                (instance->bodies().find(summon)->position -
                 origin - core::Vec2{10 + .125 * (100 - retained), 0}).length() < 1e-8 &&
                (instance->profile(summon)->knockback -
                 core::Vec2{retained, 0}).length() < 1e-8,
            "summons must cross ordinary flowers without position or impulse response");
    }
  }

  const auto launch = [](w::WorldInstance& instance) {
    const auto* owner = instance.players().find_account(core::AccountId(1));
    const auto petal = instance.spawn_petal(owner->life, w::Petal::basic, {350, 300},
                                           10, 1000000, 65, 0);
    instance.bodies().find(petal)->position = {350, 300};
    instance.profile(petal)->orbit_velocity = {2, .5};
    return petal;
  };
  auto control = ready();
  const auto control_petal = launch(*control);
  control->step(.04);
  const auto endpoint = control->bodies().find(control_petal)->position;
  const auto velocity = control->profile(control_petal)->orbit_velocity;
  for (const auto kind :
       {w::Mob::beetle, w::Mob::ant_soldier, w::Mob::square, w::Mob::sandstorm}) {
    auto instance = ready();
    const auto petal = launch(*instance);
    const auto summon = add(*instance, kind, endpoint + core::Vec2{10, 0}, 30, core::AccountId(1));
    instance->step(.04);
    check(instance->bodies().find(petal)->position == endpoint &&
              instance->profile(petal)->orbit_velocity == velocity &&
              instance->bodies().find(summon)->position == endpoint + core::Vec2{10, 0} &&
              instance->profile(summon)->knockback == core::Vec2{},
          "own petals must cross summons without disrupting either body's motion");
  }

  // Native en_US/changelog.txt, February 6th 2025: every non-flower
  // entity phases through Sandstorms, including other Sandstorms.
  for (const auto first_owner : {core::AccountId{}, core::AccountId(1)}) {
    for (const auto second_owner : {core::AccountId{}, core::AccountId(1), core::AccountId(2)}) {
      for (const auto kind : {w::Mob::beetle, w::Mob::ant_soldier, w::Mob::square,
                              w::Mob::sandstorm, w::Mob::rock}) {
        auto instance = ready();
        const auto first = add(*instance, w::Mob::sandstorm, {300, 300}, 10, first_owner);
        const auto second = add(*instance, kind, {325, 300}, 20, second_owner);
        instance->profile(first)->knockback = {100, 0};
        instance->step(.03);
        const double retained = 100 * std::pow(.992, 30);
        check((instance->bodies().find(first)->position -
               core::Vec2{300 + .125 * (100 - retained), 300}).length() < 1e-8 &&
                  instance->bodies().find(second)->position == core::Vec2{325, 300} &&
                  (instance->profile(first)->knockback -
                   core::Vec2{retained, 0}).length() < 1e-8 &&
                  instance->profile(second)->knockback == core::Vec2{},
              "Sandstorms must phase through non-flower bodies independently of ownership");
      }
    }
  }
  for (const auto kind :
       {w::Mob::beetle, w::Mob::ant_soldier, w::Mob::square, w::Mob::sandstorm}) {
    for (const bool corrupted : {false, true}) {
      auto instance = ready();
      const auto* other = instance->players().find_account(core::AccountId(2));
      if (corrupted) {
        w::Loadout loadout{};
        loadout[0] = {w::Petal::corruption, w::Rarity::ultra};
        instance->enqueue_loadout(other->account, loadout);
        instance->step(.001);
      }
      const auto mob = add(*instance, kind, {125, 600}, 10,
                           corrupted ? core::AccountId(1) : core::AccountId{});
      instance->step(.03);
      check(std::abs((instance->bodies().find(mob)->position -
                     instance->bodies().find(other->body)->position).length() - 35) < 1e-8 &&
                instance->profile(other->body)->knockback.x < 0,
            "wild mobs and summons touching Corrupted flowers retain physical contact");
    }
  }
}

void petal_contact_units() {
  const auto launch = [](w::WorldInstance& instance) {
    instance.set_gameplay_tuning(core::GameplayTuning::recorded_vanilla());
    const auto* owner = instance.players().find_account(core::AccountId(1));
    instance.enqueue_loadout(owner->account, {});
    instance.step(0.05);
    const auto petal = instance.spawn_petal(owner->life, w::Petal::basic, {350, 300},
                                           10, 1000000, 65, 0);
    instance.bodies().find(petal)->position = {350, 300};
    instance.profile(petal)->orbit_velocity = {2, 0.5};
    return petal;
  };
  auto control = world();
  const auto control_petal = launch(*control);
  control->step(0.04);
  const auto endpoint = control->bodies().find(control_petal)->position;
  const auto velocity = control->profile(control_petal)->orbit_velocity;
  for (const auto kind : {w::Mob::rock, w::Mob::ant_soldier}) {
    auto instance = world();
    const auto petal = launch(*instance);
    const auto mob = instance->spawn_mob(kind, endpoint + core::Vec2{10, 0}, 30, 1000000);
    instance->profile(mob)->damage = 0;
    instance->profile(mob)->status.shock_until = instance->elapsed() + 100;
    instance->step(0.04);
    const auto after = instance->profile(petal)->orbit_velocity;
    if (kind == w::Mob::rock) {
      check(std::abs(after.x + velocity.x) < 1e-8 &&
                std::abs(after.y - velocity.y) < 1e-8 &&
                instance->profile(mob)->knockback == core::Vec2{},
            "legacy static contact does not reflect only the petal's normal velocity");
    } else {
      const auto momentum_before = velocity * (100 * 1000);
      const auto momentum_after = after * (100 * 1000) + instance->profile(mob)->knockback * 900;
      check((momentum_after - momentum_before).length() < 1e-6,
            "petal/mob contact mixes milliseconds and seconds in momentum transfer");
    }
  }
}

void large_mobs_traverse_narrow_corridors() {
  auto level = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"corridor","source":{"sha256":"test"},
    "grid":{"width":16,"height":12,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":1024,"maxY":768},
    "playableRegion":{"minX":0,"minY":0,"maxX":1024,"maxY":768},"spawn":[100,300],
    "collision":[[[200,250],[760,250],[760,270],[200,270]],
                 [[200,330],[700,330],[700,600],[680,600],[680,350],[200,350]],
                 [[760,250],[780,250],[780,600],[760,600]]],
    "spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  for (const double radius : {90., 520.}) {
    const auto corner = level.resolve_mob_move({100, 300}, {630, 0}, radius);
    check(corner == core::Vec2{730, 300}, "large mob cannot enter a 60-unit corridor");
    const auto end = level.resolve_mob_move(corner, {50, 250}, radius);
    check(end.x > 734.9 && end.x <= 735 && end.y > 549.9,
          "large mob cannot slide around the corridor bend");
  }
  w::WorldInstance instance(core::WorldInstanceId(1), std::move(level), 7, catalog());
  const auto mob = instance.spawn_mob(w::Mob::roach, {400, 300}, 90, 100000);
  instance.profile(mob)->status.shock_until = 10;
  instance.step(.03);
  check(instance.bodies().find(mob)->position == core::Vec2{400, 300} &&
            instance.view(mob)->collision_radius == 90,
        "placement repair moved or shrank the Roach inside a corridor");
  instance.profile(mob)->knockback = {1000, 5000};
  instance.step(.03);
  const auto after = instance.bodies().find(mob)->position;
  check(after.x > 410 && after.y > 304.9 && after.y <= 305,
        "knockback must slide along the corridor without crossing its wall");
}

void small_mobs_keep_their_wall_clearance() {
  auto instance = world();
  const core::Vec2 legal{680, 500};
  check(!instance->map().blocked(legal, 14) && instance->map().blocked(legal, 25),
        "wall fixture distinguishes a Fly's radius from a flower's radius");
  check(instance->map().reachable(legal, 14) && !instance->map().reachable(legal, 25),
        "small mob navigation uses its own clearance");
  const auto fly = instance->spawn_mob(w::Mob::fly, legal, 14, 1000000);
  instance->profile(fly)->damage = 0;
  instance->profile(fly)->status.shock_until = 100;
  for (int i = 0; i < 8; ++i) instance->step(.03);
  check(instance->bodies().find(fly)->position == legal,
        "a legal near-wall Fly must not be teleported by flower-clearance repair");
  const auto sealed = instance->spawn_mob(w::Mob::fly, {800, 500}, 14, 1000000);
  instance->profile(sealed)->status.shock_until = 100;
  instance->step(.03);
  check(instance->map().reachable(instance->bodies().find(sealed)->position, 14),
        "actual inaccessible placements still receive repair");
  instance->bodies().find(fly)->position = {800, 500};
  instance->step(.06);
  check(instance->map().reachable(instance->bodies().find(fly)->position, 14),
        "an external teleport invalidates stationary-body clearance");
  instance->bodies().find(fly)->position = legal;
  instance->step(.06);
  instance->profile(fly)->radius = 25;
  instance->step(.06);
  check(instance->map().reachable(instance->bodies().find(fly)->position, 25),
        "growing a stationary body invalidates its previous clearance");
}

void steering_uses_retained_contact_velocity() {
  for (const double dt : {.015, .03, .05, .06}) {
    auto instance = world();
    instance->set_gameplay_tuning(core::GameplayTuning::recorded_vanilla());
    const auto* owner = instance->players().find_account(core::AccountId(1));
    instance->enqueue_loadout(owner->account, {});
    instance->step(.001);
    instance->bodies().find(owner->body)->position = {300, 300};
    const auto rock = instance->spawn_mob(w::Mob::rock, {334 + 312.5*dt, 300}, 10, 1000000);
    instance->profile(rock)->damage = 0;
    florr::sim::PlayerInput input;
    input.sequence = 1;
    input.distance = 100;
    input.buttons = florr::sim::input_baseline_bit;
    instance->enqueue_input(core::ConnectionId(1), owner->life, input);
    instance->step(dt);
    const double q = std::pow(.992, 1000*dt);
    const double retained = 312.5*dt*q / (.125*(1-q));
    check(std::abs(instance->profile(owner->body)->knockback.x + 2*retained + 200) < 1e-6,
          "steering travel must be converted through the native drag kernel before impact");
  }
}

void shortcuts_are_flower_only() {
  auto level = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"shortcut","source":{"sha256":"test"},
    "grid":{"width":16,"height":12,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":1024,"maxY":768},
    "playableRegion":{"minX":0,"minY":0,"maxX":1024,"maxY":768},"spawn":[100,100],
    "collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "shortcuts":[{"bounds":{"minX":400,"minY":100,"maxX":500,"maxY":500},
                   "shape":{"kind":"rectangle","points":[[400,100],[500,100],[500,500],[400,500]]}}],
    "disablePetals":[{"bounds":{"minX":600,"minY":100,"maxX":700,"maxY":500},
                       "shape":{"kind":"rectangle","points":[[600,100],[700,100],[700,500],[600,500]]}}]
  })");
  check(level.shortcut({450, 300}) && level.petals_disabled({450, 300}),
        "shortcut trigger was discarded");
  check(!level.shortcut({650, 300}) && level.petals_disabled({650, 300}),
        "resting area trigger was discarded");
  check(!level.petals_disabled({350, 300}), "open ground disables petals");
  check(!level.blocked({450, 300}, 25), "shortcut blocks flowers");
  check(level.mob_blocked({450, 300}, 25) && level.mob_blocked({650, 300}, 25),
        "shortcut/resting area permits mob placement");
  check(level.resolve_move({350, 300}, {200, 0}, 25) == core::Vec2{550, 300},
        "flower cannot enter and cross a shortcut");
  const auto contact = level.resolve_mob_move({350, 300}, {400, 0}, 25);
  check(contact.x <= 375 + 1e-6 && contact.x > 374.9,
        "mob tunnels across a shortcut with a large movement");
  const auto slide = level.resolve_mob_move({350, 200}, {100, 100}, 25);
  check(slide.x <= 375 + 1e-6 && slide.y > 250,
        "mob cannot slide along shortcut boundary");

  w::WorldInstance instance(core::WorldInstanceId(42), std::move(level), 7, catalog());
  w::Loadout equipment{};
  equipment[0] = {w::Petal::basic, w::Rarity::common};
  equipment[1] = {w::Petal::soil, w::Rarity::common};
  equipment[2] = {w::Petal::ant_egg, w::Rarity::common};
  equipment[3] = {w::Petal::antennae, w::Rarity::common};
  equipment[4] = {w::Petal::air, w::Rarity::common};
  instance.enqueue_loadout(core::AccountId(1), equipment);
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  instance.step(.05);
  const auto* owner = instance.players().find_account(core::AccountId(1));
  check(instance.player_stats(owner->life).max_health_bonus > 0,
        "Soil is active before entering the shortcut");
  check(instance.player_stats(owner->life).vision_delta > 0 &&
            instance.player_stats(owner->life).size_delta > 0,
        "decorative petal bonuses are active before entering the shortcut");
  instance.bodies().find(owner->body)->position = {450, 300};
  instance.step(.05);
  check((instance.view(owner->body)->effect_flags & 8) == 0,
        "a flower in a shortcut retains its ordinary above-ground appearance");
  const auto states = instance.petal_states();
  const auto status = instance.petal_slot_status(owner->life);
  check(!states.empty() &&
            std::ranges::all_of(states, [](const auto& state) { return !state.entity.valid(); }) &&
            status[0].recharge_progress == 0 && status[1].recharge_progress == 0 &&
            status[2].recharge_progress == 0 && status[3].recharge_progress == 0 &&
            status[4].recharge_progress == 0 && instance.view(owner->body)->orbit_speed == 0,
        "a shortcut still disables every petal and its active body");
  check(instance.player_stats(owner->life).max_health_bonus == 0 &&
            instance.player_stats(owner->life).vision_delta == 0 &&
            instance.player_stats(owner->life).size_delta == 0 &&
            instance.view(owner->body)->appearance_flags == 0,
        "a map Disable still suppresses decorative petals and their flower bonuses");
  instance.bodies().find(owner->body)->position = {550, 300};
  instance.step(.05);
  check(instance.view(owner->body)->orbit_speed > 0 &&
            (instance.view(owner->body)->effect_flags & 8) == 0,
        "leaving a shortcut restores petals without changing the flower's appearance");
  instance.profile(owner->body)->status.burrow_until = instance.elapsed() + 1;
  check((instance.view(owner->body)->effect_flags & 8) != 0,
        "an actual burrow status still projects the native underground appearance");
}

void sponge_repayment_on_map_disable() {
  for (const auto destination : {core::Vec2{450, 300}, core::Vec2{650, 300}}) {
    auto level = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"sponge-disable","source":{"sha256":"test"},
    "grid":{"width":16,"height":12,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":1024,"maxY":768},
    "playableRegion":{"minX":0,"minY":0,"maxX":1024,"maxY":768},"spawn":[100,100],
    "collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "shortcuts":[{"bounds":{"minX":400,"minY":100,"maxX":500,"maxY":500},
                   "shape":{"kind":"rectangle","points":[[400,100],[500,100],[500,500],[400,500]]}}],
    "disablePetals":[{"bounds":{"minX":600,"minY":100,"maxX":700,"maxY":500},
                       "shape":{"kind":"rectangle","points":[[600,100],[700,100],[700,500],[600,500]]}}]
    })");
    w::WorldInstance instance(core::WorldInstanceId(42), std::move(level), 7, catalog());
    w::Loadout equipment{};
    equipment[0] = {w::Petal::sponge, w::Rarity::unusual};
    instance.enqueue_loadout(core::AccountId(1), equipment);
    instance.enqueue_level(core::AccountId(1), 55);
    instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    instance.enqueue_fixture("empty");
    instance.step(.05);
    const auto* owner = instance.players().find_account(core::AccountId(1));
    instance.profile(owner->body)->status.invulnerable_until = 0;
    const auto sponge = instance.petal_states().front().entity;
    check(instance.profile(sponge), "Sponge is active before map disable");
    for (const double damage : {60.0, 30.0}) {
      const auto hit = instance.spawn_entity(w::EntityKind::projectile, "Sponge hit fixture",
                                             instance.bodies().find(owner->body)->position, 1, 100);
      auto* incoming = instance.profile(hit);
      incoming->petal = w::Petal::missile;
      incoming->hostile = true;
      incoming->damage = damage;
      incoming->lifetime = 2;
    }
    instance.step(.05);
    check(instance.profile(sponge)->sponge_damage.size() == 2 &&
              std::abs(instance.profile(sponge)->petal_counter - 90) < 1e-8,
          "Sponge stores both incoming hits before map disable");
    instance.bodies().find(owner->body)->position = destination;
    instance.step(.05);
    const auto* flower = instance.profile(owner->body);
    check(!instance.profile(sponge) &&
              !instance.petal_slot_status(owner->life)[0].counter &&
              std::abs(flower->max_health - flower->health - 90) < 1e-8,
          "map disable immediately repays every Sponge debt, including the final periodic slice");
    const auto health = flower->health;
    for (int tick = 0; tick < 4; ++tick) instance.step(.05);
    check(std::abs(instance.profile(owner->body)->health - health) < 1e-8,
          "disabled Sponge cannot repay the same debt again");
    auto* target = instance.profile(owner->body);
    target->status.poison_dps = 60;
    target->status.poison_until = instance.elapsed() + .05;
    instance.step(.05);
    check(std::abs(instance.profile(owner->body)->health - (health - 3)) < 1e-8,
          "map disable does not grant immunity to ordinary damage");
    const double health_fraction =
        instance.profile(owner->body)->health / instance.profile(owner->body)->max_health;
    instance.bodies().find(owner->body)->position = {100, 100};
    for (int tick = 0; tick < 140; ++tick) instance.step(.05);
    const auto restored = instance.petal_states().front().entity;
    flower = instance.profile(owner->body);
    check(instance.profile(restored) && instance.profile(restored)->sponge_damage.empty() &&
              std::abs(flower->health / flower->max_health - health_fraction) < 1e-8,
          "re-enabling Sponge cannot restore or repay cleared debt");
    if (!instance.map().shortcut(destination)) continue;

    instance.bodies().find(owner->body)->position = destination;
    instance.step(.05);
    const double before_projectile = instance.profile(owner->body)->health;
    const auto missile = instance.spawn_entity(w::EntityKind::projectile, "outside missile",
                                                {350, 300}, 3, 100);
    auto* incoming = instance.profile(missile);
    incoming->petal = w::Petal::missile;
    incoming->hostile = true;
    incoming->damage = 15;
    incoming->velocity = {2000, 0};
    incoming->lifetime = 2;
    instance.step(.05);
    check(std::abs(instance.profile(owner->body)->health - (before_projectile - 15)) < 1e-8,
          "a projectile from outside can hit a flower inside a shortcut");

    instance.bodies().find(owner->body)->position = {401, 300};
    instance.profile(owner->body)->knockback = {};
    const auto rock = instance.spawn_mob(w::Mob::rock, {380, 300}, 20, 1000000);
    instance.profile(rock)->damage = 12;
    const double before_contact = instance.profile(owner->body)->health;
    instance.step(.05);
    check(std::abs(instance.profile(owner->body)->health - (before_contact - 12)) < 1e-8 &&
              instance.profile(rock)->health < 1000000,
          "a flower inside a shortcut exchanges body damage with an outside mob");
    check(instance.bodies().find(owner->body)->position.x > 401 &&
              instance.bodies().find(rock)->position == core::Vec2{380, 300},
          "shortcut boundaries preserve physical collision response with outside mobs");
  }
}

void recorded_flower_movement() {
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  for (const auto [distance, expected] :
       {std::pair{1000.0, 15.625}, std::pair{100.0, 15.625}, std::pair{50.0, 7.8125},
        std::pair{10.0, 1.5625}, std::pair{0.0, 0.0}}) {
    florr::sim::PlayerInput input;
    input.sequence = static_cast<std::uint32_t>(instance->tick());
    input.distance = distance;
    input.buttons = florr::sim::input_baseline_bit;
    const auto before = instance->bodies().find(owner->body)->position;
    instance->enqueue_input(core::ConnectionId(1), owner->life, input);
    instance->step(0.05);
    const auto after = instance->bodies().find(owner->body)->position;
    check(std::abs(after.x - before.x - expected) < 1e-6 && after.y == before.y,
          "flower movement does not match recorded speed and native pointer scaling");
  }
}

void hel_centipede_spawn_avoids_player() {
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  auto* body = instance->bodies().find(owner->body);
  body->position = {300, 300};
  instance->profile(owner->body)->previous_position = {300, 300};
  instance->profile(owner->body)->knockback = {};
  const auto before = instance->visible_entities().size();
  instance->spawn_mob_from_catalog(w::Mob::centipede_hel, w::Rarity::epic, {600, 300});
  check(instance->visible_entities().size() > before + 1,
        "Hel centipede spawns its body chain");
  // The chain reaches from the head across the player's position. It must
  // bend around the player instead of spawning overlapping bodies that shove
  // the player away on the first collision pass.
  check_geometry(*instance);
  for (int tick = 0; tick < 5; ++tick) {
    instance->step(0.05);
    check_geometry(*instance);
  }
  check(std::abs(body->position.x - 300) < 1e-6 && std::abs(body->position.y - 300) < 1e-6,
        "spawning a Hel centipede must not shove a nearby player");
}

void segments_and_summons() {
  auto instance = world();
  instance->spawn_mob_from_catalog(w::Mob::centipede, w::Rarity::common, {40, 250});
  check_geometry(*instance);
  const auto* owner = instance->players().find_account(core::AccountId(1));
  instance->bodies().find(owner->body)->position = {25, 400};
  w::Loadout equipment{};
  equipment[0] = {w::Petal::ant_egg, w::Rarity::common};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  for (int tick = 0; tick < 100; ++tick) {
    instance->step(0.05);
    // A single pair pass can leave crowd overlaps while the chain is moving.
    // Wall constraints hold immediately; resting contacts converge below.
    check_geometry(*instance, false);
  }
  instance->enqueue_loadout(core::AccountId(1), {});
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind == w::EntityKind::mob) {
      instance->profile(entity.id)->status.shock_until = instance->elapsed() + 3;
    }
  }
  // A split head now correctly chases its killer, changing this crowd's final
  // packing. Allow two seconds for the single-pair-pass relaxation to settle;
  // the same strict overlap tolerance still applies to the resting result.
  for (int tick = 0; tick < 40; ++tick) {
    instance->step(0.05);
  }
  check_geometry(*instance);
}

void growth_near_walls() {
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  instance->bodies().find(owner->body)->position = {25, 200};
  const auto petal = instance->spawn_petal(owner->life, w::Petal::basic, {25, 200},
                                         10, 100, 65, 0);
  w::Loadout equipment{};
  equipment[0] = {w::Petal::air, w::Rarity::common};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  instance->step(0.05);
  check(instance->profile(owner->body)->radius == 25, "growth embeds a flower in a wall");
  check(instance->profile(petal)->orbit_radius == 65,
        "petal orbit expands before collision-delayed flower growth");
  instance->bodies().find(owner->body)->position = {300, 200};
  instance->step(0.05);
  check(instance->profile(owner->body)->radius == 33, "growth does not resume on open ground");
  check(instance->profile(petal)->orbit_radius == 73,
        "petal orbit does not expand when flower growth resumes");
  check_geometry(*instance);
}

void occupied_transfer_landing() {
  auto instance = world();
  const core::Vec2 portal{300, 300};
  const auto rock = instance->spawn_mob(w::Mob::rock, portal, 30, 1000);
  check(!instance->can_receive_transfer(core::AccountId(2), portal),
        "occupied transfer point accepted");
  const auto landing = instance->available_transfer_point(core::AccountId(2), portal);
  check(landing && (*landing - portal).length() >= 55, "transfer has no adjacent free landing");
  check(instance->can_receive_transfer(core::AccountId(2), *landing),
        "adjacent landing is blocked");
  instance->bodies().find(rock)->position = *landing;
  check(!instance->can_receive_transfer(core::AccountId(2), *landing),
        "transfer validation used the index invalidated by a body edit");
  check(instance->available_transfer_point(core::AccountId(2), portal) == portal &&
            !instance->can_receive_transfer(core::AccountId(2), *landing),
        "landing search did not refresh the moved blocker");
  instance->spawn_mob(w::Mob::rock, portal, 390, 1000);
  check(!instance->available_transfer_point(core::AccountId(2), portal),
        "landing search missed a newly spawned blocker covering every ring");
}

void underground_worm_collision_layer() {
  auto instance = world();
  const core::Vec2 position{300, 300};
  const auto worm = instance->spawn_mob(w::Mob::worm, position, 30, 1000000);
  instance->profile(worm)->status.shock_until = instance->elapsed() + 100;
  check(instance->can_receive_transfer(core::AccountId(2), position),
        "a buried Worm blocks a ground-level transfer before its first AI tick");
  const auto rock = instance->spawn_mob(w::Mob::rock, position, 30, 1000000);
  for (int tick = 0; tick < 5; ++tick) instance->step(0.05);
  check(instance->bodies().find(worm)->position == position &&
            instance->bodies().find(rock)->position == position,
        "buried Worms must overlap ground bodies without pushing either body");
  const auto second = instance->spawn_mob(w::Mob::worm, position + core::Vec2{10, 0}, 30, 1000000);
  instance->profile(second)->status.shock_until = instance->elapsed() + 100;
  for (int tick = 0; tick < 30; ++tick) instance->step(0.05);
  check((instance->bodies().find(worm)->position - instance->bodies().find(second)->position).length()
            >= 60 - 1e-5,
        "two underground Worms must separate from one another");
  check(instance->bodies().find(rock)->position == position,
        "underground separation must not move overlapping ground bodies");
}

void petals_cross_walls_and_boundaries() {
  for (const bool boundary : {false, true}) {
    auto instance = world();
    const auto* owner = instance->players().find_account(core::AccountId(1));
    const core::Vec2 position = boundary ? core::Vec2{25, 300} : core::Vec2{674, 500};
    instance->bodies().find(owner->body)->position = position;
    const auto petal = instance->spawn_petal(owner->life, w::Petal::basic, position,
                                             boundary ? 60 : 10, 100, 65, boundary ? 3.14 : 0);
    bool crossed{};
    bool entered_wall{};
    for (int tick = 0; tick < 60; ++tick) {
      instance->step(0.05);
      const auto view = instance->view(petal);
      check(view.has_value(), "map geometry destroys a petal");
      crossed |= boundary ? view->position.x < 0 : view->position.x > 720;
      entered_wall |= instance->map().blocked(view->position, 1);
      const auto visible = instance->entities_in_interest(position, 200);
      check(std::any_of(visible.begin(), visible.end(),
                        [&](const auto& entity) { return entity.id == petal; }),
            "petal beyond a wall or boundary is not projected");
      check_geometry(*instance);
    }
    check(crossed, "petal cannot cross a wall or map boundary");
    check(entered_wall, "petal is constrained by map geometry");
  }
}

void projectiles_cross_walls_and_boundaries() {
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  for (const bool hostile : {false, true}) {
    const core::Vec2 position{650, hostile ? 550.0 : 500.0};
    const auto projectile = instance->spawn_entity(
        w::EntityKind::projectile, "Missile", position, 5, 1,
        hostile ? core::AccountId{} : owner->account, hostile ? core::LifeId{} : owner->life);
    auto* profile = instance->profile(projectile);
    profile->petal = w::Petal::missile;
    profile->hostile = hostile;
    profile->velocity = {400, 0};
    profile->lifetime = 2;
    profile->bounces = 3;
    for (int tick = 1; tick <= 25; ++tick) {
      instance->step(0.05);
      const auto view = instance->view(projectile);
      check(view && std::abs(view->position.x - (position.x + tick * 20)) < 1e-6 &&
                view->position.y == position.y,
            "wall or boundary blocks or reflects a projectile");
      check(instance->profile(projectile)->velocity == core::Vec2{400, 0},
            "wall changes projectile velocity");
      const auto visible = instance->entities_in_interest(position, 600);
      check(std::any_of(visible.begin(), visible.end(),
                        [&](const auto& entity) { return entity.id == projectile; }),
            "projectile beyond a wall or boundary is not projected");
      check_geometry(*instance);
    }
    for (int tick = 0; tick < 20; ++tick) {
      instance->step(0.05);
    }
    check(!instance->view(projectile), "projectile beyond the map never expires");
  }
}

void wearables() {
  auto instance = world();
  const auto* owner = instance->players().find_account(core::AccountId(1));
  w::Loadout equipment{};
  equipment[0] = {w::Petal::antennae, w::Rarity::rare};
  equipment[1] = {w::Petal::cutter, w::Rarity::common};
  equipment[2] = {w::Petal::third_eye, w::Rarity::legendary};
  equipment[3] = {w::Petal::disc, w::Rarity::common};
  equipment[4] = {w::Petal::basic, w::Rarity::common};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  instance->step(0.05);
  const auto initial = instance->petal_states();
  for (int tick = 0; tick < 20; ++tick) {
    instance->step(0.05);
  }
  const auto slots = instance->petal_states();
  for (std::size_t i = 0; i < slots.size(); ++i) {
    const auto* definition = catalog()->find_petal(slots[i].kind);
    if (!definition->passive) {
      continue;
    }
    check(slots[i].phase == initial[i].phase, "wearable participates in orbit rotation");
    check(!instance->profile(slots[i].entity)->orbit, "wearable participates in contact combat");
    check(!instance->view(slots[i].entity), "wearable has a separate sprite");
    check(instance->bodies().find(slots[i].entity)->position ==
              instance->bodies().find(owner->body)->position,
          "wearable is not attached to the flower");
  }
  const auto flower = instance->view(owner->body);
  check(flower && flower->appearance_flags == (4 | 8 | 16 | 256),
        "native wearable flags are missing");
  const auto face =
      florr::wire::player_face_delta(32769, true, true, {1, 0}, flower->appearance_flags);
  florr::wire::Reader reader(face);
  (void)reader.u32();
  check(reader.u8() == protocol::entity_header::xor_mask, "native face header");
  check(reader.varuint() == protocol::tags::end, "native face component list");
  // 52618cae puts gaze6 before flower flags8 in the sparse stream (tags 6^1 and 2^1).
  check(reader.varuint() == 7, "native gaze field");
  check(reader.u8() == 0, "native gaze follows facing");
  check(reader.varuint() == 3, "native flower flags field");
  check(reader.varuint() == (4 | 8 | 16 | 256 | 3), "actions clear native wearable flags");
  check(reader.varuint() == protocol::tags::end && reader.empty(), "native face field terminator");
  equipment = {{{w::Petal::magic_eye, w::Rarity::common},
                {w::Petal::mecha_antennae, w::Rarity::common},
                {w::Petal::bandage, w::Rarity::common},
                {w::Petal::pharaoh_crown, w::Rarity::common},
                {w::Petal::goggles, w::Rarity::common}}};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  instance->step(0.05);
  check(instance->view(owner->body)->appearance_flags == (1024 | 16384 | 32768 | 65536 | 131072),
        "native wearable variants have incorrect flags");
  equipment = {};
  equipment[0] = {w::Petal::corruption, w::Rarity::common};
  equipment[1] = {w::Petal::champion_crown, w::Rarity::common};
  equipment[2] = {w::Petal::relic, w::Rarity::common};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  instance->step(0.05);
  check(instance->view(owner->body)->appearance_flags == (128 | 512 | 262144),
        "native Relic body and crowns are missing");
  instance->enqueue_loadout(core::AccountId(1), {});
  instance->step(0.05);
  check(instance->view(owner->body)->appearance_flags == 0, "unequipping leaves stale decorations");
}
}  // namespace

int main() {
  try {
    navigation();
    administrative_spawning();
    shortcuts_are_flower_only();
    sponge_repayment_on_map_disable();
    recorded_flower_movement();
    crowds_and_walls();
    crowded_placement_keeps_living_mobs();
    body_contact_response();
    summon_body_contacts();
    petal_contact_units();
    large_mobs_traverse_narrow_corridors();
    small_mobs_keep_their_wall_clearance();
    steering_uses_retained_contact_velocity();
    hel_centipede_spawn_avoids_player();
    segments_and_summons();
    growth_near_walls();
    occupied_transfer_landing();
    underground_worm_collision_layer();
    petals_cross_walls_and_boundaries();
    projectiles_cross_walls_and_boundaries();
    wearables();
    std::cout << "Spatial constraints and native wearables passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
