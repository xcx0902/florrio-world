#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
void check(bool condition, const std::string& message) {
  if (!condition) throw std::runtime_error(message);
}
bool near(double first, double second, double epsilon = 1e-6) {
  return std::abs(first - second) <= epsilon;
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
std::unique_ptr<w::WorldInstance> make_world(std::uint64_t seed = 17,
                                             std::string name = "fixture") {
  auto map = w::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
      "source":{"sha256":"pyramid-behavior"},
      "grid":{"width":200,"height":200,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
      "playableRegion":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
      "spawn":[6000,6000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":5900,"y":5900,"width":200,"height":200,"center":[6000,6000],
                      "shape":{"kind":"rectangle","points":[[5900,5900],[6100,5900],[6100,6100],[5900,6100]]}}]})");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(99), std::move(map),
                                                  seed, catalog());
  world->enqueue_loadout(core::AccountId(1), {});
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.01);
  const auto* player = world->players().find_account(core::AccountId(1));
  auto* flower = world->profile(player->body);
  flower->status.shield = flower->status.shield_max = 1e12;
  flower->damage = 0;
  flower->status.invulnerable_until = 0;
  return world;
}
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
void until(w::WorldInstance& world, double time) {
  while (world.elapsed() + 1e-9 < time) {
    world.step(std::min(.02, time - world.elapsed()));
  }
}
void freeze(w::WorldInstance& world, core::EntityId entity) {
  auto* value = world.profile(entity);
  value->damage = 0;
  value->status.slow_factor = 0;
  value->status.slow_until = 10000;
}
core::EntityId hit(w::WorldInstance& world, core::EntityId target, double amount) {
  const auto shot = world.spawn_entity(w::EntityKind::projectile, "pyramid hit fixture",
      world.bodies().find(target)->position, 1, 100, player(world).account, player(world).life);
  auto* projectile = world.profile(shot);
  projectile->damage = amount;
  projectile->lifetime = world.elapsed() + 1;
  return shot;
}
std::vector<core::EntityId> mobs(const w::WorldInstance& world, w::Mob kind) {
  std::vector<core::EntityId> result;
  for (const auto& value : world.visible_entities()) {
    if (value.kind == w::EntityKind::mob && value.mob == kind) result.push_back(value.id);
  }
  return result;
}
double contributions(const w::WorldInstance& world, core::EntityId entity) {
  double result = 0;
  for (const auto& event : world.events()) {
    if (const auto* reward = event.get<w::event::RewardContribution>(); reward && event.entity == entity) {
      result += reward->damage;
    }
  }
  return result;
}

void mummy_catalog_undead_lifecycle() {
  for (unsigned index = 0; index < w::rarity_count; ++index) {
    const auto rarity = *w::rarity_from_client(index);
    auto world = make_world();
    const auto mob = world->spawn_mob_from_catalog(w::Mob::beetle_mummy, rarity, {9000, 9000});
    freeze(*world, mob);
    world->step(.01);
    const double maximum = world->profile(mob)->max_health;
    hit(*world, mob, maximum * 2);
    world->step(.01);
    const auto* undead = world->profile(mob);
    check(undead && undead->health == 1 && undead->status.undead(world->elapsed()),
          "Every catalogue Mummy rarity survives fatal damage at1HP");
    const double deadline = undead->status.undead_until;
    check(near(deadline - world->elapsed(), index + 1) &&
              (world->view(mob)->effect_flags & 20) == 20,
          "Mummy duration and native effect come from its original catalogue");
    const auto second_hit = hit(*world, mob, maximum);
    auto* payload = world->profile(second_hit);
    payload->slow_on_hit = .2;
    payload->slow_seconds = 2;
    payload->knockback_amount = 50;
    world->step(.01);
    check(world->profile(mob)->health == 1 &&
              world->profile(mob)->status.slow_until > world->elapsed() &&
              world->profile(mob)->knockback.length() > 0 &&
              world->profile(mob)->status.undead_until == deadline,
          "Undead takes control effects and does not restart its timer");
    hit(*world, mob, -maximum);
    world->step(.01);
    check(world->profile(mob)->health == 1, "Healing cannot lift an Undead Mummy above1HP");
    until(*world, deadline - .001);
    check(world->profile(mob) && world->profile(mob)->health == 1,
          "Undead remains alive immediately before its deadline");
    until(*world, deadline + .001);
    check(!world->profile(mob), "Undead expires through ordinary mob death settlement");
    check(contributions(*world, mob) >= maximum * 1.9,
          "Hits resisted during Undead still count toward damage contribution");
    const auto death_count = std::ranges::count_if(world->events(), [&](const auto& event) {
      return event.template is<florr::world::event::Death>() && event.entity == mob;
    });
    check(death_count == 1, "Each Mummy settles death exactly once");
  }
  auto world = make_world();
  const auto pharaoh = world->spawn_mob_from_catalog(w::Mob::beetle_pharaoh, w::Rarity::super,
                                                     {9000, 9000});
  freeze(*world, pharaoh);
  world->step(.01);
  hit(*world, pharaoh, world->profile(pharaoh)->max_health * 2);
  world->step(.01);
  check(world->profile(pharaoh)->health == 1 &&
            near(world->profile(pharaoh)->status.undead_until - world->elapsed(), 8),
        "Pharaoh itself uses the exported eight-second Super Undead characteristic");
}

