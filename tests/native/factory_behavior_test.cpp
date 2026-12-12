#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
int failures{};
void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << message << '\n';
  }
}
bool near(double first, double second, double epsilon = 1e-6) {
  return std::abs(first - second) <= epsilon;
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
std::unique_ptr<w::WorldInstance> make_world() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":200,"height":200,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
    "playableRegion":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
    "spawn":[6000,6000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":5900,"y":5900,"width":200,"height":200,"center":[6000,6000]}]
  })");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(99), std::move(map),
                                                  17, catalog());
  world->enqueue_loadout(core::AccountId(1), {});
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  return world;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
core::Vec2 center(const w::WorldInstance& world) {
  return world.bodies().find(player(world).body)->position;
}
void freeze(w::WorldInstance& world, core::EntityId entity) {
  auto* value = world.profile(entity);
  value->status.slow_factor = 0;
  value->status.slow_until = 1000;
}
void steps(w::WorldInstance& world, unsigned count, double dt = .01) {
  while (count--) world.step(dt);
}
void hit(w::WorldInstance& world, core::EntityId target) {
  const auto shot = world.spawn_entity(w::EntityKind::projectile, "fixture-hit",
      world.bodies().find(target)->position, 1, 1, core::AccountId(1), player(world).life);
  auto* value = world.profile(shot);
  value->damage = 10;
  value->lifetime = .1;
  world.step(.01);
}
std::vector<core::EntityId> native_missiles(const w::WorldInstance& world,
                                         core::EntityId source, bool attached) {
  std::vector<core::EntityId> result;
  for (const auto& value : world.visible_entities()) {
    if (value.native_projectile_type == 11 && value.projectile_source == source &&
        value.projectile_attached == attached) result.push_back(value.id);
  }
  return result;
}
std::vector<core::EntityId> native_webs(const w::WorldInstance& world,
                                     core::EntityId source) {
  std::vector<core::EntityId> result;
  for (const auto& value : world.visible_entities()) {
    if (value.native_web && value.projectile_source == source) result.push_back(value.id);
  }
  return result;
}
std::vector<core::EntityId> native_cogs(const w::WorldInstance& world,
                                     core::EntityId source) {
  std::vector<core::EntityId> result;
  for (const auto& value : world.visible_entities()) {
    if (value.kind == w::EntityKind::petal && value.petal == w::Petal::cog &&
        value.projectile_source == source) result.push_back(value.id);
  }
  return result;
}

