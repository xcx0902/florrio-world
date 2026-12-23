#include "sim/player_input.hpp"
#include "world/world_event_debug.hpp"
#include "world/garden_map.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"
#include "test_world.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <numbers>
#include <sstream>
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
    std::cerr << "FAIL " << message << '\n';
  }
}

std::shared_ptr<const w::WorldCatalog> content_catalog() {
  static const auto catalog = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return catalog;
}

std::unique_ptr<w::WorldInstance> make_world() {
  auto result = std::make_unique<w::WorldInstance>(
      core::WorldInstanceId(41),
      w::GardenMap::load(std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/garden.compiled.json"), 7,
      content_catalog());
  result->enqueue_loadout(core::AccountId(1), florr::test::basic_loadout());
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->enqueue_fixture("empty");
  result->step(0.05);
  result->profile(result->players().find_account(core::AccountId(1))->body)
      ->status.invulnerable_until = 0;
  return result;
}

const sim::PlayerRecord& player(const w::WorldInstance& instance) {
  return *instance.players().find_account(core::AccountId(1));
}

void step(w::WorldInstance& instance, int ticks) {
  for (int index = 0; index < ticks; ++index) instance.step(0.05);
}

void action(w::WorldInstance& instance, std::uint32_t tick, std::uint8_t buttons) {
  const auto life = player(instance).life;
  instance.enqueue_input(core::ConnectionId(1), life, {tick, buttons, 0.0, 0, 255, 1});
}

std::unique_ptr<w::WorldInstance> make_sacrifice_world(w::Rarity rarity, double difficulty,
                                                       const std::string& mobs) {
  std::ostringstream text;
  text << R"({"schema":"world.compiled-map/1","mapId":"sacrifice-test",
    "source":{"sha256":"fixture"},"grid":{"width":16,"height":16,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
    "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
    "spawn":[4096,4096],"collision":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "spawnAreas":[{"id":"sacrifice-pool","points":[[1000,1000],[7000,1000],[7000,7000],[1000,7000]],
      "shape":{"kind":"rectangle","points":[[1000,1000],[7000,1000],[7000,7000],[1000,7000]]},
      "mobs":")" << mobs << R"(","density":1,"difficulty":)" << difficulty << R"(,
      "team":0,"extraSpawnDelay":100}]
  })";
  w::Loadout loadout{};
  loadout[0] = {w::Petal::sacrifice, rarity};
  auto result = std::make_unique<w::WorldInstance>(
      core::WorldInstanceId(42), w::GardenMap::load_from_text(text.str()), 17,
      content_catalog());
  result->enqueue_loadout(core::AccountId(1), loadout);
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->step(.05);
  return result;
}

std::size_t events(const w::WorldInstance& instance, std::string_view type) {
  return static_cast<std::size_t>(std::ranges::count_if(
      instance.events(), [&](const auto& event) { return world_event_name(event) == type; }));
}

core::EntityId first_mob_named(const w::WorldInstance& instance, const std::string& name) {
  for (const auto& entity : instance.visible_entities()) {
    if (entity.kind == w::EntityKind::mob && entity.name == name) return entity.id;
  }
  return {};
}

// Coverage: the shipped behaviour table must describe every catalogue entry.
void catalog_coverage() {
  const auto& catalog = *content_catalog();
  std::size_t mobs = 0;
  for (const auto& mob : catalog.mobs()) {
    ++mobs;
    const auto& behavior = catalog.mob_behavior(mob.kind);
    check(behavior.defined, "mob behaviour is defined: " + std::string(w::mob_sid(mob.kind)));
  }
  std::size_t petals = 0;
  for (const auto& petal : catalog.petals()) {
    ++petals;
    const auto& behavior = catalog.petal_behavior(petal.kind);
    check(behavior.defined, "petal behaviour is defined: " + std::string(w::petal_sid(petal.kind)));
  }
  check(mobs == 83, "all 83 catalogue mobs are described");
  check(petals == 118, "all 118 catalogue petals are described");
  check(catalog.defined_mob_behaviors() == mobs, "mob behaviour keys match the catalogue");
  check(catalog.defined_petal_behaviors() == petals, "petal behaviour keys match the catalogue");
}

// Missile / Peas launch a real projectile when the flower attacks.
void shootable_petals() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto missile = instance->spawn_petal_from_catalog(
      player(*instance).life, w::Petal::missile, w::Rarity::common, start, 65, 0);
  action(*instance, 1, sim::input_baseline_bit | sim::input_attack_bit);
  step(*instance, 14);
  check(events(*instance, "projectile-launched") == 1, "Missile launches once on attack");
  const auto states = instance->petal_states();
  check(instance->view(missile)->kind == w::EntityKind::projectile &&
            std::ranges::any_of(states, [](const auto& slot) {
              return slot.kind == w::Petal::missile && !slot.entity.valid();
            }) && events(*instance, "petal-broken") == 0,
        "the launcher enters reload while its original entity keeps flying");
  step(*instance, 60);
  check(events(*instance, "petal-recharged") >= 1, "the launcher returns after its reload");
}

// Web turns into a ground patch that slows mobs standing in it.
void web_ground_patch() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_petal_from_catalog(player(*instance).life, w::Petal::web, w::Rarity::common, start,
                                     65, 0);
  action(*instance, 1, sim::input_baseline_bit | sim::input_attack_bit);
  step(*instance, 27);
  check(events(*instance, "ground-petal") >= 1, "the Web becomes a ground patch");
  core::EntityId patch;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind != w::EntityKind::petal) continue;
    const auto* value = instance->profile(entity.id);
    if (value && !value->orbit) patch = entity.id;
  }
  check(patch.valid(), "the ground patch is an authoritative petal entity");
  if (!patch.valid()) return;
  const auto position = instance->bodies().find(patch)->position;
  const auto beetle = instance->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::common, position);
  const auto* patch_profile = instance->profile(patch);
  const double radius = std::max(patch_profile->effect_radius, patch_profile->radius);
  const auto overlapping =
      instance->spawn_mob(w::Mob::beetle, position + core::Vec2{radius + 16, 0}, 32, 100);
  const auto outside =
      instance->spawn_mob(w::Mob::beetle, position + core::Vec2{radius + 40, 0}, 32, 100);
  instance->profile(overlapping)->status.shock_until = instance->elapsed() + 1;
  instance->profile(outside)->status.shock_until = instance->elapsed() + 1;
  step(*instance, 2);
  const auto* slowed = instance->profile(beetle);
  check(slowed != nullptr && slowed->status.web_slow_factor < 1, "the web slows mobs inside it");
  check(instance->profile(overlapping)->status.web_slow_factor < 1,
        "the web includes mobs whose collision radius overlaps the patch");
  check(instance->profile(outside)->status.web_slow_factor == 1,
        "the web excludes mobs outside the patch");
}

// Mobs use their own projectiles: Hornet missiles are hostile entities.
void mob_projectiles() {
  auto instance = make_world();
  // Starter petals can now destroy the real tail missile before it fires.
  // Isolate the firing path here; interception has its own contact regression.
  instance->enqueue_loadout(player(*instance).account, {});
  step(*instance, 1);
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_mob_from_catalog(w::Mob::hornet, w::Rarity::common, start + core::Vec2{260, 0});
  step(*instance, 40);
  bool hostile = false;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind != w::EntityKind::projectile) continue;
    const auto* value = instance->profile(entity.id);
    if (value && value->hostile) hostile = true;
  }
  check(hostile || events(*instance, "mob-attack") > 0, "Hornet fires hostile missiles");
}

// Summons: the queen ant lays eggs that auto-hatch into soldiers.
void mob_summons() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->profile(player(*instance).body)->health =
      instance->profile(player(*instance).body)->max_health = 1e9;
  instance->spawn_mob_from_catalog(w::Mob::ant_queen, w::Rarity::common,
                                   start + core::Vec2{320, 0});
  step(*instance, 30);
  check(events(*instance, "mob-summon") >= 1, "Queen Ant lays eggs over time");
  check(first_mob_named(*instance, "Ant Egg").valid() ||
            first_mob_named(*instance, "Soldier Ant").valid(),
        "the summon is a real mob entity");
}

// Segments: centipedes spawn a trailed body chain that follows the head.
void mob_segments() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto head = instance->spawn_mob_from_catalog(w::Mob::centipede, w::Rarity::rare,
                                                     start + core::Vec2{260, 0});
  const auto head_position = instance->bodies().find(head)->position;
  const double head_radius = instance->profile(head)->radius;
  std::size_t segments = 0;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind != w::EntityKind::mob) continue;
    const auto* value = instance->profile(entity.id);
    if (!value || !value->segment) continue;
    ++segments;
    check(entity.rarity == w::Rarity::rare && entity.radius == head_radius &&
              entity.collision_radius == head_radius,
          "Centipede segments inherit the head's scaled radius");
    check(!instance->map().blocked(entity.position, head_radius),
          "Centipede segments fit the map with their scaled radius");
    for (const auto& other : instance->visible_entities()) {
      if (other.id == entity.id || other.kind != w::EntityKind::mob ||
          entity.segment_leader == other.id || other.segment_leader == entity.id) {
        continue;
      }
      check((entity.position - other.position).length() + 1e-6 >=
                entity.collision_radius + other.collision_radius,
            "Centipede segments avoid overlap outside their immediate links");
    }
  }
  check(segments == 9, "Centipede spawns nine body segments behind its head");
  step(*instance, 30);
  check(instance->events().size() > 0, "a segmented mob steps deterministically");
  const auto moved = instance->bodies().find(head)->position;
  check((moved - head_position).length() > 1, "the Centipede head pursues the flower");
}

// Dash families produce a telegraph event and move faster during the dash.
void dash_family() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_mob_from_catalog(w::Mob::crab, w::Rarity::common, start + core::Vec2{200, 0});
  step(*instance, 120);
  check(events(*instance, "mob-dash") >= 1, "the Crab dashes after its strafe cycle");
}

// Burrowers toggle underground state and only move while buried.
void burrow_family() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_mob_from_catalog(w::Mob::worm, w::Rarity::common, start + core::Vec2{200, 0});
  step(*instance, 120);
  check(events(*instance, "mob-burrow") + events(*instance, "mob-surface") >= 1,
        "the Worm toggles between burrowed and surfaced");
}

// Petal buffs feed the derived flower statistics.
void petal_buffs() {
  auto instance = make_world();
  const auto life = player(*instance).life;
  const auto no_stats = instance->player_stats(life);
  check(no_stats.heal_multiplier == 1.0, "a bare flower has a neutral heal multiplier");
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_petal_from_catalog(life, w::Petal::soil, w::Rarity::common, start, 65, 0);
  instance->spawn_petal_from_catalog(life, w::Petal::basil, w::Rarity::common, start, 65, 1);
  step(*instance, 1);
  const auto stats = instance->player_stats(life);
  check(stats.max_health_bonus >= 49.0, "Soil raises the flower's maximum health");
  check(stats.heal_multiplier > 1.19, "Basil raises the flower's healing");
  check(instance->profile(player(*instance).body)->max_health >= 149.0,
        "derived maximum health reaches the body profile");
}

void flower_growth_expands_petal_orbits() {
  auto instance = make_world();
  const auto life = player(*instance).life;
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto basic = instance->spawn_petal_from_catalog(
      life, w::Petal::basic, w::Rarity::common, start, 65, 0);
  const auto rose = instance->spawn_petal_from_catalog(
      life, w::Petal::rose, w::Rarity::common, start, 65, 1);
  const auto expect_orbits = [&](double body_radius, double basic_radius, double rose_radius,
                                 const std::string& state) {
    check(instance->profile(player(*instance).body)->radius == body_radius,
          state + ": flower radius");
    check(instance->profile(basic)->orbit_radius == basic_radius, state + ": Basic orbit");
    check(instance->profile(rose)->orbit_radius == rose_radius, state + ": Rose orbit");
  };
  step(*instance, 1);
  expect_orbits(25, 65, 65, "bare flower");

  w::Loadout equipment{};
  equipment[0] = {w::Petal::soil, w::Rarity::common};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  step(*instance, 1);
  expect_orbits(35, 75, 75, "Soil growth");

  equipment[1] = {w::Petal::air, w::Rarity::ultra};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  step(*instance, 1);
  expect_orbits(91, 131, 131, "stacked Air and Soil growth");

  action(*instance, 1, sim::input_baseline_bit | sim::input_attack_bit);
  step(*instance, 1);
  expect_orbits(91, 196, 131, "attack preserves Rose's neutral extension");
  action(*instance, 2, sim::input_baseline_bit | sim::input_defend_bit);
  step(*instance, 1);
  expect_orbits(91, 106, 106, "defend growth");

  equipment[1] = {};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  step(*instance, 1);
  expect_orbits(35, 50, 50, "removing Air retracts defensive orbits");
  equipment[0] = {};
  instance->enqueue_loadout(core::AccountId(1), equipment);
  action(*instance, 3, sim::input_baseline_bit);
  step(*instance, 1);
  expect_orbits(25, 65, 65, "removing all growth restores neutral orbits");
}

// Mob defenses come from the wiki record, not from ad-hoc code.
void mob_defenses() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto fly = instance->spawn_mob_from_catalog(w::Mob::fly, w::Rarity::common,
                                                    start + core::Vec2{200, 0});
  check(instance->profile(fly)->evasion > 0.8, "the Fly carries its evasion defence");
  const auto ghost = instance->spawn_mob_from_catalog(w::Mob::ghost, w::Rarity::common,
                                                      start + core::Vec2{240, 0});
  check(instance->profile(ghost)->invisible, "the Ghost starts invisible");
  const auto bubble = instance->spawn_mob_from_catalog(w::Mob::bubble, w::Rarity::common,
                                                       start + core::Vec2{280, 0});
  check(instance->profile(bubble)->damage == 0 || instance->profile(bubble)->radius > 0,
        "the Bubble instantiates from the behaviour table");
}

// Mana: magic petals need mana, which comes from a Mana Orb / Magic Leaf.
void mana_loop() {
  auto instance = make_world();
  w::Loadout loadout{};
  loadout[0].kind = w::Petal::magic_leaf;
  loadout[1].kind = w::Petal::magic_missile;
  loadout[2].kind = w::Petal::orb;
  instance->enqueue_loadout(player(*instance).account, loadout);
  step(*instance, 2);
  check(instance->player_stats(player(*instance).life).max_mana > 50,
        "Magic Leaf and Orb expose a mana pool");
  action(*instance, 3, sim::input_baseline_bit | sim::input_attack_bit);
  step(*instance, 60);
  check(events(*instance, "mana-blocked") >= 1, "a magic petal waits when mana is short");
  step(*instance, 240);
  check(events(*instance, "mana-grant") + events(*instance, "mana-spent") >= 1,
        "mana is gained and spent through the petal loop");
  check(events(*instance, "mana-spent") >= 1, "the magic missile spends mana when it fires");
}

// Mimic copies the previous loadout slot, wrapping leftmost -> rightmost.
void mimic_copy() {
  auto instance = make_world();
  w::Loadout loadout{};
  loadout[0].kind = w::Petal::basic;
  loadout[1].kind = w::Petal::mimic;
  instance->enqueue_loadout(player(*instance).account, loadout);
  step(*instance, 2);
  bool copied = false;
  for (const auto& slot : instance->petal_states()) {
    if (slot.loadout_slot != 1) continue;
    copied = slot.kind == w::Petal::basic;
  }
  check(copied, "Mimic takes the identity of the slot before it");
  check(events(*instance, "mimic") >= 1, "Mimic announces its copied identity");
}

// Moon anchors the orbit away from the flower.
void moon_anchor() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_petal_from_catalog(player(*instance).life, w::Petal::moon, w::Rarity::common,
                                     start, 65, 0);
  instance->spawn_petal_from_catalog(player(*instance).life, w::Petal::basic, w::Rarity::common,
                                     start, 65, 3.14);
  step(*instance, 10);
  core::Vec2 moon_position{};
  core::EntityId petal;
  for (const auto& entity : instance->visible_entities()) {
    const auto* value = instance->profile(entity.id);
    if (!value || value->kind != w::EntityKind::petal) continue;
    if (value->petal == w::Petal::moon) moon_position = entity.position;
    else petal = entity.id;
  }
  check(moon_position.finite() && moon_position.squared_length() > 0, "the Moon is placed");
  if (!petal.valid()) return;
  // Move the flower away: petals stay with the anchored Moon.
  instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                          {6, sim::input_baseline_bit, 120.0, 0, 255, 1});
  step(*instance, 10);
  const auto petal_position = instance->bodies().find(petal)->position;
  const auto player_position = instance->bodies().find(player(*instance).body)->position;
  check((petal_position - moon_position).length() < 120,
        "the anchored petal stays near the Moon");
  check((petal_position - player_position).length() > 40,
        "the anchored petal does not follow the flower");
}

