#include "core/json.hpp"
#include "world/world_event_debug.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <utility>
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
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
w::GardenMap fixture_map() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                    "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
  })");
}
std::unique_ptr<w::WorldInstance> make_world(
    w::Loadout loadout = {}, bool ready = true,
    std::shared_ptr<const w::WorldCatalog> content = catalog()) {
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(91), fixture_map(),
                                                  7, content);
  result->enqueue_loadout(core::AccountId(1), loadout);
  result->enqueue_level(core::AccountId(1), 55);
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  if (ready) result->enqueue_fixture("empty");
  result->step(.05);
  result->profile(result->players().find_account(core::AccountId(1))->body)
      ->status.invulnerable_until = 0;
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
                       {sequence, static_cast<std::uint8_t>(sim::input_baseline_bit | flags),
                        0.0, 0, 255, 1});
}
core::EntityId spawn(w::WorldInstance& world, w::Petal kind,
                     w::Rarity rarity = w::Rarity::common) {
  return world.spawn_petal_from_catalog(player(world).life, kind, rarity,
      world.bodies().find(player(world).body)->position, 65, 0);
}
std::unique_ptr<w::WorldInstance> make_attraction_world() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.orbit_speed = .001;
  rules.neutral_radius = 200;
  world->set_combat_rules(rules);
  return world;
}
double attribute(w::Petal kind, w::Rarity rarity, const char* key) {
  return catalog()->petal(kind).rarities[rarity]->attributes.at(key);
}

std::vector<core::EntityId> owned_summons(const w::WorldInstance& world) {
  std::vector<core::EntityId> result;
  for (const auto& body : world.bodies().snapshot()) {
    const auto* value = world.profile(body.id);
    if (value && value->kind == w::EntityKind::mob &&
        value->owner == core::AccountId(1)) result.push_back(body.id);
  }
  return result;
}

void summons_use_selected_catalog() {
  for (const auto* file : {"catalog.json", "summon-buff.json"}) {
    const auto content = std::make_shared<const w::WorldCatalog>(
        w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/" + file));
    for (const auto kind : {w::Petal::beetle_egg, w::Petal::ant_egg, w::Petal::stick}) {
      for (const auto& tier : w::rarity_registry) {
        w::Loadout loadout{};
        loadout[0] = {kind, tier.kind};
        auto world = make_world(loadout, true, content);
        if (kind == w::Petal::stick) {
          steps(*world, 100);
        } else {
          for (const auto& egg : world->petal_states()) {
            if (egg.kind == kind) world->profile(egg.entity)->health = 0;
          }
          world->step(.05);
        }
        const auto active = owned_summons(*world);
        const auto& attributes = content->petal(kind).rarities[tier.kind]->attributes;
        check(active.size() == (kind == w::Petal::ant_egg ? 4u : 1u),
              "selected catalog preserves Egg and first Stick summon counts");
        for (const auto id : active) {
          const auto* value = world->profile(id);
          check(near(value->max_health, attributes.at("mob_health")) &&
                    near(value->health, attributes.at("mob_health")) &&
                    near(value->damage, attributes.at("mob_damage")),
                std::string(file) + " supplies summon health and damage for " +
                    std::string(w::petal_sid(kind)) + " tier " +
                    std::to_string(tier.client_id));
        }
      }
    }
  }
}

void recorded_summon_radii() {
  struct EggSample {
    w::Petal petal;
    w::Rarity rarity;
    double wire_radius;
    double wild_radius;
  };
  // Independent wire witnesses across Ant-Hell(-2), Sewers-Battery and
  // Petal-Attraction-2; Ultra alone cannot distinguish the old quarter rule.
  for (const auto& sample : {
           EggSample{w::Petal::ant_egg, w::Rarity::rare, 22.894285202026367, 30},
           EggSample{w::Petal::ant_egg, w::Rarity::epic, 24.77124786376953, 38},
           EggSample{w::Petal::ant_egg, w::Rarity::mythic, 34.199520111083984, 100},
           EggSample{w::Petal::ant_egg, w::Rarity::ultra, 40, 160},
           EggSample{w::Petal::beetle_egg, w::Rarity::epic, 49.54249572753906, 76},
           EggSample{w::Petal::beetle_egg, w::Rarity::mythic, 68.39904022216797, 200},
           EggSample{w::Petal::beetle_egg, w::Rarity::ultra, 80, 320}}) {
    w::Loadout loadout{};
    loadout[0] = {sample.petal, sample.rarity};
    auto world = make_world(loadout);
    for (const auto& egg : world->petal_states()) world->profile(egg.entity)->health = 0;
    world->step(.05);
    const auto active = owned_summons(*world);
    check(active.size() == (sample.petal == w::Petal::ant_egg ? 4u : 1u),
          "recorded size regression hatches every actual Egg copy");
    for (const auto id : active) {
      const auto* value = world->profile(id);
      const auto view = world->view(id);
      check(static_cast<float>(value->radius) == sample.wire_radius &&
                value->display_radius == value->radius && view &&
                view->collision_radius == value->radius &&
                static_cast<float>(view->radius) == sample.wire_radius,
            "hatched mob collision and native wire size reproduce recorded f32 radii");
    }
    const auto wild = world->spawn_mob_from_catalog(
        sample.petal == w::Petal::ant_egg ? w::Mob::ant_soldier : w::Mob::beetle,
        sample.rarity, {600, 600});
    check(near(world->profile(wild)->radius, sample.wild_radius),
          "player summon sizing does not shrink wild mobs of the same species and tier");
  }

  for (const auto& [rarity, radius] : {std::pair{w::Rarity::unusual, 32.86334991455078},
                                       std::pair{w::Rarity::rare, 36.74234390258789},
                                       std::pair{w::Rarity::ultra, 84.85281372070312}}) {
    auto world = make_world();
    spawn(*world, w::Petal::square, rarity);
    world->step(.05);
    const auto active = owned_summons(*world);
    check(active.size() == 1, "Square summons one allied mob");
    if (active.size() != 1) continue;
    const auto view = world->view(active.front());
    check(view && view->mob == w::Mob::square && near(view->radius, radius, 1e-5) &&
              view->collision_radius == view->radius,
          "allied Square radii match the Crystal recording");
  }

  struct StormSample {
    w::Rarity rarity;
    double multiplier;
    double factor;
  };
  for (const auto& sample : {
           StormSample{w::Rarity::epic, 1.9, 1.2385623455047607},
           StormSample{w::Rarity::legendary, 3, 1.4422495365142822},
           StormSample{w::Rarity::mythic, 5, 1.7099759578704834}}) {
    auto world = make_world();
    spawn(*world, w::Petal::stick, sample.rarity);
    steps(*world, 100);
    const auto active = owned_summons(*world);
    check(active.size() == 1, "size regression uses Stick's actual timed summon path");
    if (active.size() != 1) continue;
    const auto* value = world->profile(active.front());
    const auto view = world->view(active.front());
    check(value->radius >= 50 * sample.factor && value->radius <= 75 * sample.factor &&
              view && view->radius == value->radius && view->collision_radius == value->radius,
          "Epic/Legendary/Mythic Sandstorms retain Common variation with recorded tier scaling");
    auto control = make_world();
    const auto wild = control->spawn_mob_from_catalog(w::Mob::sandstorm, sample.rarity, {600, 600});
    check(near(value->radius / sample.factor,
               control->profile(wild)->radius / sample.multiplier),
          "summon placement and body reuse one random Common radius without resampling");
  }
}

void egg_summons_hold_slots_until_death() {
  for (const auto kind : {w::Petal::beetle_egg, w::Petal::ant_egg}) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::common};
    auto world = make_world(loadout);
    const auto life = player(*world).life;
    const auto eggs = world->petal_states();
    const auto copies = kind == w::Petal::ant_egg ? 4u : 1u;
    check(eggs.size() == copies, "each Egg copy starts with its own shell");
    for (const auto& egg : eggs) world->profile(egg.entity)->health = 0;
    world->step(.05);
    const auto summons = owned_summons(*world);
    check(summons.size() == copies, "each broken shell hatches exactly one owned mob");
    if (summons.size() != copies) continue;
    for (const auto id : summons) {
      auto* value = world->profile(id);
      value->health = value->max_health * .5;
    }
    auto status = world->petal_slot_status(life)[0];
    check(near(status.health_fraction, .5) && near(status.recharge_progress, 1),
          "a hatched Egg displays its summons' health without entering recharge");
    for (const auto& egg : world->petal_states()) {
      check(!egg.entity.valid() && near(egg.reload_remaining, 0),
            "a living hatchling occupies its shell's slot without a reload timer");
    }
    world->enqueue_talents(core::AccountId(1), {27, 32});
    world->step(.05);
    check(owned_summons(*world).empty() &&
              std::ranges::all_of(summons, [&](auto id) { return !world->profile(id); }),
          "changing talents immediately deletes every Egg summon");
    const auto reload = *catalog()->petal(kind).rarities[w::Rarity::common]->reload_seconds *
                        world->player_stats(life).reload_multiplier;
    const auto reload_steps = static_cast<unsigned>(std::lround(reload / .05));
    check(std::ranges::all_of(world->petal_states(), [&](const auto& egg) {
            return !egg.entity.valid() && near(egg.reload_remaining, reload - .05);
          }), "talent changes restart the complete recharge of every Egg copy");
    steps(*world, reload_steps);
    for (const auto& egg : world->petal_states()) world->profile(egg.entity)->health = 0;
    world->step(.05);
    const auto fresh_summons = owned_summons(*world);
    check(fresh_summons.size() == copies, "recharged shells hatch a fresh set of summons");
    if (fresh_summons.size() != copies) continue;
    for (const auto id : fresh_summons)
      world->profile(id)->health = world->profile(id)->max_health * .5;
    world->profile(fresh_summons.front())->health = 0;
    world->step(.05);
    auto states = world->petal_states();
    check(std::ranges::count_if(states, [&](const auto& egg) {
            return near(egg.reload_remaining, reload);
          }) == 1,
          "only the dead hatchling's shell begins its full recharge at death");
    status = world->petal_slot_status(life)[0];
    check(near(status.recharge_progress, 1 - 1.0 / copies) &&
              near(status.health_fraction, .5 * (copies - 1) / copies),
          "Ant Egg aggregates health and independent recharge across its hatchlings");
    check(world->drops().empty(), "a dead hatchling cannot create wild-mob drops");
    steps(*world, reload_steps - 1);
    check(std::ranges::none_of(world->petal_states(),
              [](const auto& egg) { return egg.entity.valid(); }),
          "a dead hatchling's shell cannot reappear before its entire cooldown");
    world->step(.05);
    states = world->petal_states();
    check(std::ranges::count_if(states,
              [](const auto& egg) { return egg.entity.valid(); }) == 1 &&
              owned_summons(*world).size() == copies - 1,
          "one full death cooldown restores only the corresponding unhatched shell");
  }
}

void egg_hatchlings_start_at_shell_position_and_collide() {
  for (const auto kind : {w::Petal::beetle_egg, w::Petal::ant_egg}) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::common};
    auto world = make_world(loadout);
    const auto center =
        world->bodies().find(player(*world).body)->position + core::Vec2{500, 0};
    // A blocker at the shell position makes the old free-space search move
    // the hatchling away. Hatching must keep the exact shell position.
    const auto blocker = world->spawn_mob(w::Mob::rock, center, 40, 1e9);
    for (const auto& egg : world->petal_states()) {
      world->bodies().find(egg.entity)->position = center;
      world->profile(egg.entity)->health = 0;
    }

    world->step(.001);
    const auto expected = kind == w::Petal::ant_egg ? w::Mob::ant_soldier : w::Mob::beetle;
    std::vector<core::EntityId> hatchlings;
    for (const auto& event : world->events()) {
      const auto* summon = event.get<w::event::PetalSummon>();
      if (!summon || summon->mob != expected || !world->profile(event.entity)) continue;
      hatchlings.push_back(event.entity);
      check((event.position - center).length() < 1e-9,
            "egg hatch events retain the shell's exact position");
    }
    const std::size_t copies = kind == w::Petal::ant_egg ? 4 : 1;
    check(hatchlings.size() == copies, "every broken shell records one hatchling");
    for (const auto hatchling : hatchlings) {
      const auto* body = world->bodies().find(hatchling);
      check(body && (body->position - center).length() < 1e-9,
            "an egg hatchling materializes at its shell position without a placement search");
    }

    if (kind == w::Petal::beetle_egg && !hatchlings.empty()) {
      const auto hatchling = hatchlings.front();
      world->step(.001);
      const auto* body = world->bodies().find(hatchling);
      const auto* profile = world->profile(hatchling);
      const auto* blocker_profile = world->profile(blocker);
      check(body && profile && blocker_profile &&
                (body->position - center).length() >=
                    profile->radius + blocker_profile->radius - 1e-6,
            "the regular collision pass separates an overlapping hatchling");
    }
  }
}

void hatched_eggs_release_orbit_positions() {
  constexpr double tau = 2 * std::numbers::pi;
  const auto gap = [&](const auto& states, w::Petal first, w::Petal second) {
    const auto a = std::ranges::find_if(states, [&](const auto& state) {
      return state.kind == first;
    });
    const auto b = std::ranges::find_if(states, [&](const auto& state) {
      return state.kind == second;
    });
    return a != states.end() && b != states.end()
        ? std::abs(std::remainder(a->phase - b->phase, tau)) : -1.0;
  };
  for (const auto kind : {w::Petal::beetle_egg, w::Petal::ant_egg}) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::common};
    loadout[1] = {w::Petal::basic, w::Rarity::common};
    loadout[2] = {w::Petal::rock, w::Rarity::common};
    auto world = make_world(loadout);
    const unsigned copies = kind == w::Petal::ant_egg ? 4 : 1;
    auto states = world->petal_states();
    check(near(gap(states, w::Petal::basic, w::Petal::rock), tau / (copies + 2)),
          "unhatched Egg copies each reserve their normal orbit position");
    world->profile(states.front().entity)->health = 0;
    world->step(.05);
    states = world->petal_states();
    check(near(gap(states, w::Petal::basic, w::Petal::rock), tau / (copies + 1)),
          "one hatched Egg immediately releases just its own orbit position");
    for (const auto& state : states) {
      if (state.kind == kind && state.entity.valid()) world->profile(state.entity)->health = 0;
    }
    world->step(.05);
    states = world->petal_states();
    check(near(gap(states, w::Petal::basic, w::Petal::rock), std::numbers::pi),
          "all hatched Eggs leave the remaining petals evenly opposed");
    const auto basic = std::ranges::find_if(states, [](const auto& state) {
      return state.kind == w::Petal::basic;
    })->entity;
    const double before = world->profile(basic)->orbit_phase;
    world->step(.05);
    check(near(std::remainder(world->profile(basic)->orbit_phase - before, tau), .125),
          "re-spacing preserves the normal continuous rotation speed");
    world->enqueue_loadout(core::AccountId(1), loadout);
    world->step(.05);
    check(near(gap(world->petal_states(), w::Petal::basic, w::Petal::rock), std::numbers::pi),
          "an unchanged loadout refresh does not restore hatched Egg gaps");
    const auto summons = owned_summons(*world);
    check(summons.size() == copies, "orbit layout fixture has all expected living hatchlings");
    if (summons.empty()) continue;
    world->profile(summons.front())->health = 0;
    world->step(.05);
    const double reload = world->petal_states().front().reload_seconds;
    world->step(.05);
    states = world->petal_states();
    check(std::ranges::none_of(states, [&](const auto& state) {
            return state.kind == kind && state.entity.valid();
          }) && near(gap(states, w::Petal::basic, w::Petal::rock), tau / 3),
          "only the dead hatchling's recharging shell reserves an orbit position");
    steps(*world, static_cast<unsigned>(std::lround(reload / .05)) - 2);
    const double before_return = world->profile(basic)->orbit_phase;
    world->step(.05);
    states = world->petal_states();
    check(std::ranges::count_if(states, [&](const auto& state) {
            return state.kind == kind && state.entity.valid();
          }) == 1 && near(gap(states, w::Petal::basic, w::Petal::rock), tau / 3),
          "the restored shell keeps the orbit position reserved during recharge");
    check(near(std::remainder(world->profile(basic)->orbit_phase - before_return, tau), .125),
          "a returning shell preserves the existing petal's phase");
    world->profile(basic)->health = 0;
    world->step(.05);
    check(near(gap(world->petal_states(), w::Petal::basic, w::Petal::rock), tau / 3),
          "ordinary broken petals retain their existing orbit gaps");
  }
}

void egg_spacing_handles_swap_and_yin_yang() {
  constexpr double tau = 2 * std::numbers::pi;
  w::Loadout loadout{};
  loadout[1] = {w::Petal::basic, w::Rarity::common};
  loadout[2] = {w::Petal::rock, w::Rarity::common};
  for (const auto kind : {w::Petal::beetle_egg, w::Petal::ant_egg}) {
    loadout[0] = {kind, w::Rarity::common};
    auto charging = make_world();
    charging->enqueue_loadout(core::AccountId(1), loadout);
    charging->step(.05);
    const auto states = charging->petal_states();
    const unsigned copies = kind == w::Petal::ant_egg ? 4 : 1;
    check(states.size() == copies + 2 && std::ranges::none_of(states,
              [](const auto& state) { return state.entity.valid(); }) && near(
              std::abs(std::remainder(states[copies].phase - states[copies + 1].phase, tau)),
              tau / (copies + 2)),
          "each Egg copy reserves its orbit position throughout initial swap recharge");
  }
  loadout[0] = {w::Petal::square, w::Rarity::common};
  auto world = make_world();
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  auto states = world->petal_states();
  check(!states[0].entity.valid() && near(
            std::abs(std::remainder(states[1].phase - states[2].phase, tau)), tau / 3),
        "Square retains its orbit position during the same swap recharge");

  loadout[0] = {w::Petal::ant_egg, w::Rarity::common};
  loadout[3] = loadout[4] = {w::Petal::yin_yang, w::Rarity::common};
  world = make_world(loadout);
  states = world->petal_states();
  for (const auto& state : states) {
    if (state.kind == w::Petal::ant_egg) world->profile(state.entity)->health = 0;
  }
  world->step(.05);
  states = world->petal_states();
  const auto basic = std::ranges::find_if(states, [](const auto& state) {
    return state.kind == w::Petal::basic;
  });
  const auto rock = std::ranges::find_if(states, [](const auto& state) {
    return state.kind == w::Petal::rock;
  });
  check(near(std::abs(std::remainder(basic->phase - rock->phase, tau)), std::numbers::pi),
        "Yin Yang columns count only the orbit positions remaining after hatching");

  loadout[0] = {w::Petal::beetle_egg, w::Rarity::ultra};
  loadout[3] = {w::Petal::mimic, w::Rarity::ultra};
  loadout[4] = {};
  // Mimic copies the preceding active slot.
  std::swap(loadout[1], loadout[3]);
  world = make_world(loadout);
  states = world->petal_states();
  for (const auto& state : states) {
    if (state.kind == w::Petal::beetle_egg && state.entity.valid())
      world->profile(state.entity)->health = 0;
  }
  world->step(.05);
  states = world->petal_states();
  const auto mimic_basic = std::ranges::find_if(states, [](const auto& state) {
    return state.kind == w::Petal::basic;
  });
  const auto mimic_rock = std::ranges::find_if(states, [](const auto& state) {
    return state.kind == w::Petal::rock;
  });
  check(owned_summons(*world).size() == 2 &&
            near(std::abs(std::remainder(mimic_basic->phase - mimic_rock->phase, tau)),
                 std::numbers::pi),
        "a Mimic copied as an Egg also releases its hatched shell's orbit position");
}

