#include "core/json.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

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
bool near(double a, double b, double tolerance = 1e-6) {
  return std::abs(a - b) <= tolerance;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
w::GardenMap open_map() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"sewers-fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
}
std::unique_ptr<w::WorldInstance> make_world(w::GardenMap map = open_map()) {
  static const auto catalog = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(95), std::move(map),
                                                 29, catalog);
  world->enqueue_loadout(core::AccountId(1), {});
  world->enqueue_level(core::AccountId(1), 55);
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  auto* flower = world->profile(player(*world).body);
  flower->health = flower->max_health = 1e9;
  flower->damage = 0;
  flower->status.invulnerable_until = 0;
  return world;
}
void steps(w::WorldInstance& world, int count, double dt = .05) {
  while (count--) world.step(dt);
}
void until(w::WorldInstance& world, double time) {
  while (world.elapsed() + 1e-9 < time) world.step(std::min(.05, time - world.elapsed()));
}
std::vector<core::EntityId> mobs(const w::WorldInstance& world, w::Mob kind) {
  std::vector<core::EntityId> result;
  for (const auto& view : world.visible_entities()) {
    if (view.kind == w::EntityKind::mob && view.mob == kind) result.push_back(view.id);
  }
  return result;
}
core::EntityId contact(w::WorldInstance& world, core::Vec2 position, double damage) {
  const auto hit = world.spawn_entity(w::EntityKind::petal, "Sewers damage fixture", position,
                                      1, 1e9, player(world).account, player(world).life);
  auto* value = world.profile(hit);
  value->petal = w::Petal::basic;
  value->orbit = true;
  value->damage = damage;
  return hit;
}

void recorded_wall_visibility() {
  auto world = make_world(w::GardenMap::load(
      std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/sewers.compiled.json"));
  const auto flower = player(*world).body;
  // Sewers 3690480, Roach 43957258 has radius 90 and a wall distance of 25.047.
  const core::Vec2 roach{17951.58203125, 23014.953125};
  check(world->map().blocked(roach, 90) && !world->map().mob_blocked(roach, 90),
        "recorded Roach fits against the sewer wall");
  // Sewers, epoch 1, healthy Epic Fly 45089875. All four positions are
  // inside acquisition range. State bit 0 changes at both corners.
  const auto fly = world->spawn_mob_from_catalog(w::Mob::fly, w::Rarity::epic,
                                                {28662.525, 30687.359});
  const auto sample = [&](int tick, core::Vec2 flower_position, core::Vec2 fly_position,
                          bool alert) {
    world->bodies().find(flower)->position = flower_position;
    world->bodies().find(fly)->position = fly_position;
    world->step(.01);
    check(((world->view(fly)->mob_state & 1) != 0) == alert,
          "Sewers Fly alert at tick " + std::to_string(tick));
  };
  sample(3682195, {28801.205, 31238.256}, {28662.525, 30687.359}, false);
  sample(3682200, {28815.262, 31194.861}, {28724.867, 30698.332}, true);
  sample(3682575, {31170.789, 27630.141}, {31239.391, 28255.146}, true);
  sample(3682580, {31127.664, 27538.047}, {31273.221, 28201.111}, false);
  sample(3682200, {28815.262, 31194.861}, {28724.867, 30698.332}, true);
}

void silverfish_attachment_and_pickup() {
  auto world = make_world();
  const auto fish = world->spawn_mob_from_catalog(w::Mob::silverfish, w::Rarity::common,
                                                  {3400, 3000});
  world->profile(fish)->damage = 0;
  world->profile(fish)->status.shock_until = 10;
  world->step(.01);
  const auto bags = mobs(*world, w::Mob::garbage);
  check(bags.size() == 1, "Silverfish spawns one same-rarity Garbage");
  if (bags.size() != 1) return;
  const auto bag = bags.front();
  const auto initial = world->bodies().find(bag)->position;
  steps(*world, 10);
  check(mobs(*world, w::Mob::fly).empty(),
        "a Silverfish's new Garbage waits for its first ten-second hatch timer");
  const auto* carried = world->profile(bag);
  const double radii = world->profile(fish)->radius + carried->radius;
  check(carried->rarity == w::Rarity::common && carried->projectile_attached &&
            carried->projectile_source == fish && near(carried->projectile_offset.x, radii) &&
            near(carried->projectile_offset.y, 0),
        "Garbage uses the native carrier link and the exact forward radius sum");
  check((world->bodies().find(bag)->position - initial).length() < 1e-6,
        "a stationary Silverfish's Garbage does not autonomously orbit it");

  world->profile(fish)->status.shock_until = 0;
  const auto facing = world->bodies().find(fish)->facing;
  world->step(.01);
  const auto* fish_body = world->bodies().find(fish);
  const double turn = std::remainder(std::atan2(fish_body->facing.y, fish_body->facing.x) -
      std::atan2(facing.y, facing.x), 2 * std::acos(-1));
  check(std::abs(turn) <= .020001 && std::abs(turn) > .0199,
        "carrying Silverfish turns at the recorded 2 rad/s cap");
  const auto expected = fish_body->position + fish_body->facing * radii;
  check((world->bodies().find(bag)->position - expected).length() < 1e-6,
        "the Garbage collision body follows the current carrier transform without a tick of lag");

  world->erase_entity(bag);
  const auto origin = world->bodies().find(fish)->position;
  const auto wrong = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::unusual,
                                                   origin + core::Vec2{0, 130});
  const auto replacement = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::common,
                                                         origin + core::Vec2{220, 0});
  world->step(.01);
  check(!world->profile(wrong)->projectile_attached &&
            !world->profile(replacement)->projectile_attached,
        "Silverfish neither picks another rarity nor teleports a remote replacement onto itself");
  steps(*world, 50);
  check(world->profile(replacement)->projectile_attached &&
            world->profile(replacement)->projectile_source == fish &&
            !world->profile(wrong)->projectile_attached,
        "Silverfish walks to the unoccupied same-rarity Garbage before picking it up");

  world->erase_entity(fish);
  world->step(.01);
  check(world->profile(replacement) && !world->profile(replacement)->projectile_attached &&
            !world->profile(replacement)->projectile_source.valid(),
        "destroying the carrier releases its Garbage in world coordinates");
}

