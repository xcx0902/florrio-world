#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>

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
bool near(double a, double b, double epsilon = 1e-6) {
  return std::abs(a - b) <= epsilon;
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
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(92), std::move(map),
                                                  17, catalog());
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->enqueue_level(core::AccountId(1), 55);
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  const auto* player = world->players().find_account(core::AccountId(1));
  world->profile(player->body)->status.invulnerable_until = 0;
  return world;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
core::Vec2 center(const w::WorldInstance& world) {
  return world.bodies().find(player(world).body)->position;
}
core::EntityId dummy(w::WorldInstance& world, core::Vec2 position, double health = 100000) {
  const auto id = world.spawn_mob(w::Mob::rock, position, 5, health);
  world.profile(id)->damage = 0;
  world.profile(id)->armor = 0;
  return id;
}
core::EntityId contact_petal(w::WorldInstance& world, w::Petal kind, core::Vec2 position) {
  const auto id = world.spawn_entity(w::EntityKind::petal, "contact fixture", position, 3, 100,
                                     player(world).account, player(world).life);
  auto* value = world.profile(id);
  value->petal = kind;
  value->orbit = true;
  return id;
}
core::EntityId hostile_hit(w::WorldInstance& world, double damage) {
  const auto id = world.spawn_entity(w::EntityKind::projectile, "incoming fixture", center(world),
                                     1, 100);
  auto* value = world.profile(id);
  value->petal = w::Petal::missile;
  value->hostile = true;
  value->damage = damage;
  value->lifetime = 2;
  return id;
}
double attr(w::Petal kind, w::Rarity rarity, const std::string& key) {
  return catalog()->petal(kind).rarities[rarity]->attributes.at(key);
}
core::EntityId equipped(const w::WorldInstance& world, std::size_t index) {
  for (const auto& slot : world.petal_states()) {
    if (slot.loadout_slot == index) return slot.entity;
  }
  return {};
}

void petal_health_scaled_contacts() {
  for (const double health : {1000.0, 500.0, 250.0}) {
    auto world = make_world();
    const auto point = center(*world) + core::Vec2{200, 0};
    const auto petal = contact_petal(*world, w::Petal::basic, point);
    auto* source = world->profile(petal);
    source->health = health;
    source->max_health = 1000;
    source->damage = 20;
    source->armor = 3;
    const auto target = world->spawn_mob(w::Mob::rock, point, 5, 1000);
    auto* mob = world->profile(target);
    check(near(mob->armor, *catalog()->mob(w::Mob::rock).rarities[w::Rarity::common]->armor),
          "custom-health mob spawns retain their catalog armor");
    mob->armor = 3;
    mob->damage = 8;

    world->step(.05);
    double first = 0;
    for (int hit = 0; hit < 10; ++hit) first += std::max(0.0, (health - 5 * hit) / 1000 * 20 - 3);
    check(near(mob->health, 1000 - first) && near(source->health, health - 50),
          "each of ten hits scales by remaining petal health before the target's flat armor");
    // This fixture has no orbit slot. Put it back in contact after the radial
    // correction so the next assertion isolates damage, rather than motion.
    world->bodies().find(petal)->position = point;
    world->step(.05);
    double second = 0;
    for (int hit = 10; hit < 20; ++hit) second += std::max(0.0, (health - 5 * hit) / 1000 * 20 - 3);
    check(near(mob->health, 1000 - first - second) && near(source->health, health - 100) &&
              near(source->damage, 20),
          "later contacts use the petal's new health while mob damage and base petal damage stay fixed");

    mob->armor = source->armor = 100;
    const double mob_health = mob->health;
    const double petal_health = source->health;
    world->bodies().find(petal)->position = point;
    world->step(.05);
    check(near(mob->health, mob_health) && near(source->health, petal_health),
          "armor above achieved damage blocks health loss without healing either participant");
  }

  auto triangle_world = make_world();
  const auto point = center(*triangle_world) + core::Vec2{200, 0};
  const auto triangle = contact_petal(*triangle_world, w::Petal::triangle, point);
  triangle_world->profile(triangle)->health = 50;
  const auto target = dummy(*triangle_world, point);
  triangle_world->profile(target)->armor = 3;
  triangle_world->step(.05);
  const double damage = attr(w::Petal::triangle, w::Rarity::common, "triangle_base_damage") * .5;
  check(near(triangle_world->profile(target)->health, 100000 - 10 * std::max(0.0, damage - 3)),
        "Triangle applies its health fraction after computing its special base damage");

  w::Loadout loadout{};
  loadout[0] = {w::Petal::bone, w::Rarity::unusual};
  auto bone_world = make_world(loadout);
  check(near(bone_world->profile(equipped(*bone_world, 0))->armor,
             attr(w::Petal::bone, w::Rarity::unusual, "armor")),
        "equipped petals load their armor at the selected rarity");
}

void mitigated_mob_armor() {
  for (const double damage : {20.0, 200.0}) {
    auto world = make_world();
    const auto point = center(*world) + core::Vec2{200, 0};
    const auto petal = contact_petal(*world, w::Petal::basic, point);
    world->profile(petal)->health = 50;
    world->profile(petal)->damage = damage;
    const auto target = world->spawn_mob_from_catalog(w::Mob::beetle_nazar, w::Rarity::common, point);
    auto* mob = world->profile(target);
    mob->health = mob->max_health = 10000;
    mob->damage = 0;
    mob->status.shock_until = 10;
    const double health = mob->health;
    const double applied = std::max(0.0, damage * .5 * .02 - mob->armor);
    world->step(.05);
    const double uncharged = std::max(0.0, damage * .5 - mob->armor);
    check(near(mob->health, health - 3 * applied - 7 * uncharged),
          "three charged hits and seven ordinary hits each subtract the target armor");
    const auto recorded = std::count_if(world->events().begin(), world->events().end(),
        [&](const auto& event) {
          const auto* health = event.template get<w::event::HealthChange>();
          return health && event.entity == target && near(health->delta, -applied);
        });
    check(recorded == (applied > 0 ? 3 : 0),
          "mitigated hits record only their actual health loss for native feedback and credit");
  }
}

void damaged_petal_projectile() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::missile, w::Rarity::common};
  auto world = make_world(loadout);
  auto* source = world->profile(equipped(*world, 0));
  source->health = source->max_health * .4;
  const double damage = source->damage * .4;
  const auto target = dummy(*world, center(*world) + core::Vec2{1000, 1000}, 1000);
  world->profile(target)->armor = 3;
  world->enqueue_input(core::ConnectionId(1), player(*world).life,
                       {1, sim::input_baseline_bit | sim::input_attack_bit, 0, 0, 255, 1});
  bool launched{};
  for (int tick = 0; tick < 40 && near(world->profile(target)->health, 1000); ++tick) {
    world->step(.05);
    for (const auto& entity : world->visible_entities()) {
      if (entity.kind != w::EntityKind::projectile || entity.petal != w::Petal::missile) continue;
      const auto* projectile = world->profile(entity.id);
      check(near(projectile->health / projectile->max_health, .4),
            "launched petals preserve their remaining health fraction");
      if (!launched) {
        world->bodies().find(target)->position =
            entity.position + core::normalized_or(projectile->velocity, {1, 0}, 1e-9) * 70;
      }
      launched = true;
    }
  }
  check(launched && near(world->profile(target)->health, 1000 - 10 * std::max(0.0, damage - 3)),
        "a damaged Missile applies scaled damage and armor to each of ten contacts: expected " +
            std::to_string(1000 - 10 * std::max(0.0, damage - 3)) + ", got " +
            std::to_string(world->profile(target)->health));
}