void egg_spacing_updates_with_rotation() {
  constexpr double tau = 2 * std::numbers::pi;
  w::Loadout loadout{};
  loadout[0] = {w::Petal::beetle_egg, w::Rarity::common};
  loadout[1] = {w::Petal::basic, w::Rarity::common};
  loadout[2] = {w::Petal::rock, w::Rarity::common};
  auto world = make_world(loadout);
  const auto center = world->bodies().find(player(*world).body)->position;
  for (const auto& state : world->petal_states()) {
    world->bodies().find(state.entity)->position = center;
    world->profile(state.entity)->orbit_velocity = {};
    if (state.kind == w::Petal::beetle_egg) world->profile(state.entity)->health = 0;
  }
  world->step(.05);
  for (const auto& state : world->petal_states()) {
    if (!state.entity.valid()) continue;
    const auto direction = core::normalized_or(
        world->bodies().find(state.entity)->position - center, {}, 1e-9);
    check((direction - core::Vec2{std::cos(state.phase), std::sin(state.phase)}).length() < 1e-6,
          "petal movement uses the new spacing in the same rotation update");
  }

  world = make_world(loadout);
  steps(*world, 30);
  auto states = world->petal_states();
  const auto contact = world->spawn_mob(w::Mob::rock,
      world->bodies().find(states[0].entity)->position, 1, 1e9);
  world->profile(contact)->damage = 1e6;
  world->step(.001);
  states = world->petal_states();
  check(!states[0].entity.valid() && owned_summons(*world).size() == 1,
        "contact damage breaks the shell after this tick's rotation update");
  check(near(std::abs(std::remainder(states[1].phase - states[2].phase, tau)), tau / 3),
        "a later contact does not change phases after petal movement");
  world->erase_entity(contact);
  const double before = states[1].phase;
  world->step(.05);
  states = world->petal_states();
  check(near(std::abs(std::remainder(states[1].phase - states[2].phase, tau)), tau / 2) &&
            near(std::remainder(states[1].phase - before, tau), .125),
        "the next rotation derives the missing shell's gap and advances exactly once");

  loadout[0] = {};
  world = make_world(loadout);
  for (const auto& state : world->petal_states()) world->profile(state.entity)->health = 0;
  world->step(.05);
  states = world->petal_states();
  const double cooling_phase = states.front().phase;
  world->step(.05);
  states = world->petal_states();
  check(std::ranges::none_of(states, [](const auto& state) { return state.entity.valid(); }) &&
            near(std::remainder(states.front().phase - cooling_phase, tau), .125),
        "an orbit with every petal cooling keeps advancing without a live phase anchor");

  loadout[0] = {w::Petal::ant_egg, w::Rarity::common};
  loadout[3] = {w::Petal::cog, w::Rarity::common};
  loadout[4] = {w::Petal::yin_yang, w::Rarity::common};
  world = make_world(loadout);
  states = world->petal_states();
  const double cog_phase = states[4].phase;
  for (const auto& state : states) {
    if (state.kind == w::Petal::ant_egg) world->profile(state.entity)->health = 0;
  }
  world->step(.05);
  states = world->petal_states();
  check(near(states[4].phase, cog_phase) &&
            near(std::abs(std::remainder(states[4].phase - states[5].phase, tau)), tau / 4),
        "simultaneous shell breaks change spacing while Cog holds the orbit still");
  steps(*world, 6);
  check(near(std::remainder(world->petal_states()[4].phase - cog_phase, tau), -1),
        "spacing recomputation retains Cog's one-radian step and Yin Yang's reverse direction");
}

void equipment_and_talent_changes_preserve_phase() {
  constexpr double tau = 2 * std::numbers::pi;
  w::Loadout loadout{};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  loadout[1] = {w::Petal::light, w::Rarity::unusual};
  loadout[2] = {w::Petal::rock, w::Rarity::common};
  auto world = make_world(loadout);
  steps(*world, 13);
  const auto survivor = world->petal_states()[1].entity;
  auto phase = world->profile(survivor)->orbit_phase;
  loadout[0] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.01);
  check(near(std::remainder(world->profile(survivor)->orbit_phase - phase, tau), .025),
        "removing the first slot preserves a surviving non-first petal's phase");

  phase = world->profile(survivor)->orbit_phase;
  loadout[0] = {w::Petal::pollen, w::Rarity::common};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.01);
  check(near(std::remainder(world->profile(survivor)->orbit_phase - phase, tau), .025),
        "a new earlier slot cannot displace an existing phase anchor");

  phase = world->profile(survivor)->orbit_phase;
  const auto slot_phase = [&] {
    for (const auto& slot : world->petal_states())
      if (slot.loadout_slot == 1) return slot.phase;
    throw std::runtime_error("Missing phase test slot");
  };
  world->enqueue_talents(core::AccountId(1), {52});
  world->step(.01);
  check(!world->profile(survivor) &&
            near(std::remainder(slot_phase() - phase, tau), .031),
        "buying Rotation restarts recharge while retaining the phase at the new speed");
  const auto base_copies = world->petal_states().size();
  world->enqueue_talents(core::AccountId(1), {52, 85});
  world->step(.01);
  check(world->petal_states().size() == base_copies + 1 &&
            std::ranges::all_of(world->petal_states(), [](const auto& slot) {
              return !slot.entity.valid() && slot.reload_remaining > 0 && std::isfinite(slot.phase);
            }), "Duplicator re-spaces every copy and restarts all cooldowns");
  world->enqueue_talents(core::AccountId(1), {});
  world->step(.01);
  check(world->petal_states().size() == base_copies &&
            std::ranges::all_of(world->petal_states(), [](const auto& slot) {
              return !slot.entity.valid() && slot.reload_remaining > 0 && std::isfinite(slot.phase);
            }), "refunding Rotation and Duplicator restarts all remaining cooldowns");

  for (const auto& state : world->petal_states()) {
    if (state.entity.valid()) world->profile(state.entity)->health = 0;
  }
  world->step(.01);
  const auto cooling = world->petal_states();
  const auto anchor = std::ranges::find_if(cooling,
      [](const auto& state) { return state.loadout_slot == 1; });
  phase = anchor->phase;
  loadout[0] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.01);
  const auto after = world->petal_states();
  const auto retained = std::ranges::find_if(after,
      [](const auto& state) { return state.loadout_slot == 1; });
  check(!retained->entity.valid() &&
            near(std::remainder(retained->phase - phase, tau), .025),
        "re-spacing an entirely recharging loadout preserves a surviving slot's phase");
}

void duplicator_single_petals_use_separate_orbit_positions() {
  constexpr double tau = 2 * std::numbers::pi;
  w::Loadout loadout{};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  loadout[1] = {w::Petal::rock, w::Rarity::common};
  loadout[2] = {w::Petal::stinger, w::Rarity::mythic};
  auto world = make_world(loadout);
  auto rules = world->combat_rules();
  rules.orbit_speed = .001;
  world->set_combat_rules(rules);
  world->enqueue_talents(core::AccountId(1), {85, 90, 91});
  world->step(.01);
  const auto states = world->petal_states();
  std::vector<double> basic, stinger;
  double rock = 0;
  for (const auto& slot : states) {
    if (slot.loadout_slot == 0) basic.push_back(slot.phase);
    if (slot.loadout_slot == 1) rock = slot.phase;
    if (slot.loadout_slot == 2) stinger.push_back(slot.phase);
  }
  check(basic.size() == 2 && stinger.size() == 5,
        "Duplicator adds one natural single Basic and two clustered Mythic Stingers");
  if (basic.size() != 2 || stinger.size() != 5) return;
  const auto gap = [&](double from, double to) {
    return std::fmod(to - from + tau, tau);
  };
  check(near(gap(basic[0], basic[1]), tau / 4) &&
            near(gap(basic[1], rock), tau / 4) &&
            near(gap(rock, stinger.front()), tau / 4) &&
            near(gap(stinger.front(), basic[0]), tau / 4),
        "Duplicator's single-petal copies take the same orbit interval as other slots");
  check(std::ranges::all_of(stinger, [&](double phase) {
          return near(std::remainder(phase - stinger.front(), tau), 0);
        }), "naturally multi-part Stingers retain their shared orbit position");
  steps(*world, 65);
  const auto center = world->bodies().find(player(*world).body)->position;
  for (const auto& slot : world->petal_states()) {
    if (slot.loadout_slot != 0) continue;
    auto* body = world->bodies().find(slot.entity);
    check(body != nullptr, "Duplicator's separate Basic copies complete their recharge");
    if (!body) continue;
    body->position = center;
    world->profile(slot.entity)->orbit_velocity = {};
  }
  world->step(.05);
  for (const auto& slot : world->petal_states()) {
    if (slot.loadout_slot != 0 || !world->bodies().find(slot.entity)) continue;
    const auto direction = core::normalized_or(
        world->bodies().find(slot.entity)->position - center, {}, 1e-9);
    check((direction - core::Vec2{std::cos(slot.phase), std::sin(slot.phase)}).length() < 1e-6,
          "Duplicator's separated Basic copies use ordinary orbit targets without cluster offsets");
  }

  loadout = {};
  loadout[0] = {w::Petal::mjolnir, w::Rarity::unique};
  loadout[1] = {w::Petal::rock, w::Rarity::common};
  auto hammer = make_world(loadout);
  hammer->enqueue_talents(core::AccountId(1), {85, 90, 91, 92});
  hammer->step(.01);
  std::vector<double> hammers;
  for (const auto& slot : hammer->petal_states()) {
    if (slot.loadout_slot == 0) hammers.push_back(slot.phase);
  }
  check(hammers.size() == 2 &&
            near(gap(hammers.front(), hammers.back()), tau / 3),
        "Unique Mjolnir uses its single hammer count rather than inherited Fragment copies");
}

void simultaneous_buttons_activate_petals() {
  for (const auto kind : {w::Petal::missile, w::Petal::ankh, w::Petal::bubble, w::Petal::web}) {
    auto world = make_world();
    const auto petal = spawn(*world, kind);
    action(*world, 1, sim::input_attack_bit | sim::input_defend_bit);
    steps(*world, 20);
    const char* event = kind == w::Petal::missile ? "projectile-launched"
                        : kind == w::Petal::ankh ? "petal-anchor"
                        : kind == w::Petal::web ? "web-launched" : "petal-propel";
    const bool activated = std::ranges::any_of(world->events(), [&](const auto& value) {
      return world_event_name(value) == event && value.entity == petal;
    });
    check(activated, "both buttons activate attack, defend and either-button petals: " +
          std::string(w::petal_sid(kind)));
  }
}

void summon_cleanup_follows_equipped_slots() {
  for (const auto kind : {w::Petal::beetle_egg, w::Petal::ant_egg, w::Petal::stick}) {
    w::Loadout loadout{};
    loadout[0] = loadout[1] = {kind, w::Rarity::common};
    auto world = make_world(loadout);
    const auto copies = kind == w::Petal::ant_egg ? 4u : 1u;
    if (kind == w::Petal::stick) {
      steps(*world, 100);
    } else {
      for (const auto& egg : world->petal_states()) world->profile(egg.entity)->health = 0;
      world->step(.05);
    }
    check(owned_summons(*world).size() == copies * 2,
          "two equal-rarity summoning petals maintain separate offspring");
    if (kind == w::Petal::stick) {
      for (const auto& slot : world->petal_states()) {
        if (slot.loadout_slot == 0) world->profile(slot.entity)->health = 0;
      }
      world->step(.05);
      check(owned_summons(*world).size() == copies * 2,
            "ordinary Stick breakage keeps its existing summons until source removal or expiry");
    }
    loadout[0] = {};
    world->enqueue_loadout(core::AccountId(1), loadout);
    world->step(.05);
    check(owned_summons(*world).size() == copies,
          "unequipping one source removes only that slot's summons");
    world->profile(player(*world).body)->status.burrow_until = world->elapsed() + 10;
    world->step(.05);
    check(owned_summons(*world).empty(), "suppression removes already-hatched and continuous summons");
    steps(*world, 20);
    check(owned_summons(*world).empty() && world->drops().empty(),
          "disabled summoning petals cannot leave offspring, hatch new eggs or grant drops");
    world->profile(player(*world).body)->status.burrow_until = 0;
    world->step(.05);
    check(owned_summons(*world).empty() &&
              near(world->petal_slot_status(player(*world).life)[1].recharge_progress, 0),
          "re-enabling a summoning petal begins full recharge without restoring its old summons");
  }
}

void mimic_reconfiguration_removes_its_summons() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::beetle_egg, w::Rarity::ultra};
  loadout[1] = {w::Petal::mimic, w::Rarity::ultra};
  auto world = make_world(loadout);
  steps(*world, 601);
  for (const auto& egg : world->petal_states()) {
    if (egg.entity.valid()) world->profile(egg.entity)->health = 0;
  }
  world->step(.05);
  check(owned_summons(*world).size() == 2, "an Egg and its Mimic each hatch a separate Beetle");
  loadout[0] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  check(owned_summons(*world).empty(),
        "removing the Egg also removes offspring of a Mimic whose copied identity disappears");
}

void removed_egg_copies_clear_their_hatchlings() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::ant_egg, w::Rarity::common};
  auto world = make_world(loadout);
  world->enqueue_talents(core::AccountId(1), {85});
  world->enqueue_fixture("empty");
  world->step(.05);
  for (const auto& egg : world->petal_states()) world->profile(egg.entity)->health = 0;
  world->step(.05);
  check(owned_summons(*world).size() == 5, "Duplicator supplies its own independent hatchling");
  world->enqueue_talents(core::AccountId(1), {});
  world->step(.05);
  check(owned_summons(*world).empty() && world->petal_states().size() == 4 &&
            world->petal_slot_status(player(*world).life)[0].recharge_progress < .01,
        "removing Duplicator clears every hatchling and recharges every remaining Egg copy");
}

void psionic_disabling_clears_summons_without_hatching_shells() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::beetle_egg, w::Rarity::common};
  loadout[1] = {w::Petal::ant_egg, w::Rarity::common};
  loadout[2] = {w::Petal::stick, w::Rarity::common};
  auto world = make_world(loadout);
  steps(*world, 100);
  for (const auto& egg : world->petal_states()) {
    if (egg.loadout_slot == 0 || (egg.loadout_slot == 1 &&
        std::ranges::none_of(owned_summons(*world), [&](const auto id) {
          return world->profile(id)->mob == w::Mob::ant_soldier;
        }))) {
      world->profile(egg.entity)->health = 0;
      world->step(.05);
    }
  }
  check(owned_summons(*world).size() == 3, "psionic fixture contains hatchlings and a Sandstorm");
  const auto origin = world->bodies().find(player(*world).body)->position;
  const auto gambler = world->spawn_mob(w::Mob::gambler, origin + core::Vec2{250, 0}, 20, 1000000);
  world->profile(gambler)->damage = 0;
  const auto gambler_cursor = world->event_cursor();
  steps(*world, 25);
  check(owned_summons(*world).size() == 3 &&
            std::none_of(world->events_after(gambler_cursor), world->events().end(),
                         [](const auto& event) { return event.template is<florr::world::event::PetalDisabled>(); }),
        "Gambler proximity cannot reset the loadout or remove summons");
  world->erase_entity(gambler);
  // Keep the Overmind's contact circle away from the unhatched eggs.
  const auto overmind = world->spawn_mob(w::Mob::termite_overmind, origin + core::Vec2{1200, 0},
                                         20, 1000000);
  world->profile(overmind)->rarity = w::Rarity::super;
  world->profile(overmind)->damage = 0;
  const auto cursor = world->event_cursor();
  bool disabled = false;
  for (unsigned tick = 0; tick < 60 && !disabled; ++tick) {
    world->step(.05);
    disabled = std::any_of(world->events_after(cursor), world->events().end(),
        [](const auto& event) { return event.template is<florr::world::event::PetalDisabled>(); });
  }
  const auto life = player(*world).life;
  const auto status = world->petal_slot_status(life);
  check(disabled && std::ranges::count(status, true, &w::PetalSlotStatus::disabled) == 1 &&
            owned_summons(*world).size() == 2,
        "Super Overmind disables one slot and removes only that slot's summon");
  for (const auto& slot : world->petal_states()) {
    if (status[slot.loadout_slot].disabled) {
      check(!slot.entity.valid(), "All copies in the selected slot must be disabled");
    }
  }
  check(std::none_of(world->events_after(cursor), world->events().end(),
            [](const auto& event) { return event.template is<florr::world::event::PetalSummon>(); }),
        "psionic deletion of unhatched shells cannot trigger their hatch effects");
  steps(*world, 40);
  check(std::ranges::none_of(world->petal_slot_status(life), &w::PetalSlotStatus::disabled),
        "A temporary psionic disable expires");
}

void summoned_mob_deaths_do_not_roll_loot() {
  auto world = make_world();
  world->set_base_drop_multiplier_handler([] { return 32u; });
  for (const auto kind : {w::Mob::beetle, w::Mob::ant_soldier, w::Mob::sandstorm}) {
    const auto id = world->spawn_mob_from_catalog(kind, w::Rarity::common, {4500, 4500});
    auto* value = world->profile(id);
    value->owner = core::AccountId(1);
    value->owner_life = player(*world).life;
    value->health = 0;
    world->step(.05);
    check(!world->profile(id) && world->drops().empty(),
          "health-depleted owned Beetles, Soldier Ants and Sandstorms die without drops");
    check(std::ranges::any_of(world->events(), [&](const auto& event) {
            return event.entity == id && event.template is<florr::world::event::Death>();
          }), "summon death still records the native death event");
  }
  const auto wild = world->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::common, {4500, 4500});
  world->profile(wild)->armor = 0;
  const auto shot = world->spawn_entity(w::EntityKind::projectile, "Reward fixture",
      {4500, 4500}, 1, 1, player(*world).account, player(*world).life);
  world->profile(shot)->damage = world->profile(wild)->health;
  world->profile(shot)->lifetime = world->elapsed() + 1;
  world->step(.05);
  check(!world->profile(wild) && !world->drops().empty() &&
            std::ranges::all_of(world->drops(), [&](const auto& drop) {
              return drop.owner == player(*world).account;
            }), "a player defeating a wild mob retains its normal private loot rolls");
}