// Nazar keeps three absorbing charges.
void nazar_charges() {
  auto instance = make_world();
  w::Loadout loadout{};
  loadout[0].kind = w::Petal::nazar;
  instance->enqueue_loadout(player(*instance).account, loadout);
  step(*instance, 2);
  check(instance->absorb_charges(player(*instance).life) == 0,
        "a swapped Nazar waits for its recharge before supplying charges");
  step(*instance, 1200);
  check(instance->absorb_charges(player(*instance).life) >= 3,
        "Nazar materializes with three absorb charges after its recharge");
}

// The Mecha Flower uses actual native Cog petals.
void mecha_cogwheels() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  instance->spawn_mob_from_catalog(w::Mob::mecha_flower, w::Rarity::common,
                                   start + core::Vec2{60, 0});
  step(*instance, 40);
  check(events(*instance, "mob-cogwheel") >= 5,
        "Mecha Flower materializes the five Common native Cog petals");
}

// The mound is an invulnerable entrance, with no exterior summon ability.
void structure_summons() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto mound = instance->spawn_mob_from_catalog(w::Mob::termite_mound, w::Rarity::common,
                                                      start + core::Vec2{140, 0});
  step(*instance, 80);
  check(instance->profile(mound) && events(*instance, "mob-summon") == 0,
        "the invulnerable Termite Mound never summons exterior termites");
}

// Silverfish carries a Garbage, flees when it breaks and picks up another.
void silverfish_carry() {
  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto fish = instance->spawn_mob_from_catalog(w::Mob::silverfish, w::Rarity::common,
                                                     start + core::Vec2{240, 0});
  step(*instance, 6);
  const auto garbage = first_mob_named(*instance, "Garbage");
  check(garbage.valid(), "Silverfish spawns holding a Garbage");
  check(events(*instance, "carry-acquired") >= 1, "the carry link is announced");
  const auto before = (instance->bodies().find(fish)->position - start).length();
  if (garbage.valid()) instance->erase_entity(garbage);
  step(*instance, 12);
  check((instance->bodies().find(fish)->position - start).length() > before,
        "a Silverfish without its Garbage flees");
  const auto replacement = instance->spawn_mob_from_catalog(
      w::Mob::garbage, w::Rarity::common, instance->bodies().find(fish)->position + core::Vec2{40, 0});
  check(replacement.valid(), "a replacement Garbage spawns nearby");
  step(*instance, 120);
  check(events(*instance, "carry-acquired") >= 2, "the Silverfish picks the Garbage back up");
}

// Sacrifice retries weighted pool candidates and commits inventory only after placement succeeds.
void sacrifice_on_death() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::eternal, w::Rarity::unique}) {
    auto instance = make_sacrifice_world(rarity, 40, "jellyfish");
    bool consumed{};
    instance->set_sacrifice_handler([&](auto, const auto&, auto, auto item_rarity) {
      consumed = true;
      return item_rarity == rarity;
    });
    instance->enqueue_kill(player(*instance).life);
    step(*instance, 1);
    core::EntityId summoned;
    for (const auto& event : instance->events()) {
      if (event.is<w::event::Sacrifice>()) summoned = event.entity;
    }
    const auto* mob = instance->profile(summoned);
    check(consumed && events(*instance, "sacrifice") == 1 && mob && mob->health > 0 &&
              mob->rarity == rarity,
          "Common, Eternal and Unique Sacrifice summon a same-rarity supported pool mob");
    check(instance->loadout(core::AccountId(1))->at(0).kind == w::Petal::none,
          "a successful Sacrifice clears the consumed loadout item");
  }

  auto fallback = make_sacrifice_world(w::Rarity::unique, 40, "rock");
  fallback->enqueue_kill(player(*fallback).life);
  step(*fallback, 1);
  core::EntityId fallback_mob;
  for (const auto& event : fallback->events()) {
    if (event.is<w::event::Sacrifice>()) fallback_mob = event.entity;
  }
  check(fallback->profile(fallback_mob) &&
            fallback->profile(fallback_mob)->rarity == w::Rarity::common &&
            fallback->loadout(core::AccountId(1))->at(0).kind == w::Petal::none,
        "a Unique Sacrifice falls back to a usable Common pool mob when no Unique row exists");

  auto blocked = make_sacrifice_world(w::Rarity::eternal, 20, "jellyfish");
  bool low_zone_attempted{};
  blocked->set_sacrifice_handler([&](auto, const auto&, auto, auto) {
    low_zone_attempted = true;
    return true;
  });
  blocked->enqueue_kill(player(*blocked).life);
  step(*blocked, 1);
  check(!low_zone_attempted && events(*blocked, "sacrifice") == 0 &&
            blocked->loadout(core::AccountId(1))->at(0).kind == w::Petal::sacrifice,
        "difficulty 20 and below preserves the existing non-activation/non-consumption rule");

  auto rejected = make_sacrifice_world(w::Rarity::unique, 40, "jellyfish");
  bool attempted{};
  rejected->set_sacrifice_handler([&](auto, const auto&, auto, auto) {
    attempted = true;
    return false;
  });
  rejected->enqueue_kill(player(*rejected).life);
  step(*rejected, 1);
  check(attempted && events(*rejected, "sacrifice") == 0 &&
            rejected->loadout(core::AccountId(1))->at(0).kind == w::Petal::sacrifice,
        "a failed durable Sacrifice transaction retains the petal and cancels the summon");
}

std::unique_ptr<w::WorldInstance> calibration_world(
    std::shared_ptr<const w::WorldCatalog> catalog = content_catalog()) {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(43), std::move(map),
                                                  7, std::move(catalog));
  result->enqueue_loadout(core::AccountId(1), florr::test::basic_loadout());
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->enqueue_fixture("empty");
  result->step(0.05);
  result->profile(result->players().find_account(core::AccountId(1))->body)
      ->status.invulnerable_until = 0;
  return result;
}

void staggered_mob_updates() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":500,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":32000,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":32000,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
  w::WorldInstance world(core::WorldInstanceId(43), std::move(map), 7, content_catalog());
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.enqueue_fixture("empty");
  world.step(0.05);
  // Diggers lose a fixed fraction of max health per simulated second.
  // Hold them still so each slot tests the same vertical view boundary.
  std::vector<core::EntityId> diggers;
  for (int i = 0; i < 8; ++i) {
    diggers.push_back(world.spawn_mob_from_catalog(w::Mob::digger, w::Rarity::common,
                                                    {25000.0 + i * 300, 3000}));
    world.profile(diggers.back())->status.shock_until = 100;
  }
  const auto lifetime = content_catalog()->mob_behavior(w::Mob::digger).mechanic("lifespanSeconds");
  const auto start = world.tick();
  std::vector<double> expected(diggers.size(), 1);
  const auto check_stride = [&](unsigned stride) {
    for (int i = 0; i < 8; ++i) {
      world.step(0.05);
      for (std::size_t j = 0; j < diggers.size(); ++j) {
        const auto id = diggers[j];
        const auto* value = world.profile(id);
        if (world.tick() % stride == id.slot % stride) {
          expected[j] = 1 - (world.tick() - start) * 0.05 / lifetime;
        }
        check(std::abs(value->health / value->max_health - expected[j]) < 1e-10,
              "LOD stride " + std::to_string(stride) + " preserves slot phase and elapsed time");
      }
    }
  };
  auto* flower = world.bodies().find(player(world).body);
  flower->position = {26050, 3000 + 630 * 2.5 + 1};
  check_stride(8);
  flower->position.y -= 1;
  check_stride(2);
  flower->position.y = 3000 + 630 * 1.25;
  check_stride(1);
  world.enqueue_input(core::ConnectionId(1), player(world).life, {1, 0, 0, 0, 255, 1.2});
  check_stride(2);

  // The first player still sees the outer tier. A second, unzoomed
  // player covers all eight at full rate through the spatial index.
  for (unsigned i = 2; i <= 10; ++i) {
    world.enqueue_join(core::AccountId(i), core::ConnectionId(i));
  }
  world.step(0.05);
  const auto* second = world.players().find_account(core::AccountId(2));
  world.bodies().find(second->body)->position = {26050, 2400};
  check_stride(1);
  world.enqueue_kill(second->life);
  check_stride(1);
  check(second->phase == sim::PlayerPhase::dead,
        "a dead flower's viewport keeps nearby idle mobs at full LOD rate");
  const auto soldier =
      world.spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common, {26050, 2400});
  world.profile(soldier)->damage = 0;
  check_stride(1);
  check(!(world.view(soldier)->mob_state & 1),
        "a corpse contributes a viewport without becoming a combat target");
  world.bodies().find(second->body)->position = {18000, 2400};
  check_stride(2);
  world.bodies().find(player(world).body)->position = {26050, 4900};
  check_stride(8);

  // With no viewers, even mobs at the spawn point use the slowest tier.
  for (unsigned i = 1; i <= 10; ++i) {
    world.enqueue_leave(core::ConnectionId(i), sim::LeaveKind::voluntary);
  }
  for (const auto id : diggers) {
    world.bodies().find(id)->position.x -= 22000;
  }
  check_stride(8);
}

void summons_ignore_world_structures() {
  for (const auto kind : {w::Mob::termite_mound, w::Mob::assembler}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    const auto summon =
        instance->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common, {3300, 3000});
    auto* minion = instance->profile(summon);
    minion->owner = player(*instance).account;
    minion->owner_life = player(*instance).life;
    const auto structure = instance->spawn_mob_from_catalog(kind, w::Rarity::common, {3500, 3000});
    step(*instance, 4);
    check(instance->bodies().find(summon)->position.x < 3300,
          "a summon follows its owner instead of acquiring a Termite Mound or Assembler");

    const auto before = instance->bodies().find(summon)->position;
    const auto enemy = instance->spawn_mob(w::Mob::ant_egg, before + core::Vec2{120, 0}, 10, 1e9);
    instance->profile(enemy)->status.shock_until = instance->elapsed() + 100;
    step(*instance, 4);
    check(instance->bodies().find(summon)->position.x > before.x,
          "a summon still acquires hostile enemy eggs");
    instance->erase_entity(enemy);

    minion->status.shock_until = instance->elapsed() + 100;
    const auto position = instance->bodies().find(structure)->position;
    instance->bodies().find(summon)->position = position;
    const auto health = minion->health;
    step(*instance, 1);
    check(instance->profile(summon) && instance->profile(summon)->health == health &&
              instance->view(summon)->alive,
          "touching a Termite Mound or Assembler cannot damage or swallow a summon");
    check(std::ranges::none_of(instance->events(),
                               [&](const auto& event) {
                                 const auto* contact = event.template get<w::event::Collision>();
                                 return contact && contact->source.entity == summon && event.entity == structure;
                               }),
          "summons never exchange contact damage with these structures");

    const auto shot = instance->spawn_entity(w::EntityKind::projectile, "summon shot", position, 1,
                                             1, minion->owner, minion->owner_life);
    auto* projectile = instance->profile(shot);
    projectile->projectile_source = summon;
    projectile->damage = 1;
    projectile->lifetime = instance->elapsed() + 10;
    step(*instance, 1);
    check(instance->profile(shot), "summon projectiles pass through ignored structures");
  }
}

std::size_t mobs_of_kind(const w::WorldInstance& instance, w::Mob kind) {
  return static_cast<std::size_t>(std::ranges::count_if(
      instance.visible_entities(), [&](const auto& entity) {
        const auto* value = instance.profile(entity.id);
        return value && value->kind == w::EntityKind::mob && value->mob == kind;
      }));
}

void ant_hole_lifetime_budget() {
  auto instance = calibration_world();
  const auto first = instance->spawn_mob_from_catalog(w::Mob::ant_hole, w::Rarity::common,
                                                       {4200, 3000});
  const auto second = instance->spawn_mob_from_catalog(w::Mob::ant_hole, w::Rarity::common,
                                                        {5400, 3000});
  // Each idle hole must have had an AI update, independently of entity slot.
  step(*instance, 8);
  check(mobs_of_kind(*instance, w::Mob::ant_baby) == 6 &&
            mobs_of_kind(*instance, w::Mob::ant_worker) == 4 &&
            mobs_of_kind(*instance, w::Mob::ant_soldier) == 2,
        "two Ant Holes each release their own initial 3/2/1 ants");
  instance->profile(first)->health = instance->profile(first)->max_health * 0.35;
  step(*instance, 8);
  check(mobs_of_kind(*instance, w::Mob::ant_queen) == 1,
        "only the damaged hole releases its Queen below forty percent HP");
  check(mobs_of_kind(*instance, w::Mob::ant_baby) == 8 &&
            mobs_of_kind(*instance, w::Mob::ant_worker) == 10,
        "damage releases every ant type using that hole's lifetime budget");
  const auto count = events(*instance, "mob-summon");
  instance->profile(first)->health = instance->profile(first)->max_health;
  instance->step(0.05);
  instance->profile(first)->health = instance->profile(first)->max_health * 0.35;
  instance->step(0.05);
  check(events(*instance, "mob-summon") == count,
        "healing and damaging an Ant Hole again cannot replenish spent ant waves");
  check(instance->profile(second)->health == instance->profile(second)->max_health,
        "a second hole's population is independent of the damaged hole");
}

void queen_eggs() {
  auto queens = calibration_world();
  queens->profile(player(*queens).body)->health = 1e9;
  queens->profile(player(*queens).body)->max_health = 1e9;
  queens->spawn_mob_from_catalog(w::Mob::ant_queen, w::Rarity::rare, {3500, 3000});
  queens->spawn_mob_from_catalog(w::Mob::ant_queen, w::Rarity::rare, {3000, 3500});
  step(*queens, 30);
  check(mobs_of_kind(*queens, w::Mob::ant_egg) == 2,
        "two Queens each lay an egg without consuming one global species cap");
  for (const auto& entity : queens->visible_entities()) {
    const auto* value = queens->profile(entity.id);
    if (value && value->mob == w::Mob::ant_egg) {
      check(value->rarity == w::Rarity::unusual, "Queen eggs are one rarity below their mother");
    }
  }
  step(*queens, 54);
  check(mobs_of_kind(*queens, w::Mob::ant_soldier) >= 2 &&
            mobs_of_kind(*queens, w::Mob::ant_baby) == 0,
        "Queen eggs auto-hatch into Soldiers instead of natural-egg Baby Ants");
  for (const auto& entity : queens->visible_entities()) {
    const auto* value = queens->profile(entity.id);
    if (value && value->mob == w::Mob::ant_soldier) {
      check(value->rarity == w::Rarity::unusual,
            "hatched Soldiers keep their egg's lower rarity");
    }
  }


}

