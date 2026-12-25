#include "wire/combat_projection.hpp"
#include "world/world_event_debug.hpp"
#include "wire/reader.hpp"
#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;
namespace wire = florr::wire;

void check(bool value, const std::string& message) {
  if (!value) throw std::runtime_error(message);
}
bool near(double a, double b) { return std::abs(a - b) < 1e-4; }
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
w::GardenMap map() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"magic-test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
core::Vec2 center(const w::WorldInstance& world) {
  return world.bodies().find(player(world).body)->position;
}
double mana(const w::WorldInstance& world) { return world.view(player(world).body)->mana; }
void steps(w::WorldInstance& world, unsigned count) {
  while (count--) world.step(.05);
}
std::unique_ptr<w::WorldInstance> make_world(
    w::Loadout loadout = {}, w::TalentSet talents = {}, double initial_mana = 0,
    std::shared_ptr<const w::WorldCatalog> content = catalog()) {
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(93), map(), 42, content);
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->enqueue_talents(core::AccountId(1), talents);
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  if (initial_mana > 0) {
    auto incoming = *world->transfer_snapshot(core::AccountId(1));
    incoming.mana = initial_mana;
    world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(94), map(), 42, content);
    check(world->accept_transfer(incoming, {3000, 3000}), "seeded mana transfer accepted");
    world->enqueue_fixture("empty");
    world->step(.05);
  }
  world->profile(player(*world).body)->status.invulnerable_until = 0;
  return world;
}
w::PetalStateView slot(const w::WorldInstance& world, std::size_t index) {
  for (const auto& state : world.petal_states())
    if (state.owner_life == player(world).life && state.loadout_slot == index) return state;
  throw std::runtime_error("missing test petal slot " + std::to_string(index));
}
std::size_t copies(const w::WorldInstance& world, std::size_t index) {
  const auto states = world.petal_states();
  return std::ranges::count_if(states, [&](const auto& state) {
    return state.owner_life == player(world).life && state.loadout_slot == index;
  });
}
void action(w::WorldInstance& world, std::uint8_t buttons, double angle = 0, double distance = 0) {
  static std::uint32_t sequence = 0;
  check(world.enqueue_input(core::ConnectionId(1), player(world).life,
        {++sequence, static_cast<std::uint8_t>(sim::input_baseline_bit | buttons),
         angle, distance, 255, 1}), "test input accepted");
  world.step(.05);
}
double attribute(w::Petal kind, w::Rarity rarity, const std::string& name) {
  return catalog()->petal(kind).rarities[rarity]->attributes.at(name);
}
std::size_t events(const w::WorldInstance& world, const std::string& type) {
  return std::ranges::count_if(world.events(), [&](const auto& event) { return world_event_name(event) == type; });
}
core::EntityId dummy(w::WorldInstance& world, core::Vec2 point) {
  const auto id = world.spawn_mob(w::Mob::rock, point, 5, 1000000);
  world.profile(id)->damage = 0;
  world.profile(id)->armor = 0;
  return id;
}
void hit(w::WorldInstance& world, double amount, bool lightning = false) {
  const auto id = world.spawn_entity(w::EntityKind::projectile, "incoming", center(world), 1, 1);
  auto* value = world.profile(id);
  value->petal = lightning ? w::Petal::blueberries : w::Petal::missile;
  value->hostile = true;
  value->damage = amount;
  value->lifetime = world.elapsed() + 1;
  world.step(.05);
}

void spawn_cost_and_recharge() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
  loadout[1] = {w::Petal::magic_stinger, w::Rarity::common};
  auto empty = make_world(loadout);
  check(!slot(*empty, 1).entity.valid() &&
            near(empty->petal_slot_status(player(*empty).life)[1].recharge_progress, 0),
        "an empty mana pool cannot materialize a free Magic Stinger");
  auto paid = make_world(loadout, {}, 25);
  check(slot(*paid, 1).entity.valid() && near(mana(*paid), 15),
        "Magic Stinger pays its exported spawn cost on initial materialization");
  paid->profile(slot(*paid, 1).entity)->health = 0;
  paid->step(.05);
  check(near(mana(*paid), 15), "breaking a paid petal does not charge again");
  steps(*paid, 20);
  check(slot(*paid, 1).entity.valid() && near(mana(*paid), 5),
        "Magic Stinger pays once again after its one-second recharge");
  paid->profile(slot(*paid, 1).entity)->health = 0;
  steps(*paid, 25);
  check(!slot(*paid, 1).entity.valid() && near(mana(*paid), 5),
        "an exhausted mana pool waits after recharge without a free respawn");
}

void blueberries_and_missile() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::unusual};
  loadout[1] = {w::Petal::blueberries, w::Rarity::unusual};
  auto world = make_world(loadout, {85}, 100);
  constexpr unsigned count = 5;
  check(near(mana(*world), 100 - 2.4 * count),
        "Blueberries pay per berry including Duplicator");
  check(near(world->profile(slot(*world, 1).entity)->damage, 90),
        "the unlaunched aggregate stores one berry's exported lightning damage");
  action(*world, sim::input_attack_bit);
  steps(*world, 9);
  check(events(*world, "projectile-launched") == count &&
            near(mana(*world), 100 - 2.4 * count),
        "launching the paid berries costs no additional mana");
  std::vector<core::EntityId> shots;
  for (const auto& entity : world->visible_entities()) {
    if (entity.kind == w::EntityKind::projectile && entity.petal == w::Petal::blueberries)
      shots.push_back(entity.id);
  }
  check(shots.size() == count, "Duplicator produces five independent Blueberry projectiles");
  const auto point = center(*world) + core::Vec2{400, 0};
  const auto target = dummy(*world, point);
  const auto neighbor = dummy(*world, point + core::Vec2{0, 150});
  world->profile(target)->armor = 10000;
  world->bodies().find(shots.front())->position = point;
  world->profile(shots.front())->velocity = {};
  world->step(.05);
  check(near(world->profile(target)->health, 1000000 - 900) &&
            near(world->profile(neighbor)->health, 1000000),
        "a Blueberry multihits with lightning damage, bypassing armor without chaining");
  check(world->profile(shots.front()) &&
            near(world->profile(shots.front())->health, 15),
        "a Blueberry retains its exported durability after hitting a harmless mob");
  const double before = world->profile(target)->health;
  world->profile(target)->damage = 3;
  // The first impact separated the bodies; arrange a second contact.
  world->bodies().find(shots.front())->position = world->bodies().find(target)->position;
  world->profile(shots.front())->velocity = {};
  world->step(.05);
  check(!world->profile(shots.front()),
        "Blueberry disappears when its durability is depleted: " +
            std::to_string(world->profile(shots.front()) ? world->profile(shots.front())->health : 0));
  check(near(before - world->profile(target)->health, 90 + 72 + 54 + 36 + 18),
        "Blueberry scales each hit by remaining durability: " +
            std::to_string(before - world->profile(target)->health));

  loadout[1] = {w::Petal::magic_missile, w::Rarity::common};
  auto missile = make_world(loadout, {}, 50);
  check(near(mana(*missile), 44.6), "Magic Missile pays the exported 5.4 spawn cost");
  action(*missile, sim::input_attack_bit);
  steps(*missile, 3);
  bool launched = false;
  for (const auto& entity : missile->visible_entities()) {
    if (entity.kind != w::EntityKind::projectile || entity.petal != w::Petal::magic_missile) continue;
    launched = true;
    check(!missile->profile(entity.id)->homing && near(missile->profile(entity.id)->damage, 35),
          "Magic Missile launches full damage with initial aim assistance and no homing");
  }
  check(launched, "the paid Magic Missile launches after its activation delay");
}