void leaf_rate_and_owner() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::ultra}) {
    auto world = make_world();
    world->enqueue_loadout(core::AccountId(2), {});
    world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world->step(.05);
    const auto body = player(*world).body;
    const auto ally = world->players().find_account(core::AccountId(2))->body;
    world->bodies().find(ally)->position = world->bodies().find(body)->position + core::Vec2{150, 0};
    world->profile(body)->health = 10;
    world->profile(ally)->health = 10;
    const auto leaf = spawn(*world, w::Petal::leaf, rarity);
    steps(*world, 10);
    check(near(world->profile(body)->health, 10 + .5 *
               attribute(w::Petal::leaf, rarity, "heal_per_second")),
          "Leaf heals its owner at the exported rarity-specific rate over real elapsed time");
    check(near(world->profile(ally)->health, 10), "Leaf does not heal another nearby flower");
    world->profile(body)->health = 10;
    world->profile(leaf)->health = 0;
    steps(*world, 10);
    check(!world->profile(leaf) && near(world->profile(body)->health, 10 + .5 *
               attribute(w::Petal::leaf, rarity, "heal_per_second")),
          "Leaf keeps healing once at its exported rate throughout recharge");
  }
}

void amulet_heals_at_full_health() {
  for (const auto kind : {w::Petal::leaf, w::Petal::yucca, w::Petal::monstera,
                         w::Petal::rose, w::Petal::dahlia, w::Petal::starfish}) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::common};
    loadout[1] = {w::Petal::amulet, w::Rarity::common};
    auto world = make_world(loadout);
    const auto flower = player(*world).body;
    if (kind == w::Petal::yucca) action(*world, 1, sim::input_defend_bit);
    steps(*world, 80);
    const auto* owner = world->profile(flower);
    check(near(owner->health, owner->max_health) &&
              (kind == w::Petal::starfish ? near(owner->status.shield, 0)
                                        : owner->status.shield > 0),
          kind == w::Petal::starfish
              ? "Starfish's health threshold still prevents full-health Amulet shielding"
              : "full-health healing grants Amulet shields for " + std::string(w::petal_sid(kind)));
  }

  w::Loadout loadout{};
  loadout[0] = {w::Petal::leaf, w::Rarity::common};
  loadout[1] = {w::Petal::amulet, w::Rarity::common};
  auto world = make_world(loadout);
  const auto flower = player(*world).body;
  core::EntityId amulet;
  for (const auto& slot : world->petal_states()) {
    if (slot.loadout_slot == 1) amulet = slot.entity;
  }
  world->profile(amulet)->health = 0;
  world->profile(flower)->status.shield = 0;
  world->profile(flower)->status.shield_max = 0;
  steps(*world, 10);
  check(near(world->profile(flower)->status.shield, 0) &&
            near(world->player_stats(player(*world).life).shield_conversion, 0),
        "a broken Amulet cannot convert full-health healing during recharge");
  steps(*world, 40);
  check(world->profile(flower)->status.shield > 0,
        "Amulet resumes overheal conversion after its own recharge");

  for (const auto kind : {w::Petal::rose, w::Petal::dahlia, w::Petal::monstera}) {
    loadout = {};
    loadout[0] = {kind, w::Rarity::common};
    auto allies = make_world(loadout);
    w::Loadout ally_loadout{};
    ally_loadout[0] = {w::Petal::amulet, w::Rarity::common};
    allies->enqueue_loadout(core::AccountId(2), ally_loadout);
    allies->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    allies->step(.05);
    const auto ally = allies->players().find_account(core::AccountId(2))->body;
    allies->bodies().find(ally)->position =
        allies->bodies().find(player(*allies).body)->position + core::Vec2{100, 0};
    steps(*allies, 100);
    check(allies->profile(ally)->status.shield > 0 &&
              near(allies->profile(player(*allies).body)->status.shield, 0),
          "ally healing uses the recipient's Amulet for " + std::string(w::petal_sid(kind)));
  }
}

void continuous_healing_requires_first_recharge() {
  for (const auto kind : {w::Petal::leaf, w::Petal::yucca, w::Petal::starfish}) {
    w::Loadout loadout{};
    loadout[0] = {kind, w::Rarity::common};
    auto world = make_world(loadout, false);
    action(*world, 1, sim::input_defend_bit);
    const double rate = attribute(kind, w::Rarity::common, "heal_per_second");
    const auto finish_recharge = [&](w::WorldInstance& current, const std::string& reason) {
      const auto flower = player(current).body;
      current.profile(flower)->health = 10;
      check(!current.petal_states()[0].entity.valid(), reason + " starts without a live petal");
      const auto ticks = static_cast<unsigned>(
          std::ceil(current.petal_states()[0].reload_remaining / .05)) + 1;
      for (unsigned tick = 0; tick < ticks && !current.petal_states()[0].entity.valid(); ++tick) {
        current.enqueue_join(core::AccountId(1), core::ConnectionId(1));
        current.step(.05);
      }
      check(near(current.profile(flower)->health, 10),
            reason + " cannot heal before the first recharge finishes");
      check(current.petal_states()[0].entity.valid(), reason + " completes its full recharge");
      current.step(.05);
      check(near(current.profile(flower)->health, 10 + .05 * rate *
                 current.player_stats(player(current).life).heal_multiplier),
            reason + " enables continuous healing after recharge");
    };
    finish_recharge(*world, "entry");

    const auto flower = player(*world).body;
    world->profile(flower)->health = 10;
    world->profile(world->petal_states()[0].entity)->health = 0;
    world->step(.05);
    check(!world->petal_states()[0].entity.valid() &&
              near(world->profile(flower)->health, 10 + .05 * rate),
          "ordinary breakage preserves continuous healing during recharge");
    world->profile(flower)->health = 10;
    world->enqueue_talents(core::AccountId(1), {32});
    world->step(.05);
    check(near(world->profile(flower)->health, 10),
          "changing talents immediately stops healing even during an ordinary recharge");
    finish_recharge(*world, "talent change");

    world->profile(flower)->health = 10;
    loadout[0] = {};
    world->enqueue_loadout(core::AccountId(1), loadout);
    world->step(.05);
    loadout[0] = {kind, w::Rarity::common};
    world->enqueue_loadout(core::AccountId(1), loadout);
    world->step(.05);
    check(near(world->profile(flower)->health, 10),
          "unequipping and re-equipping cannot retain active healing");
    finish_recharge(*world, "re-equipping");

    world->profile(flower)->health = 10;
    world->profile(flower)->status.burrow_until = world->elapsed() + 10;
    world->step(.05);
    world->profile(flower)->status.burrow_until = 0;
    world->step(.05);
    check(near(world->profile(flower)->health, 10 + .1 * rate) &&
              !world->petal_states()[0].entity.valid(),
          "Shovel preserves ready healing underground and during the emergence recharge");

    const auto incoming = world->transfer_snapshot(core::AccountId(1));
    check(incoming.has_value(), "healing fixture can transfer between maps");
    if (!incoming) continue;
    w::WorldInstance destination(core::WorldInstanceId(92), fixture_map(), 7, catalog());
    check(destination.accept_transfer(*incoming, world->bodies().find(flower)->position),
          "healing fixture transfer is accepted");
    action(destination, 2, sim::input_defend_bit);
    finish_recharge(destination, "map transfer");
  }
}

void basil_passive_healing_recipients() {
  for (const auto kind : {w::Petal::leaf, w::Petal::starfish, w::Petal::monstera}) {
    std::vector<double> owner_heals, ally_heals;
    for (const bool basil : {false, true}) {
      w::Loadout loadout{};
      loadout[0] = {kind, w::Rarity::unusual};
      if (basil) {
        loadout[1] = {w::Petal::basil, w::Rarity::mythic};
        loadout[2] = {w::Petal::basil, w::Rarity::mythic};
      }
      auto world = make_world(loadout);
      world->enqueue_talents(core::AccountId(1), {22});  // Medic I: +15%.
      world->enqueue_loadout(core::AccountId(2), {});
      world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
      world->enqueue_fixture("empty");
      world->step(.05);
      const auto flower = player(*world).body;
      const auto ally = world->players().find_account(core::AccountId(2))->body;
      world->bodies().find(ally)->position =
          world->bodies().find(flower)->position + core::Vec2{150, 0};
      world->profile(flower)->health = 10;
      world->profile(ally)->health = 10;
      steps(*world, 20);
      owner_heals.push_back(world->profile(flower)->health - 10);
      ally_heals.push_back(world->profile(ally)->health - 10);
    }
    check(owner_heals[0] > 0 && near(owner_heals[1], owner_heals[0] * 2.05 / 1.15),
          "passive self-healing adds two Mythic Basil bonuses to Medic I");
    check(near(ally_heals[1], ally_heals[0]) &&
              (kind == w::Petal::monstera ? ally_heals[0] > 0 : near(ally_heals[0], 0)),
          kind == w::Petal::monstera
              ? "Monstera heals allies with Medic but without the owner's Basil bonuses"
              : "Leaf and Starfish never pass passive healing or Basil bonuses to allies");
  }
}

void monstera_ground_healing() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::monstera, w::Rarity::common};
  auto world = make_world(loadout);
  world->enqueue_loadout(core::AccountId(2), {});
  world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  steps(*world, 10);
  const auto owner = player(*world).body;
  const auto ally = world->players().find_account(core::AccountId(2))->body;
  const auto petal = world->petal_states().front().entity;
  auto* owner_profile = world->profile(owner);
  auto* ally_profile = world->profile(ally);
  const double rate = attribute(w::Petal::monstera, w::Rarity::common, "heal_per_second");
  const auto start = world->bodies().find(owner)->position;
  world->bodies().find(ally)->position = start + core::Vec2{100, 0};
  owner_profile->health = 10;
  ally_profile->health = 10;
  action(*world, 1, sim::input_attack_bit);
  world->step(.05);
  const auto launched_pos = world->bodies().find(petal)->position;
  check(world->profile(petal) && !world->profile(petal)->orbit &&
            world->profile(petal)->knockback.length() > 1000,
        "throwing Monstera launches it radially outward like Web");
  action(*world, 2, 0);
  steps(*world, 25);
  const auto ground = world->bodies().find(petal)->position;
  check((ground - launched_pos).length() > 150,
        "thrown Monstera glides outward before settling on the ground");
  owner_profile->health = 10;
  ally_profile->health = 10;
  world->bodies().find(owner)->position = ground + core::Vec2{-80, 0};
  world->bodies().find(ally)->position = ground + core::Vec2{100, 0};
  world->step(.05);
  const double owner_heal = owner_profile->health - 10;
  const double near_ally_heal = ally_profile->health - 10;
  check(owner_heal > 0 && near_ally_heal > 0,
        "Monstera can be placed and continues healing its owner and nearby allies");
  const double near_distance =
      (world->bodies().find(ally)->position - ground).length();
  const double expected_near_heal = .05 * rate * (1 - near_distance / 260.0);
  check(std::abs(near_ally_heal - expected_near_heal) < 1e-6,
        "Monstera's healing fades linearly with distance from the placed petal");
  check(std::ranges::count_if(world->events(), [](const auto& event) {
          return world_event_name(event) == "ground-petal";
        }) == 1,
        "placing Monstera records one ground deployment");
  check(!world->petal_states().front().entity.valid() &&
            world->petal_states().front().reload_remaining > 0,
        "placing Monstera frees its slot immediately to reload another copy");

  owner_profile->health = owner_profile->max_health;
  ally_profile->health = 10;
  world->bodies().find(ally)->position = ground + core::Vec2{230, 0};
  world->step(.05);
  const double far_ally_heal = ally_profile->health - 10;
  check(far_ally_heal > 0 && far_ally_heal < near_ally_heal,
        "a farther ally receives a weaker Monstera heal");

  const auto* initial_ground_body = world->bodies().find(petal);
  if (!initial_ground_body) {
    check(false, "placed Monstera body remains available for movement checks");
  } else {
    const auto fixed = initial_ground_body->position;
    world->bodies().find(owner)->position = fixed + core::Vec2{500, 0};
    steps(*world, 10);
    const auto* moved_ground_body = world->bodies().find(petal);
    const double displacement = moved_ground_body ? (moved_ground_body->position - fixed).length() : -1;
    check(moved_ground_body && displacement < 1.0,
          "a placed Monstera remains at its ground position when its owner moves");

    // Let the single Monstera slot finish reloading (2.5s) and activation (0.5s), then place a second copy.
    steps(*world, 60);
    const auto second = world->petal_states().front().entity;
    check(second.valid() && second != petal,
          "a single Monstera slot recharges a fresh petal while the first copy stays on the ground");
    action(*world, 3, sim::input_attack_bit);
    world->step(.05);
    action(*world, 4, 0);
    check(world->bodies().find(petal) && world->bodies().find(second),
          "a single Monstera slot can maintain multiple placed ground Monsteras simultaneously");

    // Ground Monsteras survive unequipping their loadout slot and can still be destroyed or expire.
    world->enqueue_loadout(core::AccountId(1), {});
    world->step(.05);
    check(world->bodies().find(petal) && world->bodies().find(second),
          "placed ground Monsteras survive unequipping the slot");
    if (auto* planted_profile = world->profile(petal)) planted_profile->health = 0;
    world->step(.05);
    check(!world->bodies().find(petal) && world->bodies().find(second),
          "destroying one ground Monstera removes only that entity");
  }

  w::Loadout second_monstera{};
  second_monstera[0] = {w::Petal::monstera, w::Rarity::common};
  auto overlap = make_world(loadout);
  overlap->enqueue_loadout(core::AccountId(2), second_monstera);
  overlap->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  overlap->enqueue_loadout(core::AccountId(3), {});
  overlap->enqueue_join(core::AccountId(3), core::ConnectionId(3));
  // Let the second Monstera finish its startup reload (2.5s) and activation windup (0.5s).
  steps(*overlap, 62);
  const auto owner_one = overlap->players().find_account(core::AccountId(1))->body;
  const auto owner_two = overlap->players().find_account(core::AccountId(2))->body;
  const auto recipient = overlap->players().find_account(core::AccountId(3))->body;
  overlap->bodies().find(owner_one)->position = {2800, 3000};
  overlap->bodies().find(owner_two)->position = {3200, 3000};
  overlap->bodies().find(recipient)->position = {3000, 3000};
  overlap->step(.05);
  const auto life_one = overlap->players().find_account(core::AccountId(1))->life;
  const auto life_two = overlap->players().find_account(core::AccountId(2))->life;
  core::EntityId first_petal, second_petal;
  for (const auto& state : overlap->petal_states()) {
    if (state.kind != w::Petal::monstera) continue;
    if (state.owner_life == life_one) first_petal = state.entity;
    if (state.owner_life == life_two) second_petal = state.entity;
  }
  overlap->profile(recipient)->health = 10;
  overlap->enqueue_input(core::ConnectionId(1), life_one,
                         {1, sim::input_baseline_bit | sim::input_attack_bit, 0, 0, 255, 1});
  overlap->enqueue_input(core::ConnectionId(2), life_two,
                         {1, sim::input_baseline_bit | sim::input_defend_bit, 0, 0, 255, 1});
  overlap->step(.05);
  const auto* recipient_body = overlap->bodies().find(recipient);
  const auto* first_body = overlap->bodies().find(first_petal);
  const auto* second_body = overlap->bodies().find(second_petal);
  check(recipient_body && first_body && second_body,
        "both placed Monsteras and their injured recipient remain active");
  if (recipient_body && first_body && second_body) {
    const auto first_distance = (recipient_body->position - first_body->position).length();
    const auto second_distance = (recipient_body->position - second_body->position).length();
    const double first_heal = .05 *
        attribute(w::Petal::monstera, w::Rarity::common, "heal_per_second") *
        (1 - first_distance / 260.0);
    const double second_heal = .05 *
        attribute(w::Petal::monstera, w::Rarity::common, "heal_per_second") *
        (1 - second_distance / 260.0);
    check(std::abs(overlap->profile(recipient)->health - 10 -
                   std::max(first_heal, second_heal)) < 1e-5,
          "overlapping Monsteras apply only the strongest distance-scaled heal");
  }
}

void ankh_teleport_mechanics() {
  // 1) Combat destruction of a placed Ankh teleports the owner back and starts reload.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::ankh, w::Rarity::eternal};
    auto world = make_world(loadout);
    steps(*world, 12);
    const auto owner = player(*world).body;
    const auto ankh = world->petal_states().front().entity;
    action(*world, 1, sim::input_attack_bit);
    world->step(.05);
    action(*world, 2, 0);
    const auto* placed = world->bodies().find(ankh);
    check(placed != nullptr, "Ankh keeps its native entity when placed on the ground");
    const auto anchor = placed ? placed->position : core::Vec2{};
    const auto slots = world->petal_slot_status(player(*world).life);
    check(slots[0].petals[0] == ankh,
          "placed Ankh keeps its loadout slot occupied without starting reload");
    steps(*world, 40);
    check(world->bodies().find(ankh) != nullptr && !world->petal_states().front().entity.valid(),
          "placed Ankh remains indefinitely on the ground without spawning duplicates");

    world->bodies().find(owner)->position = anchor + core::Vec2{500, 0};
    const auto rev_before = world->profile(owner)->teleport_revision;
    const auto mob = world->spawn_mob(w::Mob::rock, anchor, 30, 1e9);
    world->profile(mob)->damage = 1e9;
    world->step(.05);
    check(!world->bodies().find(ankh), "hostile mob contact can destroy a placed Ankh");
    check((world->bodies().find(owner)->position - anchor).length() < 1e-3 &&
              world->profile(owner)->teleport_revision > rev_before,
          "destroying a placed Ankh teleports the owner back and bumps teleport_revision");
    check(world->petal_states().front().reload_remaining > 0,
          "destroying a placed Ankh starts the slot reload");
  }

  // 2) Unequipping a placed Ankh teleports the owner back, releases Sponge debt, and resets
  //    orbiting petals only when teleporting far away.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::ankh, w::Rarity::eternal};
    loadout[1] = {w::Petal::basic, w::Rarity::common};
    loadout[2] = {w::Petal::sponge, w::Rarity::common};
    auto world = make_world(loadout);
    steps(*world, 12);
    const auto owner = player(*world).body;
    core::EntityId ankh, basic, sponge;
    for (const auto& state : world->petal_states()) {
      if (state.kind == w::Petal::ankh) ankh = state.entity;
      if (state.kind == w::Petal::basic) basic = state.entity;
      if (state.kind == w::Petal::sponge) sponge = state.entity;
    }
    action(*world, 1, sim::input_defend_bit);
    world->step(.05);
    action(*world, 2, 0);
    const auto anchor = world->bodies().find(ankh)->position;

    // Move far away (> 1200 units) and give Sponge pending damage debt.
    world->bodies().find(owner)->position = anchor + core::Vec2{1600, 0};
    auto* owner_profile = world->profile(owner);
    owner_profile->health = owner_profile->max_health;
    const double hp_before = owner_profile->health;
    world->profile(sponge)->sponge_damage.push_back({100.0, 10.0, false});
    const auto rev_before = owner_profile->teleport_revision;

    // Swap out the Ankh slot -> triggers teleport + Sponge release + far petal reset.
    w::Loadout swapped = loadout;
    swapped[0] = {w::Petal::none, w::Rarity::common};
    world->enqueue_loadout(core::AccountId(1), swapped);
    world->step(.05);
    check(!world->bodies().find(ankh), "unequipping Ankh removes its ground anchor");
    check((world->bodies().find(owner)->position - anchor).length() < 1e-3 &&
              owner_profile->teleport_revision > rev_before,
          "unequipping a placed Ankh teleports the flower to the anchor");
    check(owner_profile->health < hp_before - 50.0,
          "Ankh teleport immediately releases Sponge absorbed damage");
    check(!world->bodies().find(basic),
          "a long-distance Ankh teleport resets orbiting main-loadout petals into reload");
  }

  // 3) A short-distance Ankh teleport preserves orbiting main-loadout petals.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::ankh, w::Rarity::eternal};
    loadout[1] = {w::Petal::basic, w::Rarity::common};
    auto world = make_world(loadout);
    steps(*world, 12);
    const auto owner = player(*world).body;
    core::EntityId ankh, basic;
    for (const auto& state : world->petal_states()) {
      if (state.kind == w::Petal::ankh) ankh = state.entity;
      if (state.kind == w::Petal::basic) basic = state.entity;
    }
    action(*world, 1, sim::input_attack_bit);
    world->step(.05);
    action(*world, 2, 0);
    const auto anchor = world->bodies().find(ankh)->position;
    world->bodies().find(owner)->position = anchor + core::Vec2{400, 0};
    w::Loadout swapped = loadout;
    swapped[0] = {w::Petal::none, w::Rarity::common};
    world->enqueue_loadout(core::AccountId(1), swapped);
    world->step(.05);
    check((world->bodies().find(owner)->position - anchor).length() < 1e-3 &&
              world->bodies().find(basic) != nullptr,
          "a short-distance Ankh teleport brings the flower back without resetting orbiting petals");
  }
}

