#include "core/json.hpp"
#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace core = florr::core;
namespace w = florr::world;

namespace {
int failures{};
std::string context;
constexpr double tau = 6.2831853071795864769;
void check(bool condition, const char* message) {
  if (!condition && ++failures < 30) std::cerr << "FAIL " << context << ": " << message << '\n';
}
void freeze(w::WorldInstance& world, core::EntityId id) {
  world.profile(id)->status.slow_factor = 0;
  world.profile(id)->status.slow_until = 1000;
}
std::unique_ptr<w::WorldInstance> make_world(w::Mob kind, bool spin_only = false,
                                            bool summon_only = false) {
  auto content = std::make_shared<w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  // The exported catalogue omits some Eternal/Unique rows. Synthetic copies
  // exercise the requested strategy without inventing production statistics.
  auto& definition = const_cast<w::MobDefinition&>(content->mob(kind));
  for (const auto rarity : {w::Rarity::eternal, w::Rarity::unique}) {
    if (!definition.rarities[rarity]) {
      definition.rarities[rarity] = definition.rarities[w::Rarity::super];
      definition.rarities[rarity]->rarity = rarity;
    }
  }
  auto& behavior = const_cast<w::MobBehavior&>(content->mob_behavior(kind));
  // Isolate the two attacks without changing the measured warning/spin timers.
  if (spin_only) behavior.mechanics.set("maxSummons", 0);
  if (summon_only) {
    behavior.mechanics.set("specialIntervalSeconds", 1000);
    behavior.mechanics.set("specialIntervalMaxSeconds", 1000);
    std::erase_if(behavior.abilities, [](const auto& ability) {
      return ability.kind != w::MobAbilityKind::summon;
    });
  }
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":320,"height":320,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":20480,"maxY":20480},
    "playableRegion":{"minX":0,"minY":0,"maxX":20480,"maxY":20480},
    "spawn":[10000,10000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":9900,"y":9900,"width":200,"height":200,"center":[10000,10000],
                    "shape":{"kind":"rectangle","points":[[9900,9900],[10100,9900],[10100,10100],[9900,10100]]}}]
  })");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(97), std::move(map), 7,
                                                  std::move(content));
  world->enqueue_loadout(core::AccountId(1), {});
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.03);
  const auto flower = world->players().find_account(core::AccountId(1))->body;
  world->profile(flower)->status.invulnerable_until = 0;
  auto& status = world->profile(flower)->status;
  status.shield = status.shield_max = 1e12;
  return world;
}
core::EntityId mounted(const w::WorldInstance& world, core::EntityId source, w::Rarity rarity) {
  for (const auto& view : world.visible_entities()) {
    if (view.projectile_source == source && view.projectile_attached && view.rarity == rarity) {
      return view.id;
    }
  }
  return {};
}
void spin(w::Mob kind, w::Rarity rarity, double dt) {
  context = std::string(w::mob_sid(kind)) + " tier " + std::to_string(w::client_rarity(rarity)) +
            " dt " + std::to_string(dt);
  auto world = make_world(kind, true);
  const auto source = world->spawn_mob_from_catalog(kind, rarity, {8000, 10000});
  freeze(*world, source);
  const auto lower = *w::rarity_from_client(w::client_rarity(rarity) - 1);
  for (unsigned tick = 0; tick < 2000 && !(world->view(source)->mob_state & 4); ++tick) {
    world->step(dt);
  }
  check(world->view(source)->mob_state == 5, "spin warning uses the original state bit plus aggro");
  if (!(world->view(source)->mob_state & 4)) return;
  const double warning = world->elapsed();
  const auto heading = world->bodies().find(source)->facing;
  const auto ordinary = mounted(*world, source, rarity);
  check(ordinary.valid(), "the real ordinary missile exists throughout its native vibration warning");
  while ((world->view(source)->mob_state & 4) && world->elapsed() - warning < 3) {
    check(world->view(source)->mob_state == 5 &&
              world->bodies().find(source)->facing.dot(heading) > 1 - 1e-10,
          "the warning freezes the heading and never combines the two telegraphs");
    check(!mounted(*world, source, lower).valid(), "no special missile is born during the warning");
    world->step(dt);
  }
  check(world->elapsed() - warning >= 2 - 1e-8 && world->elapsed() - warning < 2 + dt + 1e-8,
        "the native missile warning lasts two seconds rounded to a simulation tick");
  const double started = world->elapsed();
  auto pending = mounted(*world, source, lower);
  check(pending.valid(), "the first spin tick creates an additional lower-rarity attached missile");
  unsigned releases{}, births = pending.valid() ? 1 : 0;
  const unsigned native_type = kind == w::Mob::hornet ? 2 : kind == w::Mob::wasp ? 7 : 11;
  while (pending.valid() && world->elapsed() - started < 6) {
    const auto seed = world->view(pending);
    check(seed && seed->native_projectile_type == native_type &&
              std::abs(seed->projectile_offset.x + world->profile(source)->radius * 2 / 3) < 1e-8,
          "each extra missile uses the native type and short local attachment");
    const auto before = world->bodies().find(source)->position;
    const auto facing = world->bodies().find(source)->facing;
    const auto velocity = world->profile(source)->knockback;
    world->step(dt);
    const auto after = world->bodies().find(source)->position;
    const auto next_facing = world->bodies().find(source)->facing;
    const auto shot = world->view(pending);
    check(shot && !shot->projectile_attached && shot->projectile_source == source,
          "the next tick releases the same handle while retaining the mother as owner");
    if (!shot) return;
    ++releases;
    const auto* payload = world->profile(pending);
    check(payload->projectile_heading.dot(next_facing) < -1 + 1e-10,
          "each spin missile launches from the mother's current rear heading");
    const double decay = std::pow(.992, dt * 1000);
    const auto kick = world->profile(source)->knockback * (1 / decay) - velocity;
    check(kick.dot(next_facing) >= 400 - 1e-6 && kick.dot(next_facing) <= 480 + 1e-6 &&
              std::abs(kick.x * next_facing.y - kick.y * next_facing.x) < 1e-6,
          "the measured 400--480 forward impulse is applied once per released missile");
    check((after - before - (velocity + kick) * (.125 * (1 - decay))).length() < 1e-6,
          "the circle comes entirely from damped recoil without orbit repositioning");
    const double muzzle = world->profile(source)->radius * 1.2 + shot->radius;
    const double travel = kind == w::Mob::wasp_mecha ? 1000 * .125 * (1 - decay)
                                                    : 600 * dt + 1400 * .125 * (1 - decay);
    check((shot->position - before - payload->projectile_heading * (muzzle + travel)).length() < 1e-6,
          "release uses the previous source position and a separate world-space muzzle offset");
    const auto normal = world->view(ordinary);
    check(normal && normal->projectile_attached, "the ordinary mounted missile survives the barrage");
    pending = mounted(*world, source, lower);
    if (pending.valid()) {
      ++births;
      check(next_facing.dot(core::rotate(facing, 3 * dt)) > 1 - 1e-10,
            "active spin rotates clockwise at three radians per second");
    }
  }
  check(!pending.valid() && releases == births && births > 20,
        "one new seed per simulation tick is drained without catch-up bursts or a stranded seed");
  check(world->elapsed() - started >= 5 - dt - 1e-8 && world->elapsed() - started < 5 + dt + 1e-8,
        "the rotating barrage lasts five seconds at different host tick sizes");
  check(world->view(source)->mob_state == 1, "both native warning bits are clear after the spin");
}