void unique_mjolnir_contact() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::mjolnir, w::Rarity::unique};
  auto world = make_world(loadout);
  check(copies(*world, 0) == 1,
        "Unique Mjolnir has one base copy instead of inheriting Fragment's three");
  auto duplicated = make_world(loadout, {85, 90, 91, 92});
  check(copies(*duplicated, 0) == 2,
        "Duplicator IV adds the normal second copy to a first-slot Unique Mjolnir");
  loadout[0] = {};
  loadout[1] = {w::Petal::mjolnir, w::Rarity::unique};
  auto second_slot = make_world(loadout, {85, 90, 91, 92});
  check(copies(*second_slot, 1) == 1,
        "Duplicator's first-slot bonus does not multiply a second-slot Unique Mjolnir");
  const auto hammer = slot(*world, 0).entity;
  const double damage = attribute(w::Petal::mjolnir, w::Rarity::unique, "damage_lightning");
  check(world->profile(hammer) && near(world->profile(hammer)->damage, damage) &&
            world->profile(hammer)->chain_bounces == 0,
        "Unique Mjolnir reads its lightning tooltip damage without Fragment's inherited copies");
  auto rules = world->combat_rules();
  rules.orbit_speed = .001;
  world->set_combat_rules(rules);
  const auto point = world->bodies().find(hammer)->position;
  const auto target = dummy(*world, point);
  const auto neighbor = dummy(*world, point + core::Vec2{0, 150});
  world->profile(target)->health = world->profile(target)->max_health = 10000000;
  world->profile(target)->armor = 1000000;
  world->step(.05);
  check(near(world->profile(target)->health, 10000000 - 10 * damage) &&
            near(world->profile(neighbor)->health, 1000000),
        "Mjolnir deals ordinary repeated contact hits as electricity, bypassing armor without chaining");
  check(world->profile(hammer) && near(world->profile(hammer)->health, 328050),
        "Mjolnir remains an orbiting contact petal after striking a harmless target");
  world->erase_entity(target);
  const auto bubble = world->spawn_mob(w::Mob::bubble,
      world->bodies().find(hammer)->position, 5, 10000000);
  world->profile(bubble)->damage = 0;
  world->profile(bubble)->armor = 0;
  world->profile(bubble)->status.shock_until = world->elapsed() + 1;
  world->step(.05);
  check(near(world->profile(bubble)->health, 10000000),
        "Bubble's lightning immunity blocks Mjolnir contact damage");
}

void sources_and_capacity() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::orb, w::Rarity::common};
  auto orb = make_world(loadout);
  steps(*orb, 28);
  check(near(mana(*orb), 0), "Orb waits for the exported 1.5-second activation");
  orb->step(.05);
  for (int tick = 0; tick < 20 && near(mana(*orb), 0); ++tick) orb->step(.05);
  check(near(mana(*orb), 8.25) && !slot(*orb, 0).entity.valid(),
        "Orb grants its mana once after reaching the flower and enters recharge");
  steps(*orb, 49);
  check(!slot(*orb, 0).entity.valid(), "Orb waits for the full 2.5-second reload");
  orb->step(.05);
  check(slot(*orb, 0).entity.valid(), "Orb reappears after its reload");
  auto full = make_world(loadout, {}, 57.75);
  steps(*full, 40);
  check(slot(*full, 0).entity.valid() && near(mana(*full), 57.75),
        "a full mana pool does not consume its Orb");

  loadout[0] = {w::Petal::magic_leaf, w::Rarity::common};
  auto leaf = make_world(loadout);
  const auto before = mana(*leaf);
  steps(*leaf, 20);
  check(near(mana(*leaf) - before, 2.55), "Magic Leaf regenerates its exported mana per second");
  leaf->profile(slot(*leaf, 0).entity)->health = 0;
  leaf->step(.05);
  const auto broken = mana(*leaf);
  steps(*leaf, 10);
  check(near(mana(*leaf), broken) &&
            near(leaf->view(player(*leaf).body)->max_mana, 57.75),
        "a broken Magic Leaf keeps capacity while its mana regeneration pauses");

  loadout[1] = {w::Petal::magic_cactus, w::Rarity::common};
  auto cactus = make_world(loadout, {}, 150);
  const auto stored = mana(*cactus);
  loadout[1] = {w::Petal::magic_cactus, w::Rarity::unusual};
  cactus->enqueue_loadout(core::AccountId(1), loadout);
  cactus->step(.05);
  check(near(mana(*cactus), stored + .1275) &&
            near(cactus->view(player(*cactus).body)->max_mana, 57.75 + 231),
        "increasing Magic Cactus capacity does not grant proportional free mana");
  loadout[1] = {};
  cactus->enqueue_loadout(core::AccountId(1), loadout);
  cactus->step(.05);
  check(near(mana(*cactus), 57.75), "removing Magic Cactus clamps only overflow");
}