void flower_native_cogs_and_contacts() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual, w::Rarity::rare,
                           w::Rarity::epic, w::Rarity::legendary, w::Rarity::mythic,
                           w::Rarity::ultra}) {
    auto world = make_world();
    const auto source = world->spawn_mob_from_catalog(w::Mob::mecha_flower, rarity,
                                                       center(*world) + core::Vec2{2000, 0});
    freeze(*world, source);
    world->step(.01);
    const auto cogs = native_cogs(*world, source);
    check(cogs.size() == std::min<std::size_t>(10, 5 + w::client_rarity(rarity)),
          "Mecha Flower materializes five to ten native type98 Cog petals by rarity");
    for (const auto cog : cogs) {
      const auto* value = world->profile(cog);
      check(value && value->radius == 13 && value->rarity == rarity &&
                value->hostile && value->orbit && !value->owner_life.valid(),
            "each hostile Cog has invariant radius13 and the source mob rarity and allegiance");
    }
    if (rarity != w::Rarity::common || cogs.empty()) continue;
    const auto cog = cogs.front();
    const auto born = world->bodies().find(cog)->position;
    steps(*world, 200);
    check((world->bodies().find(cog)->position - born).length() > 20,
          "Mecha Flower Cogs move through the native petal spring while the source is idle");
    check(world->profile(cog)->orbit_velocity.squared_length() > 0,
          "Cog springs retain the orbit velocity used by collision impulses");
    const auto body = player(*world).body;
    const auto flower_position = world->bodies().find(body)->position;
    world->profile(body)->status.invulnerable_until = 0;
    world->profile(body)->damage = 0;
    world->bodies().find(body)->position = world->bodies().find(cog)->position;
    const auto cursor = world->event_cursor();
    world->step(.001);
    check(std::ranges::any_of(world->events(), [&](const auto& event) {
            return event.sequence > cursor && event.type == "health-change" &&
                   event.entity == body && event.attacker == cog &&
                   event.cause == "cogwheel-contact";
          }), "Cog damage requires an actual moving petal contact");
    world->bodies().find(body)->position = flower_position;
    const double reload = catalog()->petal(w::Petal::cog).rarities[rarity]->reload_seconds.value_or(0);
    if (auto* surviving_cog = world->profile(cog)) {
      surviving_cog->health = 0;
      world->step(.001);
    }
    check(!world->profile(cog) && native_cogs(*world, source).size() == cogs.size() - 1,
          "a depleted Mecha Flower Cog is removed from its physical orbit");
    const double recharge_at = world->elapsed() + reload;
    if (reload > .02) {
      for (double remaining = reload * .5; remaining > 1e-9; remaining -= .01)
        world->step(std::min(.01, remaining));
      check(native_cogs(*world, source).size() == cogs.size() - 1,
            "a broken Cog remains absent during its catalog recharge");
    }
    while (world->elapsed() < recharge_at + .02) world->step(.01);
    check(native_cogs(*world, source).size() == cogs.size(),
          "a depleted Cog rematerializes after its catalog recharge");
    const auto retained = native_cogs(*world, source);
    world->erase_entity(source);
    check(!retained.empty() && native_cogs(*world, source).empty(),
          "removing a Mecha Flower retires all native Cog children");
  }
}

void flower_excludes_mecha_targets() {
  auto world = make_world();
  const auto origin = center(*world) + core::Vec2{2000, 0};
  const auto source = world->spawn_mob_from_catalog(w::Mob::mecha_flower, w::Rarity::common,
                                                     origin);
  freeze(*world, source);
  const auto mecha = world->spawn_mob_from_catalog(w::Mob::wasp_mecha, w::Rarity::common,
                                                    origin + core::Vec2{200, 0});
  world->profile(mecha)->owner = core::AccountId(1);
  world->profile(mecha)->owner_life = player(*world).life;
  freeze(*world, mecha);
  world->step(.01);
  check((world->view(source)->mob_state & 1) == 0,
        "Mecha Flower excludes player-owned Mecha mobs during acquisition");
  const auto ordinary = world->spawn_mob_from_catalog(w::Mob::ladybug, w::Rarity::common,
                                                       origin + core::Vec2{250, 0});
  freeze(*world, ordinary);
  world->step(.01);
  check((world->view(source)->mob_state & 1) != 0,
        "Mecha Flower acquires a nearby non-Mecha wild mob");
  world->profile(ordinary)->mob = w::Mob::crab_mecha;
  world->profile(ordinary)->owner = core::AccountId(1);
  world->profile(ordinary)->owner_life = player(*world).life;
  world->step(.01);
  check((world->view(source)->mob_state & 1) == 0,
        "Mecha Flower discards a retained target that becomes a player-owned Mecha mob");
}