void disc_collision_damage_resistance() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::ultra}) {
    for (const auto kind : {w::EntityKind::mob, w::EntityKind::petal,
                            w::EntityKind::projectile}) {
      w::Loadout loadout{};
      loadout[0] = {w::Petal::disc, rarity};
      loadout[1] = {w::Petal::disc, w::Rarity::common};
      auto world = make_world(loadout);
      const auto flower = player(*world).body;
      const auto position = world->bodies().find(flower)->position;
      world->profile(flower)->status.invulnerable_until = 0;
      const auto attacker = kind == w::EntityKind::mob
          ? world->spawn_mob(w::Mob::rock, position + core::Vec2{30, 0}, 20, 100000)
          : world->spawn_entity(kind, "Hostile attack", position, 10, 100);
      auto* source = world->profile(attacker);
      source->damage = 100;
      source->hostile = true;
      if (kind != w::EntityKind::mob) {
        source->petal = kind == w::EntityKind::petal ? w::Petal::pollen : w::Petal::missile;
        source->lifetime = world->elapsed() + 10;
      }
      const double before = world->profile(flower)->health;
      world->step(.05);
      const double expected = kind == w::EntityKind::mob
          ? 100 * (1 - attribute(w::Petal::disc, rarity, "collision_damage_resistance"))
          : 100;
      check(near(before - world->profile(flower)->health, expected),
            kind == w::EntityKind::mob
                ? "Disc reduces mob body collisions once at the highest equipped rarity"
                : "Disc does not reduce enemy petal or projectile damage");
    }
  }
}

void yucca_stance_and_cooldown() {
  auto world = make_world();
  const auto body = player(*world).body;
  const auto yucca = spawn(*world, w::Petal::yucca);
  world->profile(body)->health = 10;
  world->profile(yucca)->health = 0;
  action(*world, 1, sim::input_defend_bit);
  steps(*world, 10);
  check(!world->bodies().find(yucca), "destroyed Yucca is actually recharging");
  check(near(world->profile(body)->health, 10 + .5 *
             attribute(w::Petal::yucca, w::Rarity::common, "heal_per_second")),
        "Yucca keeps healing while defending during its cooldown");
  const double healed = world->profile(body)->health;
  action(*world, 2, 0);
  steps(*world, 10);
  check(near(world->profile(body)->health, healed), "Yucca stops healing outside defense");
  action(*world, 3, sim::input_attack_bit | sim::input_defend_bit);
  steps(*world, 40);
  check(near(world->profile(body)->health, healed),
        "Yucca cannot heal with both buttons held, even after recharging");
  action(*world, 4, sim::input_defend_bit);
  world->step(.05);
  check(world->profile(body)->health > healed, "Releasing attack restores defensive healing");
}

void blood_stinger_spawn_cost() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::blood_stinger, w::Rarity::mythic};
  auto world = make_world(loadout, false);
  const auto body = player(*world).body;
  const auto initial = world->profile(body)->health;
  check(near(initial, world->profile(body)->max_health), "Entry must not charge for temporary shells");
  steps(*world, 149);
  check(world->petal_states().size() == 3 && near(world->profile(body)->health, initial - 3 * 405),
        "Each Mythic Blood Stinger pays its own inherited spawn cost");
  const auto copy = world->petal_states().front().entity;
  world->profile(copy)->health = 0;
  world->step(.05);
  steps(*world, 150);
  check(near(world->profile(body)->health, initial - 4 * 405),
        "Only the recharged Blood Stinger pays again");

  world->enqueue_talents(core::AccountId(1), {68});
  world->step(.05);
  world->profile(body)->health = 3;
  spawn(*world, w::Petal::blood_stinger);
  world->step(.05);
  check(near(world->profile(body)->health, 1) &&
            world->profile(body)->status.second_chance_until == 0,
        "Blood Stinger cannot kill its owner or trigger Second Chance");
  world->profile(body)->status.poison_dps = 100;
  world->profile(body)->status.poison_until = world->elapsed() + .05;
  world->step(.05);
  check(world->profile(body)->status.second_chance_until > world->elapsed(),
        "The next lethal hit can still trigger Second Chance");
  world->profile(body)->health = 10;
  spawn(*world, w::Petal::blood_stinger);
  world->step(.05);
  check(near(world->profile(body)->health, 10), "Immunity blocks Blood Stinger's spawn damage");
}

void starfish_faces_outward() {
  for (const bool with_moon : {false, true}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::starfish, w::Rarity::unusual};
    if (with_moon) loadout[1] = {w::Petal::moon, w::Rarity::legendary};
    auto world = make_world(loadout);
    steps(*world, 5);
    core::EntityId starfish, center = player(*world).body;
    for (const auto& slot : world->petal_states()) {
      if (slot.kind == w::Petal::starfish) starfish = slot.entity;
      if (slot.kind == w::Petal::moon) center = slot.entity;
    }
    check(starfish.valid() && center.valid() && (!with_moon || center != player(*world).body),
          "Starfish and its orbit center materialize");
    if (!starfish.valid() || !center.valid()) continue;
    if (with_moon) world->bodies().find(center)->position = {3400, 3000};
    for (unsigned i = 0; i < 60; ++i) {
      if (i == 15) action(*world, 1, sim::input_attack_bit);
      if (i == 35) action(*world, 2, sim::input_defend_bit);
      world->step(.05);
      const auto* body = world->bodies().find(starfish);
      const auto radial = body->position - world->bodies().find(center)->position;
      check(near(body->facing.length(), 1) &&
                near((body->facing * radial.length() - radial).length(), 0),
            "Starfish points away from its current orbit center as the radius changes");
    }
  }
}

void starfish_threshold_and_recharge() {
  auto world = make_world();
  const auto flower = player(*world).body;
  const auto starfish = spawn(*world, w::Petal::starfish, w::Rarity::unusual);
  auto* owner = world->profile(flower);
  owner->health = owner->max_health * 0.75;
  const double threshold = owner->health;
  steps(*world, 5);
  check(near(owner->health, threshold), "Starfish does not heal at or above 75% HP");
  owner->health = 10;
  steps(*world, 10);
  const double rate = attribute(w::Petal::starfish, w::Rarity::unusual, "heal_per_second");
  check(near(owner->health, 10 + .5 * rate),
        "a living Starfish heals once at the exported per-second rate below 75%");
  owner->health = 10;
  world->profile(starfish)->health = 0;
  steps(*world, 10);
  check(!world->bodies().find(starfish), "the destroyed Starfish is recharging");
  check(near(owner->health, 10 + .5 * rate),
        "Starfish continues healing below 75% throughout recharge");
  owner->health = owner->max_health * .8;
  const double above = owner->health;
  steps(*world, 2);
  check(near(owner->health, above), "recharging Starfish also respects the 75% threshold");
}

void fang_waits_for_a_hit() {
  auto world = make_world();
  const auto fang = spawn(*world, w::Petal::fang, w::Rarity::ultra);
  world->profile(player(*world).body)->health = 10;
  steps(*world, 70);
  check(world->bodies().find(fang) && near(world->profile(player(*world).body)->health, 10),
        "Fang keeps orbiting an injured flower without granting free Rose-style healing");
}

void unstackable_selection_and_recharge() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::magnet, w::Rarity::common};
  loadout[1] = {w::Petal::magnet, w::Rarity::rare};
  loadout[2] = {w::Petal::magnet, w::Rarity::rare};
  loadout[3] = {w::Petal::air, w::Rarity::common};
  loadout[4] = {w::Petal::air, w::Rarity::rare};
  auto world = make_world(loadout);
  const auto life = player(*world).life;
  const auto states = world->petal_states();
  auto status = world->petal_slot_status(life);
  check(near(status[0].recharge_progress, 0) && near(status[1].recharge_progress, 1) &&
            near(status[2].recharge_progress, 0) && near(status[3].recharge_progress, 0) &&
            near(status[4].recharge_progress, 1) &&
            std::none_of(status.begin(), status.end(), [](const auto& slot) { return slot.disabled; }),
        "only the first highest-rarity copy is ready; redundant copies are dark without crosses");
  check(!world->view(states[0].entity) && world->view(states[1].entity) &&
            !world->view(states[2].entity),
        "disabled copies have no native world sprite or contact body");
  check(near(world->player_stats(life).size_delta,
             attribute(w::Petal::air, w::Rarity::rare, "flower_radius")) &&
            near(world->player_stats(life).pickup_bonus,
                 attribute(w::Petal::magnet, w::Rarity::rare, "pick_up_range")),
        "Unstackable passive and live-body bonuses apply once at the winning rarity");

  world->profile(states[1].entity)->health = 0;
  world->step(.05);
  status = world->petal_slot_status(life);
  check(near(status[0].recharge_progress, 0) && near(status[2].recharge_progress, 0) &&
            status[1].recharge_progress < 1 &&
            near(world->player_stats(life).pickup_bonus, 0),
        "a recharging winner does not enable another equipped Unstackable copy");
  steps(*world, 40);
  loadout[1] = {};
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->step(.05);
  status = world->petal_slot_status(life);
  check(!status[2].disabled && near(status[2].recharge_progress, 0) &&
            !world->petal_states()[1].entity.valid(),
        "the next equal-rarity copy starts a full recharge when the winner is unequipped");
  steps(*world, 20);
  check(world->petal_slot_status(life)[2].recharge_progress < 1 &&
            near(world->player_stats(life).pickup_bonus, 0),
        "time spent disabled does not precharge the newly enabled copy");
  steps(*world, 12);
  check(near(world->petal_slot_status(life)[2].recharge_progress, 1) &&
            near(world->player_stats(life).pickup_bonus,
                 attribute(w::Petal::magnet, w::Rarity::rare, "pick_up_range")),
        "the newly enabled copy supplies its effect after completing its own recharge");
}

void disabling_resets_petals_without_break_effects() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  loadout[1] = {w::Petal::air, w::Rarity::common};
  loadout[2] = {w::Petal::root, w::Rarity::common};
  loadout[3] = {w::Petal::beetle_egg, w::Rarity::common};
  loadout[4] = {w::Petal::magnet, w::Rarity::rare};
  auto world = make_world(loadout);
  const auto life = player(*world).life;
  const auto flower = player(*world).body;
  steps(*world, 19);
  world->profile(flower)->status.burrow_until = world->elapsed() + 10;
  steps(*world, 60);
  const auto status = world->petal_slot_status(life);
  for (std::size_t index = 0; index < 5; ++index) {
    check(!status[index].disabled &&
              near(status[index].recharge_progress, index == 1 ? 1 : 0),
          "burrowing darkens ordinary petals while leaving decorative Air ready");
  }
  check(near(world->player_stats(life).size_delta,
             attribute(w::Petal::air, w::Rarity::common, "flower_radius")) &&
            near(world->player_stats(life).pickup_bonus, 0) &&
            near(world->player_stats(life).armor, 0),
        "burrowing retains Air's size while suppressing ordinary petal bonuses");
  check(std::none_of(world->events().begin(), world->events().end(),
                     [](const auto& event) { return event.template is<florr::world::event::PetalSummon>(); }),
        "disabling an Egg does not count as breaking or hatching it");
  world->profile(flower)->status.burrow_until = 0;
  world->step(.05);
  const auto restarting = world->petal_slot_status(life);
  check(!restarting[0].disabled && near(restarting[0].recharge_progress, 0) &&
            near(restarting[2].recharge_progress, 0),
        "emerging starts full petal recharge rather than restoring pre-burrow bodies");
  steps(*world, 20);
  check(world->petal_slot_status(life)[0].recharge_progress < 1 &&
            near(world->player_stats(life).armor, 0),
        "disabled time cannot finish a petal reload or accumulate Root armor");
}

void nonextending_attack_petals() {
  auto world = make_world();
  world->enqueue_talents(core::AccountId(1), {65});
  world->step(.05);
  const auto poo = spawn(*world, w::Petal::poo);
  const auto plank = spawn(*world, w::Petal::plank);
  const auto missile = spawn(*world, w::Petal::missile);
  const auto root = spawn(*world, w::Petal::root);
  const auto bubble = spawn(*world, w::Petal::bubble);
  const auto sawblade = spawn(*world, w::Petal::sawblade);
  const auto clover = spawn(*world, w::Petal::clover);
  action(*world, 1, sim::input_attack_bit);
  world->step(.05);
  check(near(world->profile(poo)->orbit_radius, world->combat_rules().neutral_radius) &&
            near(world->profile(plank)->orbit_radius, world->combat_rules().neutral_radius) &&
            near(world->profile(missile)->orbit_radius, world->combat_rules().neutral_radius) &&
            near(world->profile(root)->orbit_radius, world->combat_rules().neutral_radius) &&
            near(world->profile(bubble)->orbit_radius, world->combat_rules().neutral_radius),
        "Poo, Plank, Root, Bubble and unlaunched Missile remain at neutral radius while attacking");
  check(world->talent_stats(core::AccountId(1)).reach > 0 &&
            near(world->profile(sawblade)->orbit_radius, world->combat_rules().attack_radius) &&
            near(world->profile(clover)->orbit_radius,
                 world->combat_rules().attack_radius +
                     world->talent_stats(core::AccountId(1)).reach),
        "Sawblade ignores Reach while ordinary Clover still extends with it");
  action(*world, 2, sim::input_defend_bit);
  world->step(.05);
  check(near(world->profile(poo)->orbit_radius, world->combat_rules().defend_radius) &&
            near(world->profile(plank)->orbit_radius, world->combat_rules().defend_radius) &&
            near(world->profile(missile)->orbit_radius, world->combat_rules().defend_radius) &&
            near(world->profile(root)->orbit_radius, world->combat_rules().defend_radius) &&
            near(world->profile(bubble)->orbit_radius, world->combat_rules().defend_radius),
        "petals that cannot extend still retract in the defensive stance");
}

void special_orbits() {
  auto world = make_world();
  const auto magnet = spawn(*world, w::Petal::magnet);
  const auto basic = spawn(*world, w::Petal::basic);
  const auto rock = spawn(*world, w::Petal::rock);
  const auto wing = spawn(*world, w::Petal::wing);
  action(*world, 1, sim::input_attack_bit);
  std::vector<double> radii;
  for (unsigned i = 0; i < 100; ++i) {
    world->step(.05);
    const auto center = world->bodies().find(player(*world).body)->position;
    if (i >= 20) radii.push_back((world->bodies().find(wing)->position - center).length());
  }
  check(near(world->profile(magnet)->orbit_radius, world->combat_rules().neutral_radius) &&
            near(world->profile(basic)->orbit_radius, world->combat_rules().attack_radius),
        "Magnet remains at neutral distance while normal petals extend for attack");
  check(world->profile(rock)->orbit_radius > world->combat_rules().neutral_radius &&
            world->profile(rock)->orbit_radius < world->profile(basic)->orbit_radius,
        "Rock's attack extends less far than an ordinary petal");
  const auto bounds = std::minmax_element(radii.begin(), radii.end());
  check(*bounds.second > 400 && *bounds.first < 220,
        "Wing repeatedly travels far out and returns to the normal attack region");
  action(*world, 2, sim::input_defend_bit);
  world->step(.05);
  check(near(world->profile(wing)->orbit_radius, world->combat_rules().defend_radius),
        "Wing's reach oscillation only runs in attack stance");

  w::Loadout loadout{};
  loadout[0] = {w::Petal::orange, w::Rarity::unusual};
  auto oranges = make_world(loadout);
  action(*oranges, 1, sim::input_attack_bit);
  steps(*oranges, 60);
  std::vector<core::Vec2> parts;
  for (const auto& view : oranges->visible_entities()) {
    if (view.kind == w::EntityKind::petal && view.petal == w::Petal::orange)
      parts.push_back(view.position);
  }
  check(parts.size() == 3, "an Orange has three separately projected native parts");
  if (parts.size() == 3) {
    const auto center = (parts[0] + parts[1] + parts[2]) * (1.0 / 3.0);
    check((parts[0] - center).length() > 35 && (parts[0] - center).length() < 70,
          "Orange parts form the broad recorded triangle rather than a tiny contact cluster");
  }
  action(*oranges, 2, sim::input_defend_bit);
  oranges->step(.05);
  for (const auto& slot : oranges->petal_states()) {
    check(oranges->profile(slot.entity) && oranges->profile(slot.entity)->orbit,
          "defending Oranges retain their contact bodies");
  }

  auto faster_world = make_world();
  const auto faster = spawn(*faster_world, w::Petal::faster);
  const auto control = spawn(*faster_world, w::Petal::basic);
  double largest_offset = 0;
  // This synthetic jitter check uses the recording's typical 30 ms cadence.
  // Large native intervals are covered separately by recorded spring endpoints.
  for (unsigned i = 0; i < 134; ++i) {
    faster_world->step(.03);
    const double offset = (faster_world->bodies().find(faster)->position -
                           faster_world->bodies().find(control)->position).length();
    largest_offset = std::max(largest_offset, offset);
    check(offset < 10, "Faster's irregular motion stays bounded around the shared orbit; offset=" +
          std::to_string(offset));
  }
  check(largest_offset > 0.5, "Faster makes small irregular movements rather than a perfect orbit");
}

