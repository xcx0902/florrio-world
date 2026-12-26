#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <string>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {

void require(bool condition, const std::string& message) {
  if (!condition) throw std::runtime_error(message);
}

bool near(double actual, double expected, double tolerance = 1e-6) {
  return std::abs(actual - expected) <= tolerance;
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}

const sim::PlayerRecord& player(const w::WorldInstance& world, unsigned account = 1) {
  return *world.players().find_account(core::AccountId(account));
}

void position(w::WorldInstance& world, core::EntityId entity, core::Vec2 point) {
  world.bodies().find(entity)->position = point;
  world.profile(entity)->previous_position = point;
  world.profile(entity)->knockback = {};
}

std::unique_ptr<w::WorldInstance> make_world(w::Loadout loadout = {},
                                           const std::string& map_id = "fixture") {
  auto map = w::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + map_id + R"(",
      "source":{"sha256":"desert-deploy-test"},
      "grid":{"width":100,"height":100,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                      "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]})");
  auto world = std::make_unique<w::WorldInstance>(
      core::WorldInstanceId(114), std::move(map), 23, catalog());
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->enqueue_level(core::AccountId(1), 55);
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  world->profile(player(*world).body)->status.invulnerable_until = 0;
  return world;
}

void steps(w::WorldInstance& world, unsigned count) {
  while (count--) world.step(.05);
}

void action(w::WorldInstance& world, unsigned sequence, std::uint8_t flags) {
  world.enqueue_input(core::ConnectionId(1), player(world).life,
                      {sequence, static_cast<std::uint8_t>(sim::input_baseline_bit | flags),
                       0.0, 0, 255, 1});
}

core::EntityId find_petal(const w::WorldInstance& world, w::Petal kind) {
  for (const auto& body : world.bodies().snapshot()) {
    const auto* value = world.profile(body.id);
    if (value && value->kind == w::EntityKind::petal && value->petal == kind) return body.id;
  }
  return {};
}

void wax_ground_and_pushing() {
  auto world = make_world();
  const auto flower = player(*world).body;
  const auto center = world->bodies().find(flower)->position;
  const auto wax = world->spawn_petal_from_catalog(
      player(*world).life, w::Petal::wax, w::Rarity::legendary, center, 65, 0);
  require(!world->profile(wax)->orbit &&
              (world->bodies().find(wax)->position - center).length() == 0 &&
              near(world->profile(wax)->radius, 150) &&
              near(world->profile(wax)->health, 81000),
          "Wax instantly materializes under its flower with the wiki's tier stats");
  require(!world->petal_states().front().entity.valid(),
          "ground Wax has no orbit body");
  world->step(.05);
  require((world->bodies().find(wax)->position - center).length() > 0,
          "the owner can separate and push its own ground Wax");

  position(*world, wax, center);
  position(*world, flower, center + core::Vec2{-160, 0});
  world->step(.05);
  require(world->bodies().find(wax)->position.x > center.x,
          "an overlapping flower pushes Wax away instead of crossing it");

  position(*world, flower, center + core::Vec2{-600, 0});
  position(*world, wax, center);
  const auto ant = world->spawn_mob(w::Mob::ant_worker, center, 10, 10000);
  world->profile(ant)->damage = 7;
  const double before = world->profile(wax)->health;
  world->step(.05);
  require(near(world->profile(wax)->health, before - 7) &&
              near(world->profile(ant)->health, 10000) &&
              (world->bodies().find(wax)->position - center).length() > 0,
          "mobs push and damage Wax once per tick, while Wax deals no outgoing contact damage");

  for (const auto rarity : {w::Rarity::rare, w::Rarity::super}) {
    for (const unsigned account : {1u, 2u}) {
      auto pushing = make_world();
      if (account == 2) {
        pushing->enqueue_loadout(core::AccountId(2), {});
        pushing->enqueue_join(core::AccountId(2), core::ConnectionId(2));
        pushing->step(.05);
        position(*pushing, player(*pushing).body, center + core::Vec2{-1000, 0});
      }
      const auto block = pushing->spawn_petal_from_catalog(player(*pushing).life, w::Petal::wax,
                                                           rarity, center, 65, 0);
      const auto pusher = player(*pushing, account).body;
      const double reach = pushing->profile(block)->radius + pushing->profile(pusher)->radius;
      const auto start = center + core::Vec2{-reach, 0};
      position(*pushing, pusher, start);
      pushing->enqueue_input(core::ConnectionId(account), player(*pushing, account).life,
                             {1, sim::input_baseline_bit, 0, 100});
      steps(*pushing, 20);
      require(pushing->bodies().find(block)->position.x > center.x + 100 &&
                  pushing->bodies().find(pusher)->position.x > start.x + 100,
              "owners and other flowers can keep pushing large Wax blocks while walking");
      const double wall = pushing->map().bounds().max_x -
                          w::GardenMap::mob_wall_radius(pushing->profile(block)->radius);
      position(*pushing, block, {wall, center.y});
      position(*pushing, pusher, {wall - reach, center.y});
      steps(*pushing, 20);
      require(near(pushing->bodies().find(block)->position.x, wall) &&
                  pushing->bodies().find(pusher)->position.x <= wall - reach + 1e-6,
              "pushing Wax against a wall keeps the block constrained and separates the flower");
    }
  }
}