void native_projectile_durability() {
  for (const auto type : {1, 2, 3, 6, 7, 11}) {
    auto world = make_world();
    const auto point = center(*world) + core::Vec2{200, 0};
    const auto petal = contact_petal(*world, w::Petal::basic, point);
    world->profile(petal)->damage = 10;
    const auto shot = world->spawn_entity(w::EntityKind::projectile, "durable missile", point,
                                           3, 100);
    auto* missile = world->profile(shot);
    missile->petal = w::Petal::missile;
    missile->native_projectile_type = type;
    missile->hostile = true;
    missile->damage = 20;
    missile->projectile_age = .05;
    missile->lifetime = 1;
    const auto overlap = [&] {
      // Body separation follows each hit; explicitly arrange another contact.
      world->bodies().find(petal)->position = point;
      world->bodies().find(shot)->position = point;
      world->profile(petal)->orbit_velocity = {};
      world->profile(shot)->velocity = {};
    };

    world->step(.05);
    missile = world->profile(shot);
    check(missile && near(missile->health, 90) && near(world->profile(petal)->health, 80),
          "native projectile " + std::to_string(type) +
              " exchanges damage once and survives a nonlethal interception");
    if (!missile) continue;
    overlap();
    world->step(.05);
    missile = world->profile(shot);
    check(missile && near(missile->health, 82) && near(world->profile(petal)->health, 62),
          "repeated missile contacts scale both sides by their remaining durability");
    if (!missile) continue;

    const auto behind = contact_petal(*world, w::Petal::basic, point);
    world->profile(behind)->damage = 0;
    world->profile(petal)->damage = 10000;
    overlap();
    world->step(.05);
    check(!world->profile(shot) && near(world->profile(behind)->health, 100),
          "a destroyed missile cannot damage a later target in the same tick");

    const auto expired = world->spawn_entity(w::EntityKind::projectile, "missile lifetime",
        point + core::Vec2{500, 0}, 3, 100);
    auto* expiring = world->profile(expired);
    expiring->native_projectile_type = type;
    expiring->hostile = true;
    expiring->projectile_age = .05;
    expiring->lifetime = .01;
    world->step(.05);
    check(!world->profile(expired) && std::ranges::count_if(world->events(), [&](const auto& event) {
            return event.template is<florr::world::event::ProjectileExpired>() && event.entity == expired;
          }) == 1,
          "a surviving missile still expires at the end of its lifetime");
  }
}

void lightning_factions_and_projectile_bounces() {
  auto world = make_world();
  const auto origin = center(*world) + core::Vec2{200, 0};
  const auto first = dummy(*world, origin);
  const auto second = dummy(*world, origin + core::Vec2{200, 0});
  const auto last = dummy(*world, origin + core::Vec2{400, 0});
  const auto ally = dummy(*world, origin + core::Vec2{50, 0});
  world->profile(ally)->owner = player(*world).account;
  world->profile(ally)->owner_life = player(*world).life;
  const auto missile = world->spawn_entity(w::EntityKind::projectile, "native missile",
                                           origin + core::Vec2{80, 0}, 2, 100);
  auto* projectile = world->profile(missile);
  projectile->petal = w::Petal::missile;
  projectile->native_projectile_type = 2;
  projectile->hostile = true;
  projectile->lifetime = 10;
  const auto source = contact_petal(*world, w::Petal::lightning, origin);
  world->profile(source)->chain_damage = 100;
  world->profile(source)->chain_bounces = 3;
  world->step(.05);
  check(near(world->profile(first)->health, 99900) &&
            near(world->profile(second)->health, 99900),
        "Lightning applies equal full damage to each reached hostile mob");
  check(near(world->profile(last)->health, 100000) &&
            near(world->profile(ally)->health, 100000),
        "a hostile projectile consumes a bounce and allied mobs are excluded");
  check(world->profile(missile) && near(world->profile(missile)->health, 100) &&
            world->profile(missile)->status.shock_until == 0,
        "Lightning's projectile hop neither damages nor stuns the projectile");
  check(!world->profile(source), "one Lightning contact consumes its petal exactly once");
  const auto arcs = std::count_if(world->events().begin(), world->events().end(),
                                  [](const auto& event) { return event.template is<florr::world::event::LightningArc>(); });
  check(arcs == 3, "one Lightning activation emits exactly its three native arcs");
}

void catalog_lightning_contact_chain() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::lightning, rarity};
    auto world = make_world(loadout);
    const auto origin = center(*world) + core::Vec2{200, 0};
    const auto source = equipped(*world, 0);
    world->bodies().find(source)->position = origin;
    const auto first = dummy(*world, origin);
    const auto second = dummy(*world, origin + core::Vec2{200, 0});
    const auto third = dummy(*world, origin + core::Vec2{400, 0});
    world->step(.001);
    const auto damage = attr(w::Petal::lightning, rarity, "lightning");
    check(!world->profile(source) &&
              near(world->profile(first)->health, 100000 - damage) &&
              near(world->profile(second)->health, 100000 - damage) &&
              near(world->profile(third)->health,
                   rarity == w::Rarity::common ? 100000 : 100000 - damage),
          "equipped catalog Lightning conducts its exported damage and rarity-specific bounce count");
  }

  w::Loadout loadout{};
  loadout[0] = {w::Petal::lightning, w::Rarity::unusual};
  auto intercepted = make_world(loadout);
  const auto petal = equipped(*intercepted, 0);
  const auto point = center(*intercepted) + core::Vec2{200, 0};
  intercepted->bodies().find(petal)->position = point;
  const auto missile = intercepted->spawn_entity(w::EntityKind::projectile, "hostile missile",
                                                 point, 5, 100);
  auto* projectile = intercepted->profile(missile);
  projectile->petal = w::Petal::missile;
  projectile->native_projectile_type = 2;
  projectile->hostile = true;
  projectile->damage = 0;
  projectile->lifetime = 10;
  intercepted->step(.001);
  check(intercepted->profile(petal) &&
            std::ranges::none_of(intercepted->events(), [](const auto& event) {
              return event.template is<florr::world::event::LightningArc>();
            }), "projectile contact alone cannot consume or discharge Lightning");
  if (!intercepted->profile(petal)) return;
  intercepted->bodies().find(petal)->position = point;
  const auto target = dummy(*intercepted, point);
  const auto neighbor = dummy(*intercepted, point + core::Vec2{200, 0});
  intercepted->step(.001);
  const auto damage = attr(w::Petal::lightning, w::Rarity::unusual, "lightning");
  check(!intercepted->profile(petal) &&
            near(intercepted->profile(target)->health, 100000 - damage) &&
            near(intercepted->profile(neighbor)->health, 100000 - damage),
        "Lightning preserved through projectile contact subsequently conducts on mob contact");
}

void bone_armor_and_fang_applied_damage() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto bone = contact_petal(*world, w::Petal::bone, point);
  world->profile(bone)->health = world->profile(bone)->max_health = 1000;
  world->profile(bone)->armor = 40;
  const auto rock = dummy(*world, point);
  world->profile(rock)->damage = 30;
  double remaining_health = 1000;
  double remaining_armor = 40;
  auto contact_round = [&] {
    for (int hit = 0; hit < 10; ++hit) {
      remaining_health -= std::max(0.0, 30 - remaining_armor);
      remaining_armor *= .5;
    }
  };
  contact_round();
  world->step(.05);
  check(world->profile(bone) && near(world->profile(bone)->health, remaining_health) &&
            near(world->profile(bone)->armor, remaining_armor),
        "Bone halves armor after every hit, including the completely blocked first hit");
  world->bodies().find(bone)->position = point;
  contact_round();
  world->step(.05);
  check(world->profile(bone) && near(world->profile(bone)->health, remaining_health) &&
            near(world->profile(bone)->armor, remaining_armor),
        "Bone's next contact uses the armor remaining from all previous hits");

  auto fang_world = make_world();
  auto* flower = fang_world->profile(player(*fang_world).body);
  flower->health = 100;
  flower->status.heal_reduction = .5;
  flower->status.heal_reduction_until = 10;
  const auto fang_point = center(*fang_world) + core::Vec2{200, 0};
  const auto fang = contact_petal(*fang_world, w::Petal::fang, fang_point);
  fang_world->profile(fang)->damage = 100;
  dummy(*fang_world, fang_point, 30);
  const double fraction = attr(w::Petal::fang, w::Rarity::common, "damage_healed");
  fang_world->step(.05);
  check(near(flower->health, 100 + 30 * fraction * .5),
        "Fang heals from applied damage including overkill and normal healing reduction");
}

