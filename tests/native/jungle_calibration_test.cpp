#include "world/world_instance.hpp"

#include <array>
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
bool near(double first, double second, double tolerance = 1e-6) {
  return std::abs(first - second) <= tolerance;
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
std::unique_ptr<w::WorldInstance> make_world(unsigned players = 1, bool relics = false,
                                           const std::string& map_id = "fixture") {
  std::string map_text = R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[5000,5000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":4900,"y":4900,"width":200,"height":200,"center":[5000,5000],
                    "shape":{"kind":"rectangle","points":[[4900,4900],[5100,4900],[5100,5100],[4900,5100]]}}]
  })";
  map_text.replace(map_text.find("fixture"), 7, map_id);
  auto map = w::GardenMap::load_from_text(map_text);
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(93), std::move(map),
                                                 43, catalog());
  world->enqueue_fixture("empty");
  for (unsigned index = 1; index <= players; ++index) {
    w::Loadout loadout{};
    if (relics && index != 3) loadout[0] = {w::Petal::relic, w::Rarity::common};
    world->enqueue_loadout(core::AccountId(index), loadout);
    world->enqueue_join(core::AccountId(index), core::ConnectionId(index));
  }
  world->step(.03);
  for (const auto& [account, player] : world->players().records()) {
    (void)account;
    world->profile(player.body)->status.invulnerable_until = 0;
  }
  return world;
}
const sim::PlayerRecord& player(const w::WorldInstance& world, unsigned index = 1) {
  return *world.players().find_account(core::AccountId(index));
}
core::EntityId mob(w::WorldInstance& world, w::Mob kind, core::Vec2 point,
                    unsigned owner = 0) {
  const auto id = world.spawn_mob(kind, point, 15, 1000);
  auto* value = world.profile(id);
  value->damage = value->armor = value->evasion = 0;
  value->status.shock_until = 1000;
  if (owner) {
    value->owner = core::AccountId(owner);
    value->owner_life = player(world, owner).life;
  }
  return id;
}
core::EntityId glass(w::WorldInstance& world, core::Vec2 point, double damage) {
  const auto id = world.spawn_entity(w::EntityKind::petal, "Glass", point, 5, 1000,
                                      player(world).account, player(world).life);
  auto* value = world.profile(id);
  value->petal = w::Petal::glass;
  value->orbit = true;
  value->damage = damage;
  return id;
}
void psionic_wild_damage_and_team_boundary() {
  auto world = make_world();
  const std::array linked{
      mob(*world, w::Mob::termite_baby, {1000, 1000}),
      mob(*world, w::Mob::termite_worker, {1200, 1000}),
      mob(*world, w::Mob::termite_overmind, {1400, 1000})};
  const auto fire = mob(*world, w::Mob::fire_ant_soldier, {1600, 1000});
  const auto friendly = mob(*world, w::Mob::termite_soldier, {1800, 1000}, 1);
  const auto distant = mob(*world, w::Mob::termite_soldier, {3101, 1000});
  glass(*world, {1000, 1000}, 90);
  world->step(.03);
  for (const auto id : linked) {
    check(near(world->profile(id)->health, 970),
          "one hit divides equally among nearby wild Baby, Worker and Overmind");
    check(world->view(id)->mob_state == 1,
          "a connected damage recipient retaliates against the original attacker");
  }
  check(near(world->profile(fire)->health, 1000), "Fire Ant has no termite connection");
  check(near(world->profile(friendly)->health, 1000), "wild and friendly termites never connect");
  check(near(world->profile(distant)->health, 1000), "connection has a finite 2000-unit radius");
}
void relic_players_share_with_friendly_termite() {
  auto world = make_world(4, true);
  const std::array positions{core::Vec2{1000, 1000}, core::Vec2{1300, 1000},
                             core::Vec2{1900, 1000}, core::Vec2{3500, 1000}};
  std::array<double, 4> health{};
  for (unsigned index = 1; index <= 4; ++index) {
    const auto body = player(*world, index).body;
    world->bodies().find(body)->position = positions[index - 1];
    world->profile(body)->damage = 0;
    health[index - 1] = world->profile(body)->health;
  }
  const auto summon = mob(*world, w::Mob::termite_soldier, {1500, 1000}, 1);
  const auto wild = mob(*world, w::Mob::termite_soldier, {1700, 1000});
  const auto shot = world->spawn_entity(w::EntityKind::projectile, "shot", positions[0], 3, 100);
  auto* payload = world->profile(shot);
  payload->hostile = true;
  payload->damage = 90;
  payload->lifetime = 10;
  world->step(.03);
  check(near(health[0] - world->profile(player(*world).body)->health, 30),
        "Relic wearer receives one third of the incoming hit");
  check(near(health[1] - world->profile(player(*world, 2).body)->health, 30),
        "nearby Relic wearer receives a share without recursive splitting");
  check(near(world->profile(summon)->health, 970), "owned Soldier Termite shares player damage");
  check(near(health[2], world->profile(player(*world, 3).body)->health),
        "ordinary nearby player has no Common Relic connection");
  check(near(health[3], world->profile(player(*world, 4).body)->health),
        "far Relic wearer is outside the struck wearer's connection");
  check(near(world->profile(wild)->health, 1000), "player damage never spreads to wild termites");
}
void relic_pvp_squads_and_eternal_aura() {
  for (const auto& map : {"fixture", "rift", "hel"}) {
    const bool pvp = std::string(map) != "fixture";
    const bool hel = std::string(map) == "hel";
    auto world = make_world(3, pvp, map);
    world->set_squad_handler([](core::AccountId account) {
      return account == core::AccountId(3) ? std::vector<core::AccountId>{}
          : std::vector{core::AccountId(1), core::AccountId(2)};
    });
    if (!pvp) {
      w::Loadout loadout{};
      loadout[0] = {w::Petal::relic, w::Rarity::eternal};
      world->enqueue_loadout(core::AccountId(1), loadout);
      world->step(.03);
    }
    const std::array positions{core::Vec2{1000, 1000}, core::Vec2{1300, 1000},
                               core::Vec2{3300, 1000}};
    std::array<double, 3> health{};
    for (unsigned index = 1; index <= 3; ++index) {
      const auto body = player(*world, index).body;
      world->bodies().find(body)->position = positions[index - 1];
      world->profile(body)->damage = 0;
      health[index - 1] = world->profile(body)->health;
    }
    const auto ally = pvp ? mob(*world, w::Mob::termite_soldier, {1500, 1000}, 1)
                          : core::EntityId{};
    const auto enemy = pvp ? mob(*world, w::Mob::termite_soldier, {1800, 1000}, 3)
                           : core::EntityId{};
    const auto shot = world->spawn_entity(w::EntityKind::projectile, "shot", positions[1], 3, 100);
    world->profile(shot)->hostile = true;
    world->profile(shot)->damage = 90;
    world->profile(shot)->lifetime = 10;
    world->step(.03);
    for (unsigned index = 1; index <= 2; ++index) {
      const double portion = hel ? (index == 1 ? 0 : 90) : pvp ? 30 : 45;
      check(near(health[index - 1] - world->profile(player(*world, index).body)->health, portion),
            hel ? "Hel squad members remain enemies and never share Relic damage"
                : pvp ? "Rift squad Relic wearers connect with an allied Soldier Termite"
                      : "Eternal Relic grants its connection to a nearby ordinary flower");
    }
    check(near(health[2], world->profile(player(*world, 3).body)->health),
          "a flower outside the aura does not acquire a transitive connection");
    if (pvp) {
      check(near(world->profile(ally)->health, hel ? 1000 : 970),
            "only Rift grants a squad member's termite a share of player damage");
      check(near(world->profile(enemy)->health, 1000), "enemy-owned termites never share PvP damage");
    }
  }
}
void ant_detection_boundaries() {
  struct Sample { w::Mob kind; w::Rarity rarity; double distance; };
  for (const auto& sample : {
      Sample{w::Mob::fire_ant_soldier, w::Rarity::epic, 1750},
      Sample{w::Mob::fire_ant_soldier, w::Rarity::legendary, 2300},
      Sample{w::Mob::fire_ant_soldier, w::Rarity::mythic, 3300},
      Sample{w::Mob::termite_soldier, w::Rarity::legendary, 800},
      Sample{w::Mob::termite_soldier, w::Rarity::mythic, 1150}}) {
    auto world = make_world();
    const auto flower = player(*world).body;
    const core::Vec2 start{1000, 1000};
    const auto ant = world->spawn_mob_from_catalog(sample.kind, sample.rarity, start);
    // Hold the distance for a full LOD cycle, including the 3300-unit case.
    world->profile(ant)->status.slow_factor = 0;
    world->profile(ant)->status.slow_until = 1;
    world->bodies().find(flower)->position = start + core::Vec2{sample.distance + 20, 0};
    for (int i = 0; i < 8; ++i) world->step(.03);
    check(world->view(ant)->mob_state == 0, "an unprovoked ant outside calibrated sight stays idle");
    world->bodies().find(ant)->position = start;
    world->bodies().find(flower)->position = start + core::Vec2{sample.distance - 20, 0};
    for (int i = 0; i < 8; ++i) world->step(.03);
    check(world->view(ant)->mob_state == 1, "an unprovoked ant acquires a flower inside its sight");
  }
}
void egg_provokes_babies_without_connecting_egg() {
  auto world = make_world();
  const auto egg = mob(*world, w::Mob::termite_egg, {1000, 1000});
  const auto baby = mob(*world, w::Mob::termite_baby, {1300, 1000});
  const auto overmind = mob(*world, w::Mob::termite_overmind, {1500, 1000});
  glass(*world, {1000, 1000}, 90);
  world->step(.03);
  check(near(world->profile(egg)->health, 910), "Termite Egg takes the full hit");
  for (const auto id : {baby, overmind}) {
    check(near(world->profile(id)->health, 1000), "Termite Egg does not share its incoming damage");
    check(world->view(id)->mob_state == 1, "one egg hit provokes Baby and Overmind");
  }
}
void worm_emerges_at_wall_endpoints() {
  for (const double radius : {30.0, 85.0, 200.0, 400.0}) {
    for (const core::Vec2 corner : {core::Vec2{25, 25}, core::Vec2{6375, 25},
                                  core::Vec2{25, 6375}, core::Vec2{6375, 6375},
                                  core::Vec2{25, 3000}}) {
      auto world = make_world();
      const auto flower = player(*world).body;
      world->bodies().find(flower)->position = corner;
      const auto inward = core::normalized_or(core::Vec2{3200, 3200} - corner, {1, 0}, 1e-9);
      const auto worm = world->spawn_mob(w::Mob::worm,
          corner + inward * std::min(900.0, 400 + radius * 3), radius, 1e9);
      world->profile(worm)->damage = 0;
      world->profile(worm)->aggro_radius = 5000;
      bool surfaced{};
      for (unsigned tick = 0; tick < 300 && !surfaced; ++tick) {
        world->step(.03);
        for (const auto& event : world->events())
          surfaced |= event.entity == worm && event.template is<florr::world::event::MobSurface>();
      }
      check(surfaced, "Worm commits its emergence at a wall/corner for radius " +
                         std::to_string(radius));
      check(!world->map().mob_blocked(world->bodies().find(worm)->position, radius),
            "corner emergence retains the Worm's wall clearance");
    }
  }
}
void digger_is_ally_and_keeps_death_rewards() {
  auto world = make_world();
  const auto friendly = mob(*world, w::Mob::digger, {1000, 1000});
  const auto target = mob(*world, w::Mob::fire_ant_soldier, {1200, 1000});
  world->profile(friendly)->status.shock_until = 0;
  world->profile(friendly)->damage = 20;
  glass(*world, {1000, 1000}, 90);
  const auto before = world->bodies().find(friendly)->position;
  world->step(.03);
  check(near(world->profile(friendly)->health, 1000 - 1000 * .03 / 180),
        "friendly Digger ignores player petals and loses only its timed health");
  check(world->bodies().find(friendly)->position.x > before.x,
        "Digger pursues wild mobs as an ally");
  check(w::is_friendly_body(*world->profile(friendly)) &&
            !w::is_hostile_mob_body(*world->profile(friendly)),
        "target selection treats ownerless Digger as a friendly unit");
  world->erase_entity(target);
  std::vector<w::MobDefeat> rewards;
  world->set_mob_defeat_handler([&](const w::MobDefeat& defeat) {
    rewards.push_back(defeat);
    return true;
  });
  world->set_base_drop_multiplier_handler([] { return 100u; });
  world->credit_diggers({{player(*world).account, 100}});
  world->profile(friendly)->health = .01;
  world->step(.03);
  check(!world->profile(friendly), "Digger's natural health drain settles its death");
  check(!rewards.empty(), "credited Digger death uses the ordinary mob reward pipeline");
  check(!world->drops().empty(), "Digger death rolls its catalog drops");
  for (const auto& drop : world->drops())
    check(drop.kind == w::Petal::cutter || drop.kind == w::Petal::uranium,
          "Digger death retains Cutter/Uranium loot");
}
core::EntityId summon(w::WorldInstance& world, w::Mob kind, core::Vec2 position) {
  const auto id = world.spawn_mob_from_catalog(kind, w::Rarity::common, position);
  auto* value = world.profile(id);
  value->owner = player(world).account;
  value->owner_life = player(world).life;
  value->health = value->max_health = 1e6;
  value->damage = 0;
  return id;
}
void summon_wander_follow_and_priorities() {
  for (const auto kind : {w::Mob::ant_soldier, w::Mob::termite_soldier, w::Mob::beetle}) {
    auto world = make_world();
    const auto center = world->bodies().find(player(*world).body)->position;
    const auto pet = summon(*world, kind, center + core::Vec2{100, 0});
    double travel{};
    for (unsigned tick = 0; tick < 40; ++tick) {
      const auto before = world->bodies().find(pet)->position;
      world->step(.03);
      travel += (world->bodies().find(pet)->position - before).length();
    }
    check(travel > 10, "an idle Egg summon wanders inside the owner-follow threshold");
    world->bodies().find(pet)->position = center - core::Vec2{800, 0};
    const double before = (world->bodies().find(pet)->position - center).length();
    for (unsigned tick = 0; tick < 100; ++tick) world->step(.03);
    check((world->bodies().find(pet)->position - center).length() < before - 300,
          "an Egg summon returns toward a distant owner");
  }
  auto world = make_world();
  const auto center = world->bodies().find(player(*world).body)->position;
  const auto pet = summon(*world, w::Mob::ant_soldier, center + core::Vec2{-100, 0});
  const auto passive = mob(*world, w::Mob::ant_baby, center + core::Vec2{-200, 0});
  const auto hostile = mob(*world, w::Mob::fire_ant_soldier, center + core::Vec2{200, 0});
  const auto before = world->bodies().find(pet)->position;
  world->step(.03);
  check(world->bodies().find(pet)->position.x > before.x && world->view(pet)->mob_state == 1,
        "an Egg summon pursues an aggressive enemy before a closer passive mob");
  world->erase_entity(hostile);
  world->erase_entity(passive);
  world->erase_entity(pet);
}