void wasp_mounted_homing_missile() {
  auto world = make_world();
  const auto source = world->spawn_mob_from_catalog(w::Mob::wasp_mecha, w::Rarity::common,
                                                     center(*world) - core::Vec2{300, 0});
  freeze(*world, source);
  world->profile(player(*world).body)->status.invulnerable_until = 100;
  world->step(.01);
  const auto mounted = native_missiles(*world, source, true);
  check(mounted.size() == 1, "Mecha Wasp begins with one native type11 mounted missile");
  if (mounted.size() != 1) return;
  const auto missile = mounted.front();
  const auto initial = world->view(missile);
  const double radius = world->profile(source)->radius;
  check(near(initial->radius, radius * 11 / 30) &&
            near(initial->projectile_offset.x, -radius * 47 / 30) &&
            near(initial->projectile_offset.y, 0),
        "Mecha Wasp's native missile has the recorded radius and rear local offset");
  for (int tick = 0; tick < 500 && world->profile(missile) &&
       world->profile(missile)->projectile_attached; ++tick) world->step(.01);
  const auto* payload = world->profile(missile);
  check(payload && !payload->projectile_attached && payload->homing &&
            payload->native_projectile_type == 11 && payload->projectile_source == source,
        "release preserves the mounted handle and source and enables homing");
  if (!payload || payload->projectile_attached) return;
  check(world->profile(source)->knockback.dot(payload->projectile_heading) < 0 &&
            world->bodies().find(source)->facing.dot(payload->projectile_heading) < -.99,
        "Mecha Wasp turns away and recoils opposite the missile");
  const auto position = world->bodies().find(missile)->position;
  world->bodies().find(player(*world).body)->position = position + core::Vec2{0, 250};
  world->step(.01);
  check(world->profile(missile) && world->profile(missile)->velocity.y > 0,
        "the released Mecha Missile steers toward a moving flower");
}

void spider_web_rarity_and_native_source() {
  {
    auto world = make_world();
    const auto origin = center(*world) - core::Vec2{4000, 0};
    const auto source = world->spawn_mob_from_catalog(w::Mob::spider_mecha, w::Rarity::legendary,
                                                       origin);
    steps(*world, 100);
    check(native_webs(*world, source).empty() &&
              (world->bodies().find(source)->position - origin).length() > 10,
          "an idle Mecha Spider wanders without leaving Electric Webs");
  }
  for (const auto rarity : {w::Rarity::epic, w::Rarity::legendary}) {
    auto world = make_world();
    const auto source = world->spawn_mob_from_catalog(w::Mob::spider_mecha, rarity,
                                                       center(*world) - core::Vec2{1500, 0});
    steps(*world, 75);
    const auto webs = native_webs(*world, source);
    check(rarity == w::Rarity::epic ? webs.empty() : !webs.empty(),
          "Mecha Spider starts native Electric Web trails at Legendary rarity");
    if (webs.empty()) continue;
    const auto* web = world->profile(webs.front());
    check(web && web->petal == w::Petal::electric_web && web->hostile &&
              near(web->radius, world->profile(source)->radius * .7) &&
              !web->owner_life.valid(),
          "a Mecha Spider web has its native mob source, hostile side, and body-relative radius");
    const double expiry = web->lifetime;
    const double born = expiry - 10;
    check(born > 0 && born <= world->elapsed() &&
              expiry - world->elapsed() > 9,
          "Electric Web expires ten seconds after its recorded birth");
  }
}

void spider_lightning_contact() {
  auto world = make_world();
  const auto body = player(*world).body;
  auto* flower = world->profile(body);
  flower->status.invulnerable_until = 0;
  flower->armor = 1e9;
  const auto source = world->spawn_mob_from_catalog(w::Mob::spider_mecha, w::Rarity::common,
                                                     center(*world) + core::Vec2{30, 0});
  freeze(*world, source);
  world->step(.01);
  check(std::ranges::any_of(world->events(), [&](const auto& event) {
          return event.type == "health-change" && event.entity == body &&
                 event.cause == "mob-contact" && event.damage_kind == w::DamageKind::lightning;
        }), "Mecha Spider body contact reaches the lightning path despite physical armor");
}

