#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
int failures = 0;

void check(bool condition, std::string_view message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << message << '\n';
  }
}

bool near(double a, double b, double tolerance = 1e-6) {
  return std::abs(a - b) < tolerance;
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}

const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}

core::Vec2 flower_position(const w::WorldInstance& world) {
  return world.bodies().find(player(world).body)->position;
}

std::unique_ptr<w::WorldInstance> make_world(bool reach = false) {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(94), std::move(map),
                                                 7, catalog());
  world->enqueue_loadout(core::AccountId(1), {});
  world->enqueue_level(core::AccountId(1), 55);
  if (reach) world->enqueue_talents(core::AccountId(1), {65, 66, 67});
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  return world;
}

core::EntityId spawn(w::WorldInstance& world, w::Petal kind,
                     w::Rarity rarity = w::Rarity::common) {
  return world.spawn_petal_from_catalog(player(world).life, kind, rarity,
      flower_position(world), 65, 0);
}

void input(w::WorldInstance& world, std::uint32_t sequence, std::uint8_t buttons,
           std::uint8_t rotation = 255) {
  check(world.enqueue_input(core::ConnectionId(1), player(world).life,
                            {sequence, buttons, 0, 0, rotation, 1}),
        "native input with tutorial bit clear is accepted");
}

void slow_rotation(w::WorldInstance& world) {
  auto rules = world.combat_rules();
  rules.orbit_speed = .001;
  world.set_combat_rules(rules);
}

core::EntityId stationary_target(w::WorldInstance& world, core::Vec2 position,
                                 double radius = 20) {
  const auto entity = world.spawn_mob(w::Mob::rock, position, radius, 1000000);
  world.profile(entity)->damage = 0;
  return entity;
}

void offensive_ranges_and_third_eye() {
  struct Case {
    bool reach, eye;
    std::array<double, 3> radii;
  };
  // Desert: +150 Reach, +90 Mythic Third Eye, +15 Light and +10 Bur.
  for (const auto& test : std::array<Case, 4>{{
           {false, false, {130, 145, 140}},
           {true, false, {280, 295, 290}},
           {false, true, {220, 235, 230}},
           {true, true, {370, 385, 380}},
       }}) {
    auto world = make_world(test.reach);
    check(near(world->combat_rules().attack_radius, 130),
          "the recorded ordinary attack radius is the production default");
    const std::array petals{spawn(*world, w::Petal::basic),
                            spawn(*world, w::Petal::light, w::Rarity::ultra),
                            spawn(*world, w::Petal::bur, w::Rarity::mythic)};
    const auto poo = spawn(*world, w::Petal::poo, w::Rarity::ultra);
    const auto sawblade = spawn(*world, w::Petal::sawblade);
    if (test.eye) spawn(*world, w::Petal::third_eye, w::Rarity::mythic);
    input(*world, 1, sim::input_attack_bit);
    world->step(.01);
    for (std::size_t i = 0; i < petals.size(); ++i) {
      check(near(world->profile(petals[i])->orbit_radius, test.radii[i]),
            "attack-only petal offsets add to Reach and the exported Third Eye distance");
    }
    check(near(world->profile(poo)->orbit_radius, 65) &&
              near(world->profile(sawblade)->orbit_radius, 130),
          "Third Eye and Reach do not extend defensive Poo or Sawblade");

    if (test.eye) {
      spawn(*world, w::Petal::third_eye, w::Rarity::mythic);
      world->step(.01);
      check(near(world->profile(petals[0])->orbit_radius, test.radii[0]),
            "a second Mythic Third Eye does not stack");
      spawn(*world, w::Petal::third_eye, w::Rarity::ultra);
      world->step(.01);
      check(near(world->profile(petals[0])->orbit_radius, test.radii[0] + 50),
            "the strongest Third Eye replaces the weaker distance instead of adding to it");
    }
    input(*world, 2, sim::input_attack_bit | sim::input_defend_bit);
    world->step(.01);
    for (std::size_t i = 0; i < petals.size(); ++i) {
      check(near(world->profile(petals[i])->orbit_radius, test.radii[i] + (test.eye ? 50 : 0)),
            "simultaneous attack and defend retains attack range and species offsets");
    }
    input(*world, 3, sim::input_defend_bit);
    world->step(.01);
    for (const auto entity : petals) {
      check(near(world->profile(entity)->orbit_radius, 40),
            "defend alone retracts petals without attack-range bonuses");
    }
    input(*world, 4, 0);
    world->step(.01);
    for (const auto entity : petals) {
      check(near(world->profile(entity)->orbit_radius, 65),
            "neutral orbit is unaffected by all attack-range extensions");
    }
  }
}