void cotton_overflow_and_lotus_slot_order() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::cotton, w::Rarity::common};
  loadout[1] = {w::Petal::cotton, w::Rarity::common};
  auto world = make_world(loadout);
  const auto first = equipped(*world, 0);
  const auto second = equipped(*world, 1);
  world->profile(first)->health = 3;
  world->profile(second)->health = 4;
  const double before = world->profile(player(*world).body)->health;
  hostile_hit(*world, 10);
  world->step(.05);
  check(!world->profile(first) && !world->profile(second) &&
            near(world->profile(player(*world).body)->health, before - 3),
        "Cotton spends health left to right and carries overflow through to the flower");

  for (const bool lotus_first : {false, true}) {
    loadout = {};
    loadout[lotus_first ? 0 : 1] = {w::Petal::lotus, w::Rarity::common};
    loadout[lotus_first ? 1 : 0] = {w::Petal::cotton, w::Rarity::common};
    auto order = make_world(loadout);
    const auto cotton = equipped(*order, lotus_first ? 1 : 0);
    order->profile(cotton)->health = 100;
    auto& status = order->profile(player(*order).body)->status;
    status.poison_dps = 40;
    status.poison_until = order->elapsed() + 1;
    order->step(.1);
    const double lost = lotus_first ? 4 - .1 * attr(w::Petal::lotus, w::Rarity::common,
                                                   "poison_resistance") : 4;
    check(near(order->profile(cotton)->health, 100 - lost),
          "Cotton before Lotus absorbs raw poison; Lotus before Cotton negates poison first");
  }
}

double independent_poison(double dt, bool lotus) {
  w::Loadout loadout{};
  if (lotus) loadout[0] = {w::Petal::lotus, w::Rarity::common};
  auto world = make_world(loadout);
  auto* flower = world->profile(player(*world).body);
  const double before = flower->health;
  const double now = world->elapsed();
  const auto source = [&](std::uint32_t slot) { return core::EntityId{world->id(), slot, 1}; };
  flower->status.poison_effects = {
      {10, now + .2, source(10), core::LifeId(100), core::AccountId(1), w::Mob::none},
      {20, now + .1, source(11), core::LifeId(100), core::AccountId(1), w::Mob::none},
      {30, now + .2, source(12), core::LifeId(101), core::AccountId(2), w::Mob::none},
      {40, now + .2, source(13), {}, {}, w::Mob::spider},
      {15, now + .2, source(14), {}, {}, w::Mob::spider},
      {5, now + .2, source(15), {}, {}, w::Mob::bee}};
  for (double passed = 0; passed < .2 - 1e-9; passed += dt) world->step(dt);
  return before - flower->health;
}
void poison_groups_and_partial_expiry() {
  check(near(independent_poison(.1, false), 18) &&
            near(independent_poison(.05, false), 18),
        "poison adds different players/species while one player's or species' poison uses its strongest source");
  check(near(independent_poison(.1, true), 15.2) &&
            near(independent_poison(.05, true), 15.2),
        "independent poison groups share one finite Lotus budget per interval");

  auto world = make_world();
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto pincer = contact_petal(*world, w::Petal::pincer, point);
  world->profile(pincer)->poison_on_hit = 20;
  world->profile(pincer)->poison_seconds = .15;
  const auto target = dummy(*world, point);
  world->step(.05);
  world->erase_entity(pincer);
  world->step(.1);
  world->step(.1);
  check(near(world->profile(target)->health, 99997),
        "Pincer poison survives source destruction and integrates the final partial interval");
}

void dandelion_healing_debuff_stacks_and_expiry() {
  auto world = make_world();
  const auto body = player(*world).body;
  const auto hit = [&](double seconds) {
    const auto seed = hostile_hit(*world, 1);
    auto* value = world->profile(seed);
    value->petal = w::Petal::dandelion;
    value->native_projectile_type = 1;
    value->heal_reduction_on_hit = .2;
    value->heal_reduction_seconds = seconds;
    world->step(.05);
  };
  hit(.2);
  check(near(world->profile(body)->status.heal_reduction, .2),
        "one native Dandelion hit applies its exported healing reduction");
  hit(.4);
  check(near(world->profile(body)->status.heal_reduction, .4),
        "independent Dandelion hits stack rather than replacing one strongest value");
  world->step(.2);
  check(near(world->profile(body)->status.heal_reduction, .2),
        "expiring one Dandelion hit preserves the other hit's remaining duration");
  world->step(.25);
  check(near(world->profile(body)->status.heal_reduction, 0),
        "the last Dandelion expiration restores normal healing");
  for (unsigned count = 0; count < 6; ++count) hit(30);
  check(near(world->profile(body)->status.heal_reduction, 1),
        "multiple Dandelion hits can stop healing without producing negative healing");
}

void catalog_dandelion_reduces_starfish_regeneration() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.neutral_radius = 200;
  rules.orbit_speed = .001;
  world->set_combat_rules(rules);
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto target = world->spawn_mob(w::Mob::starfish, point, 5, 100000);
  auto* starfish = world->profile(target);
  starfish->health = 25000;
  starfish->damage = 100000;
  starfish->armor = 0;
  starfish->status.shock_until = world->elapsed() + 60;
  const double regeneration =
      catalog()->mob_behavior(w::Mob::starfish).mechanic("regenPercentMaxHealthPerSecond", 0) /
      100 * starfish->max_health * .05;
  check(regeneration > 0, "the Starfish fixture uses its catalogued regeneration rate");
  for (unsigned hits = 1; hits <= 5; ++hits) {
    const auto petal = world->spawn_petal_from_catalog(
        player(*world).life, w::Petal::dandelion, w::Rarity::unusual,
        world->bodies().find(target)->position, 200, 0);
    world->step(.05);
    const double reduction = std::min(1.0, .2 * hits);
    check(!world->profile(petal) && near(starfish->status.heal_reduction, reduction) &&
              near(starfish->status.heal_reduction_until, world->elapsed() + 30),
          "a catalogued Dandelion applies one lasting stack even when the contact breaks it: hit " +
              std::to_string(hits) + ", reduction " +
              std::to_string(starfish->status.heal_reduction));
    const double before = starfish->health;
    world->step(.05);
    check(near(starfish->health - before, regeneration * (1 - reduction)),
          "real Dandelion contacts progressively reduce and finally stop Starfish regeneration: hit " +
              std::to_string(hits) + ", healing " + std::to_string(starfish->health - before));
  }
}

void mob_dandelion_projectile_reduces_leaf_healing() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::leaf, w::Rarity::unusual};
  auto world = make_world(loadout);
  for (unsigned tick = 0; tick < 60; ++tick) world->step(.05);
  const auto body = player(*world).body;
  auto* flower = world->profile(body);
  flower->health = flower->max_health / 2;
  const double healing = attr(w::Petal::leaf, w::Rarity::unusual, "heal_per_second") * .05;
  const double before_normal = flower->health;
  world->step(.05);
  check(near(flower->health - before_normal, healing),
        "Leaf heals normally before the native Dandelion projectile lands");

  const auto plant = world->spawn_mob_from_catalog(
      w::Mob::dandelion, w::Rarity::common, center(*world) + core::Vec2{1000, 0});
  world->step(.05);
  core::EntityId seed;
  for (const auto& entity : world->visible_entities()) {
    if (entity.projectile_source != plant || entity.native_projectile_type != 1) continue;
    if (!seed.valid()) seed = entity.id;
    else world->erase_entity(entity.id);
  }
  check(seed.valid(), "the real Dandelion mob materializes its native seeds");
  if (!seed.valid()) return;
  world->profile(plant)->health = 0;
  world->step(.05);
  auto* shot = world->profile(seed);
  check(shot && !shot->projectile_attached,
        "the plant's death releases the original Dandelion projectile");
  if (!shot) return;
  world->bodies().find(seed)->position = center(*world);
  shot->velocity = {};
  shot->projectile_cruise_speed = 0;
  world->step(.05);
  check(!world->profile(seed) && near(flower->status.heal_reduction, .2) &&
            near(flower->status.heal_reduction_until, world->elapsed() + 30),
        "a consumed native seed preserves its healing payload after its source dies");
  const double before_reduced = flower->health;
  world->step(.05);
  check(near(flower->health - before_reduced, healing * .8),
        "the native Dandelion projectile reduces actual Leaf healing by twenty percent");
}