void orb_activation_and_projectile_radius() {
  auto world = make_world();
  const auto orb = spawn(*world, w::Petal::orb);
  const auto received_mana = [&] {
    return std::any_of(world->events().begin(), world->events().end(),
        [](const auto& event) { return event.template is<w::event::ManaGrant>(); });
  };
  steps(*world, 20);
  check(!received_mana() && world->bodies().find(orb),
        "Orb cannot grant mana before its exported activation delay");
  steps(*world, 35);
  check(received_mana(),
        "an activated Orb reaches the flower and supplies its exported mana");

  auto shooter = make_world();
  spawn(*shooter, w::Petal::missile);
  action(*shooter, 1, sim::input_attack_bit);
  steps(*shooter, 11);
  bool projectile = false;
  for (const auto& entity : shooter->visible_entities()) {
    if (entity.kind == w::EntityKind::projectile && entity.petal == w::Petal::missile) {
      projectile = true;
      check(near(shooter->profile(entity.id)->radius,
                 catalog()->petal(w::Petal::missile).simulation_radius),
            "launched petals retain the native petal radius");
    }
  }
  check(projectile, "Missile produces a real projectile for the radius check");
}

void healing_activation_and_attack_radius() {
  for (const auto kind : {w::Petal::rose, w::Petal::dahlia}) {
    auto world = make_world();
    const auto petal = spawn(*world, kind);
    const auto body = player(*world).body;
    world->profile(body)->health = 10;
    action(*world, 1, sim::input_attack_bit);
    steps(*world, 29);
    check(world->profile(petal) && near(world->profile(body)->health, 10),
          "Rose and Dahlia wait their full exported activation delay before healing");
    if (world->profile(petal))
      check(near(world->profile(petal)->orbit_radius, world->combat_rules().neutral_radius),
            "Rose and Dahlia retain neutral orbit radius while the flower attacks");
    steps(*world, 20);
    check(!world->bodies().find(petal) && world->profile(body)->health > 10,
          "activated Rose and Dahlia reach an injured flower, heal, and enter reload");
  }

  auto world = make_world();
  world->enqueue_loadout(core::AccountId(2), {});
  world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world->step(.05);
  const auto ally = world->players().find_account(core::AccountId(2))->body;
  world->bodies().find(ally)->position =
      world->bodies().find(player(*world).body)->position + core::Vec2{150, 0};
  world->profile(ally)->health = 10;
  spawn(*world, w::Petal::basil);
  spawn(*world, w::Petal::rose);
  steps(*world, 60);
  check(near(world->profile(ally)->health, 17.5),
        "Basil does not amplify Rose healing received by another flower");
}

void orange_defense_and_attraction() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.orbit_speed = .001;
  world->set_combat_rules(rules);
  const auto center = world->bodies().find(player(*world).body)->position;
  const auto orange = world->spawn_petal_from_catalog(player(*world).life, w::Petal::orange,
      w::Rarity::unusual, center + core::Vec2{140, 0}, 40, 0);
  const auto target = world->spawn_mob(w::Mob::rock, center + core::Vec2{170, 0}, 5, 100000);
  world->profile(target)->damage = world->profile(target)->armor = 0;
  action(*world, 1, sim::input_defend_bit);
  world->step(.01);
  check(world->profile(orange)->attraction_target == target,
        "each defensive Orange part acquires a mob through ordinary petal attraction");
  for (int tick = 0; tick < 30; ++tick) world->step(.01);
  check(world->profile(orange) && world->profile(orange)->orbit &&
            world->profile(target)->health < 100000,
        "defensive Orange attraction leads to real contact damage");
}

void defensive_petals_and_moving_shell() {
  for (const auto kind : {w::Petal::shell, w::Petal::cotton, w::Petal::sponge}) {
    auto world = make_world();
    const auto petal = spawn(*world, kind, w::Rarity::unusual);
    action(*world, 1, sim::input_attack_bit);
    world->step(.05);
    check(near(world->profile(petal)->orbit_radius, world->combat_rules().neutral_radius),
          std::string(w::petal_sid(kind)) + " keeps its neutral radius during attack");
    action(*world, 2, sim::input_defend_bit);
    world->step(.05);
    check(near(world->profile(petal)->orbit_radius, world->combat_rules().defend_radius),
          std::string(w::petal_sid(kind)) + " still retracts during defend");
  }

  for (const double dt : {.01, .05}) {
    auto world = make_world();
    const auto owner = player(*world).body;
    const auto origin = world->bodies().find(owner)->position;
    const auto shell = world->spawn_petal_from_catalog(player(*world).life, w::Petal::shell,
        w::Rarity::common, origin + core::Vec2{-65, 0}, 65, 0);
    world->enqueue_input(core::ConnectionId(1), player(*world).life,
                          {1, sim::input_attack_bit, 0, 100, 255, 1});
    for (int tick = 0; tick < static_cast<int>(3 / dt) && world->profile(shell); ++tick)
      world->step(dt);
    check(!world->profile(shell) && world->profile(owner)->status.shield > 0 &&
              (world->bodies().find(owner)->position - origin).length() > 300,
          "Shell catches and shields a moving flower using the Rose/Dahlia swept spring");
  }
}

void root_accumulation_and_cog_steps() {
  auto world = make_world();
  spawn(*world, w::Petal::root);
  steps(*world, 39);
  check(near(world->player_stats(player(*world).life).armor, 0),
        "Root starts without an unearned armor layer");
  world->step(.05);
  check(near(world->player_stats(player(*world).life).armor, 2.5),
        "Root gains its first exported armor layer after two seconds");
  steps(*world, 21, 1.0);
  check(near(world->player_stats(player(*world).life).armor, 25),
        "Root accumulation caps at ten layers in neutral stance");

  w::Loadout root_loadout{};
  root_loadout[0] = {w::Petal::root, w::Rarity::common};
  auto reload_world = make_world(root_loadout);
  steps(*reload_world, 19);
  reload_world->enqueue_talents(core::AccountId(1), {32});
  steps(*reload_world, 19);
  check(near(reload_world->player_stats(player(*reload_world).life).armor, 0),
        "changing Reload talent does not advance Root's first two-second layer");
  reload_world->step(.05);
  check(near(reload_world->player_stats(player(*reload_world).life).armor, 0),
        "talent changes reset Root's accumulated armor and activation clock");
  for (unsigned tick = 0; tick < 200 && !reload_world->petal_states()[0].entity.valid(); ++tick)
    reload_world->step(.05);
  steps(*reload_world, 40);
  check(near(reload_world->player_stats(player(*reload_world).life).armor, 2.5),
        "a recharged Root earns armor again after a new two-second activation interval");

  auto cog_world = make_world();
  const auto basic = spawn(*cog_world, w::Petal::basic);
  spawn(*cog_world, w::Petal::cog);
  cog_world->step(.05);
  check(near(cog_world->profile(basic)->orbit_phase, 0), "Cog pauses the complete petal orbit");
  steps(*cog_world, 7);
  check(near(cog_world->profile(basic)->orbit_phase, 1),
        "Cog advances the complete orbit in one-radian steps");
}

void powder_cap_and_compass_tracking() {
  auto world = make_world();
  const auto powder = spawn(*world, w::Petal::powder, w::Rarity::rare);
  const auto mob = world->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::rare, {3400, 3000});
  world->profile(mob)->damage = 0;
  world->step(.05);
  check(!world->bodies().find(powder) &&
            near(world->player_stats(player(*world).life).speed_multiplier, 1),
        "Powder breaks near a mob above its exported cap and immediately loses its boost");

  auto compass_world = make_world();
  const auto compass = spawn(*compass_world, w::Petal::compass, w::Rarity::super);
  const auto rock = compass_world->spawn_mob_from_catalog(w::Mob::rock, w::Rarity::super,
                                                           {3400, 3500});
  compass_world->profile(rock)->damage = 0;
  steps(*compass_world, 42);
  const auto desired = core::normalized_or(core::Vec2{400, 500}, {1, 0}, 1e-9);
  check(compass_world->bodies().find(compass)->facing.dot(desired) > .99,
        "Super Compass projects a native heading toward the nearest Super mob");
}

void ability_queries_preserve_magnet_timing_and_powder_edges() {
  auto world = make_world();
  const auto life = player(*world).life;
  const auto owner = player(*world).body;
  const auto origin = world->bodies().find(owner)->position;
  const auto first = spawn(*world, w::Petal::compass, w::Rarity::ultra);
  const auto magnet = spawn(*world, w::Petal::magnet);
  const auto second = spawn(*world, w::Petal::compass, w::Rarity::ultra);
  world->bodies().find(magnet)->position = origin + core::Vec2{1000, 0};
  world->step(.01);
  const auto expected = core::normalized_or(
      world->bodies().find(magnet)->position - world->bodies().find(second)->position, {1, 0}, 1e-9);
  check(world->bodies().find(second)->facing.dot(expected) > .999,
        "Ultra Compass sees a wearable Magnet moved earlier in the same petal pass");
  world->profile(magnet)->health = 0;
  world->step(.01);
  const auto fixed = world->spawn_entity(w::EntityKind::petal, "fixed-magnet",
      origin + core::Vec2{400, 0}, 10, 1, core::AccountId(1), life);
  world->profile(fixed)->petal = w::Petal::magnet;
  world->bodies().find(first)->facing = {0, 1};
  world->step(.01);
  check(near(world->bodies().find(first)->facing.y, 1),
        "Magnet interference excludes a center exactly at the 400-unit boundary");
  world->bodies().find(fixed)->position = origin + core::Vec2{399.9, 0};
  world->step(.01);
  const auto immediate = core::normalized_or(
      world->bodies().find(fixed)->position - world->bodies().find(first)->position, {1, 0}, 1e-9);
  check(world->bodies().find(first)->facing.dot(immediate) > .999,
        "Magnet interference responds on the next tick before the three-second target timer");

  auto powder_world = make_world();
  const auto powder = spawn(*powder_world, w::Petal::powder, w::Rarity::rare);
  const auto mob = powder_world->spawn_mob(w::Mob::rock, {3800, 3000}, 200, 100);
  powder_world->profile(mob)->rarity = w::Rarity::super;
  powder_world->profile(mob)->damage = 0;
  powder_world->profile(mob)->status.shock_until = 100;
  powder_world->step(.01);
  check(powder_world->profile(powder), "Powder retains its strict edge-distance boundary");
  powder_world->bodies().find(mob)->position.x -= .1;
  powder_world->step(.01);
  check(!powder_world->profile(powder),
        "Powder detects a large mob whose edge enters range while its center remains outside");
}

void shell_shield_and_shovel_burrow() {
  auto world = make_world();
  const auto shell = spawn(*world, w::Petal::shell);
  steps(*world, 20);
  check(near(world->profile(player(*world).body)->status.shield, 0),
        "Shell does not grant a shield before its activation delay");
  steps(*world, 20);
  check(!world->bodies().find(shell) &&
            world->profile(player(*world).body)->status.shield > 0,
        "Shell supplies a finite shield and enters its real reload");
  const double before = world->profile(player(*world).body)->status.shield;
  steps(*world, 10);
  check(world->profile(player(*world).body)->status.shield < before,
        "a consumed Shell's shield decays instead of refilling every tick");

  auto burrow = make_world();
  spawn(*burrow, w::Petal::shovel);
  const auto basic = spawn(*burrow, w::Petal::basic);
  action(*burrow, 1, sim::input_defend_bit);
  burrow->step(.05);
  check(burrow->profile(player(*burrow).body)->status.burrow_until > burrow->elapsed(),
        "a ready Shovel enters the distinct underground simulation state");
  check(burrow->view(player(*burrow).body)->effect_flags == 8,
        "Shovel projects the original underground dot through its independent effect flags");
  check(!burrow->bodies().find(basic) && !burrow->view(basic),
        "other petals have no contact body while the flower is underground");
  steps(*burrow, 41);
  const auto recharging = burrow->petal_states().back();
  check(!recharging.entity.valid() && recharging.reload_remaining > 0,
        "petals recharge after Shovel's two-second burrow ends");
  check(burrow->view(player(*burrow).body)->effect_flags == 0,
        "Shovel clears its native underground visual at emergence");
  steps(*burrow, 60);
  const auto reloaded = burrow->petal_states().back().entity;
  check(burrow->profile(reloaded) && burrow->profile(reloaded)->orbit,
        "petal interactions resume after the post-burrow recharge completes");

  auto waiting = make_world();
  w::Loadout loadout{};
  loadout[0] = {w::Petal::shovel, w::Rarity::common};
  waiting->enqueue_loadout(core::AccountId(1), loadout);
  waiting->step(.05);
  action(*waiting, 1, sim::input_defend_bit);
  while (waiting->petal_states()[0].reload_remaining > .05 + 1e-9) {
    waiting->step(.05);
    check(waiting->profile(player(*waiting).body)->status.burrow_until <= waiting->elapsed(),
          "holding defend cannot bypass Shovel's recharge");
  }
  waiting->step(.05);
  check(waiting->profile(player(*waiting).body)->status.burrow_until > waiting->elapsed(),
        "holding defend burrows on the same tick Shovel's real cooldown completes");
}

void shovel_preserves_decorative_petals() {
  unsigned checked = 0;
  for (const auto& definition : catalog()->petals()) {
    if (!definition.passive) continue;
    ++checked;
    w::Loadout loadout{};
    loadout[0] = {w::Petal::shovel, w::Rarity::common};
    loadout[1] = {definition.kind, w::Rarity::common};
    loadout[2] = {w::Petal::basic, w::Rarity::common};
    auto world = make_world(loadout);
    auto control = make_world(loadout);
    const auto life = player(*world).life;
    const auto body = player(*world).body;
    const auto initial = world->petal_states()[1];
    const auto flower = *world->profile(body);
    const auto before = world->player_stats(life);
    const auto appearance = world->view(body)->appearance_flags;
    const auto retained = [&] {
      const auto current = world->petal_states()[1];
      const auto expected = control->petal_states()[1];
      const auto* petal = world->profile(current.entity);
      const auto status = world->petal_slot_status(life)[1];
      const auto expected_status = control->petal_slot_status(player(*control).life)[1];
      // A Crown can consume and recharge normally while its wearer is buried.
      check(current.entity.valid() == expected.entity.valid() &&
                (!current.entity.valid() || (petal && !petal->orbit)) &&
                near(current.reload_remaining, expected.reload_remaining) &&
                near(current.phase, initial.phase) && !status.disabled &&
                near(status.recharge_progress, expected_status.recharge_progress),
            std::string(w::petal_sid(definition.kind)) +
                " keeps its ordinary readiness and lifecycle through Shovel burrowing");
      const auto after = world->player_stats(life);
      check(near(after.vision_delta, before.vision_delta) &&
                near(after.size_delta, before.size_delta) &&
                near(after.body_damage, before.body_damage) &&
                near(after.attack_range_bonus, before.attack_range_bonus) &&
                near(after.collision_resistance, before.collision_resistance) &&
                near(after.damage_multiplier, before.damage_multiplier) &&
                near(world->profile(body)->max_health, flower.max_health) &&
                near(world->profile(body)->radius, flower.radius) &&
                world->view(body)->appearance_flags == appearance,
            definition.name + " retains its stats and native face decoration");
    };
    retained();
    action(*world, 1, sim::input_defend_bit);
    world->step(.05);
    control->step(.05);
    check(world->profile(body)->status.burrow_until > world->elapsed(),
          definition.name + " fixture activates a real Shovel");
    retained();
    action(*world, 2, 0);
    steps(*world, 20);
    steps(*control, 20);
    retained();
    check(!world->petal_states()[2].entity.valid() &&
              near(world->petal_slot_status(life)[2].recharge_progress, 0),
          "Shovel still suppresses ordinary petals while decorations remain active");
    steps(*world, 22);
    steps(*control, 22);
    check(world->profile(body)->status.burrow_until <= world->elapsed(),
          "Shovel emergence occurs after its actual duration");
    retained();
  }
  check(checked == 15, "Shovel regression covers every native decorative petal kind");
}

void shovel_preserves_equipped_health_and_healing() {
  for (const auto kind : {w::Petal::leaf, w::Petal::yucca, w::Petal::starfish}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::shovel, w::Rarity::common};
    loadout[1] = {kind, w::Rarity::unusual};
    loadout[2] = {w::Petal::soil, w::Rarity::rare};
    loadout[3] = {w::Petal::cactus, w::Rarity::rare};
    loadout[4] = {w::Petal::relic, w::Rarity::rare};
    auto world = make_world(loadout);
    const auto life = player(*world).life;
    const auto flower = player(*world).body;
    const auto initial = *world->profile(flower);
    const double rate = attribute(kind, w::Rarity::unusual, "heal_per_second");
    world->profile(flower)->health = initial.max_health * .25;
    action(*world, 1, sim::input_defend_bit);
    bool buried = false;
    bool emerging_reload = false;
    for (unsigned tick = 0; tick < 60; ++tick) {
      const double before = world->profile(flower)->health;
      world->step(.05);
      const auto* current = world->profile(flower);
      const auto slots = world->petal_states();
      buried |= current->status.burrow_until > world->elapsed();
      emerging_reload |= current->status.burrow_until <= world->elapsed() &&
                         !slots[1].entity.valid() && slots[1].reload_remaining > 0;
      check(near(current->health, before + .05 * rate),
            "ready continuous healing never pauses at Shovel entry, underground or emergence");
      check(near(current->max_health, initial.max_health) &&
                near(current->radius, initial.radius) &&
                near(world->player_stats(life).max_health_bonus,
                     attribute(w::Petal::soil, w::Rarity::rare, "flower_health") +
                     attribute(w::Petal::cactus, w::Rarity::rare, "flower_health")),
            "Shovel retains Soil size and Soil/Cactus/Relic health without rescaling current HP");
    }
    check(buried && emerging_reload,
          "continuous-healing regression spans a real Shovel and its forced emergence recharge");

    loadout = {};
    loadout[0] = {kind, w::Rarity::unusual};
    auto unready = make_world(loadout, false);
    spawn(*unready, w::Petal::shovel);
    const auto unready_flower = player(*unready).body;
    unready->profile(unready_flower)->health = 10;
    action(*unready, 1, sim::input_defend_bit);
    steps(*unready, 45);
    check(near(unready->profile(unready_flower)->health, 10),
          "Shovel cannot activate continuous healing before its first successful recharge");
  }
}