void super_mecha_specials_use_native_entities() {
  for (const auto source_rarity : {w::Rarity::super, w::Rarity::eternal}) {
    auto world = make_world();
    world->profile(player(*world).body)->status.invulnerable_until = 1000;
    const auto source = world->spawn_mob_from_catalog(w::Mob::wasp_mecha, source_rarity,
                                                       center(*world) - core::Vec2{2000, 0});
    freeze(*world, source);
    bool barrage = false;
    std::vector<core::EntityId> children;
    for (int tick = 0; tick < 600; ++tick) {
      world->step(.05);
      children.clear();
      for (const auto& value : world->visible_entities()) {
        if (value.kind == w::EntityKind::mob && value.mob == w::Mob::wasp_mecha &&
            value.id != source) {
          children.push_back(value.id);
          check(value.rarity == w::Rarity::ultra,
                "Super+ Mecha Wasp summons Ultra Mecha Wasps");
          freeze(*world, value.id);
        }
        if (value.projectile_source == source && value.native_projectile_type == 11 &&
            !value.projectile_attached && value.rarity == w::Rarity::ultra) {
          barrage = true;
          check(near(value.radius, w::radius_for_rarity(
                         catalog()->mob(w::Mob::wasp_mecha).simulation_radius * 11 / 30,
                         w::Rarity::ultra)),
                "an Ultra barrage missile has the same native radius as an Ultra Wasp missile");
        }
      }
      check(children.size() <= 5, "Super+ Mecha Wasp never exceeds five living summons");
    }
    check(children.size() == 5 && barrage,
          "Super+ Mecha Wasp fills its summon cap and fires native Ultra Mecha Missile barrages");
    if (!children.empty()) {
      world->erase_entity(children.front());
      steps(*world, 100, .05);
      const auto population = world->visible_entities();
      check(std::ranges::count_if(population, [&](const auto& value) {
              return value.kind == w::EntityKind::mob && value.mob == w::Mob::wasp_mecha &&
                     value.id != source;
            }) == 5,
            "Super+ Mecha Wasp replaces a dead summon without exceeding its living cap");
    }
  }
  {
    auto world = make_world();
    world->profile(player(*world).body)->status.invulnerable_until = 1000;
    const auto source = world->spawn_mob_from_catalog(w::Mob::spider_mecha, w::Rarity::super,
                                                       center(*world) - core::Vec2{2500, 0});
    freeze(*world, source);
    steps(*world, 240, .05);
    const auto population = world->visible_entities();
    check(std::ranges::any_of(population, [&](const auto& value) {
            return value.native_web && value.projectile_source == source &&
                   value.petal == w::Petal::electric_web && value.rarity == w::Rarity::super &&
                   value.radius > world->profile(source)->radius * .7 + 1;
          }) && std::ranges::any_of(world->events(), [&](const auto& event) {
            return event.entity == source && event.type == "mob-giant-web";
          }), "Super Mecha Spider spin produces a large native Electric Web");
  }
}

void barrel_opens_once_and_stays_open() {
  auto world = make_world();
  const auto body = player(*world).body;
  world->profile(body)->status.invulnerable_until = 0;
  const auto barrel = world->spawn_mob_from_catalog(w::Mob::barrel, w::Rarity::common,
                                                     center(*world) + core::Vec2{100, 0});
  const auto closed_position = world->bodies().find(barrel)->position;
  steps(*world, 130);
  check(world->bodies().find(barrel)->position == closed_position &&
            world->view(barrel)->mob_flags == 0 &&
            !std::ranges::any_of(world->events(), [](const auto& event) {
              return event.cause == "poison-aura";
            }), "an untouched Barrel remains closed and emits no aura");
  hit(*world, barrel);
  const auto opened_position = world->bodies().find(barrel)->position;
  check((world->view(barrel)->mob_flags & 2) != 0,
        "the first damaging hit sets the native Barrel opening flag2");
  world->profile(barrel)->health = world->profile(barrel)->max_health;
  world->step(.01);
  check((world->view(barrel)->mob_flags & 2) != 0 &&
            std::ranges::any_of(world->events(), [&](const auto& event) {
              return event.entity == body && event.cause == "poison-aura" &&
                     event.damage_kind == w::DamageKind::poison;
            }), "healing back to full leaves the Barrel open with a continuous poison aura");
  check(world->bodies().find(barrel)->position == opened_position,
        "an opened Barrel has no autonomous movement");
  const auto position = world->bodies().find(barrel)->position;
  const double touching = world->profile(barrel)->radius + world->profile(body)->radius - 8;
  world->bodies().find(body)->position = position - core::Vec2{touching, 0};
  world->step(.01);
  check(world->bodies().find(barrel)->position.x > position.x,
        "a stationary Barrel still responds to an overlapping flower's contact impulse");
}