void summon_rarity_progression() {
  auto content = std::make_shared<w::WorldCatalog>(*content_catalog());
  // Missing exported tiers use synthetic stats only in this behavior fixture.
  for (const auto kind : {w::Mob::ant_queen, w::Mob::ant_hole, w::Mob::ant_baby,
                          w::Mob::ant_worker, w::Mob::ant_soldier, w::Mob::ant_egg,
                          w::Mob::fire_ant_burrow, w::Mob::fire_ant_soldier,
                          w::Mob::beetle_pharaoh, w::Mob::beetle_mummy}) {
    auto& definition = const_cast<w::MobDefinition&>(content->mob(kind));
    for (const auto rarity : {w::Rarity::eternal, w::Rarity::unique}) {
      if (!definition.rarities[rarity]) {
        definition.rarities[rarity] = definition.rarities[w::Rarity::super];
        definition.rarities[rarity]->rarity = rarity;
      }
    }
  }
  struct Tier {
    w::Rarity parent, lower, lower_two;
  };
  for (const auto tier : {Tier{w::Rarity::super, w::Rarity::ultra, w::Rarity::mythic},
                          Tier{w::Rarity::eternal, w::Rarity::super, w::Rarity::ultra},
                          Tier{w::Rarity::unique, w::Rarity::super, w::Rarity::ultra}}) {
    for (const auto kind : {w::Mob::ant_queen, w::Mob::ant_hole, w::Mob::fire_ant_burrow,
                            w::Mob::beetle_pharaoh}) {
      auto instance = calibration_world(content);
      instance->enqueue_loadout(player(*instance).account, {});
      instance->profile(player(*instance).body)->status.invulnerable_until = 1000;
      const auto parent = instance->spawn_mob_from_catalog(kind, tier.parent, {3200, 3000});
      unsigned births{}, lowered{}, lowered_two{};
      auto sequence = instance->event_cursor();
      const auto context = std::string(w::mob_sid(kind)) + " rarity " +
                           std::to_string(w::client_rarity(tier.parent));
      for (unsigned tick = 0; tick < 60; ++tick) {
        for (const auto& entity : instance->visible_entities()) {
          if (entity.kind != w::EntityKind::mob) continue;
          auto* value = instance->profile(entity.id);
          value->damage = 0;
          value->status.slow_factor = 0;
          value->status.slow_until = 1000;
        }
        step(*instance, 1);
        for (const auto& event : instance->events()) {
          if (event.sequence <= sequence) continue;
          const auto* summon = event.get<w::event::MobSummon>();
          if (!summon || summon->summoner != parent) continue;
          const auto* child = instance->profile(event.entity);
          if (!child || child->mob == w::Mob::digger) continue;
          ++births;
          lowered += child->rarity == tier.lower;
          lowered_two += child->rarity == tier.lower_two;
          const bool valid = kind == w::Mob::ant_queen ? child->rarity == tier.lower
              : kind == w::Mob::beetle_pharaoh ? child->rarity == tier.lower_two
              : kind == w::Mob::ant_hole
                    ? child->rarity == tier.parent || child->rarity == tier.lower
                    : child->rarity == tier.parent || child->rarity == tier.lower ||
                          child->rarity == tier.lower_two;
          check(valid, context + ": mob summons treat Eternal and Unique as the same tier");
        }
        sequence = instance->event_cursor();
      }
      check(births > 0, context + ": the real mob summoning path was exercised");
      check(kind == w::Mob::beetle_pharaoh ? lowered_two > 0 : lowered > 0,
            context + ": lower-rarity offspring were observed");
      if (kind == w::Mob::fire_ant_burrow) {
        check(lowered_two > 0, context + ": two-tier demotion uses the same progression");
      }
      if (kind == w::Mob::ant_queen) {
        unsigned soldiers{};
        for (const auto& entity : instance->visible_entities()) {
          if (entity.mob != w::Mob::ant_soldier) continue;
          ++soldiers;
          check(entity.rarity == tier.lower, context + ": hatchlings retain their egg's rarity");
        }
        check(soldiers > 0, context + ": lower-rarity Queen eggs hatch into Soldiers");
      }
    }
  }
}

void queen_laying_and_hatch_positions() {
  auto idle = calibration_world();
  const auto distant = idle->spawn_mob_from_catalog(w::Mob::ant_queen, w::Rarity::common,
                                                    {5400, 3000});
  step(*idle, 80);
  check(mobs_of_kind(*idle, w::Mob::ant_egg) == 0 && events(*idle, "mob-summon") == 0,
        "a Queen without a target does not lay eggs");
  check(idle->profile(distant) != nullptr, "the idle Queen survives the observation");

  auto instance = calibration_world();
  // The closer alert boundary brings the Queen into starter-petal contact before laying.
  instance->enqueue_loadout(core::AccountId(1), {});
  const auto flower = player(*instance).body;
  instance->profile(flower)->health = instance->profile(flower)->max_health = 1e9;
  const auto queen = instance->spawn_mob_from_catalog(w::Mob::ant_queen, w::Rarity::common,
      instance->bodies().find(flower)->position + core::Vec2{400, 0});
  instance->profile(queen)->damage = 0;
  step(*instance, 6);
  const auto warm = instance->bodies().find(queen)->position;
  step(*instance, 8);
  const double distance = (instance->bodies().find(queen)->position - warm).length();
  check(distance > 117 && distance < 121,
        "the Queen sustains the native-clock fitted 300 chase speed before laying");

  while ((instance->view(queen)->mob_state & 2) == 0 && instance->elapsed() < 1.2) {
    step(*instance, 1);
  }
  check((instance->view(queen)->mob_state & 2) != 0 &&
            !first_mob_named(*instance, "Ant Egg").valid(),
        "the original laying bit starts before the egg is created");
  const auto pause_position = instance->bodies().find(queen)->position;
  step(*instance, 4);
  check((instance->bodies().find(queen)->position - pause_position).length() < 1e-7 &&
            !first_mob_named(*instance, "Ant Egg").valid(),
        "the Queen stays still through the pre-egg laying window");
  core::EntityId egg;
  for (int index = 0; index < 10 && !egg.valid(); ++index) {
    step(*instance, 1);
    egg = first_mob_named(*instance, "Ant Egg");
  }
  check(egg.valid(), "an aggressive Queen creates an egg entity");
  if (!egg.valid()) return;
  const auto egg_position = instance->bodies().find(egg)->position;
  const double laid_at = instance->elapsed();
  const auto queen_position = instance->bodies().find(queen)->position;
  const auto facing = instance->bodies().find(queen)->facing;
  check((egg_position - queen_position).dot(facing) < 0,
        "the Queen lays at the rear of her body");
  check((instance->view(queen)->mob_state & 2) == 0,
        "the egg appears when the original laying bit clears");
  step(*instance, 18);
  check(instance->profile(egg) != nullptr,
        "the egg is still visible before its one-second hatch timer");
  core::EntityId hatchling;
  for (int index = 0; index < 4 && !hatchling.valid(); ++index) {
    step(*instance, 1);
    for (const auto& event : instance->events()) {
      if (!event.template is<florr::world::event::MobHatch>()) continue;
      const auto* soldier = instance->bodies().find(event.entity);
      check(soldier && (soldier->position - egg_position).length() < 1e-7,
            "the first hatchling snapshot uses the egg's exact position");
      check(instance->elapsed() - laid_at >= 0.99 && instance->elapsed() - laid_at <= 1.06,
            "Queen eggs hatch after approximately one second");
      hatchling = event.entity;
    }
  }
  check(hatchling.valid(), "the Queen's egg hatches on schedule");
  if (!hatchling.valid()) return;
  const auto center = instance->bodies().find(flower)->position;
  instance->bodies().find(queen)->position = center + core::Vec2{1200, 0};
  instance->bodies().find(hatchling)->position = center + core::Vec2{300, 0};
  step(*instance, 5);
  check(instance->bodies().find(hatchling)->position.x < center.x + 300,
        "a hatched Soldier pursues a nearby flower even when the Queen is far away");
}

void worm_surface_cycle() {
  auto instance = calibration_world();
  const auto flower = player(*instance).body;
  instance->profile(flower)->health = instance->profile(flower)->max_health = 1e9;
  const auto worm = instance->spawn_mob_from_catalog(w::Mob::worm, w::Rarity::common,
                                                     {3400, 3000});
  instance->profile(worm)->damage = 0;
  const auto started = instance->elapsed();
  check((instance->view(worm)->effect_flags & 8) != 0,
        "a Worm's initial baseline is buried before its first AI update");
  double waiting_at = 0;
  const auto committed_position = instance->bodies().find(flower)->position;
  for (int index = 0; index < 40 && !waiting_at; ++index) {
    step(*instance, 1);
    if (events(*instance, "mob-burrow-wait")) {
      waiting_at = instance->elapsed();
    }
  }
  double gap = (committed_position - instance->bodies().find(worm)->position).length();
  check(waiting_at > 0 && gap > 12, "the buried Worm starts braking before its strike point");
  if (!waiting_at) return;
  instance->bodies().find(flower)->position += core::Vec2{0, 400};
  instance->profile(flower)->status.burrow_until = instance->elapsed() + 3;
  bool surfaced = false;
  core::Vec2 surface_position;
  for (int index = 0; index < 60 && !surfaced; ++index) {
    step(*instance, 1);
    for (const auto& event : instance->events()) {
      if (!event.template is<florr::world::event::MobSurface>()) continue;
      surface_position = event.position;
      surfaced = true;
    }
    const double next_gap = (instance->bodies().find(worm)->position - committed_position).length();
    check(std::abs(next_gap - gap * std::exp(-8 * .05)) < 1e-6,
          "the buried Worm coasts toward its original strike even if the flower moves and hides");
    gap = next_gap;
  }
  check(surfaced, "a Worm surfaces after its underground windup");
  if (!surfaced) return;
  check(instance->elapsed() - started >= 2 && instance->elapsed() - waiting_at >= 1 - 1e-7,
        "the Worm stays buried at least two seconds and winds up at least one second after arrival");
  check((instance->view(worm)->effect_flags & 8) == 0,
        "surfacing clears the native underground flag");
  const auto position = instance->bodies().find(worm)->position;
  check((surface_position - committed_position).length() < .05,
        "a Worm surfaces at the committed target position");
  instance->profile(flower)->status.burrow_until = instance->elapsed() + 3;
  step(*instance, 8);
  check((instance->bodies().find(worm)->position - position).length() < 1e-7 &&
            (instance->view(worm)->effect_flags & 8) == 0,
        "a surfaced Worm remains still when its target hides");
  step(*instance, 21);
  check((instance->view(worm)->effect_flags & 8) == 0,
        "the Worm remains above ground for the recorded 1.5 second window");
  step(*instance, 2);
  check((instance->view(worm)->effect_flags & 8) != 0 &&
            events(*instance, "mob-burrow") > 0,
        "the Worm burrows again after its surface window");
  instance->profile(flower)->status.burrow_until = 0;
  bool repeated = false;
  for (int index = 0; index < 80 && !repeated; ++index) {
    step(*instance, 1);
    repeated = events(*instance, "mob-surface") != 0;
  }
  check(repeated, "the Worm repeats its move, wait, surface and burrow cycle");
}

void buried_worm_does_not_attract_petals() {
  auto empty = calibration_world();
  auto buried = calibration_world();
  auto surface = calibration_world();
  for (auto* instance : {empty.get(), buried.get(), surface.get()}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::basic, w::Rarity::common};
    instance->enqueue_loadout(core::AccountId(1), loadout);
    step(*instance, 1);
    // Start on the normal orbit so the ground-level control is in range of
    // both the actual petal and its orbit point from the first comparison tick.
    const auto state = instance->petal_states().front();
    const auto center = instance->bodies().find(player(*instance).body)->position;
    instance->bodies().find(state.entity)->position = center +
        core::Vec2{std::cos(state.phase), std::sin(state.phase)} * instance->combat_rules().neutral_radius;
    instance->profile(state.entity)->orbit_velocity = {};
  }
  const auto prepare = [](w::WorldInstance& instance, w::Mob kind) {
    const auto center = instance.bodies().find(player(instance).body)->position;
    const auto phase = instance.petal_states().front().phase;
    const auto mob = instance.spawn_mob(kind, center +
        core::Vec2{std::cos(phase), std::sin(phase)} * (instance.combat_rules().neutral_radius + 35),
        30, 1e9);
    instance.profile(mob)->damage = 0;
    instance.profile(mob)->status.shock_until = instance.elapsed() + 100;
  };
  prepare(*buried, w::Mob::worm);
  prepare(*surface, w::Mob::rock);
  bool attracted = false;
  for (int tick = 0; tick < 10; ++tick) {
    for (auto* instance : {empty.get(), buried.get(), surface.get()}) step(*instance, 1);
    const auto position = [](const w::WorldInstance& instance) {
      return instance.bodies().find(instance.petal_states().front().entity)->position;
    };
    check((position(*empty) - position(*buried)).length() < 1e-7,
          "a buried Worm must not change a petal's orbit, including its first AI tick");
    attracted |= (position(*empty) - position(*surface)).length() > 1;
  }
  check(attracted, "the same petal is attracted to a ground-level mob as a positive control");
}

void hornet_tracks_flower_without_strafing() {
  for (const double dt : {.01, .05}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    const auto flower = player(*instance).body;
    const core::Vec2 start{3120, 3000};
    const auto mob = instance->spawn_mob_from_catalog(w::Mob::hornet, w::Rarity::common, start);
    for (int tick = 0; tick < std::lround(.25 / dt); ++tick) {
      instance->step(dt);
    }
    check((instance->bodies().find(mob)->position - start).length() < 1e-8,
          "a locked Hornet brakes in its hover band instead of strafing around the flower");
    instance->bodies().find(flower)->position = start - core::Vec2{80, 0};
    for (int tick = 0; tick < std::lround(.15 / dt); ++tick) {
      instance->step(dt);
      const auto* body = instance->bodies().find(mob);
      check(body->facing.x < -.999999 && std::abs(body->position.y - start.y) < 1e-8,
            "a nearby Hornet keeps its head on the flower without lateral movement");
    }
    check((instance->bodies().find(mob)->position - start).length() < 1e-8,
          "a flower approaching the Hornet does not cause active retreat");
    instance->bodies().find(flower)->position =
        instance->bodies().find(mob)->position - core::Vec2{0, 200};
    for (int tick = 0; tick < std::lround(.15 / dt); ++tick) {
      instance->step(dt);
      const auto* body = instance->bodies().find(mob);
      const auto toward =
          core::normalized_or(instance->bodies().find(flower)->position - body->position, {}, 1e-9);
      check(body->facing.dot(toward) > .999999,
            "target tracking follows the flower after it moves sideways");
    }
    check(events(*instance, "mob-shot-windup") == 0,
          "normal head tracking is checked before the separate rear-facing firing windup");
  }
}

void hornet_prediction_and_recoil() {
  for (const auto rarity : {w::Rarity::rare, w::Rarity::epic}) {
    auto instance = calibration_world();
    const auto mob = instance->spawn_mob_from_catalog(w::Mob::hornet, rarity, {3400, 3000});
    const auto flower = player(*instance).body;
    instance->profile(flower)->health = instance->profile(flower)->max_health = 1e9;
    step(*instance, 1);
    core::EntityId mounted;
    for (const auto& entity : instance->visible_entities()) {
      if (entity.projectile_source != mob) {
        continue;
      }
      mounted = entity.id;
      const double radius = instance->profile(mob)->radius;
      check(entity.native_projectile_type == 2 && entity.projectile_attached &&
                std::abs(entity.radius - radius * 11 / 30) < 1e-8 &&
                std::abs(entity.projectile_offset.x + radius * 2 / 3) < 1e-8,
            "a new Hornet tail is a source-linked native missile inside the abdomen");
    }
    check(mounted.valid(), "Hornet mounts its missile before attacking");
    step(*instance, 1);
    check(instance->view(mounted) &&
              std::abs(instance->view(mounted)->projectile_offset.x +
                       instance->profile(mob)->radius * 47 / 30) < 1e-8,
          "the same missile extends to its full rear offset on the next tick");
    const double damaged_health = instance->profile(mounted)->health * .5;
    instance->profile(mounted)->health = damaged_health;
    core::Vec2 locked;
    double lock_time = 0;
    bool checked = false;
    for (int tick = 0; tick < 50 && !checked; ++tick) {
      if (lock_time > 0) {
        instance->bodies().find(flower)->position = {1000, 1000};
      } else {
        instance->bodies().find(flower)->position.y += 5;
      }
      step(*instance, 1);
      if (lock_time == 0 && events(*instance, "mob-shot-windup") > 0) {
        lock_time = instance->elapsed();
        locked = instance->bodies().find(mob)->facing * -1;
        const auto offset =
            instance->bodies().find(flower)->position - instance->bodies().find(mob)->position;
        core::Vec2 expected = offset;
        if (rarity == w::Rarity::epic) {
          const core::Vec2 velocity{0, 100};
          const double a = velocity.squared_length() - 800 * 800;
          const double b = 2 * offset.dot(velocity);
          const double lead = (-b - std::sqrt(b * b - 4 * a * offset.squared_length())) / (2 * a);
          expected += velocity * lead;
        }
        check(
            locked.dot(core::normalized_or(expected, {}, 1e-9)) > .999999,
            "Epic intercepts with fitted prediction speed800 at windup start; Rare aims directly");
        check(instance->view(mounted)->projectile_attached && events(*instance, "mob-attack") == 0,
              "turning starts a visible windup with the original missile still attached");
      }
      if (lock_time == 0) {
        continue;
      }
      check(instance->bodies().find(mob)->facing.dot(locked) < -.999999,
            "Hornet holds the locked direction when the target reverses during windup");
      const auto* shot = instance->profile(mounted);
      if (!shot || shot->projectile_attached) {
        continue;
      }
      check(instance->elapsed() - lock_time >= .299 && instance->elapsed() - lock_time <= .351,
            "the same missile detaches after about0.3s of windup");
      const double retention = std::pow(.992, 50);
      check(core::normalized_or(shot->velocity, {}, 1e-9).dot(locked) > .999999 &&
                std::abs(shot->velocity.length() - (600 + 1400 * retention)) < 1e-6,
            "release preserves locked aim and the native2000-to600 launch decay");
      check(std::abs(instance->profile(mob)->knockback.dot(locked) + 400 * retention) < 1e-6,
            "the clean Hornet firing recoil impulse is400 away from its projectile");
      step(*instance, 1);
      check(std::abs(instance->profile(mob)->knockback.dot(locked) + 400 * retention * retention) < 1e-6 &&
                instance->bodies().find(mob)->facing.dot(locked) < -.999999,
            "recoil follows native damping while the rear-facing hold continues after release");
      const auto& rules = *content_catalog()->mob(w::Mob::hornet).rarities[rarity];
      check(shot->max_health == rules.attributes.at("missile_health"),
            "Hornet missiles preserve their exported HP");
      check(shot->health == damaged_health,
            "launching a damaged mounted missile preserves its remaining durability");
      instance->bodies().find(flower)->position = {1000, 1000};
      step(*instance, 9);
      check(instance->profile(mounted) && instance->profile(mounted)->velocity.length() > 600 &&
                instance->profile(mounted)->velocity.length() < 630,
            "released missile velocity decays toward600 instead of remaining at launch speed");
      step(*instance, 2);
      bool reloaded = false;
      for (const auto& entity : instance->visible_entities()) {
        if (entity.projectile_source == mob && entity.id != mounted && entity.projectile_attached) {
          reloaded = true;
        }
      }
      check(reloaded, "Hornet reloads a new tail handle after the0.5s threshold");
      checked = true;
    }
    check(checked, "Hornet completes its recording-derived firing lifecycle");
  }
}