void cotton_damage_and_order() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
  loadout[1] = {w::Petal::magic_cotton, w::Rarity::common};
  for (const bool lightning : {false, true}) {
    auto world = make_world(loadout, {}, 10);
    const auto body = player(*world).body;
    const auto health = world->profile(body)->health;
    const auto cotton = slot(*world, 1).entity;
    hit(*world, 8, lightning);
    check(near(mana(*world), 0) && near(world->profile(body)->health, health - 3) &&
              world->profile(cotton) && near(world->profile(cotton)->health, 1),
          "Magic Cotton partially absorbs physical/lightning damage without breaking");
  }
  auto poison = make_world(loadout, {}, 20);
  auto& status = poison->profile(player(*poison).body)->status;
  status.poison_dps = 20;
  status.poison_until = poison->elapsed() + 1;
  const auto health = poison->profile(player(*poison).body)->health;
  poison->step(.05);
  check(near(mana(*poison), 18) && near(poison->profile(player(*poison).body)->health, health),
        "Magic Cotton absorbs poison through the ordinary damage pipeline");

  for (const bool magic_first : {false, true}) {
    loadout[1] = {magic_first ? w::Petal::magic_cotton : w::Petal::cotton, w::Rarity::common};
    loadout[2] = {magic_first ? w::Petal::cotton : w::Petal::magic_cotton, w::Rarity::common};
    auto world = make_world(loadout, {}, 100);
    steps(*world, 20);
    const auto cotton = slot(*world, magic_first ? 2 : 1).entity;
    const auto cotton_health = world->profile(cotton)->health;
    hit(*world, 1);
    check(world->profile(cotton) && near(mana(*world), magic_first ? 98 : 100) &&
              near(world->profile(cotton)->health, cotton_health - (magic_first ? 0 : 1)),
          "ordinary and Magic Cotton absorb in left-to-right equipment order");
  }
  loadout[1] = {w::Petal::magic_cotton, w::Rarity::common};
  loadout[2] = {w::Petal::sponge, w::Rarity::common};
  auto sponge = make_world(loadout, {}, 100);
  const auto sponge_id = slot(*sponge, 2).entity;
  hit(*sponge, 6);
  check(near(mana(*sponge), 100) && sponge->profile(sponge_id)->petal_counter > 0,
        "Sponge defers incoming damage before Magic Cotton");
  sponge->step(.05);
  check(mana(*sponge) < 100 && near(sponge->profile(player(*sponge).body)->health,
                                  sponge->profile(player(*sponge).body)->max_health),
        "Magic Cotton absorbs Sponge repayments");
}

void eye_stick_and_bubble() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
  loadout[1] = {w::Petal::magic_eye, w::Rarity::common};
  auto eye = make_world(loadout, {}, 100);
  action(*eye, sim::input_attack_bit | sim::input_defend_bit);
  steps(*eye, 30);
  check(near(mana(*eye), 100), "Magic Eye does not waste mana when no target exists");
  std::vector<core::EntityId> targets;
  for (int i = 0; i < 8; ++i)
    targets.push_back(dummy(*eye, center(*eye) + core::Vec2{200 + i * 45.0, 0}));
  eye->step(.05);
  const auto damage = 50 * attribute(w::Petal::magic_eye, w::Rarity::common, "lightning_per_mana");
  check(near(mana(*eye), 50) && events(*eye, "lightning-arc") == 7,
        "Magic Eye works with both buttons, spending half the mana on seven lightning hits");
  check(near(eye->profile(targets.front())->health, 1000000 - damage) &&
            near(eye->profile(targets.back())->health, 1000000),
        "Magic Eye scales damage by spent mana and leaves the eighth target untouched");
  steps(*eye, 19);
  check(near(mana(*eye), 50), "Magic Eye honors the exported one-second cooldown");
  eye->step(.05);
  check(near(mana(*eye), 25), "Magic Eye can fire again after its cooldown");

  loadout[0].rarity = w::Rarity::ultra;
  loadout[1] = {w::Petal::magic_stick, w::Rarity::common};
  auto stick = make_world(loadout, {}, 1000);
  steps(*stick, 220);
  check(events(*stick, "petal-summon") == 20 && near(mana(*stick), 600),
        "Magic Stick continuously pays 20 per individual summon and stops at twenty");
  auto depleted = make_world(loadout, {}, 20);
  {
    core::EntityId first_storm;
    unsigned stepped = 0;
    for (; stepped < 30 && !first_storm.valid(); ++stepped) {
      depleted->step(.05);
      for (const auto& body : depleted->bodies().snapshot()) {
        const auto* value = depleted->profile(body.id);
        if (value && value->kind == w::EntityKind::mob && value->petal == w::Petal::magic_stick) {
          first_storm = body.id;
          break;
        }
      }
    }
    const auto stick_id = slot(*depleted, 1).entity;
    const auto stick_pos = depleted->bodies().find(stick_id)->position;
    check(first_storm.valid() &&
              (depleted->bodies().find(first_storm)->position - stick_pos).length() < 1e-6,
          "Magic Stick spawns its Sandstorm at the Magic Stick petal's position");
    if (stepped < 30) steps(*depleted, 30 - stepped);
  }
  check(near(mana(*depleted), 0), "one Sandstorm drains the remaining mana");
  for (auto* world : {stick.get(), depleted.get()}) {
    const auto id = slot(*world, 1).entity;
    const auto before = world->bodies().find(id)->position - center(*world);
    steps(*world, 5);
    const auto after = world->bodies().find(id)->position - center(*world);
    check((after - before).length() > 1,
          "Magic Stick keeps orbiting at the summon cap or with insufficient mana");
  }
  core::EntityId oldest;
  for (const auto& entity : stick->visible_entities()) {
    const auto* value = stick->profile(entity.id);
    if (entity.kind != w::EntityKind::mob || value->petal != w::Petal::magic_stick) continue;
    if (!oldest.valid()) oldest = entity.id;
    check(near(value->max_health, 30) && near(value->damage, 30),
          "Magic Stick summons use their exported stats");
  }
  check(oldest.valid(), "Magic Stick created owned Sandstorms");
  while (stick->elapsed() < 20.6) stick->step(.05);
  check(!stick->profile(oldest), "each summoned Sandstorm expires after twenty seconds");
  loadout[1] = {};
  stick->enqueue_loadout(core::AccountId(1), loadout);
  stick->step(.05);
  check(std::ranges::none_of(stick->visible_entities(), [&](const auto& entity) {
          const auto* value = stick->profile(entity.id);
          return value->kind == w::EntityKind::mob && value->petal == w::Petal::magic_stick;
        }), "unequipping Magic Stick clears all Sandstorms belonging to its slot");

  loadout[0].rarity = w::Rarity::common;
  loadout[1] = {w::Petal::magic_bubble, w::Rarity::common};
  auto bubble = make_world(loadout, {}, 20);
  check(near(mana(*bubble), 15) && !bubble->profile(slot(*bubble, 1).entity)->orbit,
        "Magic Bubble pays on spawn and has no colliding orbit body");
  steps(*bubble, 14);
  const auto start = center(*bubble);
  action(*bubble, sim::input_defend_bit, 0, 0);
  check((center(*bubble) - start).length() < 1e-6,
        "a stationary Magic Bubble does not propel toward the mouse");
}