void moth_flees_after_first_small_hit() {
  auto world = make_world();
  const auto moth = world->spawn_mob_from_catalog(w::Mob::moth, w::Rarity::common, {3400, 3000});
  auto* value = world->profile(moth);
  value->armor = value->damage = 0;
  value->status.shock_until = 10;
  const auto hit = contact(*world, {3400, 3000}, .1);
  world->step(.01);
  world->erase_entity(hit);
  value = world->profile(moth);
  check(value->health > value->max_health * .5 && value->health < value->max_health,
        "the Moth fixture has taken one small contact volley while above half health");
  value->status.shock_until = 0;
  const auto before = world->bodies().find(moth)->position;
  steps(*world, 12);
  check((world->bodies().find(moth)->position - core::Vec2{3000, 3000}).length() >
            (before - core::Vec2{3000, 3000}).length() + 100,
        "Moth flees immediately after its first damage instead of approaching until half health");
}

void garbage_concurrent_and_lifetime_budgets() {
  auto world = make_world();
  const auto bag = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::common, {1800, 1800});
  world->step(.01);
  const double start = world->elapsed();
  until(*world, start + 9.9);
  check(mobs(*world, w::Mob::fly).empty(), "Garbage waits about ten seconds before its first Fly");
  until(*world, start + 30.1);
  check(mobs(*world, w::Mob::fly).size() == 3,
        "Garbage releases one Fly every ten seconds up to three living offspring");
  until(*world, start + 40.1);
  check(mobs(*world, w::Mob::fly).size() == 3, "a full Garbage does not create a fourth living Fly");
  for (const auto fly : mobs(*world, w::Mob::fly)) world->erase_entity(fly);
  until(*world, start + 70.1);
  check(mobs(*world, w::Mob::fly).size() == 3,
        "destroying offspring frees the concurrent slots for the remaining lifetime budget");
  for (const auto fly : mobs(*world, w::Mob::fly)) world->erase_entity(fly);
  until(*world, start + 110.1);
  check(mobs(*world, w::Mob::fly).empty() && world->profile(bag),
        "a Garbage that has released six Flies never replenishes its lifetime budget");
}