void live_buffs_and_health_growth() {
  auto world = make_world();
  const auto life = player(*world).life;
  const auto spawn = [&](w::Petal kind, w::Rarity rarity) {
    return world->spawn_petal_from_catalog(life, kind, rarity, center(*world), 65, 0);
  };
  spawn(w::Petal::magnet, w::Rarity::common);
  const auto magnet = spawn(w::Petal::magnet, w::Rarity::rare);
  spawn(w::Petal::poo, w::Rarity::common);
  const auto poo = spawn(w::Petal::poo, w::Rarity::rare);
  world->step(.05);
  check(near(world->player_stats(life).pickup_bonus,
             attr(w::Petal::magnet, w::Rarity::rare, "pick_up_range")) &&
            near(world->player_stats(life).aggro_multiplier,
                 1 - attr(w::Petal::poo, w::Rarity::rare, "mob_aggro_range")),
        "Magnet and Poo enable only their highest-rarity equipped copy");
  world->profile(magnet)->health = 0;
  world->profile(poo)->health = 0;
  world->step(.05);
  check(near(world->player_stats(life).pickup_bonus, 0) &&
            near(world->player_stats(life).aggro_multiplier, 1),
        "recharging Magnet and Poo stop contributing without enabling weaker copies");

  auto growth = make_world();
  auto* flower = growth->profile(player(*growth).body);
  flower->health = flower->max_health * .4;
  w::Loadout loadout{};
  loadout[0] = {w::Petal::cactus, w::Rarity::common};
  loadout[1] = {w::Petal::soil, w::Rarity::common};
  growth->enqueue_loadout(player(*growth).account, loadout);
  growth->step(.05);
  check(near(flower->health / flower->max_health, .4) &&
            growth->player_stats(player(*growth).life).speed_multiplier < 1,
        "Cactus/Soil growth preserves health percentage and Soil applies its documented speed penalty");
  growth->enqueue_loadout(player(*growth).account, {});
  growth->step(.05);
  check(near(flower->health / flower->max_health, .4),
        "removing Cactus/Soil preserves the flower's health percentage");
}

void loadout_changes_preserve_health_percentage() {
  for (const auto kind : {w::Petal::cactus, w::Petal::soil}) {
    for (const double fraction : {1.0, .4}) {
      auto world = make_world();
      auto* flower = world->profile(player(*world).body);
      const double base_health = flower->max_health;
      flower->health = base_health * fraction;
      w::Loadout loadout{};
      const auto expect_health = [&](w::Petal equipped_kind, w::Rarity rarity) {
        loadout[0] = {equipped_kind, rarity};
        world->enqueue_loadout(player(*world).account, loadout);
        world->step(.05);
        check(near(flower->max_health,
                   base_health + attr(equipped_kind, rarity, "flower_health")) &&
                  near(flower->health / flower->max_health, fraction),
              "equipping, downgrading and replacing health petals preserve health percentage");
      };
      expect_health(kind, w::Rarity::epic);
      expect_health(kind, w::Rarity::common);
      expect_health(kind == w::Petal::cactus ? w::Petal::soil : w::Petal::cactus,
                    w::Rarity::rare);
      world->enqueue_loadout(player(*world).account, {});
      world->step(.05);
      check(near(flower->max_health, base_health) &&
                near(flower->health / flower->max_health, fraction),
            "unequipping health petals preserves full and partial health percentages");
    }
  }
}

void root_selects_highest_equipped() {
  for (const bool reverse : {false, true}) {
    w::Loadout loadout{};
    loadout[reverse ? 2 : 0] = {w::Petal::root, w::Rarity::common};
    loadout[1] = {w::Petal::root, w::Rarity::unusual};
    loadout[reverse ? 0 : 2] = {w::Petal::root, w::Rarity::unusual};
    auto world = make_world(loadout);
    const std::size_t active_slot = reverse ? 0 : 1;
    const auto counters = [&] {
      return world->petal_slot_status(player(*world).life);
    };
    check(counters()[active_slot].counter == 0,
          "the selected Root exposes a visible zero before the first layer");
    for (int step = 0; step < 45; ++step) world->step(.05);
    auto* flower = world->profile(player(*world).body);
    const double armor = attr(w::Petal::root, w::Rarity::unusual, "flower_armor");
    check(near(flower->armor, armor),
          "Root uses only one highest-rarity slot regardless of slot order or duplicates");
    for (std::size_t slot = 0; slot < 3; ++slot) {
      check(slot == active_slot ? counters()[slot].counter == 1 : !counters()[slot].counter,
            "only the highest-rarity leftmost Root displays its current layer count");
    }
    const double health = flower->health;
    hostile_hit(*world, armor + 5);
    world->step(.05);
    check(near(flower->health, health - 5) && near(flower->armor, 0),
          "a physical hit uses and consumes one active Root layer");
    check(counters()[active_slot].counter == 0,
          "a physical hit immediately updates the visible Root counter to zero");
    hostile_hit(*world, armor + 5);
    world->step(.05);
    check(near(flower->health, health - 10 - armor),
          "an empty active Root does not fall back to charged lower or duplicate slots");
    for (unsigned step = 0; step < 22; ++step) world->step(1);
    check(counters()[active_slot].counter == 10,
          "the visible Root count stops at the exported ten-layer limit");
    world->enqueue_loadout(player(*world).account, {});
    world->step(.05);
    check(!counters()[active_slot].counter,
          "removing Root clears the native slot counter");
  }
}

void glass_contact_cooldown() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto glass = contact_petal(*world, w::Petal::glass, point);
  world->profile(glass)->damage = 10;
  const auto target = dummy(*world, point);
  world->profile(target)->damage = 100;
  world->step(.05);
  for (unsigned i = 0; i < 18; ++i) {
    world->bodies().find(glass)->position = point;
    world->step(.05);
  }
  check(near(world->profile(target)->health, 99990) &&
            near(world->profile(glass)->health, 100),
        "Glass neither takes contact damage nor repeatedly hits the same target inside one second");
  world->bodies().find(glass)->position = point;
  world->step(.1);
  check(near(world->profile(target)->health, 99980),
        "Glass can hit that target again after its one-second cooldown");
}

void sandstorm_phases_through_petals() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto petal = contact_petal(*world, w::Petal::basic, point);
  world->profile(petal)->health = world->profile(petal)->max_health = 1000;
  world->profile(petal)->damage = 20;
  const auto target = world->spawn_entity(w::EntityKind::mob, "Sandstorm fixture", point, 50, 1000);
  world->profile(target)->mob = w::Mob::sandstorm;
  world->profile(target)->damage = 10;
  world->step(.04);
  check(world->bodies().find(petal) && world->bodies().find(petal)->position == point &&
            near(world->profile(target)->health, 809) && near(world->profile(petal)->health, 900),
        "Sandstorm phases through petals while retaining damage in both directions");
}

void triangle_equipment_scaling() {
  for (const unsigned count : {1u, 3u}) {
    w::Loadout loadout{};
    for (unsigned i = 0; i < count; ++i)
      loadout[i] = {w::Petal::triangle, w::Rarity::common};
    loadout[4] = {w::Petal::triangle, w::Rarity::rare};
    auto world = make_world(loadout);
    const auto point = center(*world) + core::Vec2{200, 0};
    contact_petal(*world, w::Petal::triangle, point);
    const auto target = dummy(*world, point);
    world->step(.05);
    const double expected = attr(w::Petal::triangle, w::Rarity::common, "triangle_base_damage") +
        attr(w::Petal::triangle, w::Rarity::common, "triangle_bonus_damage") * (count - 1);
    check(near(world->profile(target)->health, 100000 - 10 * expected),
          "Triangle uses same-rarity equipped originals, excluding itself and other rarities");
  }
}

double web_damage(double dt) {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{500, 0};
  const auto target = dummy(*world, point);
  const auto ground = [&](core::AccountId account, core::LifeId life, double damage) {
    const auto id = world->spawn_entity(w::EntityKind::petal, "electric web", point, 100, 1,
                                         account, life);
    auto* value = world->profile(id);
    value->petal = w::Petal::electric_web;
    value->effect_radius = 100;
    value->damage = damage;
    value->lifetime = world->elapsed() + 2;
  };
  ground(core::AccountId(1), player(*world).life, 40);
  ground(core::AccountId(1), player(*world).life, 60);
  ground(core::AccountId(2), core::LifeId(101), 30);
  for (double passed = 0; passed < .2 - 1e-9; passed += dt) world->step(dt);
  return 100000 - world->profile(target)->health;
}
void electric_web_damage_rate() {
  check(near(web_damage(.1), 18) && near(web_damage(.05), 18),
        "Electric Web DPS is independent of step size; one owner's webs do not stack and different owners do");
}