void native_rotation_control_and_cog() {
  auto world = make_world();
  const auto basic = spawn(*world, w::Petal::basic);
  input(*world, 1, 0, 0);
  world->step(.1);
  check(near(world->profile(basic)->orbit_phase, .075),
        "field3 zero retains .75 rad/s rather than stopping the normal orbit");
  check(near(world->view(player(*world).body)->orbit_speed, .75),
        "the native dial receives the actual slow rotation speed");
  input(*world, 2, 0, 255);
  world->step(.1);
  check(near(world->profile(basic)->orbit_phase, .325),
        "field3 255 restores the recorded 2.5 rad/s rotation");
  check(near(world->view(player(*world).body)->orbit_speed, 2.5),
        "the native dial receives the updated full rotation speed");
  world->step(.2);
  check(near(world->profile(basic)->orbit_phase, .825),
        "rotation control persists between native input packets");
  auto boosted_world = make_world();
  boosted_world->enqueue_talents(core::AccountId(1), {52});
  boosted_world->step(.01);
  const auto boosted_basic = spawn(*boosted_world, w::Petal::basic);
  spawn(*boosted_world, w::Petal::faster);
  boosted_world->step(.01);
  const double boosted = 3.1 +
      catalog()->petal(w::Petal::faster).rarities[w::Rarity::common]->attributes.at("rotation_speed");
  check(near(boosted_world->view(player(*boosted_world).body)->orbit_speed, boosted),
        "the dial includes Rotation talents and Faster's exported speed bonus");
  const double phase = boosted_world->profile(boosted_basic)->orbit_phase;
  spawn(*boosted_world, w::Petal::yin_yang);
  boosted_world->step(.01);
  check(near(boosted_world->view(player(*boosted_world).body)->orbit_speed, -boosted) &&
            near(boosted_world->profile(boosted_basic)->orbit_phase - phase, -.01 * boosted),
        "the dial and actual orbit both reverse with Yin Yang");

  auto stepped = make_world();
  const std::array wheel{spawn(*stepped, w::Petal::basic),
                         spawn(*stepped, w::Petal::cog),
                         spawn(*stepped, w::Petal::cog)};
  input(*stepped, 1, 0, 0);
  for (int i = 0; i < 4; ++i) stepped->step(.25);
  stepped->step(.3);
  for (const auto entity : wheel) {
    check(near(stepped->profile(entity)->orbit_phase, 0),
          "slow rotation delays the shared Cog step past 1.3 seconds");
  }
  stepped->step(.05);
  for (const auto entity : wheel) {
    check(near(stepped->profile(entity)->orbit_phase, 1),
          "two Cogs share one step after the slow setting accumulates one radian");
  }
  input(*stepped, 2, 0, 255);
  stepped->step(.3);
  check(near(stepped->profile(wheel[0])->orbit_phase, 1),
        "changing Cog rotation speed preserves its fractional progress");
  stepped->step(.1);
  for (const auto entity : wheel) {
    check(near(stepped->profile(entity)->orbit_phase, 2),
          "full-speed control applies before the shared Cog step threshold");
  }
}