void super_garbage_health_thresholds() {
  auto world = make_world();
  const auto bag = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::super, {1800, 3000});
  world->step(.01);
  auto* value = world->profile(bag);
  value->health = value->max_health * .95;
  world->step(.01);
  auto children = mobs(*world, w::Mob::fly);
  check(children.size() == 5 && std::ranges::all_of(children, [&](auto id) {
          return world->profile(id)->rarity == w::Rarity::ultra;
        }), "Super Garbage releases one Ultra Fly per lost percent without the three-alive cap");
  world->profile(bag)->health = world->profile(bag)->max_health;
  world->step(.01);
  world->profile(bag)->health = world->profile(bag)->max_health * .96;
  world->step(.01);
  check(mobs(*world, w::Mob::fly).size() == 5,
        "healing a Super Garbage does not replenish already crossed HP thresholds");
  world->profile(bag)->health = 0;
  world->step(.01);
  children = mobs(*world, w::Mob::fly);
  check(std::ranges::count_if(children, [&](auto id) {
          return world->profile(id)->rarity == w::Rarity::super;
        }) == 1, "Super Garbage guarantees one same-rarity Fly on death");
}

void fly_home_dies_with_garbage() {
  auto world = make_world();
  const auto bag = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::common, {2000, 2000});
  world->step(.01);
  until(*world, world->elapsed() + 10.1);
  const auto children = mobs(*world, w::Mob::fly);
  check(children.size() == 1, "the Fly leash fixture has one known Garbage-born Fly");
  if (children.size() != 1) return;
  const auto fly = children.front();
  world->bodies().find(fly)->position = {3500, 2000};
  world->bodies().find(player(*world).body)->position = {3700, 2000};
  steps(*world, 4);
  check(world->bodies().find(fly)->position.x < 3500,
        "a Fly beyond its living Garbage's leash returns home despite a nearby flower");
  world->profile(bag)->health = 0;
  world->step(.01);
  const double before = world->bodies().find(fly)->position.x;
  steps(*world, 20);
  check(world->bodies().find(fly)->position.x > before + 100,
        "a Fly whose Garbage has died permanently loses its home tether and resumes pursuit");
}

void fly_parent_contact_filter() {
  auto world = make_world();
  const auto bag = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::common, {1800, 1800});
  world->step(.01);
  until(*world, world->elapsed() + 20.1);
  const auto children = mobs(*world, w::Mob::fly);
  check(children.size() == 2, "the parent contact fixture has two Garbage-born Flies");
  if (children.size() != 2) return;
  check(std::ranges::all_of(children, [&](auto id) {
          const auto* value = world->profile(id);
          return near(value->radius, 14) && near(value->display_radius, 14);
        }), "Common Fly collision and wire radii match its recorded native body radius of fourteen");
  const auto freeze_at = [&](core::EntityId id, core::Vec2 position) {
    auto* value = world->profile(id);
    value->status.shock_until = world->elapsed() + 100;
    value->knockback = {};
    value->velocity = {};
    value->previous_position = position;
    world->bodies().find(id)->position = position;
  };
  const auto distance = [&](core::EntityId a, core::EntityId b) {
    return (world->bodies().find(a)->position - world->bodies().find(b)->position).length();
  };
  freeze_at(bag, {1800, 1800});
  freeze_at(children[0], {1801, 1800});
  freeze_at(children[1], {2400, 1800});
  steps(*world, 4, .01);
  check(near(distance(bag, children[0]), 1),
        "a Fly remains inside its own living Garbage across multiple contact passes");

  const auto unrelated = world->spawn_mob_from_catalog(w::Mob::garbage, w::Rarity::common,
                                                        {2200, 1800});
  freeze_at(children[0], {2201, 1800});
  freeze_at(unrelated, {2200, 1800});
  world->step(.01);
  check(near(distance(unrelated, children[0]),
             world->profile(unrelated)->radius + world->profile(children[0])->radius, 1e-4),
        "a Fly separates from unrelated Garbage even though both mobs are wild");

  freeze_at(children[0], {2400, 1800});
  freeze_at(children[1], {2401, 1800});
  world->step(.01);
  check(near(distance(children[0], children[1]),
             world->profile(children[0])->radius + world->profile(children[1])->radius, 1e-4),
        "Fly siblings still separate from each other");
}