void wax_slot_and_reload() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::wax, w::Rarity::common};
  auto world = make_world(loadout);
  const auto wax = find_petal(*world, w::Petal::wax);
  require(wax.valid(), "equipping Wax creates its ground body immediately");
  world->profile(wax)->health = world->profile(wax)->max_health * .75;
  const auto status = world->petal_slot_status(player(*world).life)[0];
  require(status.petals[0] == wax && near(status.health_fraction, .75) &&
              near(status.recharge_progress, 1),
          "the native slot links to placed Wax and displays its live durability");
  steps(*world, 20);
  require(find_petal(*world, w::Petal::wax) == wax &&
              near(world->petal_states().front().reload_remaining, 0),
          "a living Wax occupies its slot without beginning a second reload");
  world->profile(wax)->health = 0;
  world->step(.05);
  require(!world->profile(wax) && !find_petal(*world, w::Petal::wax).valid() &&
              world->petal_states().front().reload_remaining > 29.9,
          "destroying placed Wax begins the complete thirty-second reload");
  steps(*world, 599);
  require(!find_petal(*world, w::Petal::wax).valid(),
          "Wax cannot regenerate early during its durability reload");
  steps(*world, 2);
  require(find_petal(*world, w::Petal::wax).valid(),
          "Wax is placed again after the complete reload");
  const auto replacement = find_petal(*world, w::Petal::wax);
  world->enqueue_loadout(core::AccountId(1), {});
  world->step(.05);
  require(!world->profile(replacement),
          "unequipping Wax removes its slot-bound ground body");

  world = make_world(loadout);
  const auto disabled = find_petal(*world, w::Petal::wax);
  world->profile(player(*world).body)->status.burrow_until = world->elapsed() + 1;
  world->step(.05);
  require(!world->profile(disabled) &&
              !world->petal_slot_status(player(*world).life)[0].petals[0].valid(),
          "suppressing Wax clears the ground body and its native slot link");
}