void crab_continuous_native_beam() {
  auto world = make_world();
  const auto body = player(*world).body;
  auto* flower = world->profile(body);
  flower->status.invulnerable_until = 0;
  flower->armor = 1e9;
  const auto crab = world->spawn_mob_from_catalog(w::Mob::crab_mecha, w::Rarity::common,
                                                   center(*world) - core::Vec2{350, 0});
  freeze(*world, crab);
  steps(*world, 10, .05);
  const auto count = std::ranges::count_if(world->events(), [&](const auto& event) {
    return event.type == "health-change" && event.entity == body &&
           event.cause == "laser" && event.damage_kind == w::DamageKind::lightning;
  });
  check(count == 10 && (world->view(crab)->mob_state & 1) != 0,
        "Mecha Crab's native active beam applies lightning every simulation step");
  const auto beam = std::ranges::find_if(world->events(), [&](const auto& event) {
    return event.type == "mob-laser" && event.entity == crab;
  });
  check(beam != world->events().end() &&
            near((beam->position - world->bodies().find(crab)->position).length(), 410),
        "Common Mecha Crab beam reaches the native 350+60-unit endpoint");
  world->bodies().find(body)->position += core::Vec2{1000, 0};
  const auto before = world->events().size();
  steps(*world, 5, .05);
  check(!std::ranges::any_of(world->events().begin() + static_cast<std::ptrdiff_t>(before),
                            world->events().end(), [&](const auto& event) {
          return event.entity == body && event.cause == "laser" && event.type == "health-change";
        }), "the retained target outside the beam's endpoint receives no laser contact");
}

core::EntityId query_projectile(w::WorldInstance& world, core::Vec2 position,
                                bool friendly = false) {
  const auto entity = world.spawn_entity(w::EntityKind::projectile, "query-fixture", position,
      1, 100000, friendly ? core::AccountId(1) : core::AccountId{},
      friendly ? player(world).life : core::LifeId{});
  auto* value = world.profile(entity);
  value->hostile = !friendly;
  value->lifetime = 100;
  return entity;
}

core::EntityId homing(w::WorldInstance& world, core::Vec2 position, double range = 150) {
  const auto entity = query_projectile(world, position);
  auto* value = world.profile(entity);
  value->homing = true;
  value->effect_radius = range;
  value->velocity = {100, 0};
  return entity;
}