void equipped_web_ground_lifecycle() {
  for (const auto kind : {w::Petal::web, w::Petal::electric_web}) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::ultra};
    auto world = make_world(loadout);
    const auto life = player(*world).life;
    const auto flower = player(*world).body;
    const auto original = equipped(*world, 0);
    const auto input = [&](std::uint32_t sequence, std::uint8_t flags) {
      world->enqueue_input(core::ConnectionId(1), life,
          {sequence, static_cast<std::uint8_t>(sim::input_baseline_bit | flags), 0, 0, 255, 1});
    };
    input(1, sim::input_attack_bit);
    core::EntityId shot;
    for (unsigned tick = 0; tick < 30 && !shot.valid(); ++tick) {
      world->step(.05);
      for (const auto& entity : world->visible_entities()) {
        if (entity.petal == kind && world->profile(entity.id)->web_flight) shot = entity.id;
      }
    }
    check(shot.valid() && shot == original && world->view(shot)->kind == w::EntityKind::petal,
          "Web launches the same native petal handle without allocating a missile entity");
    check(world->petal_states().front().reload_remaining == 0,
          "Web has not begun reloading while its original petal is flying");
    input(2, 0);
    core::EntityId ground;
    for (unsigned tick = 0; tick < 30 && !ground.valid(); ++tick) {
      world->step(.05);
      for (const auto& entity : world->visible_entities()) {
        if (entity.kind == w::EntityKind::petal && entity.petal == kind && entity.native_web)
          ground = entity.id;
      }
    }
    check(ground.valid() && !world->profile(shot),
          "a flying Web becomes a native ground Web instead of leaving its petal sprite");
    const auto* web = world->profile(ground);
    if (!web) continue;
    check(web->owner_life == life && web->owner == player(*world).account &&
              web->projectile_source == flower && !web->orbit,
          "a landed Web preserves its owner life and native flower source link");
    check(near(web->radius, attr(kind, w::Rarity::ultra, "radius")) &&
              near(web->radius, 200) && near(web->lifetime - world->elapsed(), 10),
          "Ultra Web has its exported 200-unit ground radius and ten-second lifetime");
    const auto projected = world->view(ground);
    check(projected && projected->native_web && projected->projectile_source == flower &&
              near(projected->radius, 200),
          "the real ground lifecycle projects the native Web component and radius");
    for (unsigned tick = 0; tick < 202; ++tick) world->step(.05);
    check(!world->profile(ground), "a landed Web expires after its ten-second duration");
  }
}

void web_radial_launch_break_and_slow_channels() {
  for (const auto flags : {sim::input_attack_bit, sim::input_defend_bit}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::web, w::Rarity::ultra};
    auto world = make_world(loadout);
    const auto life = player(*world).life;
    const auto petal = equipped(*world, 0);
    // Let the exported half-second activation arm in the neutral stance.
    for (int tick = 0; tick < 12; ++tick) world->step(.05);
    auto* value = world->profile(petal);
    world->bodies().find(petal)->position = center(*world) + core::Vec2{65, 0};
    value->orbit_velocity = {0, .1};
    const auto launch_position = world->bodies().find(petal)->position;
    // Aim upward while the Web is to the right of its flower.
    world->enqueue_input(core::ConnectionId(1), life,
        {1, static_cast<std::uint8_t>(sim::input_baseline_bit | flags),
         1.5707963267948966, 0, 255, 1});
    world->step(.025);
    value = world->profile(petal);
    const double decay = std::pow(.992, 25);
    check(value && value->web_flight && !value->orbit &&
              near(value->velocity.x, 2200 * decay) && near(value->velocity.y, 100 * decay),
          "attack and defend launch Web radially and retain its tangential orbit velocity");
    check((world->bodies().find(petal)->position - launch_position -
           core::Vec2{2200, 100} * (.125 * (1 - decay))).length() < 1e-6,
          "Web flight uses the recorded native .992/ms damping and125ms travel kernel");
    check(world->petal_states().front().entity == petal &&
              world->petal_states().front().reload_remaining == 0,
          "the in-flight Web still occupies its equipped slot before reloading");
    const auto last_position = world->bodies().find(petal)->position;
    value->velocity = {10.5, 0};
    world->step(.025);
    core::EntityId ground;
    for (const auto& entity : world->visible_entities())
      if (entity.native_web) ground = entity.id;
    check(ground.valid() && !world->profile(petal) &&
              (world->bodies().find(ground)->position - last_position).length() < 1e-6,
          "Web settles at its preceding position when the damped speed falls below10");
    check(near(world->petal_states().front().reload_remaining,
               world->petal_states().front().reload_seconds) &&
              world->petal_states().front().reload_remaining > 0,
          "Web starts its full reload at landing");
  }
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::web, w::Rarity::ultra};
    auto world = make_world(loadout);
    const auto petal = equipped(*world, 0);
    const auto position = world->bodies().find(petal)->position;
    world->profile(petal)->health = 0;
    world->step(.025);
    bool deployed = false;
    for (const auto& entity : world->visible_entities())
      deployed |= entity.native_web && (entity.position - position).length() < 1e-6;
    check(deployed && !world->profile(petal),
          "destroying an unlaunched Web also deploys its native ground web");
  }
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::web, w::Rarity::ultra};
    auto world = make_world(loadout);
    const auto petal = equipped(*world, 0);
    const auto position = world->bodies().find(petal)->position;
    world->enqueue_loadout(player(*world).account, {});
    world->step(.025);
    bool deployed = false;
    for (const auto& entity : world->visible_entities())
      deployed |= entity.native_web && (entity.position - position).length() < 1e-6;
    check(deployed && world->petal_states().empty(),
          "unequipping Web deploys it at the old petal position without leaving an equipped slot");
  }
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{1200, 0};
  const auto target = dummy(*world, point);
  auto* mob = world->profile(target);
  mob->rarity = w::Rarity::common;
  mob->status.slow_factor = .4;
  mob->status.slow_until = 100;
  const auto create_web = [&](w::Petal kind) {
    const auto id = world->spawn_entity(w::EntityKind::petal, "web contact fixture", point,
        200, 1, player(*world).account, player(*world).life);
    auto* web = world->profile(id);
    web->petal = kind;
    web->rarity = w::Rarity::ultra;
    web->native_web = true;
    web->effect_radius = 200;
    web->lifetime = world->elapsed() + 10;
    return id;
  };
  const auto first = create_web(w::Petal::web);
  const auto second = create_web(w::Petal::web);
  const auto electric = create_web(w::Petal::electric_web);
  for (const auto rarity : {w::Rarity::common, w::Rarity::unusual, w::Rarity::rare}) {
    mob->rarity = rarity;
    world->step(.025);
    const int gap = 6 - w::client_rarity(rarity);
    const double factor = std::pow(.7, std::pow(1.5, gap));
    check(near(mob->status.web_slow_factor, factor) &&
              near(mob->status.movement_scale(world->elapsed()), factor * .4),
          "recorded Ultra Web factors combine with other slow sources and do not stack webs");
  }
  world->erase_entity(first);
  world->erase_entity(second);
  world->erase_entity(electric);
  world->step(.025);
  check(near(mob->status.web_slow_factor, 1) &&
            near(mob->status.movement_scale(world->elapsed()), .4),
        "the next movement tick loses Web slowing immediately while other slow survives");
  const auto expiring = create_web(w::Petal::web);
  world->profile(expiring)->lifetime = world->elapsed() + .025;
  world->step(.025);
  check(!world->profile(expiring) && mob->status.web_slow_factor < 1,
        "the Web expiry frame completes its final slowed movement interval");
  world->step(.025);
  check(near(mob->status.web_slow_factor, 1),
        "the first movement frame after Web expiry has no residual slowing");
}
void sewers_sponge_debt_and_release() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::sponge, w::Rarity::unusual};
  auto world = make_world(loadout);
  const auto flower = player(*world).body;
  const auto sponge = equipped(*world, 0);
  const auto before = world->profile(flower)->health;
  const auto baseline = make_world();
  check(near(world->profile(flower)->max_health,
             baseline->profile(player(*baseline).body)->max_health * .5),
        "Sponge halves the flower's exported base maximum health");
  hostile_hit(*world, 60);
  world->step(.05);
  check(near(world->profile(flower)->health, before) &&
            near(world->profile(sponge)->petal_counter, 60),
        "Sponge stores the entire incoming physical hit without consuming petal HP");
  check(world->petal_slot_status(player(*world).life)[0].counter == 60,
        "Sponge exposes its unpaid damage through the native loadout-slot number");
  for (int i = 0; i < 20; ++i) world->step(.05);
  check(near(world->profile(flower)->health, before - 10) &&
            near(world->profile(sponge)->petal_counter, 50),
        "Unusual Sponge repays a hit at its exported six-second constant rate");
  check(world->petal_slot_status(player(*world).life)[0].counter == 50,
        "Sponge's native slot number follows the remaining debt after repayment");
  world->erase_entity(sponge);
  world->step(.05);
  check(near(world->profile(flower)->health, before - 60),
        "destroying Sponge immediately returns the complete unpaid damage to its owner");

  auto poisoned = make_world(loadout);
  const auto target = player(*poisoned).body;
  const auto start = poisoned->profile(target)->health;
  poisoned->profile(target)->status.poison_dps = 60;
  poisoned->profile(target)->status.poison_until = poisoned->elapsed() + .05;
  poisoned->step(.05);
  check(near(poisoned->profile(target)->health, start - 3) &&
            near(poisoned->profile(equipped(*poisoned, 0))->petal_counter, 0),
        "poison bypasses Sponge and never enters its displayed debt");

  auto buried = make_world(loadout);
  const auto buried_flower = player(*buried).body;
  const auto buried_sponge = equipped(*buried, 0);
  hostile_hit(*buried, 60);
  buried->step(.05);
  buried->profile(buried_flower)->status.burrow_until = buried->elapsed() + 1;
  const auto cursor = buried->event_cursor();
  buried->step(.05);
  double released{};
  for (auto it = buried->events_after(cursor); it != buried->events().end(); ++it) {
    const auto* health = it->get<w::event::HealthChange>();
    if (health && it->entity == buried_flower &&
        (health->hit.cause == w::DamageCause::sponge_destroyed ||
         health->hit.cause == w::DamageCause::sponge_repayment)) {
      released -= health->delta;
    }
  }
  check(!buried->profile(buried_sponge) && near(released, 60),
        "Shovel suppression destroys Sponge and returns its full debt through burrow protection");
}