void lentil_range_changes_with_stance_and_reach() {
  struct Case {
    w::Petal kind;
    w::Rarity rarity;
    std::uint8_t buttons;
    bool reach, eye;
    unsigned lentils;
    double orbit_radius, inside_gap, outside_gap;
  };
  // Boundary pairs bracket the fitted 27*sqrt(R/40) base plus the actual
  // active Lentil distance. Keep numeric scenarios rather than duplicating
  // the production range calculation inside the assertion.
  const std::array<Case, 6> cases{{
      {w::Petal::basic, w::Rarity::common, sim::input_defend_bit,
       false, false, 3, 40, 170, 172},
      {w::Petal::basic, w::Rarity::common, 0,
       false, false, 3, 65, 177.4, 179.4},
      {w::Petal::basic, w::Rarity::common, sim::input_attack_bit,
       true, false, 3, 280, 214.4, 216.4},
      {w::Petal::light, w::Rarity::ultra, sim::input_attack_bit,
       true, false, 3, 295, 216.3, 218.3},
      {w::Petal::basic, w::Rarity::common, sim::input_attack_bit,
       true, true, 2, 370, 177.1, 179.1},
      {w::Petal::light, w::Rarity::ultra, sim::input_attack_bit,
       true, true, 2, 385, 178.7, 180.7},
  }};
  for (const auto& test : cases) {
    for (const double mob_radius : {20.0, 100.0}) {
      for (const bool inside : {true, false}) {
        auto world = make_world(test.reach);
        slow_rotation(*world);
        const auto petal = spawn(*world, test.kind, test.rarity);
        for (unsigned i = 0; i < test.lentils; ++i) {
          spawn(*world, w::Petal::lentil, w::Rarity::mythic);
        }
        if (test.eye) spawn(*world, w::Petal::third_eye, w::Rarity::mythic);
        const auto orbit = flower_position(*world) + core::Vec2{test.orbit_radius, 0};
        world->bodies().find(petal)->position = orbit;
        const double gap = inside ? test.inside_gap : test.outside_gap;
        const auto mob = stationary_target(*world,
            orbit + core::Vec2{0, -mob_radius - gap}, mob_radius);
        input(*world, 1, test.buttons);
        world->step(.01);
        const auto target = world->profile(petal)->attraction_target;
        check(inside ? target == mob : !target.valid(),
              "acquisition brackets follow stance/reach and additive Lentils at the mob edge");
      }
    }
  }
}

struct LockFixture {
  std::unique_ptr<w::WorldInstance> world;
  core::EntityId petal, target;
};

LockFixture acquire_target(bool distant_petal = false) {
  LockFixture fixture{make_world(), {}, {}};
  auto& world = *fixture.world;
  slow_rotation(world);
  fixture.petal = spawn(world, w::Petal::basic);
  world.bodies().find(fixture.petal)->position = flower_position(world) +
      (distant_petal ? core::Vec2{-1500, 0} : core::Vec2{65, 200});
  fixture.target = stationary_target(world, flower_position(world) + core::Vec2{65, -50});
  world.step(.01);
  check(world.profile(fixture.petal)->attraction_target == fixture.target,
        "an eligible orbit point acquires a target even while the physical petal is displaced");
  return fixture;
}

void timed_pursuit_and_inertia() {
  auto live = acquire_target();
  auto reset = acquire_target();
  auto& world = *live.world;
  auto& control = *reset.world;
  const double deadline = world.profile(live.petal)->attraction_until;
  check(near(deadline - world.elapsed(), .2), "a new target starts a 200 ms hold");
  for (int i = 0; i < 2; ++i) {
    world.step(.02);
    control.step(.02);
  }
  check(near(world.profile(live.petal)->attraction_until, deadline),
        "continuous eligibility of the same target does not renew its timer every tick");

  const auto velocity_before = world.profile(live.petal)->orbit_velocity;
  const auto far = flower_position(world) + core::Vec2{1600, 0};
  world.bodies().find(live.target)->position = far;
  control.bodies().find(reset.target)->position = far;
  control.profile(reset.petal)->orbit_velocity = {};
  world.step(.01);
  control.step(.01);
  check(world.profile(live.petal)->attraction_target == live.target &&
            near(world.profile(live.petal)->attraction_until, deadline),
        "a live target remains held beyond the former owner-distance limit before expiry");
  const auto velocity_difference = world.profile(live.petal)->orbit_velocity -
                                   control.profile(reset.petal)->orbit_velocity;
  const auto position_difference = world.bodies().find(live.petal)->position -
                                   control.bodies().find(reset.petal)->position;
  check(velocity_difference.length() > velocity_before.length() * .8 &&
            velocity_difference.length() < velocity_before.length() &&
            position_difference.x * velocity_before.x +
                position_difference.y * velocity_before.y > 0,
        "held pursuit retains existing spring momentum compared with an otherwise identical reset");

  world.step(.14);
  check(world.profile(live.petal)->attraction_target == live.target && world.elapsed() < deadline,
        "the out-of-range target is still pursued immediately before hold expiry");
  const auto before_release = world.bodies().find(live.petal)->position;
  world.step(.02);
  check(!world.profile(live.petal)->attraction_target.valid() &&
            near(world.profile(live.petal)->attraction_until, 0),
        "an ineligible target releases once the original 200 ms hold expires");
  check(world.profile(live.petal)->orbit_velocity.x > 0 &&
            world.bodies().find(live.petal)->position.x > before_release.x,
        "release returns through the spring while retaining outward momentum");

  world.bodies().find(live.target)->position = flower_position(world) + core::Vec2{65, -50};
  world.step(.01);
  check(world.profile(live.petal)->attraction_target == live.target &&
            world.profile(live.petal)->attraction_until > deadline &&
            near(world.profile(live.petal)->attraction_until - world.elapsed(), .2),
        "returning inside the orbit-point range can acquire the same mob with a new hold");
}