void wax_never_reserves_orbit_positions() {
  constexpr double tau = 2 * std::numbers::pi;
  w::Loadout loadout{};
  loadout[0] = {w::Petal::wax, w::Rarity::common};
  loadout[1] = {w::Petal::basic, w::Rarity::common};
  loadout[2] = {w::Petal::rock, w::Rarity::common};
  auto world = make_world(loadout);
  const auto gap = [&] {
    const auto states = world->petal_states();
    const auto basic = std::ranges::find_if(states, [](const auto& state) {
      return state.kind == w::Petal::basic;
    });
    const auto rock = std::ranges::find_if(states, [](const auto& state) {
      return state.kind == w::Petal::rock;
    });
    return std::abs(std::remainder(basic->phase - rock->phase, tau));
  };
  require(near(gap(), std::numbers::pi),
          "living ground Wax leaves the two orbiting petals evenly opposed");
  world->profile(find_petal(*world, w::Petal::wax))->health = 0;
  world->step(.05);
  require(near(gap(), std::numbers::pi),
          "destroyed Wax reserves no orbit position during recharge");
  steps(*world, 600);
  require(find_petal(*world, w::Petal::wax).valid() && near(gap(), std::numbers::pi),
          "Wax respawning on the ground preserves the orbit spacing");
  loadout[0] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  loadout[0] = {w::Petal::wax, w::Rarity::common};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  require(!find_petal(*world, w::Petal::wax).valid() && near(gap(), std::numbers::pi),
          "newly equipped Wax reserves no orbit position during swap recharge");
  world->profile(player(*world).body)->status.burrow_until = world->elapsed() + 1;
  world->step(.05);
  require(near(gap(), std::numbers::pi),
          "suppressed Wax reserves no orbit position");
}

void wax_blocks_projectiles() {
  for (const unsigned native_type : {0u, 2u}) {
    auto world = make_world();
    const auto center = world->bodies().find(player(*world).body)->position + core::Vec2{500, 0};
    const auto wax = world->spawn_petal_from_catalog(
        player(*world).life, w::Petal::wax, w::Rarity::common, center, 65, 0);
    const double radius = world->profile(wax)->radius;
    const auto guarded = world->spawn_mob(
        w::Mob::rock, center + core::Vec2{radius + 10, 0}, 10, 1000);
    world->profile(guarded)->owner = core::AccountId(1);
    world->profile(guarded)->owner_life = player(*world).life;
    world->profile(guarded)->damage = 0;
    world->profile(guarded)->status.shock_until = 1000;
    position(*world, guarded, center + core::Vec2{radius + 10, 0});
    const auto shot = world->spawn_entity(
        w::EntityKind::projectile, "Wax interception", center + core::Vec2{radius, 0}, 4, 100);
    auto* value = world->profile(shot);
    value->hostile = true;
    value->native_projectile_type = native_type;
    value->damage = 17;
    value->lifetime = 10;
    const double before = world->profile(wax)->health;
    world->step(.05);
    require(!world->profile(shot) &&
                near(before - world->profile(wax)->health, 17),
            "Wax absorbs a hostile projectile once without requiring outgoing damage");
    require(near(world->profile(guarded)->health, 1000),
            "a projectile absorbed by Wax cannot hit a later contact body in the same tick");
  }
}

void uranium_coasts_and_detaches() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::uranium, w::Rarity::common};
  auto world = make_world(loadout);
  const auto uranium = world->petal_states().front().entity;
  action(*world, 1, sim::input_attack_bit);
  world->step(.05);
  require(world->profile(uranium) && !world->profile(uranium)->orbit &&
              near(world->profile(uranium)->effect_radius, 750),
          "reloaded Uranium throws immediately as the same native entity with the fitted aura range");
  action(*world, 2, 0);
  const auto dropped = world->bodies().find(uranium)->position;
  const auto velocity = world->profile(uranium)->knockback;
  require(velocity.length() > 1,
          "dropping Uranium retains the orbit's instantaneous velocity");
  const double retention = std::pow(.992, 50);
  world->step(.05);
  const auto expected = dropped + velocity * (.125 * (1 - retention));
  require((world->bodies().find(uranium)->position - expected).length() < 1e-6 &&
              (world->profile(uranium)->knockback - velocity * retention).length() < 1e-6,
          "ground Uranium coasts with the recorded .992/ms decay");
  steps(*world, 51);
  require(world->profile(uranium) && world->petal_states().front().entity.valid() &&
              world->petal_states().front().entity != uranium,
          "a deployed Uranium frees the equipped slot to create another copy");
  world->enqueue_loadout(core::AccountId(1), {});
  world->step(.05);
  require(world->profile(uranium),
          "deployed Uranium survives removal from the loadout");
  const auto settled = world->bodies().find(uranium)->position;
  const auto rock = world->spawn_mob(w::Mob::rock, settled + core::Vec2{0, 500}, 10, 10000);
  world->profile(rock)->damage = 0;
  world->step(.05);
  require(world->profile(rock)->health < 10000,
          "unequipped Uranium keeps radiating beyond the old 220-unit range");
  world->enqueue_loadout(core::AccountId(1), loadout);
  steps(*world, 90);
  require(world->profile(uranium) && world->petal_states().front().entity.valid() &&
              world->petal_states().front().entity != uranium,
          "re-equipping Uranium does not bind the slot to an earlier deployed body");
}