void offspring(w::Mob kind, w::Rarity rarity) {
  context = std::string(w::mob_sid(kind)) + " offspring tier " +
            std::to_string(w::client_rarity(rarity));
  auto world = make_world(kind, false, true);
  const auto first = world->spawn_mob_from_catalog(kind, rarity, {6500, 10000});
  const auto second = world->spawn_mob_from_catalog(kind, rarity, {13500, 10000});
  world->spawn_mob_from_catalog(kind, w::Rarity::ultra, {10000, 13500});
  std::map<core::EntityId, std::set<core::EntityId>> children;
  std::map<core::EntityId, double> warnings;
  std::uint64_t sequence{};
  auto living = [&](core::EntityId parent) {
    unsigned result{};
    for (const auto id : children[parent]) {
      if (const auto* child = world->profile(id); child && child->health > 0) ++result;
    }
    return result;
  };
  auto tick = [&] {
    for (const auto& view : world->visible_entities()) {
      if (view.kind == w::EntityKind::mob) freeze(*world, view.id);
    }
    world->step(.05);
    for (const auto& event : world->events()) {
      if (event.sequence <= sequence) continue;
      if (event.template is<florr::world::event::MobSummonWindup>()) {
        check(world->view(event.entity)->mob_state == 3,
              "summoning uses the native antenna warning and excludes spin warning");
        warnings[event.entity] = world->elapsed();
      } else if (const auto* summon = event.get<w::event::MobSummon>()) {
        const auto parent = summon->summoner;
        const double delay = world->elapsed() - warnings[parent];
        check(delay >= .8 - 1e-8 && delay < .85 + 1e-8,
              "one child is released after the 0.8-second antenna warning");
        check(world->profile(event.entity)->rarity == w::Rarity::ultra,
              "Super, Eternal and Unique mothers all summon Ultra offspring");
        check(parent == first || parent == second,
              "Ultra offspring never recursively summon their own children");
        children[parent].insert(event.entity);
      }
    }
    sequence = world->event_cursor();
    for (const auto& [parent, ids] : children) {
      check(living(parent) <= 2, "each parent independently has at most two living immediate children");
    }
  };
  for (unsigned i = 0; i < 800; ++i) tick();
  check(living(first) == 2 && living(second) == 2,
        "both mothers fill two slots despite unrelated wild mobs");
  for (const auto& [parent, ids] : children) {
    check(children[parent].size() == 2, "capped mothers stop creating children while both survive");
  }
  check(children.size() == 2, "only the two original mothers can summon offspring");
  if (children[first].empty()) return;
  const auto removed = *children[first].begin();
  world->erase_entity(removed);
  for (unsigned i = 0; i < 150; ++i) tick();
  check(living(first) == 2 && children[first].size() == 3 && children[second].size() == 2,
        "death frees exactly one slot for a replacement instead of spending a lifetime budget");
  if (kind == w::Mob::wasp && rarity == w::Rarity::super) {
    for (const auto id : children[first]) {
      if (world->profile(id)) { world->erase_entity(id); break; }
    }
    for (unsigned i = 0; i < 150 && !(world->view(first)->mob_state & 2); ++i) tick();
    check(world->view(first)->mob_state == 3, "a freed slot starts another warning");
    const auto count = children[first].size();
    world->erase_entity(first);
    for (unsigned i = 0; i < 30; ++i) tick();
    check(children[first].size() == count, "a mother killed during her warning cannot give birth");
  }
}