void magic_stick_uses_selected_catalog() {
  for (const auto* file : {"catalog.json", "summon-buff.json"}) {
    const auto selected = w::WorldCatalog::load(
        std::string(WORLD_SOURCE_ROOT) + "/data/catalog/" + file);
    for (const auto& tier : w::rarity_registry) {
      auto content = std::make_shared<w::WorldCatalog>(selected);
      auto& rules = const_cast<w::PetalRarityRules&>(
          *content->petal(w::Petal::magic_stick).rarities[tier.kind]);
      // Neutralize mana cost to exercise every tier's actual summon path.
      rules.attributes["spawn_mana_cost"] = 0;
      w::Loadout loadout{};
      loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
      loadout[1] = {w::Petal::magic_stick, tier.kind};
      auto world = make_world(loadout, {}, 0, content);
      steps(*world, 120);
      bool found{};
      for (const auto& body : world->bodies().snapshot()) {
        const auto* value = world->profile(body.id);
        if (!value || value->kind != w::EntityKind::mob ||
            value->petal != w::Petal::magic_stick) continue;
        found = true;
        check(near(value->max_health, rules.attributes.at("mob_health")) &&
                  near(value->health, rules.attributes.at("mob_health")) &&
                  near(value->damage, rules.attributes.at("mob_damage")),
              std::string(file) + " supplies Magic Stick summon stats");
      }
      check(found, "Magic Stick summons at tier " + std::to_string(tier.client_id));
    }
  }
}

void magic_stick_independent_caps() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::ultra};
  loadout[1] = {w::Petal::magic_stick, w::Rarity::common};
  loadout[2] = {w::Petal::magic_stick, w::Rarity::unusual};
  auto world = make_world(loadout, {}, 2000);
  steps(*world, 220);
  const auto summons = [&](w::Rarity rarity) {
    std::vector<core::EntityId> result;
    for (const auto& body : world->bodies().snapshot()) {
      const auto* value = world->profile(body.id);
      if (value && value->kind == w::EntityKind::mob && value->petal == w::Petal::magic_stick &&
          value->rarity == rarity && value->health > 0) {
        result.push_back(body.id);
      }
    }
    return result;
  };
  check(summons(w::Rarity::common).size() == 20 && summons(w::Rarity::unusual).size() == 20 &&
            near(mana(*world), 800),
        "each Magic Stick independently reaches twenty summons and pays its own rarity cost");
  auto common = summons(w::Rarity::common);
  world->profile(common.front())->health = 0;
  steps(*world, 12);
  check(!world->profile(common.front()) && summons(w::Rarity::common).size() == 20 &&
            summons(w::Rarity::unusual).size() == 20 && near(mana(*world), 780),
        "a defeated summon frees only its own Stick's capacity");
  common = summons(w::Rarity::common);
  for (const auto id : common) world->profile(id)->lifetime = world->elapsed() + .05;
  steps(*world, 12);
  check(std::ranges::none_of(common, [&](auto id) { return world->profile(id); }) &&
            summons(w::Rarity::common).size() > 0 && summons(w::Rarity::unusual).size() == 20,
        "expired summons free their Stick's capacity without disturbing another Stick");
  loadout[1] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  check(summons(w::Rarity::common).empty() && summons(w::Rarity::unusual).size() == 20,
        "unequipping one Magic Stick preserves the other Stick's summons");
}

void mimic_identity_and_neighbors() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  loadout[1] = {w::Petal::mimic, w::Rarity::ultra};
  loadout[2] = {w::Petal::mimic, w::Rarity::super};
  auto world = make_world(loadout);
  const auto copied = slot(*world, 1).entity;
  check(slot(*world, 1).kind == w::Petal::basic && world->profile(copied)->rarity == w::Rarity::ultra &&
            near(world->profile(copied)->damage,
                 *catalog()->petal(w::Petal::basic).rarities[w::Rarity::ultra]->damage) &&
            !slot(*world, 2).entity.valid(),
        "Mimic copies only its immediate non-Mimic neighbor at its own rarity");
  check(world->loadout(core::AccountId(1))->at(1).kind == w::Petal::mimic,
        "Mimic keeps its inventory/equipment identity for the native client");
  world->profile(copied)->health /= 2;
  const auto health = world->profile(copied)->health;
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  check(slot(*world, 1).entity == copied && near(world->profile(copied)->health, health),
        "resubmitting an unchanged loadout preserves Mimic's body, health and timers");
  loadout[0] = {w::Petal::rose, w::Rarity::common};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  check(slot(*world, 1).kind == w::Petal::rose && !slot(*world, 1).entity.valid(),
        "changing the source updates Mimic and starts the copied petal's swap recharge");
  steps(*world, 70);
  check(world->profile(slot(*world, 1).entity) &&
            world->profile(slot(*world, 1).entity)->rarity == w::Rarity::ultra,
        "the changed Mimic rematerializes at its own rarity");
  loadout[0] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  check(slot(*world, 1).kind == w::Petal::mimic && !slot(*world, 1).entity.valid(),
        "removing the immediate source clears the copied effect");

  loadout = {};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  loadout[2] = {w::Petal::mimic, w::Rarity::ultra};
  auto gap = make_world(loadout);
  check(!slot(*gap, 2).entity.valid(), "Mimic never searches across an empty slot");
  loadout[1] = {w::Petal::corruption, w::Rarity::ultra};
  auto corruption = make_world(loadout);
  check(!slot(*corruption, 2).entity.valid(), "Mimic cannot copy Corruption");
  loadout = {};
  loadout[0] = {w::Petal::mimic, w::Rarity::ultra};
  loadout[4] = {w::Petal::iris, w::Rarity::common};
  loadout[9] = {w::Petal::basic, w::Rarity::common};
  auto wrap = make_world(loadout);
  check(slot(*wrap, 0).kind == w::Petal::iris,
        "leftmost Mimic wraps to the last unlocked active slot, excluding locked/backup slots");
}