void crown_summons_start_undead() {
  auto world = make_world();
  const auto common =
      world->spawn_mob_from_catalog(w::Mob::beetle_mummy, w::Rarity::common, {10000, 10000});
  freeze(*world, common);
  const double common_radius = world->profile(common)->radius;
  world->spawn_petal_from_catalog(player(*world).life, w::Petal::pharaoh_crown, w::Rarity::unique,
                                  {6000, 6000}, 0, 0);
  core::EntityId child;
  for (int tick = 0; tick < 120 && !child.valid(); ++tick) {
    world->step(.01);
    for (const auto id : mobs(*world, w::Mob::beetle_mummy)) {
      if (world->profile(id)->owner == player(*world).account) {
        child = id;
      }
    }
  }
  check(child.valid(), "Unique Crown summons a Mummy Beetle");
  const auto* value = world->profile(child);
  check(near(world->profile(common)->radius, common_radius),
        "Crown-only scaling leaves wild Mummy Beetles unchanged");
  check(value->rarity == w::Rarity::mythic && value->health == 1 &&
            value->status.undead(world->elapsed()) && near(value->status.undead_duration, 6) &&
            near(value->radius, common_radius * static_cast<float>(std::cbrt(5.0)) * 1.5) &&
            value->display_radius == value->radius && near(world->view(child)->radius, value->radius) &&
            world->view(child)->collision_radius == value->radius &&
            (world->view(child)->effect_flags & 20) == 20,
        "Crown births an enlarged Mythic 1HP Undead summon with the native six-second effect");
  const double deadline = value->status.undead_until;
  freeze(*world, child);
  world->enqueue_loadout(core::AccountId(2), {});
  world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world->step(.01);
  const auto* other_owner = world->players().find_account(core::AccountId(2));
  world->profile(other_owner->body)->status.invulnerable_until = 0;
  const auto other =
      world->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common, {8000, 8000});
  freeze(*world, other);
  world->profile(other)->owner = core::AccountId(2);
  world->profile(other)->owner_life = other_owner->life;
  const auto overlap = [&] {
    for (const auto id : {child, other}) {
      world->bodies().find(id)->position = {8000, 8000};
      world->profile(id)->previous_position = {8000, 8000};
      world->profile(id)->knockback = {};
    }
  };
  overlap();
  world->step(.01);
  check((world->bodies().find(child)->position - world->bodies().find(other)->position).length() >
            1,
        "Crown beetles collide with summons from a different squad");
  world->set_squad_handler(
      [](core::AccountId) { return std::vector{core::AccountId(1), core::AccountId(2)}; });
  overlap();
  world->step(.01);
  check((world->bodies().find(child)->position - world->bodies().find(other)->position).length() <
            1e-6,
        "Crown beetles pass through another squad member's summons like ordinary summons");
  for (const double amount : {-1e6, 1e6}) {
    const auto incoming = hit(*world, child, amount);
    auto* projectile = world->profile(incoming);
    projectile->owner = {};
    projectile->owner_life = {};
    projectile->hostile = true;
  }
  world->step(.01);
  check(world->profile(child)->health == 1 &&
            world->profile(child)->status.undead_until == deadline,
        "Crown's born-Undead state blocks damage and healing without restarting its timer");
  until(*world, deadline - .001);
  check(world->profile(child) && world->profile(child)->health == 1,
        "Crown beetles stay alive for their original duration");
  until(*world, deadline + .001);
  check(!world->profile(child), "Crown beetles expire at their original six-second deadline");
}