void dandelion_finite_spiral_and_death_burst() {
  for (const unsigned scenario : {0u, 1u, 2u}) {
    const bool early_death = scenario != 0;
    auto instance = calibration_world();
    const auto flower = player(*instance).body;
    instance->profile(flower)->health = instance->profile(flower)->max_health = 1e9;
    const core::Vec2 position{3400, 3000};
    const auto dandelion = instance->spawn_mob_from_catalog(w::Mob::dandelion,
                                                           w::Rarity::common, position);
    instance->profile(dandelion)->health = instance->profile(dandelion)->max_health = 1e9;
    step(*instance, 1);
    std::vector<core::EntityId> seeds;
    for (const auto& entity : instance->visible_entities()) {
      if (entity.projectile_source != dandelion || entity.native_projectile_type != 1) continue;
      seeds.push_back(entity.id);
      check(entity.projectile_attached && std::abs(entity.projectile_offset.length() - 54) < 1e-8 &&
                std::abs(entity.radius - 10.8) < 1e-8,
            "Dandelion begins with recorded native attached seed geometry");
    }
    check(seeds.size() == 10, "Dandelion has a finite ten-seed budget");
    const core::Vec2 moved = position + core::Vec2{20, 0};
    instance->bodies().find(dandelion)->position = moved;
    instance->bodies().find(dandelion)->facing = {0, 1};
    step(*instance, 1);
    for (const auto seed : seeds) {
      const auto entity = instance->view(seed);
      const auto offset = entity->projectile_offset;
      check((entity->position - moved - core::Vec2{-offset.y, offset.x}).length() < 1e-8,
            "attached seeds follow the source's actual transform");
    }
    std::size_t expected = seeds.size();
    if (scenario == 2) {
      const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Seed interceptor",
                                              instance->view(seeds.front())->position, 1, 100,
                                              player(*instance).account, player(*instance).life);
      instance->profile(hit)->damage = 100;
      instance->profile(hit)->lifetime = 1;
      step(*instance, 1);
      --expected;
      instance->erase_entity(hit);
      check(!instance->view(seeds.front()),
            "a genuinely hit attached seed is destroyed and cannot regrow");
    }
    const auto hit =
        instance->spawn_entity(w::EntityKind::projectile, "Dandelion provoker", moved, 4, 100,
                               player(*instance).account, player(*instance).life);
    instance->profile(hit)->damage = 5;
    instance->profile(hit)->lifetime = 1;
    step(*instance, 1);
    instance->erase_entity(hit);
    check(events(*instance, "mob-attack") == 0, "damage arms the spiral for the following AI tick");
    step(*instance, 1);
    const auto first = seeds[scenario == 2 ? 1 : 0];
    const auto* shot = instance->profile(first);
    check(shot && !shot->projectile_attached && events(*instance, "mob-attack") == 1,
          "the spiral starts at slot0 and skips destroyed slots within the same interval");
    if (shot) {
      check(shot->velocity.length() > 300 && shot->velocity.length() < 420,
            "Dandelion seeds accelerate from the fitted300 toward measured600");
      if (scenario != 2) {
        check(shot->velocity.y > 300 && std::abs(shot->velocity.x) < 1e-7,
              "the first seed uses local slot0 rather than selecting a target-facing slot");
      }
    }
    instance->bodies().find(flower)->position = {2200, 3000};
    instance->profile(flower)->invisible = true;
    step(*instance, 3);
    check(events(*instance, "mob-attack") == 1, "the next seed waits the0.2s cadence");
    step(*instance, 1);
    check(events(*instance, "mob-attack") == 2,
          "the spiral continues at0.2s after the attacker is lost");
    if (early_death) {
      instance->profile(dandelion)->health = 0;
      step(*instance, 1);
      check(events(*instance, "mob-attack") == expected,
            "death releases all surviving seeds once without restoring destroyed slots");
      for (const auto& entity : instance->visible_entities()) {
        if (entity.projectile_source != dandelion || entity.native_projectile_type != 1) continue;
        check(!entity.projectile_attached && std::ranges::find(seeds, entity.id) != seeds.end(),
              "the death burst reuses each surviving native seed handle");
      }
    } else {
      step(*instance, 100);
      check(events(*instance, "mob-attack") == expected,
            "the autonomous finite volley cannot regrow into unlimited missiles");
    }
  }
}

void dandelion_seeds_take_contact_damage() {
  auto instance = calibration_world();
  instance->enqueue_loadout(player(*instance).account, {});
  step(*instance, 1);
  const auto flower = player(*instance).body;
  const core::Vec2 centre{3400, 3000};
  const auto plant =
      instance->spawn_mob_from_catalog(w::Mob::dandelion, w::Rarity::unusual, centre);
  step(*instance, 1);
  std::vector<core::EntityId> seeds;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.projectile_source == plant && entity.projectile_attached) {
      seeds.push_back(entity.id);
    }
  }
  check(seeds.size() == 10, "the contact test uses real native Dandelion seed entities");
  if (seeds.size() != 10) {
    return;
  }
  const auto seed = seeds.front();
  const auto seed_position = instance->view(seed)->position;
  const double body_health = instance->profile(plant)->health;
  const double seed_health = instance->profile(seed)->health;
  const auto hit =
      instance->spawn_entity(w::EntityKind::projectile, "Seed damage", seed_position, 1, 100,
                             player(*instance).account, player(*instance).life);
  instance->profile(hit)->damage = 5;
  instance->profile(hit)->lifetime = 1;
  step(*instance, 1);
  check(
      !instance->profile(hit) && instance->profile(seed) &&
          std::abs(instance->profile(seed)->health - (seed_health - 5)) < 1e-8 &&
          instance->view(seed)->projectile_attached,
      "a nonlethal projectile hit damages the attached seed's own HP and consumes the interceptor");
  check(instance->profile(plant)->health == body_health && events(*instance, "mob-attack") == 0,
        "hitting a seed neither damages the body nor arms its spiral");

  const double orbit = instance->combat_rules().neutral_radius;
  instance->bodies().find(flower)->position = seed_position + core::Vec2{orbit, 0};
  instance->spawn_petal_from_catalog(player(*instance).life, w::Petal::basic, w::Rarity::common,
                                     instance->bodies().find(flower)->position, orbit,
                                     std::acos(-1.0));
  step(*instance, 1);
  check(!instance->profile(seed), "a normal orbiting Basic petal can destroy an attached seed");
  check(instance->profile(plant)->health == body_health && events(*instance, "mob-attack") == 0,
        "destroying the outer seed leaves the undamaged body idle");

  instance->bodies().find(flower)->position = {3000, 3000};
  const auto provoker =
      instance->spawn_entity(w::EntityKind::projectile, "Body damage", centre, 1, 100,
                             player(*instance).account, player(*instance).life);
  instance->profile(provoker)->damage = 5;
  instance->profile(provoker)->lifetime = 1;
  step(*instance, 2);
  const auto released = seeds[1];
  check(instance->profile(released) && !instance->view(released)->projectile_attached,
        "the finite volley skips the destroyed slot and releases the next surviving handle");
  if (!instance->profile(released)) {
    return;
  }
  const double wounded_body_health = instance->profile(plant)->health;
  const auto interceptor = instance->spawn_entity(
      w::EntityKind::projectile, "Flying seed damage", instance->view(released)->position, 1, 100,
      player(*instance).account, player(*instance).life);
  instance->profile(interceptor)->damage = 100;
  instance->profile(interceptor)->lifetime = 1;
  step(*instance, 1);
  check(!instance->profile(released) && !instance->profile(interceptor),
        "a seed remains individually damageable after detaching and flying");
  check(instance->profile(plant)->health == wounded_body_health,
        "intercepting a flying seed does not redirect damage to its source body");
}

void garden_spider_weaving_and_speed() {
  auto instance = calibration_world();
  const auto flower = player(*instance).body;
  instance->profile(flower)->health = instance->profile(flower)->max_health = 1e9;
  instance->bodies().find(flower)->position = {1000, 3000};
  const auto spider =
      instance->spawn_mob_from_catalog(w::Mob::spider, w::Rarity::legendary, {5000, 3000});
  step(*instance, 10);
  check(events(*instance, "ground-petal") == 0, "an idle moving Legendary Spider does not weave");
  // At 2000 units the first acquisition attempt runs on the spider's parity.
  if ((instance->tick() + 1) % 2 != spider.slot % 2) step(*instance, 1);
  instance->bodies().find(flower)->position =
      instance->bodies().find(spider)->position - core::Vec2{2000, 0};
  step(*instance, 1);
  check((instance->view(spider)->mob_state & 1) != 0 && events(*instance, "ground-petal") == 1,
        "Legendary Spider weaves on its first alerted tick at the larger fitted sight range");
  core::EntityId first_web;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.native_web) {
      first_web = entity.id;
    }
  }
  const double born = instance->elapsed();
  step(*instance, 10);
  check(events(*instance, "ground-petal") == 1, "the web trail waits about0.6s");
  step(*instance, 3);
  check(events(*instance, "ground-petal") == 2, "the alerted web trail resumes after about0.6s");
  instance->profile(flower)->invisible = true;
  while (instance->elapsed() < born + 9.85) {
    step(*instance, 1);
  }
  check(instance->profile(first_web) != nullptr, "ordinary Spider web survives nearly10s");
  while (instance->elapsed() < born + 10.1) {
    step(*instance, 1);
  }
  check(!instance->profile(first_web) && events(*instance, "ground-petal") == 2,
        "ordinary web expires at10s and a Spider that lost its target stops weaving");

  for (const auto rarity : {w::Rarity::epic, w::Rarity::legendary}) {
    for (const double dt : {.01, .05}) {
      auto moving = calibration_world();
      const auto mob = moving->spawn_mob_from_catalog(w::Mob::spider, rarity, {4000, 3000});
      for (int tick = 0; tick < static_cast<int>(.5 / dt); ++tick) {
        moving->step(dt);
      }
      const auto warm = moving->bodies().find(mob)->position;
      for (int tick = 0; tick < static_cast<int>(.4 / dt); ++tick) {
        moving->step(dt);
      }
      const double speed = (moving->bodies().find(mob)->position - warm).length() / .4;
      const double expected = rarity == w::Rarity::epic ? 288 : 360;
      check(std::abs(speed - expected) < 1,
            "Spider sustains288 through Epic and360 from Legendary across step sizes");
    }
  }
}

void spider_web_continuous_slow() {
  for (const double dt : {0.01, 0.05}) {
    for (int scenario = 0; scenario < 3; ++scenario) {
      auto instance = calibration_world();
      const auto flower = player(*instance).body;
      const auto life = player(*instance).life;
      instance->enqueue_loadout(player(*instance).account, {});
      std::vector<core::EntityId> spiders;
      spiders.push_back(instance->spawn_mob_from_catalog(
          w::Mob::spider, scenario == 2 ? w::Rarity::mythic : w::Rarity::legendary, {4000, 3000}));
      if (scenario != 0) {
        spiders.push_back(
            instance->spawn_mob_from_catalog(w::Mob::spider, w::Rarity::legendary, {4000, 3000}));
      }
      instance->step(dt);
      std::vector<core::EntityId> webs;
      for (const auto& entity : instance->visible_entities()) {
        if (entity.native_web) {
          webs.push_back(entity.id);
        }
      }
      check(webs.size() == spiders.size(), "alerted Spiders generate the movement test webs");
      if (webs.empty()) {
        continue;
      }
      for (const auto spider : spiders) {
        instance->erase_entity(spider);
      }
      const auto center = instance->bodies().find(webs.front())->position;
      instance->bodies().find(flower)->position = center;
      instance->step(dt);
      // Spider-Web captures Legendary and Mythic trails at about 30% of the
      // flower's normal speed. Overlapping trails do not multiply this slow.
      const double expected = 312.5 * 0.3;
      std::uint32_t sequence{};
      const auto move = [&](double angle) {
        const auto before = instance->bodies().find(flower)->position;
        instance->enqueue_input(core::ConnectionId(1), life,
                                {++sequence, sim::input_baseline_bit, angle, 100.0, 255, 1});
        instance->step(dt);
        return (instance->bodies().find(flower)->position - before).length() / dt;
      };
      double minimum = 312.5, maximum = 0;
      for (int tick = 0; tick < static_cast<int>(2 / dt); ++tick) {
        // Walk back and forth while continuously touching real Spider webs.
        const double speed = move(tick % 2 == 0 ? 0 : std::numbers::pi);
        minimum = std::min(minimum, speed);
        maximum = std::max(maximum, speed);
      }
      check(std::abs(minimum - expected) < 1e-6 && std::abs(maximum - expected) < 1e-6,
            "walking inside single/overlapping Spider webs stays at " + std::to_string(expected) +
                ", observed " + std::to_string(minimum) + ".." + std::to_string(maximum) +
                " at dt=" + std::to_string(dt) + " scenario=" + std::to_string(scenario));

      double radius = 0;
      for (const auto web : webs) {
        const auto* patch = instance->profile(web);
        radius = std::max(radius, (instance->bodies().find(web)->position - center).length() +
                                      std::max(patch->radius, patch->effect_radius));
      }
      radius += instance->profile(flower)->radius;
      for (int tick = 0; tick < static_cast<int>(6 / dt) &&
                         (instance->bodies().find(flower)->position - center).length() <= radius;
           ++tick) {
        move(0);
      }
      check((instance->bodies().find(flower)->position - center).length() > radius,
            "walking crosses the Spider web boundary");
      check(std::abs(move(0) - 312.5) < 1e-6,
            "walking returns to normal speed on the next step outside all Spider webs");
      check(instance->profile(flower)->status.web_slow_factor == 1,
            "leaving a web clears its contact slow without a residual timer");
    }
  }
}