void homing_query_order_boundaries_and_live_transforms() {
  {
    auto world = make_world();
    const core::Vec2 origin{3000, 3000};
    const auto shot = homing(*world, origin);
    const auto retired = query_projectile(*world, {1000, 1000}, true);
    query_projectile(*world, origin + core::Vec2{0, 100}, true);
    world->erase_entity(retired);
    const auto reused = query_projectile(*world, origin + core::Vec2{-100, 0}, true);
    check(reused.slot == retired.slot && reused.generation != retired.generation,
          "homing tie fixture reuses a lower body slot with a new generation");
    const auto underground = world->spawn_mob(w::Mob::worm, origin + core::Vec2{0, 20}, 1, 100);
    world->profile(underground)->owner = core::AccountId(1);
    world->profile(underground)->status.shock_until = 100;
    world->step(.01);
    check(world->profile(shot)->velocity.x < -99 && near(world->profile(shot)->velocity.y, 0),
          "homing retains slot-order ties and excludes nearer underground targets");
  }
  {
    auto world = make_world();
    const auto shot = homing(*world, {-1000, -1000});
    query_projectile(*world, {-1000, -1100}, true);
    const auto boundary = homing(*world, {3000, 3000});
    query_projectile(*world, {3000, 3150}, true);
    world->step(.01);
    check(world->profile(shot)->velocity.y < -99,
          "homing can acquire a target when both bodies are outside the map");
    check(near(world->profile(boundary)->velocity.x, 100) &&
              near(world->profile(boundary)->velocity.y, 0),
          "homing excludes a target exactly at its center-distance limit");
  }
  for (const bool attached : {false, true}) {
    auto world = make_world();
    homing(*world, {1000, 1000});  // Initialize the index before the target moves.
    const auto moving = query_projectile(*world, {3300, 3200}, true);
    auto* value = world->profile(moving);
    if (attached) {
      const auto anchor = world->spawn_mob(w::Mob::rock, {3300, 3000}, 1, 100);
      world->profile(anchor)->status.shock_until = 100;
      value->projectile_attached = true;
      value->projectile_source = anchor;
      value->projectile_offset = {-300, 100};
    } else {
      value->velocity = {-3000, -1000};
    }
    const auto shot = homing(*world, {3000, 3000});
    world->step(.1);
    check(near(world->profile(shot)->velocity.x, 0) && world->profile(shot)->velocity.y > 99,
          attached ? "homing sees an earlier attached projectile's current transform"
                   : "homing sees a projectile that entered range earlier in the same tick");
  }
}

void summon_queries_see_in_phase_movement_and_spawns() {
  for (const bool spawn_target : {false, true}) {
    auto world = make_world();
    const auto allied = [&](core::Vec2 position) {
      const auto entity = world->spawn_mob(w::Mob::ant_worker, position, 1, 1000);
      auto* value = world->profile(entity);
      value->owner = core::AccountId(1);
      value->owner_life = player(*world).life;
      value->damage = 0;
      value->aggro_radius = 600;
      return entity;
    };
    allied({1000, 1000});  // Initialize the index before the second mob updates.
    core::EntityId target;
    if (spawn_target) {
      target = world->spawn_mob_from_catalog(w::Mob::silverfish, w::Rarity::common, {2700, 3000});
      world->profile(target)->invisible = true;
      world->profile(target)->status.shock_until = 100;
      world->bodies().find(target)->facing = {-1, 0};
    } else {
      target = world->spawn_mob(w::Mob::ant_baby, {2399.8, 3000}, .01, 100);
    }
    const auto seeker = allied({3000, 3000});
    world->step(.03);
    if (!spawn_target) {
      check((world->bodies().find(target)->position - core::Vec2{3000, 3000}).length() < 600,
            "the moving mob fixture crosses the acquisition boundary");
    }
    check(world->bodies().find(seeker)->position.x < 3000,
          spawn_target ? "a summon can acquire Garbage spawned earlier in the same AI phase"
                       : "a summon can acquire a mob that moved into range earlier in the phase");
  }
}

void crab_query_keeps_caps_and_target_radii() {
  auto world = make_world();
  const core::Vec2 origin{3000, 3000};
  world->bodies().find(player(*world).body)->position = origin + core::Vec2{200, 0};
  const auto crab = world->spawn_mob_from_catalog(w::Mob::crab_mecha, w::Rarity::common, origin);
  freeze(*world, crab);
  const auto& behavior = catalog()->mob_behavior(w::Mob::crab_mecha);
  const double range = behavior.mechanic("laserBaseRange", 350) +
      world->profile(crab)->radius * behavior.mechanic("laserRangePerRadius", 12.0 / 7.0);
  const double radius = 20;
  const double reach = behavior.mechanic("laserHalfWidth", 42) + radius;
  std::vector<core::EntityId> victims;
  for (const auto point : {origin + core::Vec2{range + reach, 0},
                           origin + core::Vec2{range * .5, reach},
                           origin + core::Vec2{range + reach + .01, 0}}) {
    const auto victim = query_projectile(*world, point, true);
    world->profile(victim)->radius = radius;
    victims.push_back(victim);
  }
  world->step(.01);
  for (std::size_t index = 0; index < victims.size(); ++index) {
    const bool hit = std::ranges::any_of(world->events(), [&](const auto& event) {
      return event.type == "health-change" && event.entity == victims[index] &&
             event.attacker == crab && event.cause == "laser";
    });
    check(hit == (index < 2), "beam queries preserve tangent hitboxes and rounded endpoint caps");
  }
}