void sandstorm_owner_input_and_wander() {
  auto stationary = make_world();
  auto moving = make_world();
  const auto center = stationary->bodies().find(player(*stationary).body)->position;
  const auto first = summon(*stationary, w::Mob::sandstorm, center);
  const auto second = summon(*moving, w::Mob::sandstorm, center);
  mob(*stationary, w::Mob::fire_ant_soldier, center + core::Vec2{450, 0});
  mob(*moving, w::Mob::fire_ant_soldier, center - core::Vec2{450, 0});
  double travel{};
  unsigned turns{};
  for (unsigned tick = 0; tick < 120; ++tick) {
    const auto before = *stationary->view(first);
    stationary->step(.03);
    moving->step(.03);
    const auto after = *stationary->view(first);
    travel += (after.position - before.position).length();
    if (tick && after.facing.dot(before.facing) < .98) ++turns;
    check(after.mob_state == 0 && after.position == moving->view(second)->position,
          "opposite nearby enemies leave the seeded Stick trajectory identical and passive");
  }
  check(travel > 550 && turns >= 2 && turns <= 7,
        "a stationary owner leaves the Sandstorm wandering with periodic heading changes");

  moving->enqueue_input(core::ConnectionId(1), player(*moving).life,
                        {1, sim::input_baseline_bit, 0, 100});
  for (unsigned tick = 0; tick < 20; ++tick) {
    stationary->step(.03);
    moving->step(.03);
  }
  const auto drift = moving->view(second)->position - stationary->view(first)->position;
  check(drift.x > 220 && drift.x < 245 && near(drift.y, 0) &&
            moving->view(second)->facing == stationary->view(first)->facing,
        "the owner's command adds motion along its axis while preserving independent wander");
  moving->enqueue_input(core::ConnectionId(1), player(*moving).life,
                        {2, sim::input_baseline_bit, 0, 0});
  for (unsigned tick = 0; tick < 40; ++tick) {
    stationary->step(.03);
    moving->step(.03);
  }
  const auto coast = moving->view(second)->position - stationary->view(first)->position;
  check(near(coast.x, 468.75 * .6, .02) && near(coast.y, 0),
        "stopping lets the added movement decay without dragging either summon back to center");
}
}  // namespace

int main() {
  psionic_wild_damage_and_team_boundary();
  relic_players_share_with_friendly_termite();
  relic_pvp_squads_and_eternal_aura();
  ant_detection_boundaries();
  egg_provokes_babies_without_connecting_egg();
  worm_emerges_at_wall_endpoints();
  digger_is_ally_and_keeps_death_rewards();
  summon_wander_follow_and_priorities();
  sandstorm_owner_input_and_wander();
  return failures ? 1 : 0;
}