void garden_ant_hole_births_home_and_no_impulse() {
  auto instance = calibration_world();
  const core::Vec2 centre{4200, 3000};
  const auto hole = instance->spawn_mob_from_catalog(w::Mob::ant_hole, w::Rarity::unusual, centre);
  step(*instance, 1);
  const auto initial_events = instance->events();
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind == w::EntityKind::mob && entity.id != hole) {
      check((entity.position - centre).length() < 1e-8,
            "the first birth snapshot preserves exact centre overlap");
    }
  }
  for (const auto& event : initial_events) {
    if (event.template is<florr::world::event::MobSummon>()) {
      check((event.position - centre).length() < 1e-8,
            "each initial Ant Hole birth is at the exact centre");
    }
  }
  instance->profile(hole)->health = instance->profile(hole)->max_health * (108.0 / 255);
  step(*instance, 1);
  check(mobs_of_kind(*instance, w::Mob::ant_baby) == 5 &&
            mobs_of_kind(*instance, w::Mob::ant_worker) == 8 &&
            mobs_of_kind(*instance, w::Mob::ant_soldier) == 9,
        "the fitted lifetime HP curves reproduce the recorded108/255 wave");
  bool same = false, lower = false;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind != w::EntityKind::mob || entity.id == hole) {
      continue;
    }
    same |= entity.rarity == w::Rarity::unusual;
    lower |= entity.rarity == w::Rarity::common;
  }
  check(same && lower, "hole-born ordinary ants include both parent rarity and one lower");
  for (const auto& event : instance->events()) {
    if (event.template is<florr::world::event::MobSummon>()) {
      check((event.position - centre).length() < 1e-8,
            "damage waves also spawn at the exact hole centre before ant-ant separation");
    }
  }
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind == w::EntityKind::mob && entity.id != hole) {
      instance->erase_entity(entity.id);
    }
  }
  // Equal positions, no player control, and zero body damage isolate the
  // overlap/impulse path from ordinary movement and ant births.
  const auto flower = player(*instance).body;
  instance->bodies().find(flower)->position = centre + core::Vec2{10, 0};
  instance->profile(flower)->damage = 50;
  instance->profile(hole)->armor = 0;
  instance->profile(hole)->damage = 0;
  const double hp = instance->profile(hole)->health;
  step(*instance, 1);
  check(std::abs((instance->bodies().find(flower)->position - centre).length() -
                 instance->profile(hole)->radius - instance->profile(flower)->radius) < 1e-8 &&
            (instance->bodies().find(hole)->position - centre).length() < 1e-8 &&
            instance->profile(hole)->knockback.length() < 1e-8,
        "Ant Hole blocks the flower at the radius sum while remaining fixed");
  check(instance->profile(hole)->health < hp,
        "Ant Hole body collision preserves its contact damage hitbox");
  instance->bodies().find(flower)->position = {3000, 3000};
  const auto unrelated = instance->spawn_mob_from_catalog(w::Mob::hornet,
      w::Rarity::rare, centre + core::Vec2{10, 0});
  instance->profile(unrelated)->status.shock_until = instance->elapsed() + 1;
  step(*instance, 1);
  check((instance->bodies().find(unrelated)->position - centre).length() < 11 &&
            instance->profile(unrelated)->knockback.length() < 1e-8,
        "an unrelated wild Hornet shares the hole faction and passes through its body");

  for (const auto kind : {w::Mob::ant_baby, w::Mob::ant_worker}) {
    auto home = calibration_world();
    home->bodies().find(player(*home).body)->position = centre + core::Vec2{300, 700};
    const auto parent = home->spawn_mob_from_catalog(w::Mob::ant_hole, w::Rarity::common, centre);
    step(*home, 1);
    core::EntityId child;
    for (const auto& entity : home->visible_entities()) {
      if (entity.kind != w::EntityKind::mob || entity.id == parent) {
        continue;
      }
      if (entity.mob == kind && !child.valid()) {
        child = entity.id;
      } else {
        home->erase_entity(entity.id);
      }
    }
    check(child.valid(), "the test retains one genuine hole-born ant");
    if (!child.valid()) {
      continue;
    }
    home->profile(child)->knockback = {};
    const double threshold = 500 + home->profile(parent)->radius + home->profile(child)->radius;
    home->bodies().find(child)->position = centre + core::Vec2{threshold + 1, 0};
    step(*home, 10);
    const auto warm = home->bodies().find(child)->position;
    step(*home, 8);
    const auto after = home->bodies().find(child)->position;
    check(std::abs((warm.x - after.x) / .4 - 300) < 1 && home->view(child)->mob_state == 0,
          "passive hole-born Baby/Worker return at300 after exceeding a500 surface gap");
    home->bodies().find(child)->position = centre + core::Vec2{30, 0};
    step(*home, 1);
    check(home->profile(child)->knockback.length() < 1e-8 &&
              (home->bodies().find(child)->position - centre).length() < 30,
          "returning ants enter the hole without colliding with its body");
  }
}

void garden_bee_chase_and_retention() {
  auto instance = calibration_world();
  const auto flower = player(*instance).body;
  instance->profile(flower)->health = instance->profile(flower)->max_health = 1e9;
  const auto bee = instance->spawn_mob_from_catalog(w::Mob::bee, w::Rarity::mythic, {5400, 3000});
  step(*instance, 8);
  check(instance->view(bee)->mob_state == 0, "a nearby unprovoked high-rarity Bee remains neutral");
  const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Bee provoker",
                                          instance->bodies().find(bee)->position, 1, 100,
                                          player(*instance).account, player(*instance).life);
  instance->profile(hit)->damage = 1000;
  instance->profile(hit)->lifetime = 1;
  step(*instance, 1);
  instance->erase_entity(hit);
  double peak = 0, side_min = 1e9, side_max = -1e9;
  double angle_min = 1e9, angle_max = -1e9, heading_lag = 0;
  for (int tick = 0; tick < 150; ++tick) {
    // Keep the provoker outside sight for longer than the generic6s memory,
    // while keeping the moving Bee away from map walls and body contacts.
    instance->bodies().find(bee)->position = {5400, 3000};
    instance->bodies().find(flower)->position = {3000, 3000};
    step(*instance, 1);
    const auto delta = instance->bodies().find(bee)->position - core::Vec2{5400, 3000};
    if (tick > 20) {
      peak = std::max(peak, delta.length() / .05);
      side_min = std::min(side_min, delta.y / .05);
      side_max = std::max(side_max, delta.y / .05);
      const auto facing = instance->bodies().find(bee)->facing;
      const double angle = std::atan2(-facing.y, -facing.x);
      angle_min = std::min(angle_min, angle);
      angle_max = std::max(angle_max, angle);
      heading_lag = std::max(
          heading_lag,
          std::abs(std::atan2(facing.x * delta.y - facing.y * delta.x, facing.dot(delta))));
    }
  }
  check(peak > 450 && peak <= 500 && side_min < -100 && side_max > 100,
        "the500 fitted Bee drive produces fast pursuit with alternating lateral motion");
  check(angle_min < -1.25 && angle_max > 1.25 && angle_min >= -1.301 && angle_max <= 1.301 &&
            heading_lag > .15,
        "Bee heads sweep about1.3rad to either side and lead the inertial movement direction");
  check((instance->view(bee)->mob_state & 1) != 0,
        "a provoked Bee keeps its living target beyond the generic sight-memory timeout");
  instance->profile(flower)->invisible = true;
  step(*instance, 1);
  check(instance->view(bee)->mob_state == 0,
        "invalidating the provoking life clears Bee aggression");
}

void garden_neutral_rarity_and_motion() {
  for (const auto kind : {w::Mob::bee, w::Mob::ladybug, w::Mob::centipede}) {
    for (const auto rarity : {w::Rarity::common, w::Rarity::unusual, w::Rarity::rare,
                              w::Rarity::epic, w::Rarity::legendary}) {
      auto instance = calibration_world();
      instance->enqueue_loadout(player(*instance).account, {});
      step(*instance, 1);
      const auto flower = player(*instance).body;
      instance->bodies().find(flower)->position = {5300, 3000};
      const auto mob = instance->spawn_mob_from_catalog(kind, rarity, {4300, 3000});
      instance->profile(mob)->armor = 0;
      step(*instance, 20);
      check(instance->view(mob)->mob_state == 0,
            "unprovoked Garden Bee/Ladybug/Centipede does not acquire a nearby flower");
      const double health = instance->profile(mob)->health;
      const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Garden provoker",
                                              instance->bodies().find(mob)->position, 1, 1000,
                                              player(*instance).account, player(*instance).life);
      instance->profile(hit)->damage = 1;
      instance->profile(hit)->lifetime = 1;
      step(*instance, 1);
      instance->erase_entity(hit);
      check(instance->profile(mob) && instance->profile(mob)->health < health,
            "the rarity gate is exercised by a real nonlethal hit");
      const bool retaliates =
          rarity >= (kind == w::Mob::centipede ? w::Rarity::epic : w::Rarity::rare);
      step(*instance, 16);
      check(((instance->view(mob)->mob_state & 1) != 0) == retaliates,
            "Bee/Ladybug retaliate at Rare+, Garden Centipede at Epic+");
      double peak = 0;
      for (int tick = 0; tick < 8; ++tick) {
        const auto before = instance->bodies().find(mob)->position;
        const auto target_direction =
            core::normalized_or(instance->bodies().find(flower)->position - before, {}, 1e-9);
        step(*instance, 1);
        peak = std::max(peak, (instance->bodies().find(mob)->position - before).length() / .05);
        if (retaliates && kind != w::Mob::bee) {
          check(instance->bodies().find(mob)->facing.dot(target_direction) > .999999,
                "direct retaliation faces the current flower before moving");
        }
      }
      if (retaliates) {
        check(kind == w::Mob::bee ? peak > 350 && peak <= 500 : std::abs(peak - 300) < .1,
              "provoked Bee uses the500 drive; Ladybug and Garden Centipede sustain300");
      } else {
        const double idle = kind == w::Mob::bee ? 125 : kind == w::Mob::ladybug ? 120 : 25;
        check(peak <= idle + .1, "low-rarity ordinary damage does not enable chase speed");
      }
    }
  }
}

void garden_centipede_cut_rarity_gate() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual, w::Rarity::rare, w::Rarity::epic,
                            w::Rarity::legendary}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    const auto flower = player(*instance).body;
    instance->bodies().find(flower)->position = {5900, 3000};
    const auto head = instance->spawn_mob_from_catalog(w::Mob::centipede, rarity, {4300, 3000});
    std::vector<core::EntityId> chain{head};
    while (chain.size() < 10) {
      const auto entities = instance->visible_entities();
      const auto next = std::ranges::find_if(entities, [&](const auto& entity) {
        return entity.segmented && entity.segment_leader == chain.back();
      });
      if (next == entities.end()) {
        break;
      }
      chain.push_back(next->id);
    }
    check(chain.size() == 10, "Garden Centipede has one head and nine linked bodies");
    if (chain.size() != 10) {
      continue;
    }
    const auto cut = chain[4], successor = chain[5];
    const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Garden chain cutter",
                                            instance->bodies().find(cut)->position, 1, 1000,
                                            player(*instance).account, player(*instance).life);
    instance->profile(hit)->damage = instance->profile(cut)->max_health * 2;
    instance->profile(hit)->lifetime = 1;
    step(*instance, 1);
    instance->erase_entity(hit);
    check(!instance->profile(cut) && instance->profile(successor) &&
              !instance->view(successor)->segment_leader.valid() &&
              instance->view(chain[6])->segment_leader == successor &&
              instance->view(chain[3])->segment_leader == chain[2],
          "a middle cut promotes only its direct successor and preserves both remaining chains");
    if (!instance->profile(successor)) {
      continue;
    }
    const auto split_facing = instance->bodies().find(successor)->facing;
    step(*instance, 1);
    if (rarity < w::Rarity::epic) {
      check(split_facing.dot(instance->bodies().find(successor)->facing) > std::cos(.067 * .05),
            "a passive promoted Garden head keeps its heading without a random reversal");
    }
    // The split/link assertion above uses the full production chain. Measure
    // the successor's own drive separately from collisions with the two tails.
    for (const auto segment : chain) {
      if (segment != successor) {
        instance->erase_entity(segment);
      }
    }
    instance->profile(successor)->knockback = {};
    instance->bodies().find(flower)->position = {5400, 4500};
    instance->bodies().find(successor)->position = {4300, 4500};
    step(*instance, 20);
    const auto before = instance->bodies().find(successor)->position;
    step(*instance, 1);
    const double speed = (instance->bodies().find(successor)->position - before).length() / .05;
    const bool retaliates = rarity >= w::Rarity::epic;
    check(
        ((instance->view(successor)->mob_state & 1) != 0) == retaliates &&
            std::abs(speed - (retaliates ? 300 : 25)) < .1,
        "cut-off Garden heads stay passive at25 below Epic and pursue their killer at300 above it: " +
            std::to_string(w::client_rarity(rarity)) + " speed=" + std::to_string(speed) +
            " state=" + std::to_string(instance->view(successor)->mob_state));
  }
}

void garden_centipede_slow_idle_curve() {
  auto instance = calibration_world();
  instance->enqueue_loadout(player(*instance).account, {});
  step(*instance, 1);
  const auto head =
      instance->spawn_mob_from_catalog(w::Mob::centipede, w::Rarity::rare, {3200, 3000});
  // Isolate the heading/drive from the chain's initial collision transients.
  for (const auto& entity : instance->visible_entities()) {
    if (entity.id != head && entity.segmented) {
      instance->erase_entity(entity.id);
    }
  }
  step(*instance, 1);
  double turn_min = 1e9, turn_max = -1e9, slowest = 1e9, fastest = 0;
  for (int tick = 0; tick < 1400; ++tick) {
    const auto before = *instance->bodies().find(head);
    instance->bodies().find(player(*instance).body)->position = before.position + core::Vec2{900, 0};
    step(*instance, 1);
    const auto after = *instance->bodies().find(head);
    const double turn =
        std::atan2(before.facing.x * after.facing.y - before.facing.y * after.facing.x,
                   before.facing.dot(after.facing)) /
        .05;
    turn_min = std::min(turn_min, turn);
    turn_max = std::max(turn_max, turn);
    const double speed = (after.position - before.position).length() / .05;
    slowest = std::min(slowest, speed);
    fastest = std::max(fastest, speed);
  }
  check(
      slowest > 24.9 && fastest < 25.1 && turn_min < -.05 && turn_max > .05 && turn_min > -.067 &&
          turn_max < .067,
      "passive Garden heads follow a continuous slow curve with no periodic pauses or abrupt turns: " +
          std::to_string(slowest) + ".." + std::to_string(fastest) +
          " turn=" + std::to_string(turn_min) + ".." + std::to_string(turn_max));
}

void bumble_continuous_sine_flight() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual, w::Rarity::legendary}) {
    auto instance = calibration_world();
    instance->bodies().find(player(*instance).body)->position = {4100, 3000};
    const auto bee = instance->spawn_mob_from_catalog(w::Mob::bumble_bee, rarity, {3200, 3000});
    step(*instance, 12);
    double angle_min = 1e9, angle_max = -1e9, slowest = 1e9, fastest = 0;
    int reversals = 0;
    double previous_turn = 0, angle = 0;
    for (int tick = 0; tick < 80; ++tick) {
      const auto before = *instance->bodies().find(bee);
      instance->bodies().find(player(*instance).body)->position = before.position + core::Vec2{900, 0};
      step(*instance, 1);
      const auto after = *instance->bodies().find(bee);
      const double speed = (after.position - before.position).length() / .05;
      slowest = std::min(slowest, speed);
      fastest = std::max(fastest, speed);
      const double turn =
          std::atan2(before.facing.x * after.facing.y - before.facing.y * after.facing.x,
                     before.facing.dot(after.facing));
      angle += turn;
      angle_min = std::min(angle_min, angle);
      angle_max = std::max(angle_max, angle);
      if (turn * previous_turn < 0) {
        ++reversals;
      }
      previous_turn = turn;
    }
    check(
        angle_max - angle_min > 1.18 && angle_max - angle_min <= 1.201 && reversals >= 3 &&
            reversals <= 4 && slowest > 370 && fastest <= 400,
        "Bumble Bee continuously swings about0.6rad at3rad/s with400 drive instead of random stops");
    const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Bumble provoker",
                                            instance->bodies().find(bee)->position, 1, 1000,
                                            player(*instance).account, player(*instance).life);
    instance->profile(hit)->damage = 1;
    instance->profile(hit)->lifetime = 1;
    step(*instance, 1);
    instance->erase_entity(hit);
    step(*instance, 1);
    check(instance->view(bee)->mob_state == 0, "ordinary damage leaves Bumble Bee passive");
  }
}

