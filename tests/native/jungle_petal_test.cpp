#include "core/json.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"
#include "world/petal_summon_stats.hpp"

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
int failures = 0;
void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << message << '\n';
  }
}
bool near(double a, double b, double tolerance = 1e-6) {
  return std::abs(a - b) < tolerance;
}
core::Vec2 vector(const core::JsonValue& value) {
  return {value.at(0).as_number(), value.at(1).as_number()};
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
std::unique_ptr<w::WorldInstance> make_world(w::Loadout loadout = {}) {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(92), std::move(map),
                                                              7, catalog());
  result->enqueue_loadout(core::AccountId(1), loadout);
  result->enqueue_level(core::AccountId(1), 55);
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->enqueue_fixture("empty");
  result->step(.05);
  return result;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
void steps(w::WorldInstance& world, unsigned count, double dt = .05) {
  while (count--) world.step(dt);
}
void action(w::WorldInstance& world, std::uint32_t sequence, std::uint8_t flags) {
  world.enqueue_input(core::ConnectionId(1), player(world).life,
      {sequence, static_cast<std::uint8_t>(sim::input_baseline_bit | flags), 0.0, 0, 255, 1});
}
core::EntityId spawn(w::WorldInstance& world, w::Petal kind,
                     w::Rarity rarity = w::Rarity::common, double radius = 65) {
  const auto position = world.bodies().find(player(world).body)->position;
  return world.spawn_petal_from_catalog(player(world).life, kind, rarity,
                                        position + core::Vec2{radius, 0}, radius, 0);
}
double attribute(w::Petal kind, w::Rarity rarity, const char* key) {
  return catalog()->petal(kind).rarities[rarity]->attributes.at(key);
}
std::vector<core::EntityId> owned_summons(const w::WorldInstance& world) {
  std::vector<core::EntityId> result;
  for (const auto& body : world.bodies().snapshot()) {
    const auto* value = world.profile(body.id);
    if (value && value->kind == w::EntityKind::mob && value->owner == core::AccountId(1))
      result.push_back(body.id);
  }
  return result;
}

void relic_health_and_termite_hatch() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::cactus, w::Rarity::epic};
  auto control = make_world(loadout);
  const auto base_health = control->profile(player(*control).body)->max_health;
  loadout[1] = {w::Petal::relic, w::Rarity::rare};
  auto with_relic = make_world(loadout);
  check(near(with_relic->profile(player(*with_relic).body)->max_health,
             base_health * (1 + attribute(w::Petal::relic, w::Rarity::rare,
                                          "flower_health_perc"))),
        "Relic multiplies level and Cactus health instead of adding a fixed health amount");

  for (const bool relic : {false, true}) {
    w::Loadout eggs{};
    eggs[0] = {w::Petal::ant_egg, w::Rarity::rare};
    if (relic) eggs[1] = {w::Petal::relic, w::Rarity::rare};
    auto world = make_world(eggs);
    world->enqueue_talents(core::AccountId(1), {27, 32});
    world->enqueue_fixture("empty");
    world->step(.05);
    for (const auto& egg : world->petal_states()) {
      if (egg.kind == w::Petal::ant_egg) world->profile(egg.entity)->health = 0;
    }
    world->step(.05);
    const auto active = owned_summons(*world);
    check(active.size() == 4, "each of Ant Egg's four shells hatches an owned minion");
    const auto summoner = world->talent_stats(core::AccountId(1)).summoner;
    for (const auto id : active) {
      const auto* value = world->profile(id);
      check(value->mob == (relic ? w::Mob::termite_soldier : w::Mob::ant_soldier),
            "an enabled Relic changes the Ant Egg hatchling into Soldier Termite");
      check(near(value->health, attribute(w::Petal::ant_egg, w::Rarity::rare,
                                         "mob_health") * w::summoned_petal_stat_multiplier * summoner) &&
                near(value->damage, attribute(w::Petal::ant_egg, w::Rarity::rare,
                                               "mob_damage") * w::summoned_petal_stat_multiplier),
            "Ant Egg hatchlings gain Summoner health while retaining exported damage");
      check(static_cast<float>(value->radius) == 22.894285202026367,
            "Soldier Termite uses the allied Ant Egg radius rather than wild sizing");
      world->profile(id)->health = 0;
    }
    world->step(.05);
    check(world->drops().empty(), "owned Ant Egg offspring grant no wild loot on death");
  }
}