void batch_deaths_preserve_segment_cleanup_and_promotion() {
  auto world = make_world();
  std::vector<core::EntityId> heads, shared;
  for (int index = 0; index < 2; ++index) {
    const auto head = world->spawn_mob_from_catalog(
        w::Mob::leech, w::Rarity::common, {2000 + index * 2000.0, 2000});
    heads.push_back(head);
    for (const auto& body : world->bodies().snapshot()) {
      if (world->profile(body.id)->health_owner == head) shared.push_back(body.id);
    }
  }
  const auto centipede = world->spawn_mob_from_catalog(
      w::Mob::centipede, w::Rarity::common, {8000, 3000});
  std::vector<core::EntityId> segments;
  for (const auto& entity : world->visible_entities()) {
    if (entity.mob == w::Mob::centipede_body) segments.push_back(entity.id);
    if (entity.kind == w::EntityKind::mob) freeze(*world, entity.id);
  }
  check(!shared.empty() && segments.size() >= 2, "batch cleanup fixture has linked body segments");
  if (segments.size() < 2) return;
  heads.push_back(centipede);
  heads.push_back(segments.front());
  for (const auto head : heads) world->profile(head)->health = 0;
  world->step(.01);
  for (const auto head : heads) check(!world->profile(head), "each dying head or segment is erased");
  for (const auto segment : shared) {
    check(!world->profile(segment), "batched Leech deaths erase all shared-health dependants");
  }
  check(world->profile(segments[1]) &&
            std::ranges::any_of(world->events(), [&](const auto& event) {
              return event.type == "mob-promoted" && event.entity == segments[1];
            }), "consecutive cuts in one settlement promote the next surviving body");
}

void assembler_remains_an_invulnerable_object() {
  auto world = make_world();
  const auto position = center(*world) + core::Vec2{200, 0};
  const auto assembler = world->spawn_mob_from_catalog(w::Mob::assembler, w::Rarity::common,
                                                        position);
  hit(*world, assembler);
  steps(*world, 30);
  check(near(world->profile(assembler)->health, world->profile(assembler)->max_health) &&
            world->bodies().find(assembler)->position == position &&
            world->view(assembler)->mob_state == 0,
        "Assembler stays stationary, invulnerable, and outside combat targeting");
}
}  // namespace

int main() {
  try {
    flower_native_cogs_and_contacts();
    flower_excludes_mecha_targets();
    wasp_mounted_homing_missile();
    spider_web_rarity_and_native_source();
    spider_lightning_contact();
    super_mecha_specials_use_native_entities();
    barrel_opens_once_and_stays_open();
    crab_continuous_native_beam();
    homing_query_order_boundaries_and_live_transforms();
    summon_queries_see_in_phase_movement_and_spawns();
    crab_query_keeps_caps_and_target_radii();
    batch_deaths_preserve_segment_cleanup_and_promotion();
    assembler_remains_an_invulnerable_object();
  } catch (const std::exception& error) {
    std::cerr << "Factory behavior test threw: " << error.what() << '\n';
    return 1;
  }
  if (failures) return 1;
  std::cout << "Factory behavior contracts passed\n";
  return 0;
}