void uranium_rate_and_activation() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.orbit_speed = 1e-9;
  rules.neutral_radius = 1e-9;
  world->set_combat_rules(rules);
  const auto uranium = spawn(*world, w::Petal::uranium);
  const auto flower = player(*world).body;
  world->profile(flower)->status.invulnerable_until = 0;
  const auto rock = world->spawn_mob(w::Mob::rock, {3100, 3000}, 10, 100000);
  world->profile(rock)->damage = 0;
  steps(*world, 29);
  check(near(world->profile(rock)->health, 100000),
        "Uranium waits for its exported activation delay");
  const double flower_before = world->profile(flower)->health;
  world->step(.05);
  const double separation = (world->bodies().find(uranium)->position -
                             world->bodies().find(rock)->position).length();
  const double expected = attribute(w::Petal::uranium, w::Rarity::common,
                                    "poison_per_second") * .05 * (1 - separation / 750.0);
  check(near(100000 - world->profile(rock)->health, expected),
        "Uranium integrates the exported per-second rate at the petal's position");
  const double owner_separation = (world->bodies().find(uranium)->position -
                                   world->bodies().find(flower)->position).length();
  check(near(flower_before - world->profile(flower)->health,
             attribute(w::Petal::uranium, w::Rarity::common, "poison_per_second") *
                 .05 * (1 - owner_separation / 750.0)),
        "Uranium's owner receives its full rate rather than the other-flower reduction");
}

void uranium_ground_lifecycle() {
  for (const auto flag : {sim::input_attack_bit, sim::input_defend_bit}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::uranium, w::Rarity::common};
    auto world = make_world(loadout);
    const auto uranium = world->petal_states().front().entity;
    action(*world, 1, flag);
    steps(*world, 28);
    check(world->profile(uranium) && world->profile(uranium)->orbit,
          "holding an action cannot deploy Uranium before its 1.5-second readiness");
    world->step(.05);
    check(world->profile(uranium) && !world->profile(uranium)->orbit &&
              world->profile(uranium)->lifetime > world->elapsed() &&
              world->profile(uranium)->knockback.length() > 1000,
          "either attack or defend throws the same native Uranium entity outward once ready");
    if (!world->profile(uranium)) continue;
    const auto drop = world->bodies().find(uranium)->position;
    const double expiry = world->profile(uranium)->lifetime;
    action(*world, 2, 0);
    world->bodies().find(player(*world).body)->position = drop + core::Vec2{600, 0};
    steps(*world, 51);
    check(world->profile(uranium) && world->petal_states().front().entity.valid() &&
              world->petal_states().front().entity != uranium,
          "dropped Uranium frees its slot to reload while the original stays alive");
    world->enqueue_loadout(core::AccountId(1), {});
    world->step(.05);
    check(world->profile(uranium) &&
              (world->bodies().find(uranium)->position - drop).length() > .01 &&
              world->profile(uranium)->knockback.length() < .001,
          "ground Uranium survives unequip and settles after retaining its drop inertia");
    const auto ground = world->bodies().find(uranium)->position;
    const auto rock = world->spawn_mob(w::Mob::rock, ground + core::Vec2{0, 80}, 10, 100000);
    world->profile(rock)->damage = 0;
    world->step(.05);
    check(near(100000 - world->profile(rock)->health,
               attribute(w::Petal::uranium, w::Rarity::common, "poison_per_second") *
                   .05 * (1 - 80.0 / 750.0)),
          "an unequipped ground Uranium continues its exported radiation rate");
    if (flag == sim::input_attack_bit) {
      const auto ant = world->spawn_mob(w::Mob::ant_worker, ground, 10, 100000);
      world->profile(ant)->damage = 100000;
      world->step(.05);
      check(!world->bodies().find(uranium),
            "a hostile mob can destroy the dropped Uranium body through contact");
    } else {
      while (world->elapsed() < expiry + .05) world->step(.5);
      check(!world->bodies().find(uranium),
            "a ground Uranium expires at the explicitly local lifetime");
    }
  }
}

void uranium_owner_groups_and_poison_talent() {
  auto world = make_world();
  world->enqueue_loadout(core::AccountId(2), {});
  world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world->enqueue_talents(core::AccountId(1), {75});
  world->step(.05);
  const auto flower = player(*world).body;
  const auto* other_player = world->players().find_account(core::AccountId(2));
  const auto other_flower = other_player->body;
  const auto center = world->bodies().find(flower)->position;
  world->bodies().find(other_flower)->position = center + core::Vec2{150, 0};
  world->profile(flower)->status.invulnerable_until = 0;
  world->profile(other_flower)->status.invulnerable_until = 0;
  auto rules = world->combat_rules();
  rules.orbit_speed = 1e-9;
  rules.neutral_radius = 1e-9;
  world->set_combat_rules(rules);
  const auto first = spawn(*world, w::Petal::uranium);
  const auto redundant = spawn(*world, w::Petal::uranium, w::Rarity::unusual);
  const auto independent = world->spawn_petal_from_catalog(
      other_player->life, w::Petal::uranium, w::Rarity::common,
      world->bodies().find(other_flower)->position, 65, 0);
  const auto rock = world->spawn_mob(w::Mob::rock, center + core::Vec2{0, 100}, 10, 100000);
  world->profile(rock)->damage = 0;
  steps(*world, 29);
  // The farther copy is stronger: selecting maximum DPS instead of the wiki's
  // nearest-distance source would produce a different result for this target.
  world->bodies().find(first)->position = center + core::Vec2{0, 120};
  world->bodies().find(redundant)->position = center + core::Vec2{0, 280};
  const double owner_before = world->profile(flower)->health;
  const double other_before = world->profile(other_flower)->health;
  world->step(.05);
  const auto source_position = world->bodies().find(first)->position;
  const auto independent_position = world->bodies().find(independent)->position;
  const double rate = attribute(w::Petal::uranium, w::Rarity::common, "poison_per_second") * .05;
  const double poison = world->talent_stats(core::AccountId(1)).poison;
  const auto falloff = [](core::Vec2 a, core::Vec2 b) {
    return std::max(0.0, 1 - (a - b).length() / 750.0);
  };
  const auto rock_position = world->bodies().find(rock)->position;
  check(near(100000 - world->profile(rock)->health,
             rate * (poison * falloff(source_position, rock_position) +
                     falloff(independent_position, rock_position))),
        "only the nearest Uranium from one owner applies, while another owner's radiation stacks");
  check(near(owner_before - world->profile(flower)->health,
             rate * poison * falloff(source_position, world->bodies().find(flower)->position)),
        "poison talent increases Uranium self damage without allowing foreign radiation");
  check(near(other_before - world->profile(other_flower)->health,
             rate * falloff(independent_position, world->bodies().find(other_flower)->position)),
        "each flower receives only its own Uranium, never another flower's radiation");
}

void uranium_deploys_before_shovel() {
  for (const auto shovel_first : {true, false}) {
    w::Loadout loadout{};
    loadout[shovel_first ? 0 : 1] = {w::Petal::shovel, w::Rarity::common};
    loadout[shovel_first ? 1 : 0] = {w::Petal::uranium, w::Rarity::common};
    loadout[2] = {w::Petal::basic, w::Rarity::common};
    auto world = make_world(loadout);
    core::EntityId uranium;
    core::EntityId basic;
    for (const auto& entity : world->visible_entities()) {
      if (entity.petal == w::Petal::uranium) uranium = entity.id;
      if (entity.petal == w::Petal::basic) basic = entity.id;
    }
    steps(*world, 40);
    action(*world, 1, sim::input_defend_bit);
    world->step(.05);
    check(world->profile(player(*world).body)->status.burrow_until > world->elapsed(),
          "a ready Shovel commits its burrow during the defensive tick");
    check(world->profile(uranium) && !world->profile(uranium)->orbit &&
              world->profile(uranium)->lifetime > world->elapsed(),
          "a ready Uranium deploys before burrow independently of equipped slot order");
    check(!world->profile(basic) && !world->bodies().find(basic),
          "other orbit bodies are disabled before contacts of the same burrow tick");
  }
}

void natural_petal_attraction() {
  // Sewers isolates the no-Lentil base independently in both observed stances.
  for (const double radius : {1.0, 100.0}) {
    for (const double gap : {60.0, 61.0}) {
      auto world = make_attraction_world();
      const auto basic = spawn(*world, w::Petal::basic);
      const auto position = world->bodies().find(player(*world).body)->position + core::Vec2{200, 0};
      world->bodies().find(basic)->position = position;
      const auto rock = world->spawn_mob(w::Mob::rock,
          position + core::Vec2{0, -radius - gap}, radius, 100000);
      world->profile(rock)->damage = 0;
      world->step(.01);
      check((world->profile(basic)->orbit_velocity.y < -.01) == (gap < 60.5),
            "the radius-200 base range compares the orbit point to the mob edge");
    }
  }
}

void fang_petal_attraction() {
  for (const bool lentil : {false, true}) {
    for (const double gap : {60.0, 65.0}) {
      auto world = make_attraction_world();
      const auto fang = spawn(*world, w::Petal::fang);
      if (lentil) spawn(*world, w::Petal::lentil);
      const auto position = world->bodies().find(player(*world).body)->position + core::Vec2{200, 0};
      world->bodies().find(fang)->position = position;
      const auto rock = world->spawn_mob(w::Mob::rock,
          position + core::Vec2{0, -100 - gap}, 100, 100000);
      world->profile(rock)->damage = 0;
      steps(*world, 20);
      check((world->profile(rock)->health < 100000) == (gap < 60.5 || lentil),
            "Fang receives the fitted base and additive Lentil attraction");
      check(world->bodies().find(fang) != nullptr,
            "contact does not consume Fang when the target deals no damage");
    }
  }
}

void petal_attraction_uses_orbit_target() {
  for (const bool mob_near_orbit : {false, true}) {
    auto world = make_attraction_world();
    const auto basic = spawn(*world, w::Petal::basic);
    const auto orbit = world->bodies().find(player(*world).body)->position + core::Vec2{200, 0};
    const auto displaced = orbit - core::Vec2{1000, 0};
    world->bodies().find(basic)->position = displaced;
    const auto rock = world->spawn_mob(w::Mob::rock,
        (mob_near_orbit ? orbit : displaced) + core::Vec2{0, -126}, 100, 100000);
    world->profile(rock)->damage = 0;
    world->step(.01);
    check((world->profile(basic)->orbit_velocity.y < -.001) == mob_near_orbit,
          "initial acquisition follows the normal orbit point despite a displaced body");
  }

  auto world = make_attraction_world();
  const auto basic = spawn(*world, w::Petal::basic);
  const auto orbit = world->bodies().find(player(*world).body)->position + core::Vec2{200, 0};
  world->bodies().find(basic)->position = orbit;
  const auto first = world->spawn_mob(w::Mob::rock, orbit + core::Vec2{0, -126}, 100, 100000);
  world->profile(first)->damage = 0;
  world->step(.01);
  const auto closer = world->spawn_mob(w::Mob::rock, orbit + core::Vec2{40, 0}, 20, 100000);
  world->profile(closer)->damage = 0;
  world->profile(basic)->orbit_velocity = {};
  world->step(.01);
  check(world->profile(basic)->orbit_velocity.x > 0,
        "the local nearest-edge policy reselects among eligible orbit-point targets");

  auto death_world = make_attraction_world();
  const auto active = spawn(*death_world, w::Petal::basic);
  const auto target_point = death_world->bodies().find(player(*death_world).body)->position +
                            core::Vec2{200, 0};
  death_world->bodies().find(active)->position = target_point;
  const auto dying = death_world->spawn_mob(
      w::Mob::rock, target_point + core::Vec2{0, -35}, 20, 100000);
  const auto living = death_world->spawn_mob(
      w::Mob::rock, target_point + core::Vec2{40, 0}, 20, 100000);
  death_world->profile(dying)->damage = 0;
  death_world->profile(living)->damage = 0;
  death_world->profile(dying)->health = 0;
  death_world->step(.01);
  check(death_world->profile(active)->attraction_target == living,
        "a zero-health mob awaiting death settlement cannot replace a live attraction target");
}

void structures_do_not_attract_petals() {
  for (const auto kind : {w::Mob::assembler, w::Mob::termite_mound}) {
    const auto name = std::string(w::mob_sid(kind));
    for (const auto petal : {w::Petal::basic, w::Petal::fang, w::Petal::lentil}) {
      auto world = make_attraction_world();
      const auto active = spawn(*world, petal);
      const auto orbit = world->bodies().find(player(*world).body)->position +
                         core::Vec2{200, 0};
      world->bodies().find(active)->position = orbit;
      const auto structure = world->spawn_mob(
          kind, orbit + core::Vec2{40, 0}, 20, 100000);
      world->profile(structure)->damage = 0;
      world->step(.01);
      check(!world->profile(active)->attraction_target.valid() &&
                near(world->profile(active)->orbit_velocity.x, 0),
            name + " does not attract " + std::string(w::petal_sid(petal)));

      const auto rock = world->spawn_mob(
          w::Mob::rock, orbit + core::Vec2{0, -126}, 100, 100000);
      world->profile(rock)->damage = 0;
      world->profile(active)->orbit_velocity = {};
      world->step(.01);
      check(world->profile(active)->attraction_target == rock &&
                world->profile(active)->orbit_velocity.y < -.01,
            name + " cannot replace a farther eligible mob as the attraction target");
    }

    auto world = make_attraction_world();
    const auto basic = spawn(*world, w::Petal::basic);
    const auto orbit = world->bodies().find(player(*world).body)->position + core::Vec2{200, 0};
    world->bodies().find(basic)->position = orbit;
    const auto structure = world->spawn_mob(
        kind, orbit + core::Vec2{0, -300}, 20, 100000);
    world->profile(structure)->damage = 0;
    world->profile(basic)->attraction_target = structure;
    world->profile(basic)->attraction_until = world->elapsed() + .2;
    world->step(.01);
    check(!world->profile(basic)->attraction_target.valid() &&
              near(world->profile(basic)->attraction_until, 0) &&
              world->profile(basic)->orbit_velocity.y > -.001,
          name + " is released immediately even during an active attraction hold");
  }
}

void recorded_attraction_motion() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/petal-attraction-motion.json");
  const auto vector = [](const core::JsonValue& row) {
    return core::Vec2{row.at(0).as_number(), row.at(1).as_number()};
  };
  for (const auto& test : fixture.at("cases").items()) {
    auto world = make_world();
    auto rules = world->combat_rules();
    rules.orbit_speed = 2.5;
    rules.defend_radius = 40;
    world->set_combat_rules(rules);
    const auto life = player(*world).life;
    const auto& samples = test.at("samples").items();
    const auto translation = core::Vec2{3000, 3000} - vector(test.at("dummyCenter"));
    world->bodies().find(player(*world).body)->position =
        vector(samples.front().at("ownerPoint")) + translation;
    const auto kind = test.at("petalType").as_integer() == 113 ? w::Petal::lentil : w::Petal::bone;
    const auto rarity = kind == w::Petal::lentil ? w::Rarity::mythic : w::Rarity::ultra;
    const auto petal = world->spawn_petal_from_catalog(life, kind, rarity,
        vector(samples.front().at("position")) + translation, 40,
        test.at("initialPhase").as_number());
    world->bodies().find(petal)->position = vector(samples.front().at("position")) + translation;
    world->profile(petal)->radius = test.at("petalRadius").as_number();
    world->profile(petal)->orbit_velocity = vector(test.at("initialVelocity"));
    for (int count = kind == w::Petal::lentil ? 1 : 0; count < 3; ++count) {
      const auto support = spawn(*world, w::Petal::lentil, w::Rarity::mythic);
      world->profile(support)->damage = 0;
    }
    const auto dummy = world->spawn_mob(w::Mob::rock, {3000, 3000},
        test.at("dummyRadius").as_number(), 1e9);
    world->profile(dummy)->map_object = w::MapObjectKind::target_dummy;
    world->profile(dummy)->damage = 0;  // Isolate recorded motion from health/reload simulation.
    world->enqueue_input(core::ConnectionId(1), life, {1, 2, 0, 0, 255, 1});
    for (std::size_t i = 1; i < samples.size(); ++i) {
      const auto& before = samples[i - 1];
      const auto& after = samples[i];
      world->bodies().find(player(*world).body)->position = vector(before.at("ownerPoint")) + translation;
      const double dt = (after.at("serverTimeMs").as_number() -
                         before.at("serverTimeMs").as_number()) / 1000;
      world->step(dt);
      const auto actual = world->bodies().find(petal)->position;
      const auto expected = vector(after.at("position")) + translation;
      const double error = (actual - expected).length();
      // A near-centre endpoint magnifies the fitted constants' small error
      // when projected out to the contact circle (Legendary's last sample).
      check(error < .2, test.at("name").as_string() + " official tick " +
          std::to_string(after.at("tick").as_integer()) + ", position error=" + std::to_string(error));
    }
    check(near(world->player_stats(life).petal_attraction, 144),
          "the recorded three Mythic Lentils add their exported 48-unit bonuses");
  }
}

void sewers_moving_orbit() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/sewers-moving-orbit.json");
  const auto vector = [](const core::JsonValue& row) {
    return core::Vec2{row.at(0).as_number(), row.at(1).as_number()};
  };
  for (const auto& test : fixture.at("cases").items()) {
    auto world = make_world();
    const auto& samples = test.at("samples").items();
    const auto translation = core::Vec2{3000, 3000} - vector(samples.front().at("ownerPoint"));
    const auto flower = player(*world).body;
    world->bodies().find(flower)->position = {3000, 3000};
    const auto kind = test.at("petalType").as_integer() == 40 ? w::Petal::sponge
        : test.at("petalType").as_integer() == 49 ? w::Petal::basil : w::Petal::battery;
    const auto petal = world->spawn_petal_from_catalog(player(*world).life, kind,
        *w::rarity_from_client(static_cast<unsigned>(test.at("rarity").as_integer())),
        {3000, 3000}, 65, test.at("initialPhase").as_number());
    world->bodies().find(petal)->position = vector(samples.front().at("position")) + translation;
    world->profile(petal)->orbit_velocity = vector(test.at("initialVelocity"));
    // One unchanged native keyboard direction continues to move the flower.
    // Each observed old endpoint is restored before the next tick so the
    // assertion isolates which endpoint the orbit follows from player inertia.
    world->enqueue_input(core::ConnectionId(1), player(*world).life, {1, 4, 0, 1000, 255, 1});
    for (std::size_t i = 1; i < samples.size(); ++i) {
      const auto& before = samples[i - 1];
      const auto& after = samples[i];
      world->bodies().find(flower)->position = vector(before.at("ownerPoint")) + translation;
      world->step((after.at("serverTimeMs").as_number() -
                   before.at("serverTimeMs").as_number()) / 1000);
      const auto expected = vector(after.at("position")) + translation;
      const double error = (world->bodies().find(petal)->position - expected).length();
      check(error < .05, "Sewers moving orbit tick " +
          std::to_string(after.at("tick").as_integer()) + ", error=" + std::to_string(error));
    }
  }
}

