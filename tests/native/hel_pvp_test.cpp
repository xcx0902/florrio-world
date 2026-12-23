#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
void require(bool value, const std::string& message) {
  if (!value) throw std::runtime_error(message);
}
bool near(double first, double second) {
  return std::abs(first - second) < 1e-6;
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
const sim::PlayerRecord& player(const w::WorldInstance& world, unsigned account) {
  return *world.players().find_account(core::AccountId(account));
}
void position(w::WorldInstance& world, core::EntityId id, core::Vec2 point) {
  world.bodies().find(id)->position = point;
  world.profile(id)->previous_position = point;
}
std::unique_ptr<w::WorldInstance> fixture(const std::string& map_id = "hel") {
  auto map = w::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + map_id + R"(",
      "source":{"sha256":"hel-pvp"},"grid":{"width":200,"height":200,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
      "playableRegion":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
      "spawn":[6000,6000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":5900,"y":5900,"width":200,"height":200,"center":[6000,6000],
                      "shape":{"kind":"rectangle","points":[[5900,5900],[6100,5900],[6100,6100],[5900,6100]]}}]})");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(106), std::move(map),
                                                 42, catalog());
  world->set_squad_handler([](core::AccountId) {
    return std::vector{core::AccountId(1), core::AccountId(2)};
  });
  for (unsigned account = 1; account <= 2; ++account) {
    world->enqueue_loadout(core::AccountId(account), {});
    world->enqueue_join(core::AccountId(account), core::ConnectionId(account));
  }
  world->enqueue_fixture("empty");
  world->step(.05);
  for (unsigned account = 1; account <= 2; ++account) {
    const auto id = player(*world, account).body;
    auto* value = world->profile(id);
    value->status.invulnerable_until = 0;
    value->armor = 0;
    position(*world, id, {6000.0 + (account - 1) * 500.0, 6000});
  }
  auto rules = world->combat_rules();
  rules.orbit_speed = .0001;
  world->set_combat_rules(rules);
  return world;
}
double damage(const w::WorldInstance& world, core::EntityId target,
              core::EntityId attacker = {}) {
  double total = 0;
  for (const auto& event : world.events()) {
    const auto* health = event.get<w::event::HealthChange>();
    if (health && event.tick == world.tick() && event.entity == target && health->delta < 0 &&
        (!attacker.valid() || health->hit.source.entity == attacker)) {
      total -= health->delta;
    }
  }
  return total;
}
std::size_t hit_count(const w::WorldInstance& world, core::EntityId target,
                      core::EntityId attacker) {
  return std::count_if(world.events().begin(), world.events().end(), [&](const auto& event) {
    const auto* health = event.template get<w::event::HealthChange>();
    return health && event.tick == world.tick() && event.entity == target && health->delta < 0 &&
           health->hit.source.entity == attacker;
  });
}
core::EntityId shot(w::WorldInstance& world, unsigned account, core::Vec2 point,
                    double amount = 31) {
  const auto id = world.spawn_entity(w::EntityKind::projectile, "PvP shot", point, 4, 100,
                                      core::AccountId(account), player(world, account).life);
  auto* value = world.profile(id);
  value->damage = amount;
  value->lifetime = world.elapsed() + 100;
  return id;
}
core::EntityId petal(w::WorldInstance& world, unsigned account, w::Petal kind,
                     core::Vec2 point, double amount = 10) {
  const auto id = world.spawn_entity(w::EntityKind::petal, "PvP petal", point, 10, 1000,
                                      core::AccountId(account), player(world, account).life);
  auto* value = world.profile(id);
  value->petal = kind;
  value->orbit = true;
  value->damage = amount;
  return id;
}
void body_contacts() {
  for (const auto& map : {"hel", "garden"}) {
    auto world = fixture(map);
    const auto first = player(*world, 1).body, second = player(*world, 2).body;
    position(*world, second, {6025, 6000});
    world->step(.05);
    require(damage(*world, first, second) ==
                (std::string(map) == "hel" ? world->profile(second)->damage : 0) &&
                damage(*world, second, first) ==
                (std::string(map) == "hel" ? world->profile(first)->damage : 0),
            std::string(map) + " body damage: " + std::to_string(damage(*world, first, second)) +
                ", " + std::to_string(damage(*world, second, first)) + " expected " +
                std::to_string(world->profile(second)->damage) + ", " +
                std::to_string(world->profile(first)->damage));
  }
}
void petal_contacts() {
  auto world = fixture();
  const auto first = player(*world, 1).body, second = player(*world, 2).body;
  const auto enemy_hit = petal(*world, 1, w::Petal::basic, {6500, 6000});
  const auto own_petal = petal(*world, 1, w::Petal::basic, {6000, 6000});
  world->step(.05);
  require(near(damage(*world, second, enemy_hit), 2) &&
              near(damage(*world, enemy_hit, second), world->profile(second)->damage * .2) &&
              hit_count(*world, second, enemy_hit) == 1 &&
              hit_count(*world, enemy_hit, second) == 1,
          "an enemy flower and petal exchange one hit at 20 percent damage in both directions");
  require(damage(*world, first, own_petal) == 0 && damage(*world, own_petal, first) == 0,
          "own petals never collide with their flower");
  const double next_damage =
      2 * world->profile(enemy_hit)->health / world->profile(enemy_hit)->max_health;
  // Re-establish contact after the collision has separated the flower and petal.
  position(*world, enemy_hit, world->bodies().find(second)->position);
  world->profile(enemy_hit)->orbit_velocity = {};
  world->step(.05);
  require(near(damage(*world, second, enemy_hit), next_damage) &&
              hit_count(*world, second, enemy_hit) == 1 &&
              hit_count(*world, enemy_hit, second) == 1,
          "flower/petal recontact exchanges once on the next tick using remaining petal health");

  world = fixture();
  const auto left = petal(*world, 1, w::Petal::basic, {6250, 6000}, 10);
  const auto right = petal(*world, 2, w::Petal::basic, {6250, 6000}, 20);
  double left_health = 1000, right_health = 1000;
  for (unsigned round = 0; round < 10; ++round) {
    const double outgoing = 10 * left_health / 1000;
    const double incoming = 20 * right_health / 1000;
    left_health -= incoming;
    right_health -= outgoing;
  }
  world->step(.05);
  require(near(damage(*world, left, right), 1000 - left_health) &&
              near(damage(*world, right, left), 1000 - right_health) &&
              hit_count(*world, left, right) == 10 && hit_count(*world, right, left) == 10,
          "enemy petals retain ten exchanges at their ordinary current-health damage");

  world = fixture();
  const auto attacker = petal(*world, 1, w::Petal::basic, {6250, 6000}, 10);
  const auto wax = petal(*world, 2, w::Petal::wax, {6250, 6000}, 0);
  world->profile(wax)->orbit = false;
  world->step(.05);
  require(near(damage(*world, wax, attacker), 10) && hit_count(*world, wax, attacker) == 1,
          "ground Wax receives one ordinary petal hit in Hel");
}
void petal_collision_impulses() {
  for (const auto& map : {"hel", "garden", "rift"}) {
    for (const unsigned account : {1u, 2u}) {
      for (const double radius : {8.0, 16.0}) {
        for (const double speed : {1.0, -1.0}) {
          auto world = fixture(map);
          const auto target = player(*world, 2).body;
          const auto origin = world->bodies().find(target)->position;
          const double target_radius = world->profile(target)->radius;
          const auto attacker = petal(*world, account, w::Petal::basic,
              origin - core::Vec2{target_radius + radius - 5, 0});
          auto* value = world->profile(attacker);
          value->radius = radius;
          value->orbit_velocity = {speed, 0};
          const bool enemy = std::string(map) == "hel" && account == 1;
          world->step(.03);
          const auto displacement = world->bodies().find(target)->position - origin;
          const auto impulse = world->profile(target)->knockback;
          const double weight = radius * radius /
                                (radius * radius + target_radius * target_radius);
          const double expected = enemy && speed > 0 ? 2 * speed * 1000 * weight + 200 : 0;
          require(near(impulse.x, expected) && near(impulse.y, 0) &&
                      near(displacement.x, enemy ? 5 * weight : 0) &&
                      near(displacement.y, 0),
                  "PvP petals use radius-squared collision response; own and cooperative petals phase");
          require(near(damage(*world, target, attacker), enemy ? 2 : 0) &&
                      hit_count(*world, target, attacker) == (enemy ? 1u : 0u),
                  "petal collision impulses preserve one reduced PvP damage exchange");
          world->erase_entity(attacker);
          const auto before = world->bodies().find(target)->position;
          world->step(.03);
          const double retention = std::pow(.992, 30);
          require(near(world->profile(target)->knockback.x, expected * retention) &&
                      near(world->bodies().find(target)->position.x - before.x,
                           expected * .125 * (1 - retention)),
                  "petal collision knockback continues through the normal damping integrator");
        }
      }
    }
  }
}
void petal_projectiles() {
  auto world = fixture();
  const auto enemy = player(*world, 2).body;
  const auto missile = shot(*world, 1, {6500, 6000}, 30);
  world->profile(missile)->petal = w::Petal::missile;
  world->profile(missile)->poison_on_hit = 50;
  world->profile(missile)->poison_seconds = 1;
  world->step(.05);
  require(near(damage(*world, enemy, missile), 6) &&
              near(damage(*world, missile, enemy), world->profile(enemy)->damage * .2) &&
              hit_count(*world, enemy, missile) == 1 && hit_count(*world, missile, enemy) == 1 &&
              near(world->profile(enemy)->status.poison_dps, 50),
          "flying petals exchange one reduced contact hit with flowers, preserving poison DPS");
  world->erase_entity(missile);
  world->step(.05);
  require(near(damage(*world, enemy, missile), 2.5),
          "poison keeps its ordinary DPS after the projectile is gone");
}
void projectiles_and_lightning() {
  for (const auto& map : {"hel", "garden"}) {
    auto world = fixture(map);
    const auto enemy = player(*world, 2).body;
    const auto enemy_shot = shot(*world, 1, {6500, 6000});
    const auto own_shot = shot(*world, 1, {6000, 6000});
    world->step(.05);
    require(damage(*world, enemy, enemy_shot) == (std::string(map) == "hel" ? 31 : 0),
            "player projectiles hit other flowers only in Hel");
    require(world->profile(own_shot) && damage(*world, player(*world, 1).body, own_shot) == 0,
            "projectiles ignore their owner without being consumed");
  }
  auto world = fixture();
  const auto homing = shot(*world, 1, {6000, 6100});
  world->profile(homing)->homing = true;
  world->profile(homing)->effect_radius = 1000;
  world->profile(homing)->velocity = {0, -100};
  world->step(.05);
  require(world->profile(homing)->velocity.x > 0,
          "homing projectiles acquire enemy players and ignore their nearer owner");

  world = fixture();
  const auto lightning = petal(*world, 1, w::Petal::lightning, {6500, 6000}, 0);
  world->profile(lightning)->chain_damage = 17;
  world->profile(lightning)->chain_bounces = 3;
  world->step(.05);
  require(damage(*world, player(*world, 2).body, lightning) > 0 &&
              damage(*world, player(*world, 1).body, lightning) == 0,
          "native Lightning contacts and chains reach enemy flowers without returning to owner");
}
void web_and_laser() {
  for (const auto& map : {"hel", "garden"}) {
    auto world = fixture(map);
    const auto web = petal(*world, 1, w::Petal::web, {6250, 6000}, 0);
    auto* value = world->profile(web);
    value->orbit = false;
    value->native_web = true;
    value->radius = value->effect_radius = 300;
    value->lifetime = world->elapsed() + 100;
    world->step(.05);
    require(world->profile(player(*world, 1).body)->status.web_slow_factor == 1 &&
                (world->profile(player(*world, 2).body)->status.web_slow_factor < 1) ==
                    (std::string(map) == "hel"),
            "Web slows enemy players in Hel while preserving owner and Garden immunity");

    world = fixture(map);
    const auto laser = world->spawn_petal_from_catalog(player(*world, 1).life, w::Petal::laser,
        w::Rarity::common, {6065, 6000}, 65, 0);
    const auto friendly = petal(*world, 1, w::Petal::basic, {6250, 6000}, 0);
    world->step(.05);
    require((damage(*world, player(*world, 2).body, laser) > 0) == (std::string(map) == "hel") &&
                damage(*world, friendly, laser) == 0,
            "Laser beams use Hel hostility and skip their own player's petals");
  }
}
void summons_and_connections() {
  auto world = fixture();
  const auto summon = world->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common,
                                                     {6400, 6000});
  world->profile(summon)->owner = core::AccountId(1);
  world->profile(summon)->owner_life = player(*world, 1).life;
  world->step(.05);
  require(world->bodies().find(summon)->position.x > 6400,
          "summons pursue another player's body even when both players share a squad");

  world = fixture();
  for (unsigned account = 1; account <= 2; ++account) {
    world->spawn_petal_from_catalog(player(*world, account).life, w::Petal::relic,
        w::Rarity::common, {6000.0 + (account - 1) * 500.0, 6000}, 0, 0);
  }
  const auto projectile = shot(*world, 1, {6500, 6000}, 100);
  world->step(.05);
  require(damage(*world, player(*world, 2).body, projectile) == 100 &&
              damage(*world, player(*world, 1).body, projectile) == 0,
          "Relic cannot share an enemy's damage with its attacker through squad membership");
}
void fang_and_salt() {
  auto world = fixture();
  const auto first = player(*world, 1).body;
  world->profile(first)->health *= .5;
  const auto fang = petal(*world, 1, w::Petal::fang, {6500, 6000}, 5);
  world->step(.05);
  require(std::ranges::any_of(world->events(), [&](const auto& event) {
    const auto* health = event.template get<w::event::HealthChange>();
    return health && event.tick == world->tick() && event.entity == first &&
           health->hit.source.entity == fang && health->hit.cause == w::DamageCause::fang_heal &&
           health->delta > 0;
  }), "Fang heals from damage dealt to an enemy player");

  world = fixture();
  for (unsigned account = 1; account <= 2; ++account) {
    world->spawn_petal_from_catalog(player(*world, account).life, w::Petal::salt,
        w::Rarity::unusual, {6000.0 + (account - 1) * 500.0, 6000}, 65, 0);
  }
  const auto projectile = shot(*world, 1, {6500, 6000}, 40);
  world->step(.05);
  require(damage(*world, player(*world, 2).body, projectile) == 40 &&
              damage(*world, player(*world, 1).body, player(*world, 2).body) == 8,
          "Salt reflects 20 percent of player damage to the owning flower without recursion");
}
}  // namespace

int main() {
  try {
    body_contacts();
    petal_contacts();
    petal_collision_impulses();
    petal_projectiles();
    projectiles_and_lightning();
    web_and_laser();
    summons_and_connections();
    fang_and_salt();
    std::cout << "Hel PvP: passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