void pharaoh_births_emerge_and_expire() {
  auto world = make_world();
  const auto boss = world->spawn_mob_from_catalog(w::Mob::beetle_pharaoh, w::Rarity::super,
                                                  {8500, 8500});
  freeze(*world, boss);
  world->step(.01);
  const double start = world->elapsed();
  until(*world, start + .99);
  check(mobs(*world, w::Mob::beetle_mummy).empty(), "Pharaoh waits one second before its first birth");
  until(*world, start + 1.03);
  auto children = mobs(*world, w::Mob::beetle_mummy);
  check(children.size() == 1, "Pharaoh summons one Mummy per cycle");
  const auto first = children.front();
  const auto birth = world->bodies().find(first)->position;
  const auto first_state = world->view(first);
  check(world->profile(first)->rarity == w::Rarity::mythic &&
            world->profile(first)->health == 1 && (first_state->effect_flags & 28) == 28,
        "Super Pharaoh births a Mythic1HP Undead Mummy underground through native state");
  check((birth - world->bodies().find(boss)->position).length() <= 1800,
        "Pharaoh birth uses its documented bounded nearby placement");
  const double deadline = world->profile(first)->status.undead_until;
  until(*world, deadline - 5.6);
  check((world->view(first)->effect_flags & 8) != 0 &&
            (world->bodies().find(first)->position - birth).length() < 1e-6,
        "Underground emergence holds position without collisions");
  until(*world, deadline - 5.4);
  check((world->view(first)->effect_flags & 8) == 0,
        "The recorded half-second emergence clears the native underground bit");
  until(*world, start + 3.05);
  check(mobs(*world, w::Mob::beetle_mummy).size() == 3,
        "Pharaoh summons at one-second cadence without the generic four-child cap");
  until(*world, deadline + .02);
  check(!world->profile(first), "A summoned Mythic Mummy expires six seconds after birth");
  until(*world, start + 9.1);
  children = mobs(*world, w::Mob::beetle_mummy);
  check(children.size() >= 5 && children.size() <= 7,
        "Fixed summon lifespan naturally bounds a continuously summoning Pharaoh population");
}

void tomb_opening_is_once_and_collisionless() {
  bool released = false;
  bool empty = false;
  for (unsigned seed = 1; seed <= 24 && !(released && empty); ++seed) {
    auto world = make_world(seed);
    unsigned defeats{};
    world->set_mob_defeat_handler([&](const w::MobDefeat&) { ++defeats; return true; });
    const auto tomb = world->spawn_mob_from_catalog(w::Mob::tomb, w::Rarity::mythic, {9000, 9000});
    world->step(.01);
    hit(*world, tomb, world->profile(tomb)->max_health * 2);
    world->step(.01);
    const auto opened = world->view(tomb);
    check(opened && world->profile(tomb)->health == 0 && opened->mob_flags == 0 && defeats == 1,
          "Tomb opens the native HP0 shell and awards a single defeat");
    const auto children = mobs(*world, w::Mob::beetle_mummy);
    check(children.size() <= 1, "Tomb makes one probabilistic release roll");
    if (children.empty()) empty = true;
    else {
      released = true;
      check(world->profile(children.front())->rarity == w::Rarity::mythic,
            "Tomb's released Mummy has the recorded same rarity");
      world->erase_entity(children.front());
    }
    const auto drops = world->drops().size();
    const double deletion = world->profile(tomb)->lifetime;
    const auto shot = world->spawn_entity(w::EntityKind::projectile, "shell probe",
        world->bodies().find(tomb)->position, 1, 100, player(*world).account, player(*world).life);
    auto* projectile = world->profile(shot);
    projectile->petal = w::Petal::missile;
    projectile->damage = 100;
    projectile->lifetime = world->elapsed() + 1;
    world->step(.01);
    check(world->profile(shot), "The open Tomb cannot absorb a friendly projectile");
    world->erase_entity(shot);
    until(*world, deletion - .001);
    check(world->profile(tomb) && defeats == 1 && world->drops().size() == drops &&
              mobs(*world, w::Mob::beetle_mummy).empty(),
          "Tomb shell never repeats rewards or release rolls while retained");
    until(*world, deletion + .001);
    check(!world->profile(tomb) && defeats == 1,
          "The collisionless Tomb shell retires four seconds after opening");
  }
  check(released && empty, "Tomb release is probabilistic rather than guaranteed");
}