void recorded_mob_radii() {
  auto world = make_world();
  const std::pair<w::Mob, double> kinds[]{{w::Mob::spider, 17}, {w::Mob::fly, 14},
      {w::Mob::roach, 30}, {w::Mob::moth, 15}, {w::Mob::silverfish, 30}, {w::Mob::garbage, 40}};
  const double scales[]{1, 1.2, 1.5, 1.9, 3, 5, 8};
  for (const auto& [kind, common_radius] : kinds) {
    // Sewers has no Ultra Moth; do not label an extrapolated tier as measured.
    const int tiers = kind == w::Mob::moth ? 6 : 7;
    for (int tier = 0; tier < tiers; ++tier) {
      const auto id = world->spawn_mob_from_catalog(kind, *w::rarity_from_client(tier), {1800, 1800});
      const auto* value = world->profile(id);
      const auto view = world->view(id);
      const double expected = common_radius * scales[tier];
      check(value && view && near(value->radius, expected, 1e-4) &&
                near(view->collision_radius, expected, 1e-4) && near(view->radius, expected, 1e-4),
            "Sewers mob catalog, collision and projected radii match recorded tier " +
                std::string(w::mob_sid(kind)) + "/" + std::to_string(tier));
      world->erase_entity(id);
    }
  }
}

void roach_speed_tracks_health() {
  auto world = make_world();
  world->bodies().find(player(*world).body)->position = {5000, 3000};
  const auto roach = world->spawn_mob_from_catalog(w::Mob::roach, w::Rarity::common, {1000, 3000});
  auto* value = world->profile(roach);
  value->health = value->max_health = 1000;
  value->armor = value->damage = 0;
  const auto hit = contact(*world, {1000, 3000}, 1);
  world->step(.01);
  world->erase_entity(hit);
  world->profile(roach)->health = 1000;
  steps(*world, 40);
  auto before = world->bodies().find(roach)->position;
  world->step(.05);
  const double full_speed = (world->bodies().find(roach)->position - before).length() / .05;
  world->profile(roach)->health = 250;
  steps(*world, 40);
  before = world->bodies().find(roach)->position;
  world->step(.05);
  const double quarter_speed = (world->bodies().find(roach)->position - before).length() / .05;
  check(near(full_speed, 750, .2) && near(quarter_speed, 500, .2),
        "the recorded Roach fit gives 750 at full HP and 500 at quarter HP, retaining a remote target");
}

void attachment_placement_is_not_an_impact_velocity() {
  auto world = make_world();
  const auto fish = world->spawn_mob_from_catalog(w::Mob::silverfish, w::Rarity::common,
                                                 {3400, 3000});
  world->profile(fish)->status.shock_until = 100;
  const auto fly = world->spawn_mob(w::Mob::fly, {3490, 3000}, 14, 1e9);
  world->profile(fly)->status.shock_until = 100;
  world->profile(fly)->damage = 0;
  world->step(.01);
  check(world->profile(fly)->knockback.length() < 1e-8 &&
            world->bodies().find(fly)->position.x >= 3524-1e-6,
        "newly attached Garbage separates a neighbour without transferring its placement snap as velocity");
}

void rubber_crowds_do_not_exponentiate_velocity() {
  for (unsigned copies : {0u, 1u, 2u}) {
    auto world = make_world();
    w::Loadout loadout{};
    for (unsigned i = 0; i < copies; ++i)
      loadout[i] = {w::Petal::rubber, w::Rarity::legendary};
    world->enqueue_loadout(core::AccountId(1), loadout);
    world->step(.001);
    for (const auto& slot : world->petal_states()) {
      if (auto* value = world->profile(slot.entity)) value->health = 0;
    }
    world->step(.001);
    // Resting, initially interpenetrating bodies reproduce the old feedback
    // in one pass; no steering or Bubble burst can supply the added energy.
    for (int i = 0; i < 18; ++i) {
      const double angle = i*2*std::acos(-1)/18;
      const auto mob = world->spawn_mob(w::Mob::garbage,
          {3000+50*std::cos(angle), 3000+50*std::sin(angle)}, 30, 1e9);
      world->profile(mob)->damage = 0;
      world->profile(mob)->status.shock_until = 100;
    }
    for (int i = 0; i < 80; ++i) {
      const auto before = world->visible_entities();
      world->step(.03);
      for (const auto& old : before) {
        if (old.kind != w::EntityKind::player && old.kind != w::EntityKind::mob) continue;
        const auto* body = world->bodies().find(old.id);
        check(body && body->position.finite() &&
                  (body->position-old.position).length() < 500 &&
                  world->profile(old.id)->knockback.length() < 20000,
              "a resting Rubber crowd must not generate unbounded velocity or map-scale jumps");
      }
    }
  }
}