void sewers_battery_contacts_and_charges() {
  for (const bool sponge : {false, true}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::battery, w::Rarity::common};
    if (sponge) loadout[1] = {w::Petal::sponge, w::Rarity::unusual};
    auto world = make_world(loadout);
    hostile_hit(*world, 5);
    world->step(.05);
    check(std::none_of(world->events().begin(), world->events().end(),
                      [](const auto& event) { return event.template is<florr::world::event::LightningArc>(); }),
          "a hostile projectile hit never activates Battery");
    const auto one = dummy(*world, center(*world) + core::Vec2{20, 0});
    world->profile(one)->damage = 5;
    dummy(*world, center(*world) + core::Vec2{150, 0});
    const auto battery = equipped(*world, 0);
    world->step(.05);
    // Contact resolution separates the overlapping mob and flower before the
    // queued physical damage triggers Battery. The native source is that
    // contact-time flower center, not the flower's pre-step position.
    const auto flower_position = center(*world);
    const auto arcs = std::count_if(world->events().begin(), world->events().end(),
        [](const auto& event) { return event.template is<florr::world::event::LightningArc>(); });
    check(arcs == 2 && near(world->petal_slot_status(player(*world).life)[0].health_fraction, 2.0 / 3),
          "one physical body hit spends one Battery charge for two targets, including through Sponge");
    const auto first_arcs = std::count_if(world->events().begin(), world->events().end(),
        [&](const auto& event) {
          const auto* arc = event.template get<w::event::LightningArc>();
          return arc && arc->source.entity == battery && (arc->from - flower_position).length() < 1e-6;
        });
    check(first_arcs == 1,
          "Battery's initial native lightning arc begins at the flower center");
    for (int hit = 1; hit < 3; ++hit) {
      world->bodies().find(one)->position = center(*world) + core::Vec2{20, 0};
      world->profile(one)->knockback = {};
      world->profile(player(*world).body)->knockback = {};
      world->step(.05);
      if (hit == 1) {
        check(near(world->petal_slot_status(player(*world).life)[0].health_fraction, 1.0 / 3),
              "one remaining Battery charge projects as one-third native slot health");
      }
    }
    check(!equipped(*world, 0).valid() &&
              near(world->petal_slot_status(player(*world).life)[0].health_fraction, 0) &&
              near(world->petal_slot_status(player(*world).life)[0].recharge_progress, 0),
          "the third discharge exhausts Battery and starts its full recharge");
    world->erase_entity(one);
    for (int tick = 0; tick < 49; ++tick) world->step(.05);
    check(!equipped(*world, 0).valid(), "Battery remains absent before its 2.5-second recharge ends");
    world->step(.1);
    check(equipped(*world, 0).valid() &&
              near(world->petal_slot_status(player(*world).life)[0].health_fraction, 1),
          "recharged Battery materializes with all three charges");
  }
}

void battery_surface_ranges_and_electric_evasion() {
  // Body contact triggers a real equipped Battery; the distant targets do not
  // contact the flower. All distances below are independent of wire rendering.
  for (const double initial_gap : {599.9, 600.1}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::battery, w::Rarity::common};
    auto world = make_world(loadout);
    const auto impact = dummy(*world, center(*world) + core::Vec2{-20, 0});
    world->profile(impact)->damage = 1;
    // Keep the ramming body out of electricity's candidate set.
    world->profile(impact)->mob = w::Mob::oracle;
    const auto target = dummy(*world, center(*world) + core::Vec2{initial_gap + 40, 0});
    world->profile(target)->radius = 40;
    const auto before = world->profile(target)->health;
    // Zero flower radius prevents body-separation from shifting the source.
    world->profile(player(*world).body)->radius = 0;
    world->bodies().find(impact)->position = center(*world);
    world->step(.001);
    check((world->profile(target)->health < before) == (initial_gap < 600),
          "Battery's initial range is 600 from flower center to target surface");
  }
  for (const double gap : {299.9, 300.1}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::battery, w::Rarity::common};
    auto world = make_world(loadout);
    const auto origin = center(*world);
    world->profile(player(*world).body)->radius = 0;
    const auto impact = dummy(*world, origin + core::Vec2{1, 0});
    world->profile(impact)->damage = 1;
    const auto fly = world->spawn_mob(w::Mob::fly, origin + core::Vec2{1 + 5 + 14 + gap, 0}, 14, 10000);
    world->profile(fly)->evasion = 1;
    world->profile(fly)->damage = 0;
    world->step(.001);
    const auto landed = std::any_of(world->events().begin(), world->events().end(), [&](const auto& e) {
      const auto* health = e.template get<w::event::HealthChange>();
      return health && e.entity == fly && health->hit.kind == w::DamageKind::lightning;
    });
    check(landed == (gap < 300), "Battery jumps use the 300-unit gap between both collision discs");
    check(std::none_of(world->events().begin(), world->events().end(), [&](const auto& e) {
      return e.entity == fly && e.template is<florr::world::event::DamageDodged>();
    }), "Fly evasion cannot cancel a lightning hit, even with an evasion fixture of 100 percent");
  }
  w::Loadout loadout{};
  loadout[0] = loadout[1] = {w::Petal::battery, w::Rarity::common};
  auto world = make_world(loadout);
  world->profile(player(*world).body)->damage = 0;
  const auto impact = dummy(*world, center(*world) + core::Vec2{20, 0}, 1);
  world->profile(impact)->damage = 1;
  dummy(*world, center(*world) + core::Vec2{150, 0}, 1);
  world->step(.01);
  const auto status = world->petal_slot_status(player(*world).life);
  check(near(status[0].health_fraction, 2.0 / 3) && near(status[1].health_fraction, 1),
        "later Batteries preserve charges when an earlier chain has killed every candidate");
}

void battery_preserves_moving_target_inertia() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::battery, w::Rarity::common};
  auto charged = make_world(loadout);
  auto control = make_world();
  const auto prepare = [](w::WorldInstance& world) {
    world.profile(player(world).body)->damage = 0;
    world.profile(player(world).body)->radius = 0;
    const auto spider = world.spawn_mob(w::Mob::spider,
        center(world) + core::Vec2{450, 0}, 17, 100000);
    world.profile(spider)->damage = 0;
    for (int tick = 0; tick < 8; ++tick) world.step(.03);
    world.profile(spider)->knockback = {80, 40};
    const auto impact = dummy(world, center(world));
    // This body triggers Battery but is immune to its arcs, leaving the
    // already pursuing Spider as the sole electric target.
    world.profile(impact)->mob = w::Mob::oracle;
    world.profile(impact)->damage = 1;
    return std::pair{spider, impact};
  };
  const auto [target, impact] = prepare(*charged);
  const auto [reference, reference_impact] = prepare(*control);
  charged->step(.03);
  control->step(.03);
  check(near(charged->profile(target)->health, control->profile(reference)->health - 12),
        "motion regression activates a real Battery and damages a surviving moving target");
  const auto recoil = charged->profile(target)->knockback;
  check((recoil - control->profile(reference)->knockback).length() < 1e-9 && recoil.length() > 1,
        "Battery preserves an electric target's existing collision inertia");
  check(!charged->profile(target)->status.shocked(charged->elapsed()),
        "recorded Battery arcs do not impose a fixed AI paralysis timer");
  charged->erase_entity(impact);
  control->erase_entity(reference_impact);
  for (int tick = 0; tick < 17; ++tick) {
    const auto before = charged->bodies().find(target)->position;
    charged->step(.03);
    control->step(.03);
    check((charged->bodies().find(target)->position - before).length() > 5,
          "an already pursuing Spider keeps moving throughout the first half-second after Battery");
    check((charged->bodies().find(target)->position -
           control->bodies().find(reference)->position).length() < 1e-6,
          "Battery does not erase the target's ongoing pursuit or recoil trajectory");
  }
}

