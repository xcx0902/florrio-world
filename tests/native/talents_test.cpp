#include "world/world_instance.hpp"
#include "world/petal_summon_stats.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace core = florr::core;
namespace w = florr::world;
namespace sim = florr::sim;
namespace {
void check(bool value, const char* message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}
bool near(double a, double b) {
  return std::abs(a - b) < 1e-7;
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
std::unique_ptr<w::WorldInstance> make_world(w::TalentSet talents = {}, w::Loadout loadout = {}) {
  auto value = std::make_unique<w::WorldInstance>(
      core::WorldInstanceId(61),
      w::GardenMap::load(std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/garden.compiled.json"), 73,
      catalog());
  value->enqueue_talents(core::AccountId(1), talents);
  value->enqueue_loadout(core::AccountId(1), loadout);
  value->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  value->enqueue_fixture("empty");
  value->step(.05);
  value->profile(value->players().find_account(core::AccountId(1))->body)
      ->status.invulnerable_until = 0;
  return value;
}
const sim::PlayerRecord& player(const w::WorldInstance& value) {
  return *value.players().find_account(core::AccountId(1));
}
void steps(w::WorldInstance& value, unsigned count) {
  while (count--) {
    value.step(.05);
  }
}
void definitions_and_effects() {
  check(w::talent_definitions().size() == 96, "all frozen current nodes are available");
  check(!w::talent_definition(0) && !w::talent_definition(89),
        "removed crafting and rigid nodes stay absent");
  w::TalentSet all;
  for (const auto& node : w::talent_definitions()) {
    check(all.insert(node.id).second, "talent IDs are unique");
    for (const auto dependency : node.deps) {
      check(w::talent_definition(dependency), "every prerequisite is current");
    }
  }
  const auto effect = w::talent_effects(all);
  check(effect.slots == 10 && effect.duplicator == 4, "all slot and duplicator ranks apply");
  check(near(effect.health, 10.6) && near(effect.body_damage, std::pow(1.38, 8)),
        "WASM health and sharp edge multipliers apply");
  check(near(effect.poison, 1.5625 * 1.2) && near(effect.poison_duration, 1 / 1.2),
        "all nine poison nodes and concentration combine independently of ID order");
  check(near(effect.rotation, 5.5) && near(effect.reach, 150) && effect.vision == 1 &&
            effect.pickup == 1000,
        "range and vision effects use client values");
  check(near(effect.second_chance_seconds, 1.5) && effect.second_chance_cooldown == 30,
        "upgraded second chance replaces first rank values");
  check(near(effect.medic, 4.0455577357079076) && near(effect.summoner, effect.medic),
        "eternal medic and summoner use exported values");
}
void level_and_live_attributes() {
  auto value = make_world({12, 47, 48, 22, 17, 32, 100, 86});
  const auto body = player(*value).body;
  check(near(value->profile(body)->max_health, 260), "spawn uses current level health and talent");
  check(near(value->profile(body)->damage, 25 * 1.38 * 1.38),
        "body collision stat uses WASM baseline and sharp edges");
  const auto stats = value->player_stats(player(*value).life);
  check(near(stats.heal_multiplier, 1.15) && near(stats.reload_multiplier, .9) &&
            near(stats.vision_delta, .25),
        "healing reload and vision reach world stats");
  value->enqueue_level(core::AccountId(1), 55);
  value->step(.05);
  check(value->profile(body)->max_health > 15000 && value->profile(body)->damage > 2700,
        "level changes update live stats at tick boundary");
  value->enqueue_talents(core::AccountId(1), {});
  value->step(.05);
  check(near(value->profile(body)->max_health, w::level_base_stats(55).health),
        "reset removes health effects");
}
void slots_copies_and_health() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::sand, w::Rarity::common};
  loadout[5] = {w::Petal::basic, w::Rarity::common};
  auto value = make_world({}, loadout);
  check(value->petal_states().size() == 4,
        "locked sixth slot stays inactive while sand has four physical copies");
  auto original = value->petal_states()[0].entity;
  const double base_health = value->profile(original)->max_health;
  value->profile(original)->health = base_health / 2;
  value->enqueue_talents(core::AccountId(1), {7, 85, 100});
  value->step(.05);
  check(value->petal_states().size() == 6,
        "loadout unlock and legendary duplicator add real entities");
  check(!value->profile(original) &&
            std::ranges::all_of(value->petal_states(),
                [](const auto& slot) { return !slot.entity.valid() && slot.reload_remaining > 0; }),
        "talent activation restarts all nonpassive petal cooldowns");
  steps(*value, 100);
  const auto restored = value->petal_states()[0].entity;
  check(value->profile(restored) && near(value->profile(restored)->health,
                                         value->profile(restored)->max_health),
        "the recharged petal returns at full health");
  check(near(value->profile(restored)->max_health, base_health * 1.1499999761581421),
        "petal health affects spawned authoritative health");
  value->enqueue_talents(core::AccountId(1), {});
  value->step(.05);
  check(value->petal_states().size() == 4 && !value->profile(restored),
        "reset removes extra copies and restarts the remaining petal cooldowns");
}
void toxicity_poison_and_second_chance() {
  auto value = make_world({74, 75, 83, 68});
  const auto body = player(*value).body;
  const auto position = value->bodies().find(body)->position;
  const auto mob = value->spawn_mob(w::Mob::rock, position + core::Vec2{35, 0}, 35, 10000);
  value->profile(mob)->damage = 0;
  value->step(.05);
  check(near(value->profile(mob)->status.poison_dps, 25 * .6 * 1.0625 * 1.2),
        "body toxicity and poison damage apply to actual contact");
  check(near(value->profile(mob)->status.poison_until - value->elapsed(), 1 / 1.2),
        "concentration shortens the actual poison status");
  value->profile(body)->health = 10;
  value->profile(mob)->damage = 1000;
  value->bodies().find(body)->position = position;
  value->bodies().find(mob)->position = position + core::Vec2{35, 0};
  value->profile(body)->knockback = {};
  value->profile(mob)->knockback = {};
  value->step(.05);
  check(player(*value).phase == sim::PlayerPhase::alive && near(value->profile(body)->health, 1),
        "second chance prevents fatal contact and leaves one health");
  check(value->view(body)->invulnerable,
        "second chance exposes existing-client invulnerability state");
  value->bodies().find(body)->position = position;
  value->bodies().find(mob)->position = position + core::Vec2{35, 0};
  value->profile(body)->knockback = {};
  value->profile(mob)->knockback = {};
  value->step(.05);
  check(near(value->profile(body)->health, 1),
        "second chance immunity blocks repeated hits during duration");
  value->bodies().find(mob)->position = position + core::Vec2{1000, 0};
  steps(*value, 8);
  value->bodies().find(body)->position = position;
  value->bodies().find(mob)->position = position + core::Vec2{35, 0};
  value->profile(body)->knockback = {};
  value->profile(mob)->knockback = {};
  value->step(.05);
  check(player(*value).phase == sim::PlayerPhase::dead,
        "second chance cannot reactivate during cooldown");
}
void healing_summons_reload_and_pickup() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::rose, w::Rarity::common};
  auto value = make_world({22, 32}, loadout);
  const auto body = player(*value).body;
  value->profile(body)->health = 100;
  for (unsigned index = 0; index < 60; ++index) {
    value->step(.05);
    if (value->profile(body)->health > 100) {
      break;
    }
  }
  bool healed = false;
  for (const auto& event : value->events()) {
    const auto* health = event.get<w::event::HealthChange>();
    if (health && health->hit.cause == w::DamageCause::petal_heal) {
      healed = true;
      check(near(health->delta, 7.5 * 1.15), "medic modifies authoritative rose healing");
    }
  }
  check(healed, "rose actually healed through the damage pipeline");
  const auto slots = value->petal_states();
  check(
      !slots.empty() &&
          near(
              slots[0].reload_remaining,
              catalog()->petal(w::Petal::rose).rarities[w::Rarity::common]->reload_seconds.value() *
                  .9),
      "reload talent shortens real recharge");
  value->enqueue_talents(core::AccountId(1), {});
  value->step(.05);
  check(near(value->petal_states()[0].reload_remaining,
             *catalog()->petal(w::Petal::rose).rarities[w::Rarity::common]->reload_seconds - .05),
        "talent reset restarts the entire cooldown using the new reload multiplier");
  auto collector = make_world({73});
  bool picked = false;
  collector->set_pickup_handler([&](auto, const auto&) {
    picked = true;
    return true;
  });
  const auto center = collector->bodies().find(player(*collector).body)->position;
  collector->spawn_drop(w::Petal::basic, w::Rarity::common, center + core::Vec2{900, 0});
  steps(*collector, 7);
  check(picked && collector->drops().empty(), "magnetism extends authoritative pickup range");
  w::Loadout egg_loadout{};
  egg_loadout[0] = {w::Petal::beetle_egg, w::Rarity::common};
  auto summoner = make_world({27}, egg_loadout);
  const auto life = player(*summoner).life;
  const auto egg = summoner->petal_states()[0].entity;
  summoner->profile(egg)->health = 0;
  summoner->enqueue_input(core::ConnectionId(1), life,
                          {1, sim::input_baseline_bit | sim::input_attack_bit, 0, 0, 255, 1});
  steps(*summoner, 2);
  bool summoned = false;
  core::EntityId minion;
  for (const auto& entity : summoner->visible_entities()) {
    if (entity.kind == w::EntityKind::mob && entity.owner == core::AccountId(1)) {
      const auto& row = catalog()->petal(w::Petal::beetle_egg).rarities[w::Rarity::common];
      const double egg_health = row->attributes.at("mob_health");
      check(near(entity.max_health, egg_health * w::summoned_petal_stat_multiplier * 1.15),
            "summoner scales the egg's boosted exported minion health");
      check(near(summoner->profile(entity.id)->damage,
                   row->attributes.at("mob_damage") * w::summoned_petal_stat_multiplier),
            "summoner preserves the egg's exported minion damage");
      summoned = true;
      minion = entity.id;
    }
  }
  check(summoned, "egg produces an owned minion");
  summoner->profile(minion)->health = summoner->profile(minion)->max_health / 2;
  summoner->enqueue_talents(core::AccountId(1), {});
  summoner->step(.05);
  check(!summoner->profile(minion) && !summoner->petal_states()[0].entity.valid() &&
            summoner->petal_states()[0].reload_remaining > 0,
        "talent reset immediately removes Egg summons and starts a complete shell recharge");
}
void duplicated_passives_and_rotation() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::yin_yang, w::Rarity::rare};
  auto value = make_world({85, 90, 91}, loadout);
  check(value->petal_states().size() == 2, "super duplicator adds a real first-slot copy");
  check(near(value->petal_states()[0].phase, -.05 * 2.5),
        "duplicated Yin Yang does not apply its passive twice");
  loadout[0] = {w::Petal::faster, w::Rarity::common};
  auto faster = make_world({52}, loadout);
  check(near(faster->petal_states()[0].phase, .05 * (2.5 + .6 + .5)),
        "Faster and Petal Rotation add their radians per second");
}
}
int main() {
  try {
    definitions_and_effects();
    level_and_live_attributes();
    slots_copies_and_health();
    toxicity_poison_and_second_chance();
    healing_summons_reload_and_pickup();
    duplicated_passives_and_rotation();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  std::cout << "Talent gameplay contracts passed\n";
}