void recorded_pearl_leash() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/jungle-pearl-leash.json");
  for (const auto* test : {&fixture, &fixture.at("farLeash")}) {
    const auto& samples = test->at("samples").items();
    auto world = make_world();
    const auto* radius = test->find("followOrbitRadius");
    if (radius) {
      auto rules = world->combat_rules();
      rules.neutral_radius = radius->as_number();
      world->set_combat_rules(rules);
    }
    const auto flower = player(*world).body;
    const auto position = world->bodies().find(flower)->position;
    const auto* phase = test->find("initialPhase");
    const auto pearl = world->spawn_petal_from_catalog(player(*world).life,
        w::Petal::pearl, w::Rarity::mythic, position, 65,
        phase ? phase->as_number() - .6 * 2.5 : 0);
    steps(*world, 12);
    const auto translation = core::Vec2{3000, 3000} - vector(samples.front().at("ownerPosition"));
    world->bodies().find(pearl)->position = vector(samples.front().at("position")) + translation;
    world->profile(pearl)->orbit_velocity = vector(test->at("initialVelocity"));
    action(*world, 1, 1);
    for (std::size_t index = 1; index < samples.size(); ++index) {
      const auto& before = samples[index - 1];
      const auto& after = samples[index];
      world->bodies().find(flower)->position = vector(before.at("ownerPosition")) + translation;
      world->step(after.at("clockSeconds").as_number() - before.at("clockSeconds").as_number());
      const auto actual = world->bodies().find(pearl)->position;
      const auto error = (actual - vector(after.at("position")) - translation).length();
      check(error < .04, "Jungle-2 Pearl native-clock tick " +
          std::to_string(after.at("tick").as_integer()) + " error=" + std::to_string(error));
    }
    check(world->profile(pearl)->kind == w::EntityKind::petal &&
              world->petal_states().front().entity == pearl,
          "dropping Pearl keeps its original native petal type and equipped handle");
  }
}

void pearl_return_and_follow() {
  auto world = make_world();
  const auto pearl = spawn(*world, w::Petal::pearl);
  const auto flower = player(*world).body;
  steps(*world, 12);
  action(*world, 1, 1);
  steps(*world, 100);
  check(world->profile(pearl) && world->profile(pearl)->kind == w::EntityKind::petal &&
            world->petal_states().front().entity == pearl &&
            near(world->petal_states().front().reload_remaining, 0),
        "a held Pearl remains deployed for more than a projectile lifetime without reloading");
  const auto flower_position = world->bodies().find(flower)->position;
  world->bodies().find(pearl)->position = flower_position + core::Vec2{1400, 0};
  world->profile(pearl)->orbit_velocity = {};
  steps(*world, 10);
  check((world->bodies().find(pearl)->position - flower_position).length() < 1200,
        "a deployed Pearl beyond its far leash moves back toward its owner");
  action(*world, 2, 0);
  steps(*world, 100);
  check(world->profile(pearl) &&
            (world->bodies().find(pearl)->position - flower_position).length() < 80 &&
            world->petal_states().front().entity == pearl,
        "releasing attack pulls the same Pearl back into its normal orbit");
}

core::EntityId dummy(w::WorldInstance& world, core::Vec2 position) {
  const auto target = world.spawn_mob(w::Mob::rock, position, 80, 1e9);
  auto* value = world.profile(target);
  value->status.shock_until = 1000;
  value->damage = 1e6;
  value->armor = 0;
  return target;
}

void glass_phases_and_keeps_target_clock() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.orbit_speed = .001;
  rules.neutral_radius = 200;
  world->set_combat_rules(rules);
  const auto center = world->bodies().find(player(*world).body)->position + core::Vec2{200, 0};
  const auto glass = world->spawn_entity(w::EntityKind::petal, "Glass", center, 10, 1000,
                                         player(*world).account, player(*world).life);
  world->profile(glass)->petal = w::Petal::glass;
  world->profile(glass)->orbit = true;
  world->profile(glass)->damage =
      catalog()->petal(w::Petal::glass).rarities[w::Rarity::common]->damage.value_or(0);
  const auto first = dummy(*world, center);
  const auto glass_health = world->profile(glass)->health;
  const auto damage = world->profile(glass)->damage;
  world->step(.05);
  const auto first_hit = world->elapsed();
  check(near(1e9 - world->profile(first)->health, damage, 1e-5),
        "Glass deals one attack on first contact, without the normal ten-hit exchange");
  check((world->bodies().find(glass)->position - center).length() < 10 &&
            near(world->profile(glass)->health, glass_health),
        "Glass passes through the monster body without physical projection or retaliation");
  steps(*world, 5);
  world->bodies().find(first)->position = center + core::Vec2{1000, 0};
  steps(*world, 3);
  world->bodies().find(first)->position = center;
  world->step(.05);
  check(near(1e9 - world->profile(first)->health, damage, 1e-5),
        "leaving and re-entering a monster does not reset Glass's one-second target clock");
  const auto second = dummy(*world, center);
  world->step(.05);
  check(near(1e9 - world->profile(second)->health, damage, 1e-5) &&
            near(1e9 - world->profile(first)->health, damage, 1e-5),
        "Glass maintains an independent attack clock for each penetrated monster");
  world->step(first_hit + 1.001 - world->elapsed());
  check(near(1e9 - world->profile(first)->health, damage * 2, 1e-5) &&
            near(world->profile(glass)->health, glass_health),
        "Glass attacks again after one second and remains invincible inside monsters");
}
void orbital_glass_crosses_a_mob() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.neutral_radius = 200;
  world->set_combat_rules(rules);
  const auto glass = spawn(*world, w::Petal::glass, w::Rarity::common, 200);
  const auto origin = world->bodies().find(glass)->position;
  const auto target = dummy(*world, origin);
  const double health = world->profile(glass)->health;
  world->step(.03);
  check(1e9 - world->profile(target)->health > 0 &&
            (world->bodies().find(glass)->position -
             world->bodies().find(target)->position).length() < world->profile(target)->radius &&
            near(world->profile(glass)->health, health),
        "a real catalog Glass stays on its orbit through a monster without contact projection");
}