void super_mob_spin_attacks() {
  auto instance = calibration_world();
  const auto flower = player(*instance).body;
  instance->profile(flower)->health = instance->profile(flower)->max_health = 1e12;
  instance->profile(flower)->status.invulnerable_until = instance->elapsed() + 15;
  const auto mob = instance->spawn_mob_from_catalog(w::Mob::spider, w::Rarity::super, {3400, 3000});
  instance->profile(mob)->damage = 0;
  instance->profile(mob)->poison_on_hit = 0;
  step(*instance, 230);
  check(events(*instance, "mob-special-start") >= 1,
        "Super Spider starts a timed spin attack against its target");
  check(events(*instance, "mob-giant-web") == 1,
        "Super Spider spins three turns then drops one giant hostile web");
  bool giant = false;
  for (const auto& entity : instance->visible_entities()) {
    const auto* value = instance->profile(entity.id);
    if (value && value->petal == w::Petal::web && value->effect_radius >= 500) {
      giant = value->hostile;
    }
  }
  check(giant, "the giant Spider web has its own large radius and hostile allegiance");
}

void centipede_link_spacing() {
  for (const auto kind : {w::Mob::centipede, w::Mob::centipede_evil, w::Mob::centipede_desert,
                          w::Mob::centipede_hel}) {
    for (const auto rarity : {w::Rarity::common, w::Rarity::rare}) {
      auto world = calibration_world();
      const double scale = rarity == w::Rarity::common ? 1 : 1.5;
      world->enqueue_loadout(player(*world).account, {});
      step(*world, 1);
      world->bodies().find(player(*world).body)->position = {3950, 3300};
      const auto head = world->spawn_mob_from_catalog(kind, rarity, {3600, 3000});
      for (int tick = 0; tick < 10; ++tick) {
        int links = 0;
        bool varied = false;
        for (const auto& entity : world->visible_entities()) {
          if (!entity.segment_leader.valid()) continue;
          const auto* leader = world->bodies().find(entity.segment_leader);
          const auto offset = leader->position - entity.position;
          double spacing = 70 * scale;
          if (kind == w::Mob::centipede_hel) {
            const double previous_radius = world->profile(entity.segment_leader)->radius;
            varied |= previous_radius != entity.radius;
            spacing = (previous_radius + entity.radius) / 1.1;
            check(entity.radius >= 27.5 * scale && entity.radius <= 55 * scale,
                  "Hel Centipede segments use the recorded size range");
          } else {
            check(entity.radius == 38.5 * scale, "Centipede segments use the current radius");
          }
          check(entity.radius == entity.collision_radius && std::abs(offset.length() - spacing) < 1e-6,
                "Centipede links keep recorded spacing at spawn and through a turn");
          if (tick > 0) {
            check(offset.dot(entity.facing) > offset.length() - 1e-6,
                  "a Centipede body faces its predecessor even as the link compresses");
          }
          ++links;
        }
        check(links == 9, "every link in a ten-part Centipede is present");
        if (kind == w::Mob::centipede_hel) check(varied, "Hel sizes vary within a single chain");
        if (tick == 0) world->bodies().find(head)->position += core::Vec2{-12, 24};
        step(*world, 1);
      }
    }
  }
}

void centipede_follow_speed_and_rock_ejection() {
  auto chain = calibration_world();
  const auto head = chain->spawn_mob_from_catalog(w::Mob::centipede, w::Rarity::epic, {2600, 3000});
  chain->profile(head)->armor = 0;
  core::EntityId follower;
  double nearest = 1e9;
  for (const auto& entity : chain->visible_entities()) {
    const auto* value = chain->profile(entity.id);
    if (!value || !value->segment) continue;
    const double distance = (entity.position - chain->bodies().find(head)->position).length();
    if (distance < nearest) {
      nearest = distance;
      follower = entity.id;
    }
    check(value->max_health == chain->profile(head)->max_health &&
              value->damage == chain->profile(head)->damage,
          "Centipede body segments inherit the head's full health and contact damage");
  }
  check(follower.valid(), "the Centipede has a first following segment");
  if (follower.valid()) {
    const auto hit = chain->spawn_entity(w::EntityKind::projectile, "Centipede provoker",
        {2600, 3000}, 4, 100, player(*chain).account, player(*chain).life);
    chain->profile(hit)->damage = 20;
    chain->profile(hit)->lifetime = 1;
    chain->step(0.05);
    chain->erase_entity(hit);
    const auto initial_head = chain->bodies().find(head)->position;
    const auto initial_follower = chain->bodies().find(follower)->position;
    for (int tick = 0; tick < 40; ++tick) {
      chain->bodies().find(player(*chain).body)->position.x += 10;
      chain->step(0.05);
    }
    const auto head_position = chain->bodies().find(head)->position;
    const auto follower_position = chain->bodies().find(follower)->position;
    const double head_displacement = (head_position - initial_head).length();
    check(head_displacement > 100, "a provoked Epic Centipede sustains a chase");
    check((follower_position - initial_follower).length() > 0.8 * head_displacement &&
              (head_position - follower_position).length() < nearest + 30,
          "an intact body keeps pace with its chasing leader instead of lagging at 35 units/s");
  }

  auto rocks = calibration_world();
  const core::Vec2 position{4500, 3000};
  const auto parent = rocks->spawn_mob_from_catalog(w::Mob::rock, w::Rarity::super, position);
  rocks->profile(parent)->armor = 0;
  step(*rocks, 24);
  const auto hit = rocks->spawn_entity(w::EntityKind::projectile, "Rock provoker", position,
      4, 100, player(*rocks).account, player(*rocks).life);
  rocks->profile(hit)->damage = 20;
  rocks->profile(hit)->lifetime = 1;
  rocks->step(0.05);
  rocks->erase_entity(hit);
  rocks->step(0.05);
  bool ejected = false;
  for (const auto& entity : rocks->visible_entities()) {
    const auto* value = rocks->profile(entity.id);
    if (!value || value->mob != w::Mob::rock || entity.id == parent) continue;
    ejected = (value->rarity == w::Rarity::mythic || value->rarity == w::Rarity::ultra) &&
              value->knockback.length() > 300;
  }
  check(ejected, "damaged Super Rocks eject a moving Mythic/Ultra Rock body");
}

void bumble_pollen_properties() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::legendary}) {
    auto instance = calibration_world();
    const auto bee = instance->spawn_mob_from_catalog(w::Mob::bumble_bee, rarity, {3600, 3000});
    instance->profile(bee)->owner = player(*instance).account;
    instance->profile(bee)->owner_life = player(*instance).life;
    step(*instance, 12);
    bool checked = false;
    const auto& rules = *content_catalog()->mob(w::Mob::bumble_bee).rarities[rarity];
    for (const auto& entity : instance->visible_entities()) {
      const auto* value = instance->profile(entity.id);
      if (!value || value->petal != w::Petal::pollen || value->orbit) continue;
      check(value->radius == (rarity == w::Rarity::common ? 7 : 21),
            "Bumble Pollen uses recorded Common 7 / Legendary 21 radii");
      check(value->health == rules.attributes.at("pollen_health") &&
                value->damage == rules.attributes.at("pollen_damage"),
            "Bumble Pollen uses exported health and damage rather than one HP");
      check(!value->hostile && value->owner == player(*instance).account &&
                value->owner_life == player(*instance).life,
            "Bumble Pollen keeps its source mob's allegiance");
      check(value->native_projectile_type == 5 && value->projectile_source == bee,
            "Bumble Pollen uses its source-linked native client projectile renderer");
      checked = true;
    }
    check(checked, "a live Bumble Bee continuously creates real Pollen entities");
    step(*instance, 20);
    check(events(*instance, "ground-petal") >= 4,
          "Bumble Pollen follows the recorded approximately 0.32-second cadence");
  }

  auto spider = calibration_world();
  spider->spawn_mob_from_catalog(w::Mob::spider, w::Rarity::legendary, {3400, 3000});
  step(*spider, 12);
  bool measured_web = false;
  for (const auto& entity : spider->visible_entities()) {
    const auto* value = spider->profile(entity.id);
    if (value && value->petal == w::Petal::web && !value->orbit) {
      measured_web = value->hostile && std::abs(value->radius - 35.7) < 1e-6;
      check(value->native_web && value->projectile_source.valid(),
            "Spider webs use the source-linked native Web reader rather than a Web petal");
    }
  }
  check(measured_web, "Legendary Spider Web uses the recorded 35.7 radius");
}

void underground_target_selection() {
  for (const auto kind : {w::Mob::ant_soldier, w::Mob::worm}) {
    auto instance = calibration_world();
    instance->profile(player(*instance).body)->status.burrow_until = instance->elapsed() + 2;
    const auto mob = instance->spawn_mob_from_catalog(kind, w::Rarity::common, {3400, 3000});
    step(*instance, 4);
    check(instance->bodies().find(mob)->position.x > 3400,
          "burrowed flowers do not attract Soldier Ants or Worms");
  }
}

core::EntityId ground_honey(w::WorldInstance& instance, core::Vec2 position) {
  const auto entity = instance.spawn_entity(w::EntityKind::petal, "Honey", position, 10, 1e9,
                                             player(instance).account, player(instance).life);
  auto* honey = instance.profile(entity);
  honey->petal = w::Petal::honey;
  honey->rarity = w::Rarity::rare;
  honey->effect_radius = 600;
  return entity;
}

void honey_target_rules() {
  struct Case {
    w::Mob kind;
    w::Rarity rarity;
    bool attracted;
  };
  for (const auto test : {Case{w::Mob::ant_worker, w::Rarity::unusual, true},
                          Case{w::Mob::ant_worker, w::Rarity::rare, false},
                          Case{w::Mob::hornet, w::Rarity::common, false},
                          Case{w::Mob::bumble_bee, w::Rarity::common, false}}) {
    auto instance = calibration_world();
    auto control = calibration_world();
    instance->profile(player(*instance).body)->invisible = true;
    control->profile(player(*control).body)->invisible = true;
    ground_honey(*instance, {3800, 3000});
    const auto mob = instance->spawn_mob_from_catalog(test.kind, test.rarity, {4000, 3000});
    const auto baseline = control->spawn_mob_from_catalog(test.kind, test.rarity, {4000, 3000});
    instance->profile(mob)->damage = 0;
    control->profile(baseline)->damage = 0;
    step(*instance, 4);
    step(*control, 4);
    check(test.attracted ? instance->bodies().find(mob)->position.x < 4000
                         : (instance->bodies().find(mob)->position -
                            control->bodies().find(baseline)->position)
                                   .length() < 1e-9,
          "Rare Honey respects its exported Unusual mob cap and flying insect immunity");
  }

  auto instance = calibration_world();
  instance->profile(player(*instance).body)->invisible = true;
  auto honey = ground_honey(*instance, {3800, 3000});
  const auto worker = instance->spawn_mob_from_catalog(w::Mob::ant_worker, w::Rarity::common,
                                                        {4000, 3000});
  instance->profile(worker)->damage = 0;
  // Separate exposures to distinct Honey entities must accumulate. Hold the
  // Worker in range so collisions and wandering cannot shorten either sample.
  for (int tick = 0; tick < 62; ++tick) {
    instance->bodies().find(worker)->position = {4000, 3000};
    instance->step(0.05);
  }
  check(events(*instance, "mob-honey-immune") == 0,
        "a short Honey exposure does not grant immediate immunity");
  instance->erase_entity(honey);
  step(*instance, 10);
  honey = ground_honey(*instance, {3800, 3000});
  for (int tick = 0; tick < 65; ++tick) {
    instance->bodies().find(worker)->position = {4000, 3000};
    instance->step(0.05);
  }
  check(events(*instance, "mob-honey-immune") == 1,
        "Honey immunity follows cumulative exposure across different placed Honeys");
  instance->erase_entity(honey);
  const auto before = instance->bodies().find(worker)->position;
  instance->step(0.05);
  const auto after = instance->bodies().find(worker)->position;
  const auto heading = core::normalized_or(after - before, {1, 0}, 1e-9);
  ground_honey(*instance, after - heading * 200);
  step(*instance, 4);
  check((instance->bodies().find(worker)->position - after).dot(heading) >= -1e-6 &&
            events(*instance, "mob-honey-immune") == 1,
        "an immune Worker ignores a fresh Honey and immunity is recorded once");
}

void target_sight_memory() {
  auto instance = calibration_world();
  const auto flower = player(*instance).body;
  const auto soldier = instance->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common,
                                                         {3320, 3000});
  instance->profile(soldier)->damage = 0;
  step(*instance, 4);
  check((instance->view(soldier)->mob_state & 1) != 0,
        "a Soldier first acquires a visible flower inside its sight range");
  instance->bodies().find(flower)->position = {1000, 3000};
  // Keep the bodies outside sight throughout the local six-second memory
  // window; a pursuing Soldier would otherwise eventually catch up.
  for (int tick = 0; tick < 110; ++tick) {
    instance->bodies().find(soldier)->position = {3400, 3000};
    instance->step(0.05);
  }
  check(events(*instance, "mob-disengage") == 0,
        "leaving sight preserves a Soldier's target for the configured memory window");
  for (int tick = 0; tick < 20; ++tick) {
    instance->bodies().find(soldier)->position = {3400, 3000};
    instance->step(0.05);
  }
  check(events(*instance, "mob-disengage") == 1,
        "a Soldier loses its target after it remains outside sight");
  instance->bodies().find(flower)->position = {3000, 3000};
  instance->bodies().find(soldier)->position = {3320, 3000};
  step(*instance, 4);
  check((instance->view(soldier)->mob_state & 1) != 0,
        "a Soldier can acquire the flower again after sight returns");
}

void ant_hell_alert_distances() {
  // Adjacent healthy snapshots on either side of native state bit0, not motion onset.
  // Raw records and canvas locations: docs/recording/evidence/ant-hell-aggro.json.
  struct Bracket { w::Mob kind; w::Rarity rarity; double inside; double outside; };
  for (const auto bracket : {
           Bracket{w::Mob::ant_queen, w::Rarity::common, 448.787082, 457.506021},
           Bracket{w::Mob::ant_queen, w::Rarity::legendary, 1037.570292, 1057.863328},
           Bracket{w::Mob::worm, w::Rarity::common, 690.303875, 713.532592},
           Bracket{w::Mob::worm, w::Rarity::legendary, 1253.746602, 1260.354456}}) {
    for (const bool inside : {false, true}) {
      auto instance = calibration_world();
      const auto origin = instance->bodies().find(player(*instance).body)->position;
      const auto mob = instance->spawn_mob_from_catalog(
          bracket.kind, bracket.rarity,
          origin + core::Vec2{inside ? bracket.inside : bracket.outside, 0});
      instance->step(.01);
      check(((instance->view(mob)->mob_state & 1) != 0) == inside,
            "Ant-Hell Queen/Worm alert acquisition matches the recorded center-distance bracket");
    }
  }
}

