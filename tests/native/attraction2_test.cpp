#include "core/json.hpp"
#include "sim/player_input.hpp"
#include "world/world_instance.hpp"

#include <cmath>
#include <iostream>
#include <memory>
#include <string>

namespace {
namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;
int failures = 0;
void check(bool value, const std::string& message) {
  if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
core::Vec2 vector(const core::JsonValue& row) {
  return {row.at(0).as_number(), row.at(1).as_number()};
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
std::unique_ptr<w::WorldInstance> make_world() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(97), std::move(map), 7, catalog());
  result->enqueue_loadout(core::AccountId(1), {});
  result->enqueue_talents(core::AccountId(1), {65, 66, 67});
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->enqueue_fixture("empty");
  result->step(.05);
  return result;
}

void recorded_motion(const std::string& filename, bool attraction) {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/" + filename);
  for (const auto& test : fixture.at("cases").items()) {
    auto world = make_world();
    const auto& samples = test.at("samples").items();
    const auto offset = core::Vec2{3000, 3000} - vector(samples.front().at("ownerPoint"));
    const auto flower = player(*world).body;
    const double radius = attraction ? samples.front().at("orbitRadius").as_number()
                                     : test.at("orbitRadius").as_number();
    const auto petal = world->spawn_petal_from_catalog(player(*world).life,
        *w::petal_from_client(test.at("petalType").as_integer()),
        *w::rarity_from_client(test.at("rarity").as_integer()), {3000, 3000}, radius,
        test.at("initialPhase").as_number());
    world->bodies().find(petal)->position = vector(samples.front().at("position")) + offset;
    world->profile(petal)->orbit_velocity = vector(test.at("initialVelocity"));
    core::EntityId target;
    if (attraction) {
      // Motion is independent of HP. The separate exchange tests below verify
      // durability; this replay must retain the petal through its last endpoint.
      for (int i = 0; i < 2; ++i) {
        world->spawn_petal_from_catalog(player(*world).life, w::Petal::lentil, w::Rarity::mythic,
                                       {3000, 3000}, 65, 3.0 + i);
      }
      const auto& recorded = test.at("target");
      target = world->spawn_mob(w::Mob::rock, vector(recorded.at("position")) + offset,
                                recorded.at("radius").as_number(), 1e12);
      auto* mob = world->profile(target);
      mob->map_object = w::MapObjectKind::target_dummy;
      mob->damage = mob->armor = 0;
    }
    const auto buttons = radius == 40 ? sim::input_defend_bit : radius == 280 ? sim::input_attack_bit : 0;
    check(world->enqueue_input(core::ConnectionId(1), player(*world).life,
                              {1, static_cast<std::uint8_t>(buttons), 0, 0, 255, 1}),
          "recorded native stance and maximum rotation input accepted");
    double maximum_error = 0;
    for (std::size_t i = 1; i < samples.size(); ++i) {
      const auto& before = samples[i - 1];
      const auto& after = samples[i];
      // Measured flower endpoints are the external driving input. Neither
      // petal position nor velocity is reset during this continuous replay.
      world->bodies().find(flower)->position = vector(before.at("ownerPoint")) + offset;
      world->step((after.at("serverTimeMs").as_number() - before.at("serverTimeMs").as_number()) / 1000);
      const auto* actual = world->bodies().find(petal);
      check(actual != nullptr, test.at("name").as_string() + " remains materialized");
      if (!actual) break;
      const double error = (actual->position - vector(after.at("position")) - offset).length();
      maximum_error = std::max(maximum_error, error);
      check(error < (attraction ? test.at("positionTolerance").as_number() : .004),
            test.at("name").as_string() + " tick " + std::to_string(after.at("tick").as_integer()) +
                " position error=" + std::to_string(error));
      if (attraction) {
        for (const auto& transition : test.at("replay").at("transitions").items()) {
          if (transition.at("tick").as_integer() != after.at("tick").as_integer()) continue;
          check(world->profile(petal)->attraction_target.valid() == transition.at("attracted").as_bool(),
                test.at("name").as_string() + " recorded acquisition/release boundary");
        }
      }
    }
    std::cout << test.at("name").as_string() << " max position error " << maximum_error << '\n';
  }
}

void sequential_contacts() {
  auto world = make_world();
  const auto point = core::Vec2{3500, 3000};
  const auto corn = world->spawn_entity(w::EntityKind::petal, "Corn", point, 17, 145800,
                                       player(*world).account, player(*world).life);
  auto* petal = world->profile(corn);
  petal->petal = w::Petal::corn;
  petal->rarity = w::Rarity::ultra;
  petal->orbit = true;
  petal->damage = 5832;
  const auto dummy = world->spawn_mob(w::Mob::rock, point, 75, 1e10);
  auto* mob = world->profile(dummy);
  mob->map_object = w::MapObjectKind::target_dummy;
  mob->damage = 810;
  mob->armor = 65;
  double expected_damage = 0;
  for (int hit = 0; hit < 10; ++hit) expected_damage += 5832 * (145800 - hit * 810.) / 145800 - 65;
  world->step(.04);
  check(std::abs(world->profile(corn)->health - (145800 - 8100)) < 1e-8,
        "recorded Corn/Dummy contact loses ten successive hits in one simulation tick");
  check(std::abs(world->profile(dummy)->health - (1e10 - expected_damage)) < 1e-4,
        "each outgoing hit reads new petal health and applies the target armor separately");
  int hits = 0, retaliation = 0;
  for (const auto& event : world->events()) {
    const auto* health = event.get<w::event::HealthChange>();
    if (!health) continue;
    hits += event.entity == dummy && health->hit.source.entity == corn;
    retaliation += event.entity == corn && health->hit.source.entity == dummy;
  }
  check(hits == 10 && retaliation == 10, "native feedback retains individual exchanges");

  // Only two further exchanges can start with this petal alive. The remaining
  // queued rounds must not deal damage after it breaks.
  world->profile(corn)->health = 1000;
  const double before = world->profile(dummy)->max_health;  // Dummy heals at the next tick.
  world->profile(dummy)->armor = 0;
  world->bodies().find(corn)->position = point;
  world->step(.04);
  check(!world->profile(corn), "low remaining durability breaks on the second retaliation");
  const double final_damage = 5832.0 * (1000 + 190) / 145800;
  check(std::abs(world->profile(dummy)->health - (before - final_damage)) < 1e-4,
        "broken petals cannot complete the other eight queued contact rounds: damage=" +
            std::to_string(before - world->profile(dummy)->health) +
            ", expected=" + std::to_string(final_damage));

  auto lethal_world = make_world();
  const auto attacker = lethal_world->spawn_entity(w::EntityKind::petal, "Corn", point, 17, 1000,
      player(*lethal_world).account, player(*lethal_world).life);
  auto* attacker_profile = lethal_world->profile(attacker);
  attacker_profile->petal = w::Petal::corn;
  attacker_profile->orbit = true;
  attacker_profile->damage = 1000;
  const auto victim = lethal_world->spawn_mob(w::Mob::rock, point, 75, 100);
  auto* victim_profile = lethal_world->profile(victim);
  victim_profile->map_object = w::MapObjectKind::target_dummy;
  victim_profile->damage = 10;
  victim_profile->armor = 0;
  lethal_world->step(.04);
  const auto* surviving_petal = lethal_world->profile(attacker);
  check(surviving_petal && std::abs(surviving_petal->health - 990) < 1e-8,
        "the lethal exchange retaliates once, then a dead mob cannot start another round");
  hits = retaliation = 0;
  for (const auto& event : lethal_world->events()) {
    const auto* health = event.get<w::event::HealthChange>();
    if (!health) continue;
    hits += event.entity == victim && health->hit.source.entity == attacker;
    retaliation += event.entity == attacker && health->hit.source.entity == victim;
  }
  check(hits == 1 && retaliation == 1, "dead mobs do not emit the nine remaining exchanges");
}
}  // namespace

int main() {
  recorded_motion("petal-attraction2-orbit.json", false);
  recorded_motion("petal-attraction2-attraction.json", true);
  sequential_contacts();
  return failures ? 1 : 0;
}