void recorded_glass_attraction_motion() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/glass-attraction-motion.json");
  for (const auto& test : fixture.at("cases").items()) {
    auto world = make_world();
    auto rules = world->combat_rules();
    rules.attack_radius = 280;
    rules.orbit_speed = test.at("angularSpeed").as_number();
    world->set_combat_rules(rules);
    const auto& samples = test.at("samples").items();
    const auto translation = core::Vec2{3000, 3000} - vector(samples.front().at("ownerPoint"));
    const auto flower = player(*world).body;
    const auto glass = world->spawn_petal_from_catalog(player(*world).life,
        w::Petal::glass, w::Rarity::common, vector(samples.front().at("position")) + translation,
        test.at("orbitRadius").as_number(), test.at("initialPhase").as_number());
    world->profile(glass)->orbit_velocity = vector(test.at("initialVelocity"));
    for (int count = 0; count < test.at("lentilCount").as_integer(); ++count) {
      const auto lentil = spawn(*world, w::Petal::lentil, w::Rarity::mythic);
      world->profile(lentil)->damage = 0;
    }
    const auto target = world->spawn_mob(w::Mob::rock,
        vector(test.at("targetPosition")) + translation, test.at("targetRadius").as_number(), 1e9);
    world->profile(target)->map_object = w::MapObjectKind::target_dummy;
    world->profile(target)->damage = world->profile(target)->armor = 0;
    world->profile(target)->status.shock_until = 1000;
    const auto health = world->profile(glass)->health;
    action(*world, 1, samples.front().at("actions").as_integer());
    for (std::size_t index = 1; index < samples.size(); ++index) {
      const auto& before = samples[index - 1];
      const auto& after = samples[index];
      world->bodies().find(flower)->position = vector(before.at("ownerPoint")) + translation;
      world->step((after.at("serverTimeMs").as_number() -
                   before.at("serverTimeMs").as_number()) / 1000);
      const double error = (world->bodies().find(glass)->position -
          vector(after.at("position")) - translation).length();
      check(error < .06, test.at("name").as_string() + " raw Glass tick " +
          std::to_string(after.at("tick").as_integer()) + " error=" + std::to_string(error));
      check((world->profile(glass)->attraction_target == target) ==
                (before.at("expectedMode").as_string() == "mob"),
            "recorded Glass hits, returns to orbit during target cooldown, and reacquires when ready");
    }
    check(near(world->profile(glass)->health, health),
          "recorded Glass remains invincible through both attraction and return-to-orbit motion");
  }
}

void glass_cooldown_keeps_other_targets_available() {
  for (const bool lentil : {false, true}) {
    auto world = make_world();
    auto rules = world->combat_rules();
    rules.orbit_speed = .001;
    rules.neutral_radius = 200;
    world->set_combat_rules(rules);
    const auto glass = spawn(*world, w::Petal::glass, w::Rarity::common, 200);
    if (lentil) spawn(*world, w::Petal::lentil, w::Rarity::mythic);
    const auto center = world->bodies().find(glass)->position;
    const auto first = dummy(*world, center);
    world->step(.03);
    check(world->profile(glass)->contact_cooldowns.contains(first),
          "Glass contact starts its real target cooldown");
    const auto second = dummy(*world, center + core::Vec2{0, 100});
    world->step(.03);
    check(world->profile(glass)->attraction_target == second,
          "a cooling Glass target does not suppress attraction toward another eligible mob");
    world->erase_entity(second);
    world->step(.03);
    check(!world->profile(glass)->attraction_target.valid(),
          "Glass clears the held first target while its contact clock is active");
    // The attraction pass runs before contacts prune this expired entry.
    world->profile(glass)->contact_cooldowns[first] = world->elapsed();
    world->step(.03);
    check(world->profile(glass)->attraction_target == first,
          "an expired Glass contact entry allows reacquisition during the same movement pass");
  }
}
}  // namespace

int main() {
  relic_health_and_termite_hatch();
  recorded_pearl_leash();
  pearl_return_and_follow();
  glass_phases_and_keeps_target_clock();
  orbital_glass_crosses_a_mob();
  recorded_glass_attraction_motion();
  glass_cooldown_keeps_other_targets_available();
  if (failures) return 1;
  std::cout << "Jungle petal calibration tests passed\n";
}