void sewers_attraction_motion() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/sewers-attraction-motion.json");
  const auto vector = [](const core::JsonValue& row) {
    return core::Vec2{row.at(0).as_number(), row.at(1).as_number()};
  };
  for (const auto& test : fixture.at("cases").items()) {
    auto world = make_world();
    const auto flower = player(*world).body;
    const auto& samples = test.at("samples").items();
    const auto translation = core::Vec2{3000, 3000} - vector(samples.front().at("ownerPoint"));
    const auto petal = world->spawn_petal_from_catalog(player(*world).life, w::Petal::talisman,
        w::Rarity::ultra, {3000, 3000}, test.at("orbitRadius").as_number(),
        test.at("initialPhase").as_number());
    world->bodies().find(petal)->position = vector(samples.front().at("position")) + translation;
    world->profile(petal)->orbit_velocity = vector(test.at("initialVelocity"));
    const auto target = world->spawn_mob(w::Mob::fly,
        vector(samples.front().at("target").at("position")) + translation,
        test.at("targetRadius").as_number(), 1e9);
    world->profile(target)->map_object = w::MapObjectKind::target_dummy;
    world->profile(target)->status.shock_until = world->elapsed() + 100;
    world->profile(target)->damage = 0;
    if (!test.at("initialTarget").is_null()) {
      world->profile(petal)->attraction_target = target;
      world->profile(petal)->attraction_until = world->elapsed() +
          test.at("initialHoldRemainingMs").as_number() / 1000;
    }
    action(*world, 1, test.at("orbitRadius").as_number() == 40 ? sim::input_defend_bit : 0);
    for (std::size_t i = 1; i < samples.size(); ++i) {
      const auto& before = samples.at(i - 1);
      const auto& after = samples.at(i);
      world->bodies().find(flower)->position = vector(before.at("ownerPoint")) + translation;
      world->bodies().find(target)->position = vector(before.at("target").at("position")) + translation;
      const double dt = (after.at("serverTimeMs").as_number() -
                          before.at("serverTimeMs").as_number()) / 1000;
      world->step(dt);
      const auto expected = vector(after.at("position")) + translation;
      const auto actual = world->bodies().find(petal)->position;
      const auto target_position = world->bodies().find(target)->position;
      const double contact_radius = world->profile(target)->radius + world->profile(petal)->radius;
      // These tests restore moving-mob endpoints externally rather than fit
      // Fly's AI. At the final defend endpoint the stationary substitute would
      // overlap: assert the recorded spring velocity, which contact preserves.
      if ((expected - target_position).length() >= contact_radius) {
        check((actual - expected).length() < .03,
              test.at("name").as_string() + " recorded attraction tick " +
              std::to_string(after.at("tick").as_integer()) + " error=" +
              std::to_string((actual - expected).length()));
      }
      const double retention = std::pow(.992, dt * 1000);
      const auto expected_velocity = (vector(after.at("position")) -
          vector(before.at("position"))) * (retention / (125 * (1 - retention)));
      check((world->profile(petal)->orbit_velocity - expected_velocity).length() < .001,
            "recorded attraction force preserves the inferred spring velocity");
      check(world->profile(petal)->attraction_target.valid() ==
                !before.at("expectedTarget").is_null(),
            "attraction distinguishes acquisition, held pursuit and release");
    }
  }
}

void desert_recorded_physics_motion() {
  const auto fixture = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/tests/recording/fixtures/desert-physics-motion.json");
  const auto vector = [](const core::JsonValue& row) {
    return core::Vec2{row.at(0).as_number(), row.at(1).as_number()};
  };
  for (const auto& test : fixture.at("cases").items()) {
    auto world = make_world();
    world->enqueue_talents(core::AccountId(1), {65, 66, 67});
    world->step(.001);  // Commit Reach before installing the recorded phase.
    const auto life = player(*world).life;
    const auto flower = player(*world).body;
    const auto& samples = test.at("samples").items();
    const auto translation = core::Vec2{3000, 3000} - vector(samples.front().at("ownerPoint"));
    const auto kind = test.at("petalType").as_integer() == 113 ? w::Petal::lentil : w::Petal::light;
    const auto petal = world->spawn_petal_from_catalog(life, kind,
        *w::rarity_from_client(static_cast<unsigned>(test.at("rarity").as_integer())),
        {3000, 3000}, samples.front().at("orbitRadius").as_number(),
        test.at("initialPhase").as_number());
    world->bodies().find(petal)->position = vector(samples.front().at("position")) + translation;
    world->profile(petal)->radius = test.at("petalRadius").as_number();
    world->profile(petal)->orbit_velocity = vector(test.at("initialVelocity"));
    const int lentils = static_cast<int>(test.at("lentilBonus").as_number() / 48);
    for (int i = kind == w::Petal::lentil ? 1 : 0; i < lentils; ++i) {
      const auto support = spawn(*world, w::Petal::lentil, w::Rarity::mythic);
      world->profile(support)->damage = 0;
    }
    if (std::any_of(samples.begin(), samples.end(), [](const auto& sample) {
          return sample.at("orbitRadius").as_number() > 300;
        })) {
      spawn(*world, w::Petal::third_eye, w::Rarity::mythic);
    }
    core::EntityId target;
    if (!test.at("targetHandle").is_null()) {
      target = world->spawn_mob(w::Mob::scorpion,
          vector(samples.front().at("target").at("position")) + translation,
          test.at("targetRadius").as_number(), 1e9);
      // Restore observed target endpoints instead of substituting local AI.
      world->profile(target)->map_object = w::MapObjectKind::target_dummy;
      world->profile(target)->status.shock_until = world->elapsed() + 100;
      world->profile(target)->damage = 0;
    }
    for (std::size_t i = 1; i < samples.size(); ++i) {
      const auto& before = samples[i - 1];
      const auto& after = samples[i];
      world->bodies().find(flower)->position = vector(before.at("ownerPoint")) + translation;
      if (target.valid()) {
        world->bodies().find(target)->position = vector(before.at("target").at("position")) + translation;
      }
      const auto control = test.at("angularSpeed").as_number() < 1 ? 0 : 255;
      world->enqueue_input(core::ConnectionId(1), life,
          {static_cast<std::uint32_t>(i), static_cast<std::uint8_t>(
              sim::input_baseline_bit | before.at("actions").as_integer()), 0, 0,
           static_cast<std::uint8_t>(control), 1});
      const double dt = (after.at("serverTimeMs").as_number() -
                         before.at("serverTimeMs").as_number()) / 1000;
      world->step(dt);
      const auto actual = world->bodies().find(petal)->position;
      const auto expected = vector(after.at("position")) + translation;
      const double error = (actual - expected).length();
      check(error < .05, test.at("name").as_string() + " Desert tick " +
          std::to_string(after.at("tick").as_integer()) + " error=" + std::to_string(error));
      check(near(world->profile(petal)->orbit_radius, before.at("orbitRadius").as_number()),
            "Desert fixture uses the measured stance, Reach, Third Eye and Light radii");
      check(world->profile(petal)->attraction_target.valid() ==
                !before.at("expectedTarget").is_null(),
            "Desert native motion distinguishes free flight, held pursuit and timed release");
    }
  }
}

void sewers_bubble_trajectory() {
  const auto evidence = core::load_json(std::string(WORLD_SOURCE_ROOT) +
      "/docs/protocol/evidence/sewers-bubble-impulse.json");
  const auto vector = [](const core::JsonValue& row) {
    return core::Vec2{row.at(0).as_number(), row.at(1).as_number()};
  };
  for (const auto& test : evidence.at("cases").items()) {
    auto world = make_world();
    const auto flower = player(*world).body;
    std::vector<core::EntityId> bubbles;
    for (const auto& bubble : test.at("bubbles").items()) {
      (void)bubble;
      bubbles.push_back(spawn(*world, w::Petal::bubble, w::Rarity::mythic));
    }
    steps(*world, 5);
    const auto& samples = test.at("ownerEndpoints").items();
    const auto& before = samples.at(1);
    const auto translation = core::Vec2{3000, 3000} - vector(before.at("position"));
    world->bodies().find(flower)->position = {3000, 3000};
    const auto previous_recoil = vector(test.at("retainedVelocityBeforePop"));
    world->profile(flower)->knockback = previous_recoil;
    for (std::size_t i = 0; i < bubbles.size(); ++i) {
      world->bodies().find(bubbles[i])->position =
          vector(test.at("bubbles").at(i).at("before").at("position")) + translation;
    }
    action(*world, 1, sim::input_defend_bit);
    for (std::size_t i = 2; i < samples.size(); ++i) {
      const auto& after = samples.at(i);
      const double elapsed = (after.at("serverTimeMs").as_number() -
                              before.at("serverTimeMs").as_number()) / 1000;
      const double dt = (after.at("serverTimeMs").as_number() -
                          samples.at(i - 1).at("serverTimeMs").as_number()) / 1000;
      world->step(dt);
      // Remove fitted constant steering to isolate the recorded recoil.
      const auto expected = vector(after.at("position")) + translation -
                            vector(test.at("decayFit").at("driftVelocity")) * elapsed;
      const auto actual = world->bodies().find(flower)->position;
      const double tolerance = i == 2 ? .12 : .95;
      check((actual - expected).length() < tolerance,
            "Sewers Bubble impulse/integration tick " +
            std::to_string(after.at("tick").as_integer()));
    }
    check(std::none_of(bubbles.begin(), bubbles.end(), [&](auto id) {
            return world->bodies().find(id) != nullptr;
          }), "Every popped Bubble enters its own reload");
  }
}

void petal_projection_preserves_swept_path() {
  const auto launch = [](w::WorldInstance& world) {
    const auto petal = spawn(world, w::Petal::basic);
    world.bodies().find(petal)->position =
        world.bodies().find(player(world).body)->position + core::Vec2{200, 0};
    world.profile(petal)->orbit_velocity = {6.2, -3};
    return petal;
  };
  auto control = make_attraction_world();
  const auto control_petal = launch(*control);
  const auto previous = control->bodies().find(control_petal)->position;
  control->step(.04);
  const auto endpoint = control->bodies().find(control_petal)->position;
  const auto mob_center = endpoint - core::Vec2{10, 0};
  const auto projected = mob_center + core::Vec2{85, 0};
  // This small target lies on the artificial previous->projected line, away
  // from both the actual flight and the endpoint's radial correction segment.
  const auto decoy_center = (previous + projected) * .5;
  for (const bool reversed : {false, true}) {
    auto world = make_attraction_world();
    const auto petal = launch(*world);
    const auto target = [&](core::Vec2 position, double radius) {
      const auto mob = world->spawn_mob(w::Mob::rock, position, radius, 1000);
      world->profile(mob)->map_object = w::MapObjectKind::target_dummy;
      world->profile(mob)->damage = world->profile(mob)->armor = 0;
      return mob;
    };
    core::EntityId large, decoy;
    if (reversed) {
      decoy = target(decoy_center, 1);
      large = target(mob_center, 75);
    } else {
      large = target(mob_center, 75);
      decoy = target(decoy_center, 1);
    }
    world->step(.04);
    check(world->profile(large)->health < 1000 && near(world->profile(decoy)->health, 1000),
          "radial correction cannot create swept damage to another target in either spawn order");
    check((world->bodies().find(petal)->position - projected).length() < 1e-6 &&
              (world->profile(petal)->orbit_velocity -
               control->profile(control_petal)->orbit_velocity).length() < 1e-6,
          "a real contact projects the endpoint while preserving free-flight velocity");
  }
}

void desert_stick_sequential_summons_and_lifetime() {
  const auto summons = [](const w::WorldInstance& world) {
    std::vector<core::EntityId> result;
    for (const auto& body : world.bodies().snapshot()) {
      const auto* value = world.profile(body.id);
      if (value && value->kind == w::EntityKind::mob && value->mob == w::Mob::sandstorm &&
          value->owner == core::AccountId(1)) result.push_back(body.id);
    }
    return result;
  };
  w::Loadout loadout{};
  loadout[0] = {w::Petal::stick, w::Rarity::unique};
  auto unique = make_world(loadout);
  steps(*unique, 200);
  const auto storms = summons(*unique);
  check(storms.size() == 2, "A ready Unique Stick summons twice in ten seconds");
  for (const auto id : storms) {
    const auto* storm = unique->profile(id);
    check(storm->rarity == w::Rarity::unique &&
              near(storm->health, attribute(w::Petal::stick, w::Rarity::unique, "mob_health")) &&
              near(storm->damage, attribute(w::Petal::stick, w::Rarity::unique, "mob_damage")),
          "Unique Stick summons Unique Sandstorms with the petal's stats");
  }

  auto world = make_world();
  const auto stick = spawn(*world, w::Petal::stick, w::Rarity::legendary);
  steps(*world, 99);
  check(summons(*world).empty(), "Stick waits five seconds before its first summon");
  world->step(.05);
  auto active = summons(*world);
  check(active.size() == 1 && world->profile(stick),
        "Desert Stick summons one Sandstorm and keeps its physical petal in orbit");
  if (active.empty()) return;
  const auto first = active.front();
  const auto* value = world->profile(first);
  check(near(value->health, attribute(w::Petal::stick, w::Rarity::legendary, "mob_health")) &&
            near(value->damage, attribute(w::Petal::stick, w::Rarity::legendary, "mob_damage")),
        "allied Sandstorm health and damage use Stick attributes rather than wild mob stats");
  check(value->radius >= 72.11247 && value->radius <= 108.16873,
        "Legendary allied Sandstorm uses Common50..75 times cbrt3");
  steps(*world, 99);
  check(summons(*world).size() == 1, "Stick never emits a second summon before the next five-second cycle");
  world->step(.05);
  check(summons(*world).size() == 2, "Stick repeats activation without a four-second reload");
  steps(*world, 200);
  check(summons(*world).size() == 4 && world->profile(first),
        "one intact Stick accumulates four living Sandstorms over twenty seconds");
  steps(*world, 100);
  check(summons(*world).size() == 4 && !world->profile(first) && world->profile(stick),
        "the first Sandstorm expires twenty seconds after birth while the Stick replaces it");
  check(world->drops().empty(), "expiration of an allied summon grants no wild-mob loot");
  bool native_death = false;
  for (const auto& event : world->events()) {
    using Death = w::event::Death;
    const auto* death = event.get<Death>();
    if (death && event.entity == first &&
        death->cause == decltype(death->cause){Death::OtherCause::summon_expired}) {
      native_death = true;
    }
  }
  check(native_death, "summon expiration uses the existing native death projection");

  auto talented = make_world();
  talented->enqueue_talents(core::AccountId(1), {27, 32, 33, 34, 35, 36, 37});
  talented->step(.05);
  spawn(*talented, w::Petal::stick, w::Rarity::legendary);
  steps(*talented, 99);
  check(summons(*talented).empty(), "Reload talents do not shorten Stick's five-second activation");
  talented->step(.05);
  active = summons(*talented);
  check(active.size() == 1, "Stick still summons sequentially with Reload and Summoner talents");
  if (!active.empty()) {
    value = talented->profile(active.front());
    const double multiplier = talented->talent_stats(core::AccountId(1)).summoner;
    check(near(value->health, 2430 * multiplier) && near(value->damage, 2430),
          "Summoner increases Sandstorm health while preserving its damage");
  }
}

void stick_summons_at_petal_position() {
  const auto summons = [](const w::WorldInstance& world) {
    std::vector<core::EntityId> result;
    for (const auto& body : world.bodies().snapshot()) {
      const auto* value = world.profile(body.id);
      if (value && value->kind == w::EntityKind::mob && value->mob == w::Mob::sandstorm &&
          value->owner == core::AccountId(1)) result.push_back(body.id);
    }
    return result;
  };
  const auto summon_event_position = [](const w::WorldInstance& world, core::EntityId entity) {
    for (const auto& event : world.events()) {
      const auto* summoned = event.get<w::event::PetalSummon>();
      if (summoned && event.entity == entity) return event.position;
    }
    return core::Vec2{};
  };

  // Large Eternal Sandstorm overlapping the flower and prior Sandstorms must
  // still spawn at the Stick petal's exact position (including when extended).
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::stick, w::Rarity::eternal};
    auto world = make_world(loadout);
    auto rules = world->combat_rules();
    // Advance phase to pi (directly left of the flower) at t = 5s.
    rules.orbit_speed = std::numbers::pi / 5.0;
    world->set_combat_rules(rules);
    const auto stick = world->petal_states().front().entity;
    action(*world, 1, sim::input_attack_bit);
    // make_world already ran one 0.05s step, so 98 more steps reach 4.95s.
    steps(*world, 98);
    check(summons(*world).empty(), "Eternal Stick waits five seconds before summoning");
    action(*world, 2, sim::input_attack_bit);
    world->step(.05);
    const auto first_batch = summons(*world);
    check(first_batch.size() == 1, "Eternal Stick spawns its first Sandstorm at five seconds");
    if (!first_batch.empty()) {
      const auto first = first_batch.front();
      const auto stick_pos = world->bodies().find(stick)->position;
      const auto storm_pos = world->bodies().find(first)->position;
      const auto owner_pos = world->bodies().find(player(*world).body)->position;
      check(stick_pos.x < owner_pos.x - 50 &&
                (storm_pos - stick_pos).length() < 1e-6 &&
                (summon_event_position(*world, first) - stick_pos).length() < 1e-6,
            "Eternal Stick spawns its Sandstorm at the Stick petal position");
    }
    // Second summon while overlapping the existing Sandstorm and flower (100 steps = +5.00s).
    steps(*world, 99);
    world->step(.05);
    const auto second_batch = summons(*world);
    check(second_batch.size() == 2, "Eternal Stick spawns a second Sandstorm at ten seconds");
    if (second_batch.size() == 2) {
      const auto second = second_batch.back();
      const auto stick_pos = world->bodies().find(stick)->position;
      const auto storm_pos = world->bodies().find(second)->position;
      check((storm_pos - stick_pos).length() < 1e-6,
            "subsequent Sandstorms spawn at the Stick position without body-avoidance displacement");
    }
  }

  // When Stick orbits a Moon away from the flower, the Sandstorm spawns at the
  // Stick around the Moon rather than beside the flower.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::moon, w::Rarity::legendary};
    loadout[1] = {w::Petal::stick, w::Rarity::legendary};
    auto world = make_world(loadout);
    steps(*world, 5);
    core::EntityId moon, stick;
    for (const auto& state : world->petal_states()) {
      if (state.kind == w::Petal::moon) moon = state.entity;
      if (state.kind == w::Petal::stick) stick = state.entity;
    }
    check(moon.valid() && stick.valid(), "Moon and Stick materialize together");
    if (moon.valid() && stick.valid()) {
      world->bodies().find(moon)->position = {3400, 3000};
      world->bodies().find(stick)->position = {3400, 3200};
      std::vector<core::EntityId> active;
      for (unsigned i = 0; i < 120 && active.empty(); ++i) {
        world->step(.05);
        active = summons(*world);
      }
      check(active.size() == 1, "Moon-anchored Stick summons a Sandstorm");
      if (!active.empty()) {
        const auto stick_pos = world->bodies().find(stick)->position;
        const auto storm_pos = world->bodies().find(active.front())->position;
        const auto owner_pos = world->bodies().find(player(*world).body)->position;
        check((stick_pos - owner_pos).length() > 250 &&
                  (storm_pos - stick_pos).length() < 1e-6,
              "Moon-anchored Stick spawns Sandstorm at the Stick position around Moon");
      }
    }
  }

  // If the orbiting Stick pokes inside a wall, clamp along the wall next to the
  // Stick without spawning inside blocked geometry or flinging to +x.
  {
    auto walled = w::GardenMap::load_from_text(R"({
      "schema":"world.compiled-map/1","mapId":"stick-wall","source":{"sha256":"test"},
      "grid":{"width":100,"height":100,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "spawn":[3000,3000],
      "collision":[[[2800,2600],[2960,2600],[2960,3400],[2800,3400]]],
      "spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":2980,"y":2900,"width":200,"height":200,"center":[3000,3000],
                      "shape":{"kind":"rectangle","points":[[2980,2900],[3180,2900],[3180,3100],[2980,3100]]}}]
    })");
    w::Loadout loadout{};
    loadout[0] = {w::Petal::stick, w::Rarity::legendary};
    auto world =
        std::make_unique<w::WorldInstance>(core::WorldInstanceId(92), std::move(walled), 7, catalog());
    world->enqueue_loadout(core::AccountId(1), loadout);
    world->enqueue_level(core::AccountId(1), 55);
    world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world->enqueue_fixture("empty");
    world->step(.05);
    auto rules = world->combat_rules();
    rules.orbit_speed = std::numbers::pi / 5.0;
    world->set_combat_rules(rules);
    world->bodies().find(player(*world).body)->position = {3000, 3000};
    world->profile(player(*world).body)->previous_position = {3000, 3000};
    action(*world, 1, sim::input_attack_bit);
    std::vector<core::EntityId> active;
    for (unsigned i = 0; i < 120 && active.empty(); ++i) {
      world->step(.05);
      active = summons(*world);
    }
    check(active.size() == 1, "Stick poking into a wall still summons a Sandstorm");
    if (!active.empty()) {
      const auto storm_pos = world->bodies().find(active.front())->position;
      const auto radius = world->profile(active.front())->radius;
      check(!world->map().mob_blocked(storm_pos, radius) &&
                world->map().reachable(storm_pos, w::GardenMap::mob_wall_radius(radius)) &&
                storm_pos.x >= 2985 - 1e-3 && storm_pos.x <= 3000 + 1e-3 &&
                std::abs(storm_pos.y - 3000) < 10,
            "walled Stick clamps Sandstorm cleanly to the playable wall face beside the Stick");
    }
  }
}