void mimic_swap_recharge() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::antennae, w::Rarity::rare};
  auto world = make_world(loadout, {32});
  const auto account = player(*world).account;
  const auto life = player(*world).life;
  const auto baseline = world->player_stats(life);
  const auto swap = [&] {
    world->enqueue_loadout(account, loadout);
    world->step(.05);
  };
  loadout[1] = {w::Petal::mimic, w::Rarity::ultra};
  swap();
  check(slot(*world, 1).entity.valid() && !slot(*world, 0).entity.valid() &&
            near(world->petal_slot_status(life)[1].recharge_progress, 1),
        "a newly equipped Mimic of passive Antennae is immediately ready");

  loadout[0] = {w::Petal::beetle_egg, w::Rarity::ultra};
  swap();
  check(slot(*world, 1).reload_remaining > 20, "the copied Egg starts its long reload");
  loadout[0] = {w::Petal::rose, w::Rarity::ultra};
  loadout[2] = {w::Petal::golden_leaf, w::Rarity::ultra};
  loadout[3] = loadout[2];
  swap();
  const double factor = 1 - attribute(w::Petal::golden_leaf, w::Rarity::ultra, "reload_perc");
  const double multiplier = baseline.reload_multiplier * factor * factor;
  check(multiplier < baseline.reload_multiplier &&
            near(world->player_stats(life).reload_multiplier, multiplier) &&
            near(world->player_stats(life).heal_multiplier, baseline.heal_multiplier),
        "Golden Leaves stack multiplicatively on reload and preserve healing");
  const double reload = *catalog()->petal(w::Petal::rose).rarities[w::Rarity::ultra]->reload_seconds *
                        multiplier;
  check(near(slot(*world, 0).reload_remaining, reload - .05) &&
            near(slot(*world, 1).reload_remaining, reload - .05) &&
            near(world->petal_slot_status(life)[1].recharge_progress, .05 / reload),
        "Mimic replaces the Egg timer with the same modified swap reload as the new Rose");
  swap();
  check(near(slot(*world, 1).reload_remaining, reload - .1),
        "an unchanged source keeps its in-progress copied reload");
  loadout[0] = {w::Petal::antennae, w::Rarity::ultra};
  swap();
  check(!slot(*world, 1).entity.valid(), "an equal Antennae wins over Mimic");
  loadout[0].rarity = w::Rarity::rare;
  swap();
  check(slot(*world, 1).entity.valid() && near(slot(*world, 1).reload_remaining, 0),
        "a previously suppressed passive Mimic activates on the same tick");
  loadout[0] = {w::Petal::beetle_egg, w::Rarity::ultra};
  swap();
  loadout[0] = {w::Petal::antennae, w::Rarity::rare};
  swap();
  check(slot(*world, 1).entity.valid() && near(world->petal_slot_status(life)[1].recharge_progress, 1),
        "a passive copy immediately clears a previous active form's swap recharge");
}

void mimic_unstackable_duplicator_and_magic() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::mimic, w::Rarity::ultra};
  loadout[4] = {w::Petal::air, w::Rarity::ultra};
  auto equal = make_world(loadout);
  check(!slot(*equal, 0).entity.valid() && slot(*equal, 4).entity.valid(),
        "a real unstackable petal beats an equal-rarity Mimic even in a later slot");
  loadout[0].rarity = w::Rarity::super;
  auto higher = make_world(loadout);
  check(slot(*higher, 0).entity.valid() && !slot(*higher, 4).entity.valid() &&
            near(higher->player_stats(player(*higher).life).size_delta,
                 attribute(w::Petal::air, w::Rarity::super, "flower_radius")),
        "a higher-rarity Mimic disables the real unstackable petal and supplies its own stats");
  loadout[4] = {w::Petal::basic, w::Rarity::common};
  auto duplicate = make_world(loadout, {85, 90, 91});
  check(copies(*duplicate, 0) == 2, "Super Duplicator applies to a stackable petal copied by Mimic");
  auto changed_talents = make_world(loadout);
  const auto preserved = slot(*changed_talents, 0).entity;
  changed_talents->profile(preserved)->health /= 2;
  changed_talents->enqueue_talents(core::AccountId(1), {85, 90, 91});
  changed_talents->step(.05);
  check(copies(*changed_talents, 0) == 2 && !changed_talents->profile(preserved) &&
            !slot(*changed_talents, 0).entity.valid() &&
            slot(*changed_talents, 0).reload_remaining > 0,
        "adding a Duplicator copy restarts the copied petal's recharge");
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::ultra};
  loadout[1] = {w::Petal::magic_stinger, w::Rarity::common};
  loadout[2] = {w::Petal::mimic, w::Rarity::ultra};
  loadout[4] = {};
  auto magic = make_world(loadout, {}, 1500);
  check(near(mana(*magic), 850) && slot(*magic, 2).entity.valid(),
        "a magic Mimic pays its own rarity's spawn cost, independently of the source");

  loadout = {};
  loadout[0] = {w::Petal::mjolnir, w::Rarity::unique};
  loadout[1] = {w::Petal::mimic, w::Rarity::ultra};
  auto fragment = make_world(loadout);
  check(fragment->profile(slot(*fragment, 1).entity)->petal == w::Petal::mjolnir &&
            fragment->profile(slot(*fragment, 1).entity)->rarity == w::Rarity::ultra &&
            near(fragment->profile(slot(*fragment, 1).entity)->damage, 364.5),
        "non-Unique Mimic of Mjolnir uses the same client ID with Fragment's rarity and stats");
}