void sewers_totem_last_hit_and_independent_stacks() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::totem, w::Rarity::unusual};
  auto world = make_world(loadout);
  const auto flower = player(*world).body;
  const auto totem = equipped(*world, 0);
  world->profile(flower)->health = 10;
  world->step(.05);
  check(near(world->profile(flower)->health, 10) &&
            world->profile(totem)->petal_counter == 0,
        "Totem has no passive healing before the flower lands a killing hit");
  check(world->petal_slot_status(player(*world).life)[0].counter == 0,
        "an active empty Totem keeps its native zero visible");
  const auto kill = [&] {
    const auto victim = dummy(*world, center(*world) + core::Vec2{20, 0}, 1);
    world->step(.05);
    check(!world->profile(victim), "the flower's body damage lands the last hit");
  };
  kill();
  check(world->profile(totem)->petal_counter == 1,
        "a mob last hit increments the native number above Totem");
  check(world->petal_slot_status(player(*world).life)[0].counter == 1,
        "Totem sends the kill stack count through its native loadout-slot number");
  for (int i = 0; i < 20; ++i) world->step(.05);
  check(near(world->profile(flower)->health, 13),
        "one Unusual Totem stack heals at the exported three HP per second");
  kill();
  check(world->profile(totem)->petal_counter == 2,
        "another kill gives an independent healing stack");
  for (int i = 0; i < 180; ++i) world->step(.05);
  check(world->profile(totem)->petal_counter == 1,
        "the first ten-second stack expires without resetting the later kill's timer");
  world->erase_entity(totem);
  world->step(.05);
  const auto replacement = equipped(*world, 0);
  check(replacement != totem && world->profile(replacement) &&
            world->profile(replacement)->petal_counter == 0,
        "destroying Totem discards every stack instead of transferring them to the replacement");
}

void sewers_talisman_equipped_evasion() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::talisman, w::Rarity::mythic};
  loadout[1] = {w::Petal::talisman, w::Rarity::ultra};
  auto world = make_world(loadout);
  const auto flower = player(*world).body;
  const double expected = 1 -
      (1 - attr(w::Petal::talisman, w::Rarity::mythic, "flower_evasion")) *
      (1 - attr(w::Petal::talisman, w::Rarity::ultra, "flower_evasion"));
  check(near(world->profile(flower)->evasion, expected),
        "mixed-rarity Talisman evasion combines independent failures multiplicatively");
  for (const auto& slot : world->petal_states()) {
    world->profile(slot.entity)->health = 0;
  }
  world->step(.05);
  check(!equipped(*world, 0).valid() && !equipped(*world, 1).valid() &&
            near(world->profile(flower)->evasion, expected),
        "Talisman's flower evasion remains active while both petal sprites recharge");
  for (int i = 0; i < 100; ++i) {
    hostile_hit(*world, 1);
    world->step(.05);
  }
  const auto dodges = std::count_if(world->events().begin(), world->events().end(),
      [&](const auto& event) { return event.template is<florr::world::event::DamageDodged>() && event.entity == flower; });
  check(dodges > 0 && dodges < 100,
        "Talisman produces distinct damage-dodged events while physical hits can still land");
  const double before_poison = world->profile(flower)->health;
  world->profile(flower)->status.poison_dps = 60;
  world->profile(flower)->status.poison_until = world->elapsed() + .05;
  world->step(.05);
  check(near(world->profile(flower)->health, before_poison - 3),
        "Talisman's physical evasion never cancels poison repayment intervals");
}

void sewers_nazar_three_charges() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::nazar, w::Rarity::legendary};
  auto world = make_world(loadout);
  const auto flower = player(*world).body;
  const double before = world->profile(flower)->health;
  for (int hit = 0; hit < 3; ++hit) {
    hostile_hit(*world, 100);
    world->step(.05);
    check(near(world->profile(flower)->health, before - (hit + 1) * 2),
          "each Nazar charge reduces a separate incoming hit by 98 percent");
    if (hit < 2) check(near(world->petal_slot_status(player(*world).life)[0].health_fraction,
                            (2.0 - hit) / 3),
                       "Nazar's remaining charges use the same native slot-health mask as Battery");
  }
  check(!equipped(*world, 0).valid() &&
            near(world->petal_slot_status(player(*world).life)[0].health_fraction, 0),
        "Nazar enters its full petal reload immediately after the third consumed charge");
  hostile_hit(*world, 100);
  world->step(.05);
  check(near(world->profile(flower)->health, before - 106),
        "Nazar cannot replenish depleted charges during derived-stat recomputation");
  for (int tick = 0; tick < 300; ++tick) world->step(.05);
  check(equipped(*world, 0).valid(), "Nazar materializes again after its rarity reload");
  const double reloaded_health = world->profile(flower)->health;
  hostile_hit(*world, 100);
  world->step(.05);
  check(near(world->profile(flower)->health, reloaded_health - 2),
        "a reloaded Nazar starts with fresh mitigation charges");

  auto poisoned = make_world(loadout);
  const auto target = player(*poisoned).body;
  const double start = poisoned->profile(target)->health;
  poisoned->profile(target)->status.poison_dps = 60;
  poisoned->profile(target)->status.poison_until = poisoned->elapsed() + .2;
  for (int tick = 0; tick < 3; ++tick) poisoned->step(.05);
  // Each 0.05s tick deals 3.0 raw poison; Nazar reduces each of the first 3 ticks by 98% (0.06 each).
  check(near(poisoned->profile(target)->health, start - 0.18) &&
            !equipped(*poisoned, 0).valid() &&
            near(poisoned->petal_slot_status(player(*poisoned).life)[0].health_fraction, 0),
        "poison ticks consume one Nazar charge per tick and mitigate 98 percent per tick");
  poisoned->step(.05);
  check(near(poisoned->profile(target)->health, start - 3.18),
        "after Nazar charges expire, subsequent poison ticks deal full damage");
}

void sewers_bulb_exported_radius_and_activation() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::bulb, w::Rarity::ultra};
  auto world = make_world(loadout);
  const auto moth = world->spawn_mob_from_catalog(w::Mob::moth, w::Rarity::common,
                                                 center(*world) + core::Vec2{1800, 0});
  world->profile(moth)->damage = 0;
  for (int tick = 0; tick < 7; ++tick) world->step(.05);
  check(std::none_of(world->events().begin(), world->events().end(),
      [&](const auto& event) { return event.template is<florr::world::event::Provoked>() && event.entity == moth; }),
      "Bulb waits for its exported activation delay before provoking a distant mob");
  for (int tick = 0; tick < 3; ++tick) world->step(.05);
  check(std::any_of(world->events().begin(), world->events().end(),
      [&](const auto& event) {
        const auto* provoked = event.template get<w::event::Provoked>();
        return provoked && event.entity == moth &&
               near(provoked->radius, attr(w::Petal::bulb, w::Rarity::ultra, "radius"));
      }), "Ultra Bulb uses its exported 2100-unit radius rather than the Common radius");
}