void factory_clay_travel_radius() {
  for (unsigned rarity_index = 0; rarity_index < 10; ++rarity_index) {
    const auto rarity = static_cast<w::Rarity>(rarity_index);
    const auto& damage_range = *catalog()->petal(w::Petal::clay).rarities[rarity]->damage_range;
    auto world = make_world();
    const auto clay = spawn(*world, w::Petal::clay, rarity);
    const auto flower = player(*world).body;
    check(near(world->profile(clay)->damage, damage_range.front()),
          "Clay starts at its rarity's damage_range minimum");
    steps(*world, 20);
    check(near(world->profile(clay)->radius, 5) &&
              near(world->profile(clay)->damage, damage_range.front()),
          "Clay's own orbit does not charge radius or damage while the flower is stationary");

    auto previous_endpoint = world->bodies().find(flower)->position;
    double distance = 0;
    world->enqueue_input(core::ConnectionId(1), player(*world).life,
                         {1, sim::input_baseline_bit, 0, 1000, 255, 1});
    for (unsigned tick = 0; tick < 95; ++tick) {
      const auto before = world->bodies().find(flower)->position;
      distance += (before - previous_endpoint).length();
      previous_endpoint = before;
      world->step(.05);
      const auto* value = world->profile(clay);
      const auto view = world->view(clay);
      const double expected_radius = std::min(30.0, 5 + .025 * distance);
      const double progress = std::clamp((expected_radius - 5) / 25, 0.0, 1.0);
      const double expected_damage = damage_range.front() +
          (damage_range.back() - damage_range.front()) * progress;
      check(value && near(value->radius, expected_radius) &&
                near(value->display_radius, expected_radius) && view &&
                near(view->collision_radius, expected_radius) && near(view->radius, expected_radius),
            "Clay uses the preceding flower interval for collision and native display size");
      check(value && near(value->damage, expected_damage),
            "Clay damage grows linearly with its radius progress at every rarity");
    }
    check(near(world->profile(clay)->radius, 30),
          "Clay reaches radius30 after one thousand world units and retains its cap");
    check(near(world->profile(clay)->damage, damage_range.back()),
          "Clay reaches its rarity's damage_range maximum at the radius cap");
    action(*world, 2, 0);
    steps(*world, 40);
    world->profile(clay)->health = 0;
    world->step(.05);
    check(!world->bodies().find(clay), "a depleted Clay recharges through the normal petal lifecycle");
    steps(*world, 50);
    bool fresh_clay = false;
    for (const auto& state : world->petal_states()) {
      const auto* value = world->profile(state.entity);
      if (value && value->petal == w::Petal::clay) {
        fresh_clay = value->radius < 5.001 && value->display_radius == value->radius &&
                     near(value->damage, damage_range.front());
      }
    }
    check(fresh_clay, "a recharged Clay resets to radius5 and its rarity's minimum damage");
  }
}

void factory_missile_recorded_motion() {
  const auto fixture = core::load_json(
      std::string(WORLD_SOURCE_ROOT) + "/docs/protocol/fixtures/factory-petal-motion.json");
  for (const auto& sample : fixture.at("samples").items()) {
    auto world = make_world();
    const bool mecha = sample.at("type").as_number() == 95;
    const auto& points = sample.at("states").items();
    const auto position = [](const auto& point) {
      return core::Vec2{point.at(2).as_number(), point.at(3).as_number()};
    };
    const auto time = [](const auto& point) { return point.at(1).as_number(); };
    const double angle = points[0].at(4).as_number() * std::numbers::pi * 2 / 65536;
    const core::Vec2 heading{std::cos(angle), std::sin(angle)};
    const auto translation = core::Vec2{4300, 4300} - position(points[1]);
    const double initial_dt = (time(points[1]) - time(points[0])) / 1000;
    const double decay = std::pow(.992, initial_dt * 1000);
    const double kernel = .125 * (1 - decay);
    const auto projectile = world->spawn_entity(w::EntityKind::projectile, "recorded-shot",
        position(points[1]) + translation, mecha ? 11 : 10, 1000);
    auto* value = world->profile(projectile);
    value->petal = mecha ? w::Petal::mecha_missile : w::Petal::missile;
    value->owner = core::AccountId(1);
    value->owner_life = player(*world).life;
    value->projectile_age = initial_dt;
    value->projectile_heading = heading;
    value->lifetime = 10;
    if (mecha) {
      value->velocity = (position(points[1]) - position(points[0])) * (decay / kernel);
      value->petal_projectile_acceleration = 4000;
    } else {
      value->projectile_cruise_speed = 600;
      value->petal_projectile_inertia =
          (position(points[1]) - position(points[0]) - heading * (600 * initial_dt)) *
          (decay / kernel);
      value->velocity = heading * 600 + value->petal_projectile_inertia;
    }
    for (std::size_t index = 2; index < points.size(); ++index) {
      world->step((time(points[index]) - time(points[index - 1])) / 1000);
      const auto* body = world->bodies().find(projectile);
      check(body && (body->position - position(points[index]) - translation).length() < .1,
            "Factory shot motion follows recorded variable-step endpoints within wire precision");
      if (!mecha && body) {
        check((body->facing - heading).length() < 1e-9,
              "ordinary Missile keeps its launch angle while its inherited velocity decays");
      }
    }
  }
  for (const auto kind : {w::Petal::missile, w::Petal::mecha_missile}) {
    auto world = make_world();
    const auto projectile = spawn(*world, kind, w::Rarity::mythic);
    steps(*world, 12);
    auto inherited = make_world();
    const auto inertial_projectile = spawn(*inherited, kind, w::Rarity::mythic);
    steps(*inherited, 12);
    const core::Vec2 extra_velocity{.25, -.4};
    inherited->profile(inertial_projectile)->orbit_velocity += extra_velocity;
    action(*world, 1, sim::input_attack_bit);
    action(*inherited, 1, sim::input_attack_bit);
    world->step(.05);
    inherited->step(.05);
    const double launch_decay = std::pow(.992, 50);
    check((inherited->bodies().find(inertial_projectile)->position -
               world->bodies().find(projectile)->position -
               extra_velocity * (125 * (1 - launch_decay))).length() < 1e-6 &&
              (inherited->profile(inertial_projectile)->velocity -
               world->profile(projectile)->velocity -
               extra_velocity * (1000 * launch_decay)).length() < 1e-6,
          "same-body Missile launch carries prior orbit velocity into damped flight");
    const double lifetime = kind == w::Petal::missile ? 1.5 : 3;
    check(world->profile(projectile) &&
              world->profile(projectile)->kind == w::EntityKind::projectile &&
              near(world->profile(projectile)->lifetime, lifetime),
          "Factory shot TTL starts at release after the launch interval");
    action(*world, 2, 0);
    steps(*world, static_cast<unsigned>(lifetime / .05) - 1);
    check(world->profile(projectile) != nullptr,
          "Factory shot remains live through the last interval before its measured TTL");
    world->step(.05);
    check(!world->profile(projectile), "Factory shot expires at ordinary1.5 or Mecha3 seconds");
  }
}

void factory_laser_native_beam() {
  auto world = make_world();
  auto rules = world->combat_rules();
  rules.orbit_speed = .000001;
  world->set_combat_rules(rules);
  const auto laser = spawn(*world, w::Petal::laser, w::Rarity::common);
  world->bodies().find(laser)->position =
      world->bodies().find(player(*world).body)->position + core::Vec2{65, 0};
  const auto start = world->bodies().find(laser)->position;
  const auto dummy = [&](core::Vec2 offset) {
    const auto id = world->spawn_mob(w::Mob::rock, start + offset, 5, 1000000);
    auto* value = world->profile(id);
    value->damage = 0;
    value->armor = 1e9;
    value->evasion = 1;
    return id;
  };
  const auto near_target = dummy({100, 0});
  const auto far_target = dummy({350, 0});
  const auto edge_target = dummy({619, 0});
  const auto past_end = dummy({630, 0});
  const auto off_axis = dummy({200, 8});
  world->profile(laser)->health = world->profile(laser)->max_health * .5;
  world->step(.05);
  const double expected = attribute(w::Petal::laser, w::Rarity::common,
                                    "damage_per_second_lightning") * .05;
  for (const auto id : {near_target, far_target, edge_target}) {
    check(near(world->profile(id)->health, 1000000 - expected),
          "native Laser hits every body along its finite beam with a full frozen lightning rate");
  }
  check(near(world->profile(past_end)->health, 1000000) &&
            near(world->profile(off_axis)->health, 1000000),
        "native Laser respects its emitter offset, 600-unit length and local collision half-width");
  world->profile(laser)->health = 0;
  world->step(.05);
  check(near(world->profile(near_target)->health, 1000000 - expected),
        "a broken Laser ceases emitting immediately");

  auto moving = make_world();
  const auto moving_laser = spawn(*moving, w::Petal::laser);
  const auto flower = player(*moving).body;
  const auto flower_before = moving->bodies().find(flower)->position;
  moving->bodies().find(moving_laser)->position = flower_before + core::Vec2{0, 65};
  moving->profile(moving_laser)->orbit_velocity = {};
  moving->enqueue_input(core::ConnectionId(1), player(*moving).life,
      {1, sim::input_baseline_bit, 0, 1000, 255, 1});
  moving->step(.05);
  check((moving->bodies().find(moving_laser)->facing - core::Vec2{0, 1}).length() < 1e-9 &&
            (moving->bodies().find(flower)->position - flower_before).length() > 0,
        "moving Laser orientation uses the preceding flower/petal radial vector");
}

void honey_ground_lure() {
  auto world = make_world();
  const auto honey = spawn(*world, w::Petal::honey, w::Rarity::rare);
  steps(*world, 12);
  check(world->profile(honey) && world->profile(honey)->orbit,
        "Honey remains in orbit until either action button is held");
  action(*world, 1, sim::input_attack_bit);
  world->step(.05);
  check(world->profile(honey) && !world->profile(honey)->orbit &&
            world->profile(honey)->knockback.length() > 1000,
        "activated Honey throws radially outward as the native ground petal entity");
  if (!world->bodies().find(honey)) return;
  const auto launch = world->bodies().find(honey)->position;
  action(*world, 2, 0);
  steps(*world, 30);
  const auto ground = world->bodies().find(honey)->position;
  check((ground - launch).length() > 150,
        "thrown Honey glides outward like Web before settling");
  world->bodies().find(player(*world).body)->position = ground + core::Vec2{600, 0};
  const auto ant = world->spawn_mob_from_catalog(w::Mob::ant_worker, w::Rarity::common,
                                                  ground + core::Vec2{0, 180});
  world->profile(ant)->damage = 0;
  steps(*world, 15);
  check((world->bodies().find(honey)->position - ground).length() < 1.0,
        "settled Honey stays on the ground when the flower moves away");
  check((world->bodies().find(ant)->position - ground).length() < 170,
        "an eligible mob approaches the ground Honey rather than its distant owner");
  world->profile(ant)->damage = 100000;
  world->bodies().find(ant)->position = world->bodies().find(honey)->position;
  world->step(.05);
  check(!world->bodies().find(honey),
        "an attracted mob consumes ground Honey through normal contact damage");
}

void honey_slot_lifecycle() {
  for (const auto button : {sim::input_attack_bit, sim::input_defend_bit}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::honey, w::Rarity::rare};
    auto world = make_world(loadout);
    const auto life = player(*world).life;
    const auto honey = world->petal_states().front().entity;
    steps(*world, 12);
    action(*world, 1, button);
    world->step(.05);
    check(world->profile(honey) && !world->profile(honey)->orbit,
          "either action button places the equipped Honey on the ground");
    if (!world->profile(honey)) continue;
    world->profile(honey)->health = world->profile(honey)->max_health * .5;
    steps(*world, 50);
    const auto status = world->petal_slot_status(life)[0];
    const auto state = world->petal_states().front();
    check(status.petals[0] == honey && near(status.health_fraction, .5) &&
              near(status.recharge_progress, 1) && !state.entity.valid() &&
              near(state.reload_remaining, 0),
          "living ground Honey keeps its native slot charged and linked to its durability");

    action(*world, 2, 0);
    world->profile(honey)->health = 0;
    world->step(.05);
    const double reload = state.reload_seconds * world->player_stats(life).reload_multiplier;
    check(!world->profile(honey) &&
              near(world->petal_states().front().reload_remaining, reload) &&
              near(world->petal_slot_status(life)[0].recharge_progress, 0),
          "destroying ground Honey starts its full recharge at the time of destruction");
    const auto reload_steps = static_cast<unsigned>(std::lround(reload / .05));
    steps(*world, reload_steps - 1);
    check(!world->petal_states().front().entity.valid(),
          "Honey cannot return before the complete destruction cooldown");
    world->step(.05);
    const auto replacement = world->petal_states().front().entity;
    check(world->profile(replacement) && world->profile(replacement)->orbit &&
              near(world->petal_slot_status(life)[0].recharge_progress, 1),
          "a full recharge restores Honey to orbit in the charged state");
    if (!world->profile(replacement)) continue;
    steps(*world, 10);
    action(*world, 3, button);
    world->step(.05);
    check(world->profile(replacement) && !world->profile(replacement)->orbit,
          "recharged Honey can be placed again");
    world->enqueue_loadout(core::AccountId(1), {});
    world->step(.05);
    check(!world->profile(replacement) && world->petal_states().empty(),
          "unequipping Honey also removes its ground entity");

    world = make_world(loadout);
    const auto suppressed = world->petal_states().front().entity;
    action(*world, 1, button);
    steps(*world, 12);
    check(world->profile(suppressed) && !world->profile(suppressed)->orbit,
          "the suppression fixture has a placed Honey");
    world->profile(player(*world).body)->status.burrow_until = world->elapsed() + 1;
    world->step(.05);
    check(!world->profile(suppressed) &&
              !world->petal_slot_status(player(*world).life)[0].petals[0].valid(),
          "suppressing Honey clears its ground entity and native slot link");
  }
}
}  // namespace

int main() {
  recorded_summon_radii();
  summons_use_selected_catalog();
  egg_summons_hold_slots_until_death();
  egg_hatchlings_start_at_shell_position_and_collide();
  hatched_eggs_release_orbit_positions();
  egg_spacing_handles_swap_and_yin_yang();
  egg_spacing_updates_with_rotation();
  equipment_and_talent_changes_preserve_phase();
  duplicator_single_petals_use_separate_orbit_positions();
  simultaneous_buttons_activate_petals();
  summon_cleanup_follows_equipped_slots();
  mimic_reconfiguration_removes_its_summons();
  removed_egg_copies_clear_their_hatchlings();
  psionic_disabling_clears_summons_without_hatching_shells();
  summoned_mob_deaths_do_not_roll_loot();
  leaf_rate_and_owner();
  amulet_heals_at_full_health();
  continuous_healing_requires_first_recharge();
  basil_passive_healing_recipients();
  monstera_ground_healing();
  ankh_teleport_mechanics();
  disc_collision_damage_resistance();
  yucca_stance_and_cooldown();
  blood_stinger_spawn_cost();
  starfish_faces_outward();
  starfish_threshold_and_recharge();
  fang_waits_for_a_hit();
  unstackable_selection_and_recharge();
  disabling_resets_petals_without_break_effects();
  nonextending_attack_petals();
  special_orbits();
  orb_activation_and_projectile_radius();
  healing_activation_and_attack_radius();
  root_accumulation_and_cog_steps();
  powder_cap_and_compass_tracking();
  ability_queries_preserve_magnet_timing_and_powder_edges();
  shell_shield_and_shovel_burrow();
  shovel_preserves_decorative_petals();
  shovel_preserves_equipped_health_and_healing();
  orange_defense_and_attraction();
  defensive_petals_and_moving_shell();
  uranium_rate_and_activation();
  uranium_ground_lifecycle();
  uranium_owner_groups_and_poison_talent();
  uranium_deploys_before_shovel();
  natural_petal_attraction();
  fang_petal_attraction();
  petal_attraction_uses_orbit_target();
  structures_do_not_attract_petals();
  recorded_attraction_motion();
  sewers_moving_orbit();
  sewers_attraction_motion();
  desert_recorded_physics_motion();
  sewers_bubble_trajectory();
  petal_projection_preserves_swept_path();
  desert_stick_sequential_summons_and_lifetime();
  stick_summons_at_petal_position();
  factory_clay_travel_radius();
  factory_missile_recorded_motion();
  factory_laser_native_beam();
  honey_ground_lure();
  honey_slot_lifecycle();
  if (failures) return 1;
  std::cout << "petal recording behavior tests passed\n";
}