void recorded_ant_hell_motion() {
  // Bracket the locally fitted sight range, using real sizes and the player radius.
  struct SightBracket { w::Rarity rarity; double inside; double outside; };
  for (const auto bracket : {SightBracket{w::Rarity::common, 340, 350},
                             SightBracket{w::Rarity::unusual, 400, 415},
                             SightBracket{w::Rarity::rare, 500, 515},
                             SightBracket{w::Rarity::epic, 620, 640}}) {
    for (const bool inside : {false, true}) {
      auto instance = calibration_world();
      const auto origin = instance->bodies().find(player(*instance).body)->position;
      const auto start = origin + core::Vec2{inside ? bracket.inside : bracket.outside, 0};
      const auto mob = instance->spawn_mob_from_catalog(w::Mob::ant_soldier, bracket.rarity, start);
      instance->step(0.05);
      const double dx = instance->bodies().find(mob)->position.x - start.x;
      check(inside ? dx < 0 : dx > 0,
            "recorded Soldier Ant sight range scales with its real body radius");
    }
  }

  for (const auto bracket : {SightBracket{w::Rarity::common, 1035, 1055},
                             SightBracket{w::Rarity::unusual, 1235, 1260},
                             SightBracket{w::Rarity::rare, 1540, 1570},
                             SightBracket{w::Rarity::epic, 1940, 1980}}) {
    for (const bool inside : {false, true}) {
      auto instance = calibration_world();
      const auto origin = instance->bodies().find(player(*instance).body)->position;
      const auto mob = instance->spawn_mob_from_catalog(w::Mob::spider, bracket.rarity,
          origin + core::Vec2{inside ? bracket.inside : bracket.outside, 0});
      // Sample a complete two-tick cycle without drifting across the sight boundary.
      instance->profile(mob)->status.slow_factor = 0;
      instance->profile(mob)->status.slow_until = 1;
      step(*instance, 2);
      const bool alerted = (instance->view(mob)->mob_state & 1) != 0;
      check(alerted == inside,
            "Garden-3 Spider acquisition brackets hold across Common through Epic");
    }
  }

  for (const auto rarity : {w::Rarity::common, w::Rarity::mythic}) {
    for (const double dt : {0.01, 0.05}) {
      auto instance = calibration_world();
      const auto body = player(*instance).body;
      const core::Vec2 start{3320, 3000};
      const auto mob = instance->spawn_mob_from_catalog(w::Mob::ant_soldier, rarity, start);
      instance->profile(mob)->damage = 0;
      instance->step(dt);
      // Acquire inside Common sight, then leave enough room to measure the
      // full speed without the larger Mythic soldier meeting the flower.
      instance->bodies().find(mob)->position = {3450, 3000};
      for (int tick = 0; tick < static_cast<int>(0.3 / dt + 0.5); ++tick) instance->step(dt);
      const auto warm = instance->bodies().find(mob)->position;
      for (int tick = 0; tick < static_cast<int>(0.5 / dt + 0.5); ++tick) instance->step(dt);
      const double displacement = (instance->bodies().find(mob)->position - warm).length();
      check(displacement > 147 && displacement < 151,
            "Common and Mythic soldiers sustain 300 units/s across simulation step sizes");
      check(instance->profile(body)->health > 0, "calibration stays outside body contact");
    }
  }

  auto neutral = calibration_world();
  const auto worker = neutral->spawn_mob_from_catalog(w::Mob::ant_worker, w::Rarity::common,
                                                       {3300, 3000});
  step(*neutral, 10);
  check(neutral->bodies().find(worker)->position.x > 3300,
        "an unprovoked Worker Ant continues wandering despite a nearby flower");

  auto summons = calibration_world();
  const auto beetle = summons->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::ultra,
                                                       {3600, 3000});
  summons->profile(beetle)->radius = 80;
  summons->profile(beetle)->display_radius = 80;
  summons->profile(beetle)->owner = player(*summons).account;
  summons->profile(beetle)->owner_life = player(*summons).life;
  summons->spawn_mob_from_catalog(w::Mob::digger, w::Rarity::common, {3400, 3000});
  const auto rock = summons->spawn_mob_from_catalog(w::Mob::rock, w::Rarity::common, {4000, 3000});
  step(*summons, 4);
  check(summons->bodies().find(beetle)->position.x > 3600,
        "a summoned Beetle chases hostile mobs while ignoring its owner and a closer NPC");
  summons->erase_entity(rock);
  const auto before_follow = summons->bodies().find(beetle)->position;
  step(*summons, 12);
  check(summons->bodies().find(beetle)->position.x > before_follow.x,
        "a summoned Beetle turns gradually toward its owner at 1.4 radians/s");
  step(*summons, 52);
  check(summons->bodies().find(beetle)->position.x < before_follow.x,
        "a summoned Beetle follows its owner after its hostile target disappears");

  auto bait = calibration_world();
  const auto soldier = bait->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common,
                                                     {3600, 3000});
  const auto ally = bait->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::common, {3900, 3000});
  bait->profile(ally)->owner = player(*bait).account;
  bait->profile(ally)->owner_life = player(*bait).life;
  step(*bait, 4);
  check(bait->bodies().find(soldier)->position.x > 3600,
        "wild soldiers can acquire friendly summoned mobs inside their sight range");
}

void oracle_combat_immunity_and_drift() {
  auto instance = calibration_world();
  auto control = calibration_world();
  for (auto* world : {instance.get(), control.get()}) {
    world->enqueue_loadout(core::AccountId(1), {});
    world->step(.05);
  }
  const core::Vec2 position{4000, 3000};
  // Special entities have no combat-stat rarity row in the original export.
  const auto oracle = instance->spawn_mob(w::Mob::oracle, position, 70, 1);
  const auto baseline = control->spawn_mob(w::Mob::oracle, position, 70, 1);
  const double health = instance->profile(oracle)->health;
  const auto flower = player(*instance).body;
  const auto projectile = [&](core::Vec2 point, bool chain = false) {
    const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Oracle immunity probe",
        point, 2, 1000, player(*instance).account, player(*instance).life);
    auto* value = instance->profile(hit);
    value->damage = chain ? 1 : 1e6;
    value->lifetime = 1;
    value->poison_on_hit = 100;
    value->poison_seconds = 10;
    value->slow_on_hit = .4;
    value->slow_seconds = 10;
    value->armor_debuff_on_hit = 100;
    value->armor_debuff_seconds = 10;
    value->heal_reduction_on_hit = 1;
    value->heal_reduction_seconds = 10;
    value->chain_bounces = chain ? 3 : 0;
    value->chain_damage = 10;
    return hit;
  };
  const auto hit = projectile(position);
  instance->profile(oracle)->knockback = {1000, 0};
  instance->bodies().find(flower)->position = position + core::Vec2{60, 0};
  instance->profile(flower)->status.invulnerable_until = 0;
  const double flower_health = instance->profile(flower)->health;
  instance->step(.05);
  control->step(.05);
  check(instance->profile(oracle) && instance->profile(oracle)->health == health &&
            events(*instance, "damage-blocked") > 0,
        "Oracle blocks a real lethal physical hit on its first tick");
  instance->erase_entity(hit);
  check((instance->bodies().find(oracle)->position -
         control->bodies().find(baseline)->position).length() < 1e-8 &&
            instance->profile(oracle)->knockback == core::Vec2{},
        "Oracle ignores external impulses and flower contact while retaining its own drift");
  check(instance->profile(flower)->health == flower_health && instance->profile(oracle)->damage == 0,
        "Oracle contact cannot hurt a flower");
  instance->bodies().find(flower)->position = {3000, 3000};
  for (const auto kind : {w::Petal::web, w::Petal::electric_web, w::Petal::pollen}) {
    const auto patch = instance->spawn_entity(w::EntityKind::petal, "Oracle ground effect probe",
        position, 150, 1000, player(*instance).account, player(*instance).life);
    auto* value = instance->profile(patch);
    value->petal = kind;
    value->effect_radius = 150;
    value->damage = 50;
    value->lifetime = instance->elapsed() + 10;
  }
  const auto rock = instance->spawn_mob_from_catalog(w::Mob::rock, w::Rarity::common,
                                                     position + core::Vec2{170, 0});
  instance->profile(rock)->armor = 0;
  const auto chain = projectile(instance->bodies().find(rock)->position, true);
  for (int tick = 0; tick < 12; ++tick) {
    instance->step(.05);
    control->step(.05);
  }
  instance->erase_entity(chain);
  const auto* value = instance->profile(oracle);
  check(value && value->health == health && value->status.poison_effects.empty() &&
            value->status.poison_dps == 0 && value->status.slow_until == 0 &&
            value->status.shock_until == 0 && value->status.armor_debuffs.empty() &&
            value->status.heal_reduction == 0,
        "Oracle rejects poison, Web, Electric Web, armor/heal debuffs and Lightning shock");
  check(events(*instance, "lightning-arc") > 0 &&
            std::ranges::none_of(instance->events(), [&](const auto& event) {
              return event.template is<florr::world::event::LightningArc>() && event.entity == oracle;
            }), "real Lightning arcs skip Oracle instead of consuming a chain bounce");
  check((instance->bodies().find(oracle)->position -
         control->bodies().find(baseline)->position).length() < 1e-8 &&
            (instance->bodies().find(oracle)->position - position).length() > 1,
        "Oracle autonomous drift continues unchanged during nearby combat and ground effects");
}

void centipede_split_targets_killer() {
  auto instance = calibration_world();
  instance->enqueue_loadout(core::AccountId(1), {});
  instance->enqueue_loadout(core::AccountId(2), {});
  instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  instance->step(.05);
  const auto a = player(*instance).body;
  const auto& b_player = *instance->players().find_account(core::AccountId(2));
  const auto b = b_player.body;
  instance->bodies().find(a)->position = {5000, 3000};
  instance->bodies().find(b)->position = {2000, 2000};
  const auto head = instance->spawn_mob_from_catalog(w::Mob::centipede_evil, w::Rarity::rare,
                                                     {4700, 3000});
  instance->step(.05);
  std::vector<core::EntityId> chain{head};
  while (chain.size() < 10) {
    const auto previous = chain.back();
    const auto entities = instance->visible_entities();
    const auto next = std::ranges::find_if(entities, [&](const auto& entity) {
      return entity.segmented && entity.segment_leader == previous;
    });
    if (next == entities.end()) break;
    chain.push_back(next->id);
  }
  check(chain.size() == 10, "Jungle Centipede exposes its ten linked native segments");
  if (chain.size() != 10) return;
  const auto cut = chain[4];
  const auto successor = chain[5];
  const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Remote chain cutter",
      instance->bodies().find(cut)->position, 1, 1000, b_player.account, b_player.life);
  instance->profile(hit)->damage = 1e9;
  instance->profile(hit)->lifetime = 1;
  instance->step(.05);
  instance->erase_entity(hit);
  check(!instance->profile(cut) && instance->profile(successor) &&
            !instance->view(successor)->segment_leader.valid() &&
            instance->view(chain[6])->segment_leader == successor,
        "destroying a middle segment promotes only its direct successor and preserves its tail");
  if (!instance->profile(successor)) return;
  const auto before = instance->bodies().find(successor)->position;
  const auto toward_b = core::normalized_or(instance->bodies().find(b)->position - before, {}, 1e-9);
  const auto toward_a = core::normalized_or(instance->bodies().find(a)->position - before, {}, 1e-9);
  step(*instance, 6);
  const auto movement = instance->bodies().find(successor)->position - before;
  check(movement.dot(toward_b) > 1 && movement.dot(toward_a) < 0,
        "the promoted head pursues the remote killer beyond ordinary aggro range, not the old target");
}

void desert_test_impact(w::WorldInstance& instance, core::EntityId target, double damage) {
  const auto shot = instance.spawn_entity(w::EntityKind::projectile, "fixture impact",
      instance.bodies().find(target)->position, .1, 1, player(instance).account,
      player(instance).life);
  auto* value = instance.profile(shot);
  value->petal = w::Petal::peas;
  value->damage = damage;
  value->lifetime = instance.elapsed() + 1;
}

void desert_scorpion_tail_lifecycle() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::legendary}) {
    auto instance = calibration_world();
    const auto flower = player(*instance).body;
    instance->enqueue_loadout(player(*instance).account, {});
    instance->profile(flower)->health = instance->profile(flower)->max_health = 1e12;
    step(*instance, 1);
    const auto mob = instance->spawn_mob_from_catalog(w::Mob::scorpion, rarity, {3500, 3000});
    desert_test_impact(*instance, mob, 1);
    step(*instance, 1);
    core::EntityId tail;
    for (const auto& entity : instance->visible_entities()) {
      if (entity.projectile_source != mob) continue;
      tail = entity.id;
      const double radius = instance->profile(mob)->radius;
      check(entity.native_projectile_type == 3 && entity.projectile_attached &&
                std::abs(entity.radius - radius * .1) < 1e-8 &&
                std::abs(entity.projectile_offset.x + radius * .2875) < 1e-8 &&
                entity.facing.x > .999999 && std::abs(entity.facing.y) < 1e-8,
            "Scorpion mounts the native type3 tail with its recorded radius, local offset and zero angle");
    }
    check(tail.valid(), "Scorpion has a physical tail before it fires");
    bool checked = false;
    for (int tick = 0; tick < 125; ++tick) {
      instance->bodies().find(mob)->position = {3500, 3000};
      instance->bodies().find(flower)->position = {3000, 3000};
      step(*instance, 1);
      const auto* shot = instance->profile(tail);
      if (!checked && shot && !shot->projectile_attached) {
        const auto& rules = *content_catalog()->mob(w::Mob::scorpion).rarities[rarity];
        check(shot->native_projectile_type == 3 && shot->mob == w::Mob::scorpion &&
                  std::abs(shot->poison_on_hit - rules.attributes.at("missile_poison_per_second")) < 1e-8 &&
                  std::abs(shot->poison_seconds - 8.0 / 3) < 1e-8,
              "released Scorpion poison uses exported DPS and total/DPS duration");
        const auto facing = instance->bodies().find(mob)->facing;
        const double decay = std::pow(.992, 50);
        const double travel = 50 + 1400 * .125 * (1 - decay) - .2875 * instance->profile(mob)->radius;
        const auto offset = instance->bodies().find(tail)->position - core::Vec2{3500, 3000};
        check(std::abs(shot->velocity.dot(facing) - (1000 + 1400 * decay)) < 1e-6 &&
                  (offset - facing * travel).length() < 1e-6 &&
                  shot->projectile_cruise_speed == 1000 && shot->lifetime == 3,
              "Scorpion fires forward from the rear mount with the recorded launch boost");
        checked = true;
      }
      // Preserve the live target for the reload assertion: derived player
      // stats clamp synthetic HP boosts, so neutralize only fixture damage
      // after checking the real released projectile values above.
      for (const auto& entity : instance->visible_entities()) {
        if (entity.projectile_source != mob) continue;
        auto* projectile = instance->profile(entity.id);
        projectile->damage = 0;
        projectile->poison_on_hit = 0;
      }
    }
    check(checked, "Scorpion releases its original tail handle");
    check(rarity < w::Rarity::legendary ? events(*instance, "mob-attack") == 1
                                       : events(*instance, "mob-attack") >= 2,
          "Common Scorpion has one missile while Legendary reloads");
  }

  auto intercepted = calibration_world();
  intercepted->enqueue_loadout(player(*intercepted).account, {});
  step(*intercepted, 1);
  const auto mob = intercepted->spawn_mob_from_catalog(w::Mob::scorpion, w::Rarity::epic,
                                                       {4200, 3000});
  step(*intercepted, 1);
  for (const auto& entity : intercepted->visible_entities()) {
    if (entity.projectile_source == mob) intercepted->erase_entity(entity.id);
  }
  step(*intercepted, 100);
  check(std::ranges::none_of(intercepted->visible_entities(), [&](const auto& entity) {
          return entity.projectile_source == mob;
        }), "destroying an Epic Scorpion's attached tail spends its single missile");
}

void desert_fire_burrow_finite_swarm() {
  auto instance = calibration_world();
  const auto flower = player(*instance).body;
  instance->enqueue_loadout(player(*instance).account, {});
  instance->profile(flower)->status.invulnerable_until = 100;
  step(*instance, 1);
  const auto burrow = instance->spawn_mob_from_catalog(w::Mob::fire_ant_burrow,
                                                       w::Rarity::rare, {3500, 3000});
  const auto dormant = instance->spawn_mob_from_catalog(w::Mob::fire_ant_burrow,
                                                        w::Rarity::rare, {5000, 3000});
  const double radius = instance->profile(burrow)->radius;
  const double health = instance->profile(burrow)->health;
  desert_test_impact(*instance, burrow, 1e9);
  step(*instance, 1);
  check(instance->profile(burrow)->health == health && mobs_of_kind(*instance, w::Mob::fire_ant_soldier) == 0,
        "a dormant Fire Burrow is invulnerable and does not release ants outside its trigger range");
  instance->bodies().find(flower)->position = {3500, 3000};
  step(*instance, 1);
  check(std::abs(instance->profile(burrow)->radius - radius / 2) < 1e-8 &&
            (instance->bodies().find(flower)->position - core::Vec2{3500, 3000}).length() < 1e-8,
        "the Fire Burrow halves its native radius when triggered and has no solid hitbox");
  // Keep the burrow in view without killing soldiers through body contact.
  instance->profile(flower)->invisible = true;
  instance->bodies().find(flower)->position = {2300, 3000};
  step(*instance, 30);
  check(mobs_of_kind(*instance, w::Mob::fire_ant_soldier) == 30,
        "one triggered Fire Burrow releases thirty Soldiers in1.5 seconds");
  step(*instance, 60);
  check(mobs_of_kind(*instance, w::Mob::fire_ant_soldier) == 30 &&
            instance->profile(dormant)->radius == radius,
        "the swarm is finite and does not consume another Burrow's trigger");
  for (const auto& entity : instance->visible_entities()) {
    const auto* value = instance->profile(entity.id);
    if (!value || value->mob != w::Mob::fire_ant_soldier) continue;
    check(value->rarity <= w::Rarity::rare, "Fire Burrow never releases a higher-rarity Soldier");
    instance->profile(entity.id)->health = 0;
  }
  step(*instance, 2);
  check(!instance->profile(burrow) && instance->profile(dormant),
        "a Fire Burrow self-destructs only after its own finite swarm is cleared");
}