const w::MobDropDefinition& loot(w::Mob mob, w::Petal petal) {
  for (const auto& drop : catalog()->mob(mob).drops)
    if (drop.petal == petal) return drop;
  throw std::runtime_error("missing drop fixture");
}
void magic_drop_tables() {
  const auto& rose = loot(w::Mob::ladybug, w::Petal::rose);
  check(rose.reward(w::Rarity::common, .1) ==
            std::pair{w::Petal::rose, w::Rarity::common} &&
            rose.reward(w::Rarity::common, .1, w::Rarity::common) ==
            std::pair{w::Petal::orb, w::Rarity::common},
        "equipped Orb converts Rose to Orb");
  check(rose.reward(w::Rarity::common, .65, w::Rarity::common) ==
            std::pair{w::Petal::rose, w::Rarity::unusual},
        "ordinary drops above the Orb's rarity remain ordinary at their rolled rarity");
  for (const auto& mob : catalog()->mobs()) {
    for (const auto& drop : mob.drops) {
      for (int sample = 0; sample < 1000; ++sample) {
        const auto reward = drop.reward(w::Rarity::super, (sample + .5) / 1000, w::Rarity::super);
        if (reward && drop.magic_petal != w::Petal::none && reward->first == drop.magic_petal)
          check(reward->second <= w::Rarity::ultra, "magic variants never drop above Ultra");
      }
    }
  }
  for (const auto& mob : catalog()->mobs()) {
    for (const auto& drop : mob.drops) {
      if (drop.petal != w::Petal::golden_leaf && drop.petal != w::Petal::dead_leaf &&
          drop.petal != w::Petal::mecha_missile) continue;
      const auto reward = drop.reward(w::Rarity::common, .001, w::Rarity::unusual);
      check(!drop.roll(w::Rarity::common, .001) && reward &&
                reward->first == drop.magic_petal && reward->second == w::Rarity::unusual,
            "low-rarity mobs can drop the converted variant below the ordinary petal's first tier");
    }
  }
  const auto& direct = loot(w::Mob::firefly_magic, w::Petal::orb);
  check(direct.reward(w::Rarity::common, .1)->first == w::Petal::orb,
        "Magic Firefly directly drops Orb without an equipped Orb");
}

void private_magic_drops() {
  w::Loadout first{}, second{};
  first[0] = {w::Petal::orb, w::Rarity::common};
  second[10] = {w::Petal::orb, w::Rarity::ultra};
  auto world = make_world(first);
  world->enqueue_loadout(core::AccountId(2), second);
  world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world->set_squad_handler([](core::AccountId) {
    return std::vector{core::AccountId(1), core::AccountId(2)};
  });
  world->step(.05);
  bool converted = false, ordinary = false;
  for (int kill = 0; kill < 30; ++kill) {
    const auto target = world->spawn_mob(w::Mob::ladybug, {4500, 4500}, 5, 1);
    world->profile(target)->armor = 0;
    const auto shot = world->spawn_entity(w::EntityKind::projectile, "loot credit",
        {4500, 4500}, 1, 1, core::AccountId(1), player(*world).life);
    world->profile(shot)->damage = 10;
    world->profile(shot)->lifetime = world->elapsed() + 1;
    world->step(.05);
  }
  for (const auto& drop : world->drops()) {
    if (drop.owner == player(*world).account) converted |= drop.kind == w::Petal::orb;
    if (drop.owner == core::AccountId(2)) {
      check(drop.kind != w::Petal::orb, "an Orb in a backup slot does not convert private drops");
      ordinary |= drop.kind == w::Petal::rose;
    }
  }
  check(converted && ordinary, "each squad recipient gets its own Orb-dependent drop conversion");
}

void catalog_spawn_position() {
  auto world = make_world();
  const auto position = center(*world) + core::Vec2{160, -80};
  const auto petal = world->spawn_petal_from_catalog(
      player(*world).life, w::Petal::basic, w::Rarity::common, position, 58, .5);
  check(world->bodies().find(petal)->position == position &&
            world->profile(petal)->previous_position == position,
        "catalog fixture spawning preserves its explicit starting position");
}

void pollen_layout_and_ground() {
  for (const auto [rarity, count] :
       {std::pair{w::Rarity::unusual, 1u}, {w::Rarity::rare, 2u}, {w::Rarity::epic, 3u}}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::pollen, rarity};
    loadout[1] = {w::Petal::basic, w::Rarity::common};
    auto world = make_world(loadout);
    steps(*world, 40);
    check(copies(*world, 0) == count, "Pollen has its exported number of copies");
    std::vector<core::EntityId> original;
    double orbit_radius = -1;
    for (const auto& state : world->petal_states()) {
      const auto* value = world->profile(state.entity);
      if (state.loadout_slot != 0) continue;
      original.push_back(state.entity);
      const double radius = (world->bodies().find(state.entity)->position - center(*world)).length();
      if (orbit_radius >= 0) check(near(radius, orbit_radius), "Pollen copies have no cluster offset");
      orbit_radius = radius;
      check(near(std::fmod(value->orbit_phase - world->profile(original.front())->orbit_phase +
                              6.283185307179586, 6.283185307179586),
                 (original.size() - 1) * 6.283185307179586 / (count + 1)),
            "Pollen copies occupy independent, equally spaced Light-style orbit positions");
    }
    action(*world, sim::input_attack_bit);
    std::vector<core::Vec2> positions;
    const double expires = world->profile(original.front())->lifetime;
    for (const auto id : original) {
      check(world->profile(id) && !world->profile(id)->orbit &&
                near((world->bodies().find(id)->position - center(*world)).length(),
                     world->combat_rules().attack_radius),
            "attack places each original Pollen body at the base attack radius");
      positions.push_back(world->bodies().find(id)->position);
    }
    check(!slot(*world, 0).entity.valid(), "Pollen begins recharging immediately after placement");
    action(*world, 0, 0, 100);
    steps(*world, 40);
    check(slot(*world, 0).entity.valid(), "new orbiting Pollen coexists with the ground copies");
    for (std::size_t index = 0; index < original.size(); ++index)
      check(world->bodies().find(original[index])->position == positions[index],
            "ground Pollen stays fixed while its owner moves");
    while (world->elapsed() + .05 < expires - 1e-8) world->step(.05);
    check(world->profile(original.front()), "ground Pollen persists for five seconds");
    steps(*world, 2);
    check(!world->profile(original.front()), "ground Pollen expires after five seconds");
  }
  w::Loadout loadout{};
  loadout[0] = {w::Petal::pollen, w::Rarity::epic};
  auto defending = make_world(loadout);
  const auto first = slot(*defending, 0).entity;
  action(*defending, sim::input_defend_bit);
  steps(*defending, 7);
  check(defending->profile(first)->orbit && events(*defending, "ground-petal") == 0,
        "Pollen waits for its half-second activation delay");
  defending->step(.05);
  check(!defending->profile(first)->orbit &&
            near((defending->bodies().find(first)->position - center(*defending)).length(),
                 defending->combat_rules().defend_radius),
        "defend retracts Pollen before placing it on the ground");
  const auto point = defending->bodies().find(first)->position;
  const auto mob = dummy(*defending, point);
  defending->step(.05);
  check(defending->profile(mob)->health < 1000000,
        "ground Pollen damages an enemy that contacts it");
  const auto shot = defending->spawn_entity(w::EntityKind::projectile, "incoming", point, 1, 1);
  defending->profile(shot)->hostile = true;
  defending->profile(shot)->lifetime = 2;
  defending->step(.05);
  check(!defending->profile(shot), "ground Pollen intercepts hostile projectiles");
}