void eligible_target_can_start_a_new_hold_after_expiry() {
  auto fixture = acquire_target(true);
  auto& world = *fixture.world;
  const double deadline = world.profile(fixture.petal)->attraction_until;
  // The petal starts far away so no contact can displace the stationary mob.
  world.step(.18);
  check(near(world.profile(fixture.petal)->attraction_until, deadline),
        "a continuously eligible target keeps the original hold until its deadline");
  world.step(.03);
  check(world.profile(fixture.petal)->attraction_target == fixture.target &&
            world.profile(fixture.petal)->attraction_until > deadline &&
            near(world.profile(fixture.petal)->attraction_until - world.elapsed(), .2),
        "an eligible target is acquired again when the previous hold has expired");
}

void invalid_targets_cancel_active_holds() {
  auto dead = acquire_target(true);
  const double deadline = dead.world->profile(dead.petal)->attraction_until;
  dead.world->profile(dead.target)->health = 0;
  dead.world->step(.01);
  check(dead.world->elapsed() < deadline &&
            !dead.world->profile(dead.petal)->attraction_target.valid() &&
            near(dead.world->profile(dead.petal)->attraction_until, 0),
        "death cancels an existing hold immediately rather than waiting for its timer");

  auto world = make_world();
  slow_rotation(*world);
  const auto petal = spawn(*world, w::Petal::basic);
  world->bodies().find(petal)->position = flower_position(*world) + core::Vec2{-1000, 0};
  const auto worm = world->spawn_mob(w::Mob::worm,
      flower_position(*world) + core::Vec2{65, -50}, 20, 1000000);
  world->profile(worm)->damage = 0;
  // A persisted lock at a tick boundary must be invalidated if its target is
  // now underground. Native Worm is underground before its first AI update;
  // seed only the prior hold instead of exposing private MobBrain test hooks.
  world->profile(petal)->attraction_target = worm;
  world->profile(petal)->attraction_until = world->elapsed() + .2;
  world->step(.01);
  check(!world->profile(petal)->attraction_target.valid() &&
            near(world->profile(petal)->attraction_until, 0),
        "an underground target immediately cancels an unexpired existing hold");
}

void fire_burrows_do_not_attract_petals() {
  auto world = make_world();
  slow_rotation(*world);
  const auto petal = spawn(*world, w::Petal::basic);
  const auto burrow = world->spawn_mob_from_catalog(w::Mob::fire_ant_burrow,
      w::Rarity::common, flower_position(*world) + core::Vec2{65, -50});
  world->profile(burrow)->status.shock_until = 100;
  world->bodies().find(petal)->position = flower_position(*world) + core::Vec2{-1500, 0};
  world->step(.01);
  check(!world->profile(petal)->attraction_target.valid(),
        "a hitbox-less Fire Ant Burrow is excluded from petal attraction candidates");
  world->profile(petal)->attraction_target = burrow;
  world->profile(petal)->attraction_until = world->elapsed() + .2;
  world->step(.01);
  check(!world->profile(petal)->attraction_target.valid() &&
            near(world->profile(petal)->attraction_until, 0),
        "a stale Fire Ant Burrow attraction lock is cancelled immediately");
}
}  // namespace

int main() {
  offensive_ranges_and_third_eye();
  native_rotation_control_and_cog();
  lentil_range_changes_with_stance_and_reach();
  timed_pursuit_and_inertia();
  eligible_target_can_start_a_new_hold_after_expiry();
  invalid_targets_cancel_active_holds();
  fire_burrows_do_not_attract_petals();
  if (failures) return 1;
  std::cout << "Desert physics tests passed\n";
}
