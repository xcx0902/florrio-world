#include "wire/combat_projection.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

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
int failures{};
void check(bool condition, const std::string& message) {
  if (!condition) {
    ++failures;
    std::cerr << "FAIL: " << message << '\n';
  }
}
bool near(double first, double second, double epsilon = 1e-6) {
  return std::abs(first - second) <= epsilon;
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
std::unique_ptr<w::WorldInstance> make_world(w::Petal kind, bool hel = false) {
  auto map = w::GardenMap::load_from_text(std::string(R"({
    "schema":"world.compiled-map/1","mapId":")") + (hel ? "hel" : "fixture") + R"(",
    "source":{"sha256":"test"},"grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(96), std::move(map),
                                                  19, catalog());
  w::Loadout loadout{};
  loadout[0] = {kind, w::Rarity::common};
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
core::EntityId equipped(const w::WorldInstance& world) {
  return world.petal_states().front().entity;
}
std::vector<core::EntityId> pieces(const w::WorldInstance& world, w::Petal kind) {
  std::vector<core::EntityId> result;
  for (const auto& entity : world.visible_entities()) {
    if (entity.petal == kind && entity.owner == core::AccountId(1)) result.push_back(entity.id);
  }
  return result;
}
void steps(w::WorldInstance& world, unsigned count, double dt = .05) {
  while (count--) world.step(dt);
}
core::EntityId dummy(w::WorldInstance& world, core::Vec2 position, double health = 10000) {
  const auto entity = world.spawn_mob(w::Mob::rock, position, 20, health);
  auto* profile = world.profile(entity);
  profile->damage = profile->armor = 0;
  profile->status.shock_until = 1000;
  return entity;
}

void coral_recursive_lifecycle() {
  auto world = make_world(w::Petal::coral);
  const auto root = equipped(*world);
  const double damage = world->profile(root)->damage;
  check(near(world->profile(root)->radius, 15), "Coral root uses recorded radius 15");
  world->profile(root)->health = 0;
  world->step(.05);
  auto children = pieces(*world, w::Petal::coral);
  check(children.size() == 2 && !world->profile(root),
        "the first Coral impact replaces its root with two pieces");
  for (const auto entity : children) {
    const auto* piece = world->profile(entity);
    const auto view = world->view(entity);
    check(piece->kind == w::EntityKind::petal && piece->orbit &&
              near(piece->damage, damage * .5) && near(piece->max_health, .5) &&
              near(piece->radius, 15 * std::sqrt(.5)) && view && view->petal_flags == 1,
          "first-generation pieces retain native petal rendering and half stats");
  }
  if (children.size() != 2) return;
  const auto first_position = world->bodies().find(children.front())->position;
  steps(*world, 40);
  check(!equipped(*world).valid() && pieces(*world, w::Petal::coral).size() == 2 &&
            (world->bodies().find(children.front())->position - first_position).length() > 1,
        "surviving pieces keep orbiting while their root cannot recharge");
  check((world->bodies().find(children.front())->position -
         world->bodies().find(children.back())->position).length() > 10,
        "the two Coral halves separate after their common impact position");
  auto status = world->petal_slot_status(player(*world).life)[0];
  check(near(status.recharge_progress, 1) && near(status.health_fraction, 1) &&
            std::ranges::count_if(status.petals, [](auto id) { return id.valid(); }) == 2,
        "native Live slot links track split pieces without showing a recharge");
  world->profile(children.front())->health = 0;
  world->step(.05);
  auto leaves = pieces(*world, w::Petal::coral);
  check(leaves.size() == 3 &&
            std::ranges::count_if(leaves, [&](auto id) {
              return world->profile(id)->coral_depth == 2;
            }) == 2,
        "destroying one half replaces only that half with two quarter pieces");
  status = world->petal_slot_status(player(*world).life)[0];
  check(near(status.health_fraction, 1) &&
            std::ranges::count_if(status.petals, [](auto id) { return id.valid(); }) == 3,
        "mixed half and quarter Coral pieces retain one slot's total native health");
  world->profile(children.back())->health = 0;
  world->step(.05);
  leaves = pieces(*world, w::Petal::coral);
  check(leaves.size() == 4, "both halves produce four final pieces, seven segments in total");
  for (const auto entity : leaves) {
    const auto* piece = world->profile(entity);
    const auto view = world->view(entity);
    check(near(piece->damage, damage * .25) && near(piece->max_health, .25) &&
              near(piece->radius, 7.5) && view && view->petal_flags == 2,
          "final pieces carry recorded radius 7.5, native depth 2 and quarter stats");
  }
  for (const auto entity : leaves) world->profile(entity)->health = 0;
  world->step(.05);
  check(pieces(*world, w::Petal::coral).empty() &&
            near(world->petal_states().front().reload_remaining, 1.5),
        "the full Coral reload starts only when its last final piece dies");
  steps(*world, 29);
  check(!equipped(*world).valid(), "Coral cannot respawn before its final reload interval");
  world->step(.05);
  check(equipped(*world).valid() && world->profile(equipped(*world))->coral_depth == 0,
        "Coral returns as one fresh root after all descendants and the full reload");
}

void coral_contact_damage_and_cleanup() {
  auto world = make_world(w::Petal::coral);
  auto rules = world->combat_rules();
  rules.orbit_speed = .001;
  rules.neutral_radius = 200;
  world->set_combat_rules(rules);
  steps(*world, 40);
  const auto root = equipped(*world);
  const auto target = dummy(*world, world->bodies().find(root)->position, 1000);
  world->profile(target)->radius = 50;
  world->profile(target)->damage = 100;
  const auto before = world->event_cursor();
  for (unsigned tick = 0; tick < 10 && !pieces(*world, w::Petal::coral).empty(); ++tick) {
    world->step(.01);
  }
  check(near(world->profile(target)->health, 967),
        "all seven Coral segments contact once each for 11 + 2*5.5 + 4*2.75 damage; health=" +
            std::to_string(world->profile(target)->health));
  const auto remaining = pieces(*world, w::Petal::coral);
  check(remaining.empty(), "the last Coral generation does not split again; count=" +
                              std::to_string(remaining.size()));
  check(std::ranges::count_if(world->events(), [&](const auto& event) {
          return event.sequence > before && event.template is<florr::world::event::PetalBroken>();
        }) == 7,
        "the complete contact chain destroys exactly seven Coral segments");

  auto cleanup = make_world(w::Petal::coral);
  cleanup->profile(equipped(*cleanup))->health = 0;
  cleanup->step(.05);
  const auto children = pieces(*cleanup, w::Petal::coral);
  cleanup->enqueue_loadout(core::AccountId(1), {});
  cleanup->step(.05);
  check(pieces(*cleanup, w::Petal::coral).empty() &&
            std::ranges::all_of(children, [&](auto id) { return !cleanup->profile(id); }),
        "unequipping Coral removes its remaining pieces without generating descendants");
}

std::vector<core::EntityId> break_broccoli(w::WorldInstance& world, core::EntityId killer) {
  const auto root = equipped(world);
  const auto original_position = world.bodies().find(killer)->position;
  const auto original_damage = world.profile(killer)->damage;
  auto* owner = world.profile(player(world).body);
  const auto original_invulnerability = owner->status.invulnerable_until;
  owner->status.invulnerable_until = world.elapsed() + 1;
  world.bodies().find(killer)->position = world.bodies().find(root)->position;
  world.profile(killer)->previous_position = world.bodies().find(root)->position;
  world.profile(killer)->damage = 10000;
  world.step(.01);
  world.bodies().find(killer)->position = original_position;
  world.profile(killer)->previous_position = original_position;
  world.profile(killer)->damage = original_damage;
  world.profile(killer)->health = world.profile(killer)->max_health;
  owner->status.invulnerable_until = original_invulnerability;
  return pieces(world, w::Petal::broccoli);
}
void broccoli_payload_and_motion() {
  auto world = make_world(w::Petal::broccoli);
  const auto root = equipped(*world);
  const auto killer = dummy(*world, {5000, 5000});
  const auto pellets = break_broccoli(*world, killer);
  check(pellets.size() == 3, "destroyed Broccoli creates exactly three pellets");
  if (pellets.size() != 3) return;
  const auto start = world->bodies().find(pellets.front())->position;
  std::vector<core::Vec2> headings;
  for (const auto entity : pellets) {
    const auto* pellet = world->profile(entity);
    check(pellet->kind == w::EntityKind::projectile && pellet->native_projectile_type == 13 &&
              pellet->projectile_source == root && pellet->ignore == killer &&
              near(pellet->radius, 5) && near(pellet->damage, 5) &&
              near(pellet->health, 3.3333332538604736) && near(pellet->velocity.length(), 2000),
          "Broccoli uses native type 13, recorded radius and exported missile stats");
    check((world->bodies().find(entity)->position - start).length() < 1e-6,
          "the three pellets start at the same impact position");
    headings.push_back(core::normalized_or(pellet->velocity, {1, 0}, 1e-9));
  }
  check(near(headings[0].dot(headings[1]), -.5) &&
            near(headings[1].dot(headings[2]), -.5) &&
            near(headings[2].dot(headings[0]), -.5),
        "Broccoli pellets have fixed 120-degree spacing");
  check(near(world->petal_states().front().reload_remaining, 2.8),
        "Broccoli reloads independently of its surviving pellets");
  world->step(.05);
  const double decay = std::pow(.992, 50);
  const double travel = 600 * .05 + 1400 * .125 * (1 - decay);
  check((world->bodies().find(pellets.front())->position - start -
         headings.front() * travel).length() < 1e-6 &&
            near(world->profile(pellets.front())->velocity.length(), 600 + 1400 * decay) &&
            near(world->profile(pellets.front())->lifetime, .95),
        "Broccoli flight preserves the native launch damping and one-second lifetime");
  check(!florr::wire::mob_projectile_appearance_delta(32769, 13).empty(),
        "wire projection accepts the original Broccoli projectile renderer");
}

void park_pellet(w::WorldInstance& world, core::EntityId entity, core::Vec2 position) {
  auto* pellet = world.profile(entity);
  world.bodies().find(entity)->position = position;
  pellet->previous_position = position;
  pellet->velocity = {};
  pellet->projectile_cruise_speed = pellet->projectile_speed_response = 0;
  pellet->lifetime = 10;
}
void broccoli_collision_exclusions() {
  auto world = make_world(w::Petal::broccoli);
  const core::Vec2 point{5000, 5000};
  const auto killer = dummy(*world, point);
  const auto target = dummy(*world, point);
  const auto pellets = break_broccoli(*world, killer);
  if (pellets.size() != 3) return;
  for (const auto entity : pellets) park_pellet(*world, entity, {5500, 5500});
  park_pellet(*world, pellets.front(), point);
  world->step(.01);
  check(near(world->profile(killer)->health, 10000) &&
            near(world->profile(target)->health, 9995),
        "a Broccoli pellet skips its killer mob but still hits a different mob");

  auto hel = make_world(w::Petal::broccoli, true);
  const auto remote_killer = dummy(*hel, {6000, 6000});
  const auto hel_pellets = break_broccoli(*hel, remote_killer);
  if (hel_pellets.size() != 3) return;
  for (const auto entity : hel_pellets) park_pellet(*hel, entity, {5500, 5500});
  const auto opponent = hel->spawn_entity(w::EntityKind::player, "other flower", point, 20, 100,
                                           core::AccountId(2), core::LifeId(200));
  hel->profile(opponent)->damage = 100;
  park_pellet(*hel, hel_pellets.front(), point);
  const double health = hel->profile(hel_pellets.front())->health;
  hel->step(.01);
  check(near(hel->profile(opponent)->health, 100) &&
            near(hel->profile(hel_pellets.front())->health, health),
        "Broccoli pellets pass through players without either side taking damage, even in Hel");
}
}  // namespace

int main() {
  coral_recursive_lifecycle();
  coral_contact_damage_and_cleanup();
  broccoli_payload_and_motion();
  broccoli_collision_exclusions();
  if (failures) return 1;
  std::cout << "Coral and Broccoli tests passed\n";
}