void moving_burst_healers() {
  for (const auto kind : {w::Petal::rose, w::Petal::dahlia}) {
    for (const auto stance : {std::uint8_t{0}, sim::input_attack_bit, sim::input_defend_bit}) {
      for (const double dt : {.01, .05}) {
        w::Loadout loadout{};
        loadout[0] = {kind, w::Rarity::unusual};
        auto world = make_world(loadout);
        steps(*world, 30);
        const auto start = center(*world);
        world->profile(player(*world).body)->health -= 40;
        for (const auto& state : world->petal_states()) {
          world->bodies().find(state.entity)->position = start - core::Vec2{100, 0};
          world->profile(state.entity)->orbit_velocity = {};
        }
        action(*world, stance, 0, 100);
        for (int tick = 0; tick < static_cast<int>(1.5 / dt); ++tick) world->step(dt);
        check(events(*world, "petal-heal") > 0 && (center(*world) - start).length() > 300,
              "Rose and Dahlia catch and heal a flower moving at full speed in every stance");
      }
    }
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::unusual};
    auto world = make_world(loadout);
    world->enqueue_loadout(core::AccountId(2), {});
    world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world->step(.05);
    const auto ally = *world->players().find_account(core::AccountId(2));
    world->bodies().find(ally.body)->position = center(*world) + core::Vec2{80, 0};
    world->profile(ally.body)->health -= 40;
    const double before = world->profile(ally.body)->health;
    action(*world, 0, 0, 100);
    for (std::uint32_t sequence = 1; sequence <= 60; ++sequence) {
      check(world->enqueue_input(core::ConnectionId(2), ally.life,
          {sequence, sim::input_baseline_bit, 0, 100, 255, 1}), "moving ally input accepted");
      world->step(.05);
    }
    check(events(*world, "petal-heal") > 0 && world->profile(ally.body)->health > before,
          "Rose and Dahlia can be consumed by a nearby moving ally");
  }
  w::Loadout loadout{};
  loadout[0] = loadout[1] = {w::Petal::rose, w::Rarity::common};
  auto surplus = make_world(loadout);
  steps(*surplus, 40);
  surplus->profile(player(*surplus).body)->health -= 1;
  for (const auto& state : surplus->petal_states()) {
    surplus->bodies().find(state.entity)->position = center(*surplus);
    surplus->profile(state.entity)->orbit_velocity = {};
  }
  surplus->step(.05);
  check(events(*surplus, "petal-heal") == 1 &&
            static_cast<unsigned>(slot(*surplus, 0).entity.valid()) +
                static_cast<unsigned>(slot(*surplus, 1).entity.valid()) == 1,
        "surplus Roses return to orbit instead of being consumed by a queued full heal");
}

void missile_launch_and_durability() {
  for (const auto kind : {w::Petal::missile, w::Petal::magic_missile, w::Petal::mecha_missile}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::magic_cactus, w::Rarity::rare};
    loadout[1] = {kind, w::Rarity::rare};
    auto world = make_world(loadout, {}, 100);
    steps(*world, 12);
    const auto id = slot(*world, 1).entity;
    world->bodies().find(id)->position = center(*world) + core::Vec2{0, 65};
    world->profile(id)->orbit_velocity = {};
    world->profile(id)->health /= 2;
    const double health = world->profile(id)->health;
    action(*world, sim::input_attack_bit);
    const auto* launched = world->profile(id);
    check(launched && launched->kind == w::EntityKind::projectile && near(launched->health, health) &&
              near(world->bodies().find(id)->facing.x, 0) &&
              world->bodies().find(id)->facing.y > 0 &&
              !launched->homing && !slot(*world, 1).entity.valid(),
          "all Missile variants launch radially with the same entity and remaining health");
    check(kind == w::Petal::missile ? near(launched->projectile_cruise_speed, 600) :
              kind == w::Petal::mecha_missile ? near(launched->petal_projectile_acceleration, 4000) :
                                               near(launched->velocity.length(), 520),
          "recorded Missile families use their measured cruise or thrust while Magic keeps its model");
    action(*world, 0);
    steps(*world, 30);
    check(slot(*world, 1).entity.valid() && slot(*world, 1).entity != id &&
              (kind == w::Petal::missile ? !world->profile(id) : world->profile(id) != nullptr),
          "recharge starts at launch, matching ordinary flight TTL and overlapping longer variants");
    if (kind == w::Petal::magic_missile)
      check(near(mana(*world), 100 - 2 * 21.6), "Magic Missile pays once per spawned replacement");
    const auto replacement = slot(*world, 1).entity;
    action(*world, sim::input_attack_bit | sim::input_defend_bit);
    steps(*world, 12);
    check(world->profile(replacement) &&
              world->profile(replacement)->kind == w::EntityKind::projectile &&
              !slot(*world, 1).entity.valid(),
          "simultaneous attack and defend launches every Missile variant");

    auto contact = make_world(loadout, {}, 100);
    steps(*contact, 12);
    const auto missile = slot(*contact, 1).entity;
    action(*contact, sim::input_attack_bit);
    action(*contact, 0);
    const core::Vec2 point{4500, 4500};
    contact->bodies().find(missile)->position = point;
    auto* value = contact->profile(missile);
    value->velocity = {};
    value->projectile_cruise_speed = 0;
    value->petal_projectile_acceleration = 0;
    value->petal_projectile_inertia = {};
    value->lifetime = 2;
    const double full_health = value->max_health, damage = value->damage;
    const auto target = dummy(*contact, point);
    contact->profile(target)->damage = 1;
    contact->step(.05);
    check(contact->profile(missile) && near(contact->profile(missile)->health, full_health - 10) &&
              near(contact->profile(target)->health, 1000000 - damage * (10 - 45 / full_health)),
          "launched Missiles exchange durability and scale each of ten hits by remaining health");
    contact->erase_entity(target);
    const auto incoming = contact->spawn_entity(
        w::EntityKind::projectile, "incoming", contact->bodies().find(missile)->position, 1, 1000);
    contact->profile(incoming)->hostile = true;
    contact->profile(incoming)->damage = 100;
    contact->profile(incoming)->lifetime = 2;
    contact->step(.05);
    check(!contact->profile(missile), "a launched Missile is destroyed when collision depletes its health");

    auto melee = make_world(loadout, {}, 100);
    steps(*melee, 12);
    const auto orbiting = slot(*melee, 1).entity;
    const auto mob = dummy(*melee, melee->bodies().find(orbiting)->position);
    melee->step(.05);
    double dealt = 0;
    for (const auto& event : melee->events()) {
      const auto* health = event.get<w::event::HealthChange>();
      if (health && event.entity == mob && health->hit.source.entity == orbiting) dealt -= health->delta;
    }
    check(near(dealt, *catalog()->petal(kind).rarities[w::Rarity::rare]->damage * 2),
          "unlaunched Missile variants deal twenty percent damage on each of ten contacts");
  }
}