void recorded_body_recoil() {
  const auto evidence = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/docs/recording/evidence/sewers-knockback.json");
  const auto vector = [](const core::JsonValue& value) {
    return core::Vec2{value.at(0).as_number(), value.at(1).as_number()};
  };
  for (const auto& test : evidence.at("cases").items()) {
    auto world = make_world();
    const auto flower = player(*world).body;
    if (test.at("rubberBonus").as_number() > 0) {
      w::Loadout loadout{};
      loadout[0] = {w::Petal::rubber, w::Rarity::legendary};
      world->enqueue_loadout(core::AccountId(1), loadout);
      world->step(.001);
      for (const auto& slot : world->petal_states()) {
        if (auto* value = world->profile(slot.entity)) value->health = 0;
      }
      world->step(.001);
    }
    const double dt = test.at("dtMs").as_number()/1000;
    const double q = std::pow(.992, dt*1000), travel = .125*(1-q);
    const auto normal = vector(test.at("normal"));
    const auto incoming = vector(test.at("incomingFlowerVelocity"));
    const auto other_velocity = vector(test.at("incomingMobVelocity"));
    const double radius = test.at("mobRadius").as_number();
    // Inject fitted incoming retained velocities into a two-body contact. The
    // original AI is not replayed; the observed velocity jump is the oracle.
    world->bodies().find(flower)->position = core::Vec2{3000, 3000}-incoming*(travel/q);
    world->profile(flower)->knockback = incoming/q;
    const auto mob = world->spawn_mob(w::Mob::garbage,
        core::Vec2{3000, 3000}+normal*(25+radius-1)-other_velocity*(travel/q), radius, 1e9);
    world->profile(mob)->status.shock_until = 100;
    world->profile(mob)->damage = 0;
    world->profile(mob)->knockback = other_velocity/q;
    world->step(dt);
    const double impulse = -(world->profile(flower)->knockback-incoming).dot(normal);
    check(std::abs(impulse-test.at("measuredAwayImpulse").as_number()) < 45,
          "Sewers contact impulse matches the recorded, fitted velocity jump");

    // Independently replay every free-tail endpoint through the production
    // integrator, removing only the fitted constant steering displacement.
    auto tail = make_world();
    const auto tail_flower = player(*tail).body;
    tail->bodies().find(tail_flower)->position = {3000, 3000};
    const auto& samples = test.at("endpoints").at("flower");
    const auto& anchor = samples.at(5);
    const double start = anchor.at("serverTimeMs").as_number();
    const auto translation = core::Vec2{3000, 3000}-vector(anchor.at("position"));
    const auto drift = vector(test.at("after").at("steadyVelocity"));
    tail->profile(tail_flower)->knockback = vector(test.at("after").at("modelKnockbackAtReference"));
    for (std::size_t i = 6; i < samples.items().size(); ++i) {
      const auto& sample = samples.at(i);
      const double now = sample.at("serverTimeMs").as_number();
      tail->step((now-samples.at(i-1).at("serverTimeMs").as_number())/1000);
      const auto expected = vector(sample.at("position"))+translation-drift*((now-start)/1000);
      check((tail->bodies().find(tail_flower)->position-expected).length() < .15,
            "recorded collision tail keeps its measured damping, travel scale and timing");
    }
  }
}
}  // namespace

int main() {
  recorded_wall_visibility();
  silverfish_attachment_and_pickup();
  moth_flees_after_first_small_hit();
  garbage_concurrent_and_lifetime_budgets();
  super_garbage_health_thresholds();
  fly_home_dies_with_garbage();
  fly_parent_contact_filter();
  recorded_mob_radii();
  roach_speed_tracks_health();
  attachment_placement_is_not_an_impact_velocity();
  rubber_crowds_do_not_exponentiate_velocity();
  recorded_body_recoil();
  if (failures) return 1;
  std::cout << "Sewers behavior checks passed\n";
}