core::Vec2 point(const core::JsonValue& value) {
  return {value.at(0).as_number(), value.at(1).as_number()};
}
void recorded_flight() {
  context = "recorded Super Hornet flight";
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/super-hornet-special.json");
  const auto& rows = fixture.at("firstSpinMissile").items();
  const auto& sources = fixture.at("sourceSamples").items();
  const auto source = std::ranges::find_if(sources, [&](const auto& row) {
    return row.at("tick").as_number() == rows.front().at("tick").as_number();
  });
  const double angle = rows[1].at("angleU16").as_number() * tau / 65536;
  const core::Vec2 heading{std::cos(angle), std::sin(angle)}, origin{8000, 8000};
  auto world = make_world(w::Mob::hornet);
  const auto shot = world->spawn_entity(w::EntityKind::projectile, "Hornet",
      origin + heading * fixture.at("fit").at("muzzleDistance").as_number(), 88, 100);
  auto* payload = world->profile(shot);
  payload->petal = w::Petal::missile;
  payload->native_projectile_type = 2;
  payload->hostile = true;
  payload->lifetime = 3;
  payload->projectile_heading = heading;
  payload->projectile_cruise_speed = 600;
  payload->projectile_speed_response = 8;
  payload->velocity = heading * 2000;
  double clock = rows.front().at("serverClockMs").as_number(), maximum_error{};
  for (std::size_t i = 1; i < rows.size(); ++i) {
    const double next = rows[i].at("serverClockMs").as_number();
    world->step((next - clock) / 1000);
    clock = next;
    const auto expected = origin + point(rows[i].at("position")) - point(source->at("position"));
    maximum_error = std::max(maximum_error, (world->bodies().find(shot)->position - expected).length());
  }
  check(maximum_error < .1, "native launch and drag reproduce all four recorded flight endpoints");

  context = "recorded Super Wasp flight";
  const auto wasp = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/super-wasp-special.json");
  const auto& samples = wasp.at("firstMissileOneTickAttachmentObservers").items();
  const auto& fields = samples[1].at("fields");
  const double rear = fields.at("angle").as_number() * tau / 65536;
  const core::Vec2 aim{std::cos(rear), std::sin(rear)};
  const double dt = (samples[1].at("clock").as_number() - samples[0].at("clock").as_number()) / 1000;
  auto* body = world->bodies().find(shot);
  body->position = origin;
  payload->native_projectile_type = 7;
  payload->projectile_heading = aim;
  payload->projectile_curve_amplitude = 1;
  payload->projectile_curve_frequency = 300.0 / 240;
  payload->projectile_curve_phase = dt * payload->projectile_curve_frequency;
  payload->projectile_age = dt;
  payload->petal_projectile_inertia = aim * (1400 * std::pow(.992, dt * 1000));
  world->step((samples[2].at("clock").as_number() - samples[1].at("clock").as_number()) / 1000);
  const auto& last = samples[2].at("fields");
  const auto expected = origin + core::Vec2{last.at("x").as_number() - fields.at("x").as_number(),
                                            last.at("y").as_number() - fields.at("y").as_number()};
  check((world->bodies().find(shot)->position - expected).length() < .02,
        "the lower-rarity Wasp curve clock reproduces the next recorded world position");
  const double facing = last.at("angle").as_number() * tau / 65536;
  check(world->bodies().find(shot)->facing.dot({std::cos(facing), std::sin(facing)}) > 1 - 1e-8,
        "the lower-rarity curve reproduces the recorded missile facing");
}
}  // namespace

int main() {
  for (const auto kind : {w::Mob::hornet, w::Mob::wasp, w::Mob::wasp_mecha}) {
    for (const auto rarity : {w::Rarity::super, w::Rarity::eternal, w::Rarity::unique}) {
      spin(kind, rarity, kind == w::Mob::wasp ? .038 : .03);
      offspring(kind, rarity);
    }
  }
  spin(w::Mob::hornet, w::Rarity::super, .2);
  recorded_flight();
  return failures ? 1 : 0;
}