void uranium_targets_and_range() {
  for (const std::string map_id : {"fixture", "hel"}) {
    auto world = make_world({}, map_id);
    world->enqueue_loadout(core::AccountId(2), {});
    world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world->step(.05);
    const auto flower = player(*world).body;
    const auto foreign = player(*world, 2).body;
    const auto center = world->bodies().find(flower)->position;
    position(*world, foreign, center + core::Vec2{200, 0});
    world->profile(foreign)->status.invulnerable_until = 0;
    const auto source = world->spawn_entity(
        w::EntityKind::petal, "Ground Uranium", center, 10, 10000,
        core::AccountId(1), player(*world).life);
    auto* radiation = world->profile(source);
    radiation->petal = w::Petal::uranium;
    radiation->rarity = w::Rarity::common;
    radiation->effect_radius = 750;
    radiation->lifetime = world->elapsed() + 30;
    const auto spawn_target = [&](w::Mob kind, core::Vec2 offset) {
      const auto id = world->spawn_mob(kind, center + offset, 10, 10000);
      world->profile(id)->damage = 0;
      return id;
    };
    const auto distant = spawn_target(w::Mob::rock, {500, 0});
    const auto inside = spawn_target(w::Mob::rock, {0, 749});
    const auto boundary = spawn_target(w::Mob::rock, {-750, 0});
    const auto outside = spawn_target(w::Mob::rock, {0, -751});
    const auto underground = spawn_target(w::Mob::worm, {-300, 300});
    const auto digger = spawn_target(w::Mob::digger, {400, 400});
    const auto own_summon = spawn_target(w::Mob::beetle, {300, -200});
    const auto foreign_summon = spawn_target(w::Mob::beetle, {-300, -200});
    const auto foreign_hel = spawn_target(w::Mob::beetle_hel, {-200, -350});
    for (const auto summon : {own_summon, foreign_summon, foreign_hel}) {
      const unsigned owner = summon == own_summon ? 1 : 2;
      world->profile(summon)->owner = core::AccountId(owner);
      world->profile(summon)->owner_life = player(*world, owner).life;
    }
    const double owner_health = world->profile(flower)->health;
    const double foreign_health = world->profile(foreign)->health;
    world->step(.05);
    const double rate =
        catalog()->petal(w::Petal::uranium).rarities[w::Rarity::common]
            ->attributes.at("poison_per_second");
    require(near(owner_health - world->profile(flower)->health, rate * .05) &&
                near(10000 - world->profile(distant)->health, rate * .05 / 3) &&
                world->profile(inside)->health < 10000 &&
                near(world->profile(boundary)->health, 10000) &&
                near(world->profile(outside)->health, 10000),
            map_id + ": radiation uses center-distance falloff and its strict 750-unit boundary");
    require(world->profile(underground)->health < 10000 &&
                world->profile(digger)->health < 10000,
            map_id + ": Uranium reaches all wild mobs, including underground Worms and Diggers");
    require(near(world->profile(foreign)->health, foreign_health) &&
                near(world->profile(own_summon)->health, 10000) &&
                near(world->profile(foreign_summon)->health, 10000) &&
                near(world->profile(foreign_hel)->health, 10000),
            map_id + ": Uranium never damages other flowers or any owned summons, including Hel");
  }
}

}  // namespace

int main() {
  try {
    wax_ground_and_pushing();
    wax_slot_and_reload();
    wax_never_reserves_orbit_positions();
    wax_blocks_projectiles();
    uranium_coasts_and_detaches();
    uranium_targets_and_range();
    std::cout << "Desert Wax/Uranium deployment tests passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