void missile_aim_and_guidance() {
  for (const auto kind : {w::Petal::missile, w::Petal::magic_missile}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
    loadout[1] = {kind, w::Rarity::common};
    auto world = make_world(loadout, {}, 100);
    steps(*world, 12);
    const auto id = slot(*world, 1).entity;
    const auto point = center(*world) + core::Vec2{65, 0};
    world->bodies().find(id)->position = point;
    world->profile(id)->orbit_velocity = {};
    dummy(*world, point + core::Vec2{0, -80});
    const auto target = dummy(*world, point + core::Vec2{200, 60});
    action(*world, sim::input_attack_bit, 3.141592653589793, 0);
    const auto direction = world->bodies().find(id)->facing;
    check((direction - core::normalized_or(core::Vec2{200, 60}, {}, 1e-9)).length() < 1e-6,
          "initial aim assistance chooses an eligible forward target despite a closer side target");
    world->bodies().find(target)->position += {0, 150};
    world->step(.05);
    check(world->bodies().find(id)->facing == direction,
          "normal and Magic Missiles retain their launch heading despite later target movement");
  }
  for (const int controller : {-2, -1, 0, 1, 2, 3}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::mecha_missile, w::Rarity::rare};
    if (controller >= 0) loadout[controller == 3 ? 10 : 1] = {
        w::Petal::mecha_antennae, controller == 0 ? w::Rarity::unusual :
                                controller == 2 ? w::Rarity::epic : w::Rarity::rare};
    if (controller == -2) loadout[5] = {w::Petal::mecha_antennae, w::Rarity::rare};
    auto world = make_world(loadout);
    steps(*world, 12);
    const auto id = slot(*world, 0).entity;
    const auto point = center(*world) + core::Vec2{0, 65};
    world->bodies().find(id)->position = point;
    world->profile(id)->orbit_velocity = {};
    const auto target = dummy(*world, point + core::Vec2{200, -100});
    action(*world, sim::input_attack_bit);
    const bool guided = controller == 1 || controller == 2;
    check(world->profile(id)->homing == guided && world->view(id)->petal_flags == (guided ? 1 : 0),
          "Mecha guidance and its native red dot require an unlocked active controller of sufficient rarity");
    if (guided) {
      const auto direction = core::normalized_or(world->profile(id)->velocity, {}, 1e-9);
      loadout[1] = {};
      world->enqueue_loadout(core::AccountId(1), loadout);
      world->bodies().find(target)->position += {0, 200};
      action(*world, 0);
      check(!world->profile(id)->homing && world->view(id)->petal_flags == 0 &&
                (core::normalized_or(world->profile(id)->velocity, {}, 1e-9) - direction).length() < 1e-9,
            "removing Mecha Antennae immediately ends tracking and clears the native red dot");
    } else {
      check(near(world->bodies().find(id)->facing.x, 0) &&
                world->bodies().find(id)->facing.y > 0,
            "uncontrolled Mecha Missile has no ordinary Missile aim assistance");
    }
  }
}

void mana_transfer_and_wire() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
  auto world = make_world(loadout, {}, 75);
  auto incoming = *world->transfer_snapshot(core::AccountId(1));
  check(near(incoming.mana, 75), "map transfer snapshots retain current mana");
  w::WorldInstance destination(core::WorldInstanceId(95), map(), 12, catalog());
  incoming.mana = std::numeric_limits<double>::quiet_NaN();
  check(!destination.accept_transfer(incoming, {3000, 3000}), "invalid transferred mana is rejected");
  incoming.mana = 75;
  check(destination.accept_transfer(incoming, {3000, 3000}) && near(mana(destination), 75),
        "map transfer preserves mana without filling the new pool");
  destination.enqueue_kill(player(destination).life);
  destination.step(.05);
  const auto dead = destination.view(player(destination).body);
  check(near(dead->mana, 0) && near(dead->max_mana, 0),
        "death clears the old mana pool and hides its native bar");

  for (const auto [amount, maximum, expected] :
       {std::array<double, 3>{0, 0, 0}, {0, 100, 1}, {50, 100, 128}, {100, 100, 255}}) {
    const auto bytes = wire::mana_delta(32769, amount, maximum);
    wire::Reader reader(bytes);
    check(reader.u32() == 32769 && reader.u8() == wire::protocol::entity_header::xor_mask &&
              reader.varuint() == wire::protocol::tags::end &&
              reader.varuint() == (11 ^ wire::protocol::tags::xor_mask) &&
              reader.u8() == expected && reader.varuint() == wire::protocol::tags::end &&
              reader.empty(),
          "mana uses the original client's field 11 byte, including its empty-bar visibility");
  }
}
}  // namespace

int main() {
  try {
    spawn_cost_and_recharge();
    blueberries_and_missile();
    unique_mjolnir_contact();
    sources_and_capacity();
    cotton_damage_and_order();
    eye_stick_and_bubble();
    magic_stick_uses_selected_catalog();
    magic_stick_independent_caps();
    mimic_identity_and_neighbors();
    mimic_swap_recharge();
    mimic_unstackable_duplicator_and_magic();
    magic_drop_tables();
    private_magic_drops();
    catalog_spawn_position();
    pollen_layout_and_ground();
    moving_burst_healers();
    missile_launch_and_durability();
    missile_aim_and_guidance();
    mana_transfer_and_wire();
    std::cout << "Magic, Mimic, Pollen, burst healing and Missile regressions passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