void desert_centipede_burrow_cascade() {
  auto instance = calibration_world();
  instance->enqueue_loadout(player(*instance).account, {});
  instance->profile(player(*instance).body)->status.invulnerable_until = 100;
  step(*instance, 1);
  const auto head = instance->spawn_mob_from_catalog(w::Mob::centipede_desert,
                                                     w::Rarity::epic, {3500, 3000});
  const auto start = instance->bodies().find(head)->position;
  step(*instance, 10);
  check((instance->bodies().find(head)->position - start).length() > 20,
        "an aggressive surfaced Desert Centipede keeps moving");
  std::vector<core::EntityId> chain{head};
  while (chain.size() < 10) {
    core::EntityId next;
    for (const auto& entity : instance->visible_entities()) {
      if (entity.segment_leader == chain.back()) next = entity.id;
    }
    if (!next.valid()) break;
    chain.push_back(next);
  }
  check(chain.size() == 10, "Desert Centipede preserves the native leader chain");
  for (int tick = 0; tick < 160 && !(instance->view(head)->effect_flags & 8); ++tick)
    step(*instance, 1);
  check(instance->view(head)->effect_flags & 8, "the Desert head enters its buried phase");
  const double buried_at = instance->elapsed();
  if (chain.size() == 10) {
    check(!(instance->view(chain[1])->effect_flags & 8),
          "the first body does not bury on the head's transition tick");
    step(*instance, 1);
    check((instance->view(chain[1])->effect_flags & 8) &&
              !(instance->view(chain[2])->effect_flags & 8),
          "Desert body burial propagates one segment per0.05 second");
    step(*instance, 8);
    check(instance->view(chain.back())->effect_flags & 8, "the burial wave reaches the tail");
  }
  for (int tick = 0; tick < 75 && (instance->view(head)->effect_flags & 8); ++tick)
    step(*instance, 1);
  check(std::abs(instance->elapsed() - buried_at - 3) < .051,
        "the Desert head resurfaces after the recorded three seconds");
}

void desert_centipede_targeting_and_combat_burrow() {
  auto buried = calibration_world();
  buried->enqueue_loadout(player(*buried).account, {});
  buried->profile(player(*buried).body)->status.invulnerable_until = 100;
  step(*buried, 1);
  const auto head = buried->spawn_mob_from_catalog(w::Mob::centipede_desert,
                                                   w::Rarity::epic, {3500, 3000});
  for (int tick = 0; tick < 180 && !(buried->view(head)->effect_flags & 8); ++tick) {
    step(*buried, 1);
  }
  check(buried->view(head)->effect_flags & 8, "an unprovoked Desert Centipede burrows");
  const auto position = buried->bodies().find(head)->position;
  const auto honey = ground_honey(*buried, position + core::Vec2{0, -100});
  buried->profile(honey)->rarity = w::Rarity::super;
  step(*buried, 2);
  check((buried->view(head)->effect_flags & 8) && !(buried->view(head)->mob_state & 1),
        "an underground Desert Centipede does not acquire even an eligible nearby Honey");

  for (const bool promoted_body : {false, true}) {
    auto fighting = calibration_world();
    fighting->enqueue_loadout(player(*fighting).account, {});
    fighting->profile(player(*fighting).body)->status.invulnerable_until = 100;
    step(*fighting, 1);
    const auto centipede = fighting->spawn_mob_from_catalog(w::Mob::centipede_desert,
                                                            w::Rarity::epic, {3500, 3000});
    step(*fighting, 1);
    auto target = centipede;
    if (promoted_body) {
      for (const auto& entity : fighting->visible_entities()) {
        if (entity.segment_leader == centipede) target = entity.id;
      }
      fighting->profile(centipede)->health = 0;
      step(*fighting, 1);
    }
    check(target.valid() && fighting->profile(target), "the Desert combat fixture has a head");
    if (!fighting->profile(target)) continue;
    fighting->bodies().find(target)->position = {3500, 3000};
    fighting->profile(target)->damage = 0;
    fighting->profile(target)->armor = 0;
    desert_test_impact(*fighting, target, 1);
    step(*fighting, 1);
    check(fighting->view(target)->mob_state & 1,
          "a surfaced Desert head or promoted body retaliates against damage");
    for (int tick = 0; tick < 240; ++tick) {
      fighting->bodies().find(target)->position = {3500, 3000};
      step(*fighting, 1);
      check(!(fighting->view(target)->effect_flags & 8),
            "a provoked Desert head or promoted body stays above ground throughout combat");
    }
  }
}

void super_bubble_children_do_not_reproduce() {
  auto instance = calibration_world();
  instance->enqueue_loadout(player(*instance).account, {});
  instance->profile(player(*instance).body)->status.invulnerable_until = 100;
  step(*instance, 1);
  const auto bubble =
      instance->spawn_mob_from_catalog(w::Mob::bubble, w::Rarity::super, {4000, 3000});
  step(*instance, 25);
  instance->profile(bubble)->armor = 0;
  desert_test_impact(*instance, bubble, 1);
  step(*instance, 2);
  std::vector<core::EntityId> children;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.mob == w::Mob::bubble && entity.id != bubble) {
      children.push_back(entity.id);
      check(entity.rarity == w::Rarity::mythic || entity.rarity == w::Rarity::ultra,
            "a Super Bubble releases only non-reproducing Mythic or Ultra children");
    }
  }
  check(!children.empty(), "damaging a Super Bubble releases a child Bubble");
  for (const auto child : children) {
    instance->profile(child)->armor = 0;
    instance->profile(child)->health = instance->profile(child)->max_health = 1000000;
    const auto shot = instance->spawn_entity(w::EntityKind::projectile, "child Bubble impact",
        instance->bodies().find(child)->position, .1, 1, player(*instance).account,
        player(*instance).life);
    auto* value = instance->profile(shot);
    value->petal = w::Petal::peas;
    value->damage = 1;
    value->lifetime = instance->elapsed() + 1;
  }
  step(*instance, 60);
  check(mobs_of_kind(*instance, w::Mob::bubble) == children.size() + 1,
        "damaged child Bubbles do not recursively generate more Super Bubbles");
}

void desert_beetle_turn_and_nazar_mitigation() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual, w::Rarity::rare,
                            w::Rarity::epic}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    const auto beetle = instance->spawn_mob_from_catalog(w::Mob::beetle, rarity, {4000, 3000});
    instance->profile(beetle)->damage = 0;
    const double sight = 16 * instance->profile(beetle)->radius;
    auto* flower = instance->bodies().find(player(*instance).body);
    flower->position = {4000, 3000 + sight + 40};
    step(*instance, 2);
    check(instance->view(beetle)->mob_state == 0,
          "an unprovoked Beetle does not acquire a flower beyond its size-scaled sight");
    flower->position = instance->bodies().find(beetle)->position + core::Vec2{0, sight - 40};
    step(*instance, 2);
    check(instance->view(beetle)->mob_state == 1,
          "Beetle acquires beyond the former fixed550 range at every observed rarity");
  }

  auto motion = calibration_world();
  motion->enqueue_loadout(player(*motion).account, {});
  step(*motion, 1);
  const auto driven = motion->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::common,
                                                     {3000, 3000});
  motion->profile(driven)->damage = 0;
  motion->bodies().find(driven)->facing = {1, 0};
  core::Vec2 velocity;
  const double pi = std::acos(-1);
  for (const double error : {pi / 3, pi / 3, -pi / 3, 5 * pi / 6, -5 * pi / 6,
                             pi / 2 + .07}) {
    const auto* before = motion->bodies().find(driven);
    const auto origin = before->position;
    const auto direction = core::rotate(before->facing, error);
    const auto heading = core::rotate(before->facing, error > 0 ? .07 : -.07);
    motion->bodies().find(player(*motion).body)->position = origin + direction * 300;
    const double drive = 350 * std::abs(heading.dot(direction));
    const double retention = std::pow(.992, 50);
    velocity += heading * (drive * 8 * .05);
    const auto expected = origin + velocity * (.125 * (1 - retention));
    velocity = velocity * retention;
    step(*motion, 1);
    const auto* after = motion->bodies().find(driven);
    check((after->facing - heading).length() < 1e-9,
          "Beetle keeps steering at1.4rad/s, including perpendicular zero-drive turns");
    check((after->position - expected).length() < 1e-8,
          "Beetle applies the current heading's cosine drive before native tick drag");
  }

  auto turning = calibration_world();
  turning->enqueue_loadout(player(*turning).account, {});
  step(*turning, 1);
  const auto beetle = turning->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::epic,
                                                       {4000, 3000});
  turning->bodies().find(player(*turning).body)->position = {4000, 4000};
  step(*turning, 2);
  check(turning->view(beetle)->mob_state == 1,
        "the Epic Beetle turn regression actually has a target1000 units away");
  for (int tick = 0; tick < 15; ++tick) {
    const auto before = turning->bodies().find(beetle)->facing;
    step(*turning, 1);
    const auto after = turning->bodies().find(beetle)->facing;
    const double delta = std::abs(std::remainder(std::atan2(after.y, after.x) -
        std::atan2(before.y, before.x), 2 * std::acos(-1)));
    check(delta <= .070001, "Beetle pursuit is limited to the measured1.4 radians per second");
  }
  for (const auto rarity : {w::Rarity::epic, w::Rarity::super}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    const auto nazar = instance->spawn_mob_from_catalog(w::Mob::beetle_nazar, rarity, {5000, 5000});
    const int maximum = rarity == w::Rarity::super ? 15 : 3;
    const auto mitigated = [&]() {
      return std::ranges::count_if(instance->events(), [](const auto& event) {
        using Mitigated = w::event::DamageMitigated;
        const auto* blocked = event.template get<Mitigated>();
        return blocked && blocked->method == Mitigated::Method::charges;
      });
    };
    const auto hit_many = [&](int count) {
      for (int index = 0; index < count; ++index) {
        desert_test_impact(*instance, nazar, 10);
      }
      step(*instance, 1);
    };
    hit_many(maximum + 1);
    check(mitigated() == maximum,
          "Nazar starts with the catalog's full three or fifteen mitigation charges");
    step(*instance, 60);
    hit_many(4);
    check(mitigated() == maximum + 3,
          "Nazar restores elapsed one-second charges even without damage during the interval");
  }
}

void pursuit_arrival_and_wall_reversal() {
  for (const double starting_distance : {499.0, 501.0, 540.0}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    instance->bodies().find(player(*instance).body)->position = {3000, 3000};
    const auto scorpion = instance->spawn_mob_from_catalog(w::Mob::scorpion,
        w::Rarity::legendary, {3000 + starting_distance, 3000});
    instance->profile(scorpion)->damage = 0;
    // The Legendary Scorpion resumes circling while its tail reloads.
    instance->profile(player(*instance).body)->status.invulnerable_until = 1000;
    for (int tick = 0; tick < 55; ++tick) {
      step(*instance, 1);
    }
    const auto start = instance->bodies().find(scorpion)->position;
    const auto toward = core::normalized_or(core::Vec2{3000, 3000} - start, {}, 1e-9);
    for (int tick = 0; tick < 5; ++tick) {
      step(*instance, 1);
    }
    const auto travel = instance->bodies().find(scorpion)->position - start;
    check(travel.length() > 55 && travel.length() < 65 && std::abs(travel.dot(toward)) < 12,
          "a reloading Scorpion strafes near 250 without radial reversals around 500");
  }

  // Honey has no physical collision response. Both a direct pursuer and a
  // passive mob using the Honey-only pursuit path must stop at its centre.
  for (const auto kind : {w::Mob::ant_worker, w::Mob::ant_baby}) {
    auto instance = calibration_world();
    instance->enqueue_loadout(player(*instance).account, {});
    step(*instance, 1);
    const auto bait = instance->spawn_entity(w::EntityKind::petal, "Arrival honey", {3200, 3000},
                                            1, 1e9, player(*instance).account,
                                            player(*instance).life);
    instance->profile(bait)->petal = w::Petal::honey;
    instance->profile(bait)->rarity = w::Rarity::common;
    const auto pursuer = instance->spawn_mob_from_catalog(kind, w::Rarity::common, {3199, 3000});
    instance->profile(pursuer)->damage = 0;
    for (int tick = 0; tick < 10; ++tick) step(*instance, 1);
    const auto settled = instance->bodies().find(pursuer)->position;
    double excursion = 0;
    for (int tick = 0; tick < 10; ++tick) {
      step(*instance, 1);
      excursion = std::max(excursion,
          (instance->bodies().find(pursuer)->position - settled).length());
    }
    const auto label = std::string(w::mob_sid(kind));
    check((settled - instance->bodies().find(bait)->position).length() < 1e-6,
          "a Honey target is reached by " + label);
    check(excursion < 1e-6,
          "Honey pursuit settles without centre overshoot: " + label);
  }

  auto wall = calibration_world();
  wall->enqueue_loadout(player(*wall).account, {});
  step(*wall, 1);
  const auto head = wall->spawn_mob(w::Mob::centipede_desert, {3000, 3000}, 18, 1e9);
  step(*wall, 1);
  auto* head_body = wall->bodies().find(head);
  const auto heading = head_body->facing;
  const bool vertical_wall = std::abs(heading.x) > std::abs(heading.y);
  const bool low_side = vertical_wall ? heading.x < 0 : heading.y < 0;
  const core::Vec2 normal = vertical_wall ? core::Vec2{low_side ? 1.0 : -1.0, 0}
                                         : core::Vec2{0, low_side ? 1.0 : -1.0};
  const double boundary = low_side ? 18 : 6382;
  const core::Vec2 on_wall = vertical_wall ? core::Vec2{boundary, 3000}
                                          : core::Vec2{3000, boundary};
  head_body->position = on_wall;
  wall->bodies().find(player(*wall).body)->position = on_wall + normal * 400;
  for (int tick = 0; tick < 30; ++tick) step(*wall, 1);
  check((wall->bodies().find(head)->position - on_wall).dot(normal) > 100,
        "an inertial wandering Centipede reverses once and leaves the wall: " +
            std::to_string((wall->bodies().find(head)->position - on_wall).dot(normal)));
}

}  // namespace

int main() {
  try {
    catalog_coverage();
    staggered_mob_updates();
    shootable_petals();
    web_ground_patch();
    mob_projectiles();
    mob_summons();
    summons_ignore_world_structures();
    mob_segments();
    dash_family();
    burrow_family();
    petal_buffs();
    flower_growth_expands_petal_orbits();
    mob_defenses();
    mana_loop();
    mimic_copy();
    moon_anchor();
    nazar_charges();
    sacrifice_on_death();
    mecha_cogwheels();
    silverfish_carry();
    structure_summons();
    ant_hell_alert_distances();
    recorded_ant_hell_motion();
    ant_hole_lifetime_budget();
    queen_eggs();
    summon_rarity_progression();
    queen_laying_and_hatch_positions();
    worm_surface_cycle();
    buried_worm_does_not_attract_petals();
    hornet_tracks_flower_without_strafing();
    hornet_prediction_and_recoil();
    dandelion_finite_spiral_and_death_burst();
    dandelion_seeds_take_contact_damage();
    garden_spider_weaving_and_speed();
    spider_web_continuous_slow();
    garden_ant_hole_births_home_and_no_impulse();
    garden_bee_chase_and_retention();
    garden_neutral_rarity_and_motion();
    garden_centipede_cut_rarity_gate();
    garden_centipede_slow_idle_curve();
    bumble_continuous_sine_flight();
    super_mob_spin_attacks();
    centipede_link_spacing();
    centipede_follow_speed_and_rock_ejection();
    bumble_pollen_properties();
    underground_target_selection();
    honey_target_rules();
    target_sight_memory();
    oracle_combat_immunity_and_drift();
    centipede_split_targets_killer();
    desert_scorpion_tail_lifecycle();
    desert_fire_burrow_finite_swarm();
    desert_centipede_burrow_cascade();
    desert_centipede_targeting_and_combat_burrow();
    super_bubble_children_do_not_reproduce();
    desert_beetle_turn_and_nazar_mitigation();
    pursuit_arrival_and_wall_reversal();
  } catch (const std::exception& error) {
    std::cerr << "behaviour test threw: " << error.what() << '\n';
    return 1;
  }
  if (failures != 0) {
    std::cerr << failures << " behaviour failure(s)\n";
    return 1;
  }
  std::cout << "Behavior contracts passed\n";
  return 0;
}