void beetle_motion_and_neutral_targeting() {
  for (const auto kind : {w::Mob::beetle_mummy, w::Mob::beetle_nazar}) {
    auto world = make_world();
    world->profile(player(*world).body)->invisible = true;
    const auto mob = world->spawn_mob_from_catalog(kind, w::Rarity::unusual, {6600, 6000});
    world->profile(mob)->damage = 0;
    bool turned = false;
    double maximum_speed = 0;
    for (unsigned step = 0; step < 800; ++step) {
      const auto before = world->bodies().find(mob)->facing;
      const auto position = world->bodies().find(mob)->position;
      world->bodies().find(player(*world).body)->position = position - core::Vec2{600, 0};
      world->step(.02);
      const auto after = world->bodies().find(mob)->facing;
      const double rotation = std::abs(std::remainder(std::atan2(after.y, after.x) -
          std::atan2(before.y, before.x), 2 * std::acos(-1)));
      check(rotation <= .028001, "Passive beetle steering respects the measured1.4rad/s cap");
      turned = turned || rotation > .02;
      maximum_speed = std::max(maximum_speed,
          (world->bodies().find(mob)->position - position).length() / .02);
    }
    check(turned && maximum_speed > 110 && maximum_speed <= 125.1,
          "Unprovoked Pyramid beetles use the measured slow periodic wandering pulses");
  }
  {
    auto world = make_world();
    const auto mummy = world->spawn_mob_from_catalog(w::Mob::beetle_mummy, w::Rarity::unusual,
                                                       {6800, 6000});
    world->profile(mummy)->damage = 0;
    world->bodies().find(mummy)->facing = {-1, 0};
    until(*world, .85);
    const auto position = world->bodies().find(mummy)->position;
    until(*world, .95);
    const double speed = (world->bodies().find(mummy)->position - position).length() / .1;
    check(speed > 349 && speed <= 350.01,
          "An aligned Mummy chase converges to the recorded350-unit speed");
    world->bodies().find(player(*world).body)->position = {position.x, position.y + 600};
    for (unsigned index = 0; index < 20; ++index) {
      const auto facing = world->bodies().find(mummy)->facing;
      world->step(.02);
      const auto turned = world->bodies().find(mummy)->facing;
      const double rotation = std::abs(std::remainder(std::atan2(turned.y, turned.x) -
          std::atan2(facing.y, facing.x), 2 * std::acos(-1)));
      check(rotation <= .028001, "Mummy chase obeys the same1.4rad/s steering cap as wandering");
    }
  }
  auto world = make_world();
  const auto neutral = world->spawn_mob_from_catalog(w::Mob::beetle_nazar, w::Rarity::common,
                                                      {6500, 6000});
  freeze(*world, neutral);
  until(*world, .3);
  check((world->view(neutral)->mob_state & 1) == 0, "Common Nazar remains neutral near a flower");
  const double neutral_health = world->profile(neutral)->health;
  hit(*world, neutral, 100);
  world->step(.01);
  check(world->profile(neutral)->health < neutral_health &&
            (world->view(neutral)->mob_state & 1) != 0,
        "Damage that penetrates mitigation and armor provokes a neutral Nazar");
  world->bodies().find(player(*world).body)->position = {1000, 1000};
  until(*world, world->elapsed() + 8);
  check((world->view(neutral)->mob_state & 1) != 0,
        "Provoked Nazar retains the same living target beyond normal aggression memory");
  const auto ultra = world->spawn_mob_from_catalog(w::Mob::beetle_nazar, w::Rarity::ultra,
                                                    {1800, 1000});
  freeze(*world, ultra);
  until(*world, world->elapsed() + .2);
  check((world->view(ultra)->mob_state & 1) != 0, "Ultra Nazar acquires a nearby flower on sight");
}

void illumination_gates_new_aggro_and_loot() {
  auto world = make_world(17, "pyramid");
  const auto body = player(*world).body;
  const auto origin = world->bodies().find(body)->position;
  const double light = world->pyramid_light_radius(body);
  const auto dark_position = origin + core::Vec2{light + 1000, 0};
  const auto mummy = world->spawn_mob_from_catalog(w::Mob::beetle_mummy, w::Rarity::mythic,
                                                    dark_position);
  freeze(*world, mummy);
  until(*world, world->elapsed() + .5);
  check((world->view(mummy)->mob_state & 1) == 0, "An unilluminated Mummy does not acquire a flower");
  const double dark_health = world->profile(mummy)->health;
  hit(*world, mummy, world->profile(mummy)->armor + 10);
  world->step(.01);
  check(world->profile(mummy)->health < dark_health &&
            (world->view(mummy)->mob_state & 1) == 0,
        "Unilluminated initial damage does not wake an unseen Mummy");
  world->bodies().find(body)->position = dark_position - core::Vec2{300, 0};
  until(*world, world->elapsed() + .2);
  check((world->view(mummy)->mob_state & 1) != 0,
        "Entering illumination enables ordinary Mummy sight aggression");
  world->bodies().find(body)->position = origin;
  const auto tomb = world->spawn_mob_from_catalog(w::Mob::tomb, w::Rarity::ultra, {1000, 1000});
  unsigned gallery{}, experience{};
  world->set_mob_defeat_handler([&](const w::MobDefeat& defeat) {
    ++gallery;
    experience += defeat.experience;
    return true;
  });
  world->step(.01);
  hit(*world, tomb, world->profile(tomb)->max_health * 2);
  world->step(.01);
  check(gallery == 0 && experience == 0 && world->drops().empty(),
        "A dark Tomb grants no XP, gallery credit or loot");
}
}

int main() {
  try {
    mummy_catalog_undead_lifecycle();
    crown_summons_start_undead();
    pharaoh_births_emerge_and_expire();
    tomb_opening_is_once_and_collisionless();
    beetle_motion_and_neutral_targeting();
    illumination_gates_new_aggro_and_loot();
    std::cout << "Pyramid behavior passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