void sewers_second_chance_and_sponge_swap() {
  for (const auto [talent, duration] : {std::pair{68U, .3}, std::pair{84U, 1.5}}) {
    auto world = make_world();
    world->enqueue_talents(core::AccountId(1), {talent});
    world->step(.05);
    const auto flower = player(*world).body;
    world->profile(flower)->health = 10;
    hostile_hit(*world, 100);
    world->step(.05);
    check(near(world->profile(flower)->health, 1) &&
              near(world->profile(flower)->status.second_chance_until - world->elapsed(), duration),
          "Second Chance leaves one HP and uses its selected rarity's immunity duration");
    hostile_hit(*world, 100);
    world->step(.05);
    check(near(world->profile(flower)->health, 1),
          "Second Chance blocks subsequent lethal hits throughout its immunity state");
    while (world->elapsed() + 1e-9 < world->profile(flower)->status.second_chance_until)
      world->step(.05);
    const auto source = hostile_hit(*world, 100);
    // The later Leaf sorts after the projectile in the same health pass.
    const auto leaf = world->spawn_petal_from_catalog(player(*world).life, w::Petal::leaf,
                                                      w::Rarity::common, center(*world), 65, 0);
    check(source < leaf, "Fixture must resolve healing after the lethal hit");
    world->step(.05);
    check(player(*world).phase == sim::PlayerPhase::dead && world->profile(flower)->health == 0,
          "Healing after a lethal hit during Second Chance cooldown cannot undo death");
  }

  w::Loadout loadout{};
  loadout[0] = {w::Petal::sponge, w::Rarity::unusual};
  auto world = make_world(loadout);
  world->enqueue_talents(core::AccountId(1), {84});
  world->enqueue_fixture("empty");
  world->step(.05);
  const auto flower = player(*world).body;
  const auto sponge = equipped(*world, 0);
  world->profile(flower)->health = 10;
  hostile_hit(*world, 6000);
  world->step(.05);
  world->step(.05);
  check(near(world->profile(flower)->health, 1) &&
            world->profile(sponge)->petal_counter > 5900,
        "Sponge's periodic repayment can trigger Second Chance while retaining unpaid damage");
  world->enqueue_loadout(core::AccountId(1), {});
  world->step(.05);
  check(!world->profile(sponge) && player(*world).phase == sim::PlayerPhase::alive &&
            world->profile(flower)->health > 0,
        "swapping Sponge during Second Chance releases and clears all debt inside immunity");
  const double after_swap = world->profile(flower)->health;
  for (int tick = 0; tick < 40; ++tick) world->step(.05);
  check(near(world->profile(flower)->health, after_swap),
        "cleared Sponge damage does not return after Second Chance expires");
}
void fly_contact_payloads_and_damage_channels() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto fly = world->spawn_mob(w::Mob::fly, point, 14, 10000);
  auto* victim = world->profile(fly);
  victim->evasion = 1;
  victim->damage = victim->armor = 0;
  victim->status.shock_until = 100;
  const auto iris = contact_petal(*world, w::Petal::iris, point);
  world->profile(iris)->damage = 5;
  world->profile(iris)->poison_on_hit = 20;
  world->profile(iris)->poison_seconds = 3;
  world->step(.01);
  check(near(victim->health, 10000) && near(victim->status.poison_dps, 20),
        "Fly evades Iris contact damage but cannot evade its poison payload");
  world->erase_entity(iris);
  world->step(.05);
  check(near(victim->health, 9999), "poison ticks damage a Fly with guaranteed physical evasion");

  for (const auto kind : {w::DamageKind::physical, w::DamageKind::lightning}) {
    const auto before = victim->health;
    const auto petal = contact_petal(*world, kind == w::DamageKind::physical
                                                ? w::Petal::basic : w::Petal::blueberries, point);
    world->profile(petal)->damage = 30;
    world->step(.01);
    const auto expected = kind == w::DamageKind::physical ? .2 : 300.2;
    check(near(victim->health, before - expected),
          "only physical damage can produce a Fly Miss; poison and electricity always land");
    world->erase_entity(petal);
  }

  const auto electric = contact_petal(*world, w::Petal::basic, point);
  world->profile(electric)->damage = 1;
  world->profile(electric)->chain_bounces = 1;
  world->profile(electric)->chain_damage = 7;
  const auto before = victim->health;
  world->step(.01);
  check(victim->health < before - 7,
        "a physical Miss cannot discard an independent electric contact payload");
}

void claw_extra_damage_per_exchange() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{200, 0};
  const auto claw = contact_petal(*world, w::Petal::claw, point);
  auto* source = world->profile(claw);
  source->damage = 5;
  source->health = source->max_health = 1000;
  const auto target = dummy(*world, point, 1000);
  world->profile(target)->armor = 5;
  world->profile(target)->damage = 20;
  world->step(.01);
  check(near(world->profile(target)->health, 700.3) && near(source->health, 800),
        "Claw rechecks the 80% threshold each exchange and its combined damage takes armor once");

  auto armored = make_world();
  const auto armored_point = center(*armored) + core::Vec2{200, 0};
  const auto blocked_claw = contact_petal(*armored, w::Petal::claw, armored_point);
  armored->profile(blocked_claw)->damage = 5;
  const auto protected_target = dummy(*armored, armored_point, 1000);
  armored->profile(protected_target)->armor = 200;
  armored->step(.01);
  check(near(armored->profile(protected_target)->health, 1000),
        "Armor can fully block Claw's combined ordinary and extra physical damage");

  auto worn = make_world();
  const auto worn_point = center(*worn) + core::Vec2{200, 0};
  const auto worn_claw = contact_petal(*worn, w::Petal::claw, worn_point);
  worn->profile(worn_claw)->damage = 5;
  worn->profile(worn_claw)->health = 5;
  const auto sturdy = dummy(*worn, worn_point, 100000);
  worn->step(.01);
  check(near(worn->profile(sturdy)->health, 100000 - 10 * 100.25),
        "Claw's exported extra damage stays fixed while ordinary damage scales with durability");

  auto rare = make_world();
  const auto rare_point = center(*rare) + core::Vec2{200, 0};
  const auto rare_claw = contact_petal(*rare, w::Petal::claw, rare_point);
  rare->profile(rare_claw)->rarity = w::Rarity::rare;
  rare->profile(rare_claw)->damage = 45;
  const auto rare_target = dummy(*rare, rare_point, 100000);
  rare->step(.01);
  check(near(rare->profile(rare_target)->health, 100000 - 10 * 945),
        "Claw reads the current rarity's exported extra damage instead of a Common constant");

  for (const auto mob : {w::Mob::mecha_flower, w::Mob::gambler}) {
    auto flowers = make_world();
    const auto p = center(*flowers) + core::Vec2{200, 0};
    const auto petal = contact_petal(*flowers, w::Petal::claw, p);
    flowers->profile(petal)->damage = 5;
    // Mecha Flower still creates Cogs while shocked; isolate the damage rule
    // from durability lost to their overlapping contacts.
    flowers->profile(petal)->armor = 1000000;
    const auto flower = flowers->spawn_mob(mob, p, 5, 10000);
    flowers->profile(flower)->armor = 10;
    flowers->profile(flower)->damage = 0;
    flowers->profile(flower)->status.shock_until = 100;
    flowers->step(.01);
    check(near(flowers->profile(flower)->health, 9575),
          "Claw's combined damage is halved against non-player flowers before armor (mob " +
              std::to_string(static_cast<int>(mob)) + ", health " +
              std::to_string(flowers->profile(flower)->health) + ")");
  }
}
}  // namespace

int main() {
  petal_health_scaled_contacts();
  fly_contact_payloads_and_damage_channels();
  claw_extra_damage_per_exchange();
  mitigated_mob_armor();
  damaged_petal_projectile();
  native_projectile_durability();
  lightning_factions_and_projectile_bounces();
  catalog_lightning_contact_chain();
  bone_armor_and_fang_applied_damage();
  cotton_overflow_and_lotus_slot_order();
  poison_groups_and_partial_expiry();
  dandelion_healing_debuff_stacks_and_expiry();
  catalog_dandelion_reduces_starfish_regeneration();
  mob_dandelion_projectile_reduces_leaf_healing();
  live_buffs_and_health_growth();
  loadout_changes_preserve_health_percentage();
  root_selects_highest_equipped();
  glass_contact_cooldown();
  sandstorm_phases_through_petals();
  triangle_equipment_scaling();
  electric_web_damage_rate();
  equipped_web_ground_lifecycle();
  web_radial_launch_break_and_slow_channels();
  sewers_sponge_debt_and_release();
  sewers_battery_contacts_and_charges();
  battery_surface_ranges_and_electric_evasion();
  battery_preserves_moving_target_inertia();
  sewers_totem_last_hit_and_independent_stacks();
  sewers_talisman_equipped_evasion();
  sewers_nazar_three_charges();
  sewers_bulb_exported_radius_and_activation();
  sewers_second_chance_and_sponge_swap();
  if (failures) return 1;
  std::cout << "Recorded combat interactions passed\n";
}
