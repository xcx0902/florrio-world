#include "sim/player_input.hpp"
#include "world/world_event_debug.hpp"
#include "world/garden_map.hpp"
#include "world/world_instance.hpp"
#include "test_world.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <numbers>
#include <set>
#include <stdexcept>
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
      core::WorldInstanceId(1),
      w::GardenMap::load(std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/garden.compiled.json"), 42,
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
core::EntityId entity_named(const w::WorldInstance& instance, w::EntityKind kind,
                            const std::string& name) {
  for (const auto& entity : instance.visible_entities()) {
    if (entity.kind == kind && entity.name == name) {
      return entity.id;
    }
  }
  return {};
}
std::size_t events(const w::WorldInstance& instance, const std::string& type,
                   core::EntityId entity = {}) {
  return static_cast<std::size_t>(
      std::count_if(instance.events().begin(), instance.events().end(), [&](const auto& event) {
        return world_event_name(event) == type && (!entity.valid() || event.entity == entity);
      }));
}
void step(w::WorldInstance& instance, unsigned count) {
  for (unsigned index = 0; index < count; ++index) {
    instance.step(0.05);
  }
}
void action(w::WorldInstance& instance, std::uint32_t sequence, std::uint8_t buttons,
            double angle = 0, double distance = 0) {
  const auto accepted = instance.enqueue_input(core::ConnectionId(1), player(instance).life,
                                               {sequence, buttons, angle, distance, 255, 1});
  check(accepted, "finite controller input is queued");
  instance.step(0.05);
}

void catalog_enum_rarity_lifecycle() {
  auto instance = make_world();
  const auto& missile_rules =
      *content_catalog()->petal(w::Petal::missile).rarities[w::Rarity::rare];
  const auto life = player(*instance).life;
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto missile = instance->spawn_petal_from_catalog(
      life, w::Petal::missile, w::Rarity::rare, start, 65, 0);
  const auto mob = instance->spawn_mob_from_catalog(
      w::Mob::rock, w::Rarity::epic, start + core::Vec2{1000, 1000});
  const auto drop = instance->spawn_drop(
      w::Petal::magic_leaf, w::Rarity::super, start + core::Vec2{1000, 0});
  check(instance->view(missile)->petal == w::Petal::missile &&
            instance->view(missile)->rarity == w::Rarity::rare &&
            instance->view(mob)->mob == w::Mob::rock &&
            instance->view(mob)->rarity == w::Rarity::epic,
        "catalog spawns project the selected enum identities and rarities");
  check(instance->view(drop)->petal == w::Petal::magic_leaf &&
            instance->view(drop)->rarity == w::Rarity::super &&
            instance->drops().back().kind == w::Petal::magic_leaf,
        "drop identity is independent of the duplicate Leaf display name");

  action(*instance, 1, sim::input_baseline_bit | sim::input_attack_bit);
  step(*instance, static_cast<unsigned>(
      std::ceil(missile_rules.activation_seconds.value_or(0) / .05)));
  bool launched{};
  for (const auto& entity : instance->visible_entities()) {
    launched |= entity.kind == w::EntityKind::projectile &&
                entity.petal == w::Petal::missile && entity.rarity == w::Rarity::rare;
  }
  check(launched && instance->view(missile)->kind == w::EntityKind::projectile,
        "launch preserves the petal entity, enum and rarity in the projectile");

  action(*instance, 2, sim::input_baseline_bit);
  check(instance->view(missile)->kind == w::EntityKind::projectile &&
            events(*instance, "petal-recharged") == 0,
        "a higher-rarity missile waits for its inherited recharge duration");
  step(*instance, static_cast<unsigned>(
      std::ceil(missile_rules.reload_seconds.value_or(0) / .05)));
  bool recharged{};
  for (const auto& entity : instance->visible_entities()) {
    recharged |= entity.kind == w::EntityKind::petal &&
                 entity.petal == w::Petal::missile && entity.rarity == w::Rarity::rare &&
                 entity.id != missile;
  }
  check(recharged, "recharge retains the selected rarity in the replacement petal");
}

void collision_death_recharge_and_pickup() {
  auto instance = make_world();
  const auto life = player(*instance).life;
  const auto body_id = player(*instance).body;
  const auto position = instance->bodies().find(body_id)->position;
  std::set<core::EntityId> original_petals;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind == w::EntityKind::petal) original_petals.insert(entity.id);
  }
  core::EntityId old_petal;
  const auto target = instance->spawn_mob(w::Mob::rock, position + core::Vec2{45, 0}, 35, 30);
  instance->step(0.05);
  check(!instance->bodies().find(target), "real body/petal contacts kill the target");
  check(events(*instance, "death", target) == 1, "simultaneous contacts settle one death");
  check(instance->drops().size() == 1, "one mob death creates one drop");
  bool traced{};
  bool body_contact{};
  for (const auto& event : instance->events()) {
    const auto* health = event.get<w::event::HealthChange>();
    if (health && event.entity == target && health->delta < 0) {
      const auto& [entity, account, owner_life] = health->hit.source;
      const bool petal_contact = health->hit.cause == w::DamageCause::petal_contact;
      if (petal_contact && original_petals.contains(entity)) {
        old_petal = entity;
      }
      traced |= petal_contact && entity == old_petal &&
                account == core::AccountId(1) && owner_life == life &&
                event.tick == instance->tick();
      body_contact |= health->hit.cause == w::DamageCause::body_contact;
    }
  }
  check(traced && body_contact,
        "the same mob can receive body and petal damage with exact attacker/cause/life/tick");
  check(old_petal.valid() && !instance->bodies().find(old_petal),
        "contact breaks the colliding Basic petal");
  step(*instance, 52);
  bool recharged{};
  for (const auto& entity : instance->visible_entities()) {
    recharged |= entity.kind == w::EntityKind::petal && !original_petals.contains(entity.id);
  }
  check(recharged,
        "recharge materializes a fresh generational entity");
  check(events(*instance, "death", target) == 1 && instance->drops().size() == 1,
        "later snapshots cannot settle the old death or drop twice");
  std::set<std::string> committed;
  unsigned attempts{};
  instance->set_pickup_handler([&](core::AccountId account, const w::DroppedItem& drop) {
    ++attempts;
    check(account == core::AccountId(1) && drop.kind == w::Petal::rock && drop.count == 1,
          "pickup uses the Rock drop from the defeated Rock's catalog");
    return committed.insert(drop.key).second;
  });
  instance->step(0.05);
  // Knockback moved the body away from the drop; approach with real commands.
  for (std::uint32_t sequence = 1; !instance->drops().empty() && sequence < 30; ++sequence) {
    action(*instance, sequence, sim::input_baseline_bit, 0, 100);
  }
  check(instance->drops().empty() && attempts == 1 && committed.size() == 1,
        "approach commits the drop exactly once before removal");
  step(*instance, 40);
  check(attempts == 1 && events(*instance, "pickup") == 1,
        "remaining near the committed drop does not call the transaction again");
}

void centipede_body_rewards() {
  for (const auto [head_kind, body_kind] :
       {std::pair{w::Mob::centipede, w::Mob::centipede_body},
        std::pair{w::Mob::centipede_evil, w::Mob::centipede_evil_body},
        std::pair{w::Mob::centipede_desert, w::Mob::centipede_desert_body},
        std::pair{w::Mob::centipede_hel, w::Mob::centipede_hel_body}}) {
    auto content = std::make_shared<w::WorldCatalog>(*content_catalog());
    auto& definition = const_cast<w::MobDefinition&>(content->mob(head_kind));
    definition.rarities[w::Rarity::rare]->exp = 137;
    for (auto& loot : definition.drops) {
      for (auto& row : loot.chances) {
        row.fill(0);
        row[w::client_rarity(w::Rarity::common)] = 1;
      }
    }
    auto map = w::GardenMap::load_from_text(R"({
      "schema":"world.compiled-map/1","mapId":"garden","source":{"sha256":"centipede-rewards"},
      "grid":{"width":128,"height":128,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "spawn":[512,512],"collision":[],"spawnAreas":[],
      "checkpoints":[],"warps":[],"respawnAreas":[]})");
    w::WorldInstance instance(core::WorldInstanceId(1), std::move(map), 42, content);
    instance.enqueue_loadout(core::AccountId(1), {});
    instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    instance.step(.05);
    std::vector<w::MobDefeat> defeats;
    instance.set_mob_defeat_handler([&](const auto& defeat) {
      defeats.push_back(defeat);
      return true;
    });
    instance.set_base_drop_multiplier_handler([] { return 3u; });
    instance.set_drop_multiplier_handler([](auto) { return 2u; });
    const auto head = instance.spawn_mob_from_catalog(head_kind, w::Rarity::rare, {4096, 4096});
    std::vector<core::EntityId> chain{head};
    while (chain.size() < 10) {
      const auto entities = instance.visible_entities();
      const auto follower = std::find_if(entities.begin(), entities.end(), [&](const auto& entity) {
        return entity.mob == body_kind && entity.segment_leader == chain.back();
      });
      if (follower == entities.end()) break;
      chain.push_back(follower->id);
    }
    check(chain.size() == 10, "the reward fixture contains one complete Centipede chain");
    if (chain.size() != 10) continue;
    unsigned kills{};
    for (const auto target : {chain[4], chain[5], head}) {
      const auto position = instance.bodies().find(target)->position;
      instance.profile(target)->health = instance.profile(target)->max_health = 1;
      instance.profile(target)->armor = 0;
      const auto shot = instance.spawn_entity(w::EntityKind::projectile, "Reward test", position,
                                               1, 1, core::AccountId(1), player(instance).life);
      instance.profile(shot)->damage = 10;
      instance.profile(shot)->lifetime = instance.elapsed() + 1;
      instance.step(.05);
      ++kills;
      check(!instance.profile(target) && events(instance, "death", target) == 1,
            "a projectile settles one Centipede segment death");
      if (target == chain[4]) {
        check(instance.view(chain[5]) && !instance.view(chain[5])->segment_leader.valid(),
              "destroying the middle segment promotes its successor before rewarding it");
      }
      check(defeats.size() == kills && defeats.back().kind ==
                (target == head ? head_kind : body_kind) &&
                defeats.back().experience == 137,
            "original and promoted Centipede bodies keep their own defeat ID and head XP");
      std::uint64_t quantity{};
      for (const auto& drop : instance.drops()) {
        check(drop.owner == player(instance).account && drop.rarity == w::Rarity::common &&
                  std::any_of(definition.drops.begin(), definition.drops.end(),
                              [&](const auto& loot) { return loot.petal == drop.kind; }),
              "Centipede body rewards use the correct variant's private loot table");
        quantity += drop.count;
      }
      check(quantity == kills * definition.drops.size() * 6,
            "each Centipede segment independently rolls head loot with base and personal Bonus");
    }
    step(instance, 2);
    check(defeats.size() == 3, "later ticks cannot repeat Centipede segment rewards");
  }
}

void petals_follow_all_movement() {
  for (const double dt : {0.01, 0.05}) {
    auto instance = make_world();
    instance->enqueue_loadout(core::AccountId(1), {});
    instance->step(dt);
    const auto life = player(*instance).life;
    const auto flower = player(*instance).body;
    const auto start = instance->bodies().find(flower)->position;
    std::vector<core::EntityId> petals;
    for (const auto kind : {w::Petal::basic, w::Petal::rose, w::Petal::iris}) {
      petals.push_back(instance->spawn_petal_from_catalog(
          life, kind, w::Rarity::common, start, 65, static_cast<double>(petals.size()) * 2));
    }
    for (int index = 0; index < static_cast<int>(1 / dt); ++index) instance->step(dt);
    std::uint32_t sequence = 1;
    for (const auto displacement : {core::Vec2{460, 0}, core::Vec2{3000, -2000},
                                    core::Vec2{-2500, 1500}}) {
      std::vector<core::Vec2> before;
      for (const auto petal : petals) before.push_back(instance->bodies().find(petal)->position);
      instance->bodies().find(flower)->position += displacement;
      const auto destination = instance->bodies().find(flower)->position;
      instance->step(dt);
      for (std::size_t index = 0; index < petals.size(); ++index) {
        const auto position = instance->bodies().find(petals[index])->position;
        check(position.finite() && (position - before[index]).length() < displacement.length() / 2,
              "teleporting the owner preserves continuous spring motion instead of snapping petals");
      }
      for (int index = 1; index < static_cast<int>(0.5 / dt); ++index) instance->step(dt);
      for (std::size_t index = 0; index < petals.size(); ++index) {
        check((instance->bodies().find(petals[index])->position - destination).length() <
                  (before[index] - destination).length(),
              "every orbiting petal makes progress toward a teleported owner within half a second");
      }
      // Saturated spring acceleration retains inertia. Crossing several thousand
      // units takes travel time, followed by settling back onto the moving orbit.
      for (int index = 0; index < static_cast<int>(1.5 / dt); ++index) instance->step(dt);
      const auto position = instance->bodies().find(flower)->position;
      for (const auto petal : petals) {
        check((instance->bodies().find(petal)->position - position).length() < 180,
              "all orbiting petal abilities settle near the owner after sufficient travel time");
      }
    }
    for (const auto stance : {static_cast<int>(sim::input_baseline_bit),
                              sim::input_baseline_bit | sim::input_attack_bit,
                              sim::input_baseline_bit | sim::input_defend_bit}) {
      for (int index = 0; index < static_cast<int>(0.5 / dt); ++index) {
        instance->enqueue_input(core::ConnectionId(1), life,
            {sequence++, static_cast<std::uint8_t>(stance), 0, 100, 255, 1});
        instance->step(dt);
      }
      for (const auto petal : petals) {
        check((instance->bodies().find(petal)->position -
               instance->bodies().find(flower)->position).length() < 180,
              "petals keep up with movement in neutral, attack and defend stances");
      }
    }
  }
}

void depleted_petal_recharge() {
  for (const double health : {0.0, -5.0}) {
    auto instance = make_world();
    const auto life = player(*instance).life;
    const auto start = instance->bodies().find(player(*instance).body)->position;
    const auto missile = instance->spawn_petal_from_catalog(
        life, w::Petal::missile, w::Rarity::common, start, 65, 0);
    step(*instance, 12);
    instance->profile(missile)->health = health;
    action(*instance, 1, sim::input_baseline_bit | sim::input_attack_bit);
    check(!instance->bodies().find(missile) && events(*instance, "petal-broken", missile) == 1,
          "zero and negative health immediately remove the depleted petal");
    check(events(*instance, "projectile-launched") == 0,
          "a depleted petal enters recharge before it can activate");
    const auto slots = instance->petal_states();
    const auto slot = std::find_if(slots.begin(), slots.end(), [](const auto& value) {
      return value.kind == w::Petal::missile;
    });
    check(slot != slots.end() && !slot->entity.valid() && slot->reload_remaining > 0,
          "a depleted petal starts its reload immediately");
    action(*instance, 2, sim::input_baseline_bit);
    step(*instance, 45);
    const auto replacement = entity_named(*instance, w::EntityKind::petal, "Missile");
    check(replacement.valid() && replacement != missile &&
              instance->profile(replacement)->health == instance->profile(replacement)->max_health,
          "a depleted petal recharges as a fresh full-health entity");
  }

  auto instance = make_world();
  const auto start = instance->bodies().find(player(*instance).body)->position;
  const auto broccoli = instance->spawn_petal_from_catalog(
      player(*instance).life, w::Petal::broccoli, w::Rarity::common, start, 65, 0);
  instance->profile(broccoli)->health = -1;
  step(*instance, 2);
  check(!instance->bodies().find(broccoli) && events(*instance, "petal-explode", broccoli) == 1 &&
            events(*instance, "petal-broken", broccoli) == 1,
        "early depletion preserves the petal's death ability exactly once");
}

void inherited_petal_recharge() {
  for (const auto item : {w::LoadoutPetal{w::Petal::basic, w::Rarity::unusual},
                          w::LoadoutPetal{w::Petal::sawblade, w::Rarity::common},
                          w::LoadoutPetal{w::Petal::sawblade, w::Rarity::mythic},
                          w::LoadoutPetal{w::Petal::sawblade, w::Rarity::eternal}}) {
    for (const double health : {0.0, -5.0}) {
      auto instance = make_world();
      const auto start = instance->bodies().find(player(*instance).body)->position;
      const auto entity = instance->spawn_petal_from_catalog(
          player(*instance).life, item.kind, item.rarity, start, 65, 0);
      const auto index = instance->petal_states().size() - 1;
      instance->profile(entity)->health = health;
      step(*instance, 1);
      auto slot = instance->petal_states().at(index);
      check(!slot.entity.valid() && !instance->bodies().find(entity) &&
                std::abs(slot.reload_remaining - 2.5) < 1e-9,
            "depleted Basic and Sawblade start the full 2.5-second recharge at every rarity");
      step(*instance, 49);
      slot = instance->petal_states().at(index);
      check(!slot.entity.valid() && std::abs(slot.reload_remaining - .05) < 1e-9,
            "higher-rarity petals cannot return before recharge completes");
      step(*instance, 1);
      slot = instance->petal_states().at(index);
      const auto* replacement = instance->profile(slot.entity);
      check(replacement && slot.entity != entity && replacement->petal == item.kind &&
                replacement->rarity == item.rarity &&
                replacement->health == replacement->max_health &&
                events(*instance, "petal-recharged", slot.entity) == 1,
            "recharge creates one full-health petal with the original kind and rarity");
    }
  }
}

void commit_failure_and_two_player_race() {
  auto instance = make_world();
  const auto position = instance->bodies().find(player(*instance).body)->position;
  instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  instance->step(0.05);
  instance->spawn_drop(w::Petal::basic, w::Rarity::unusual, position + core::Vec2{32, 0});
  unsigned attempts{};
  core::AccountId winner;
  instance->set_pickup_handler([&](core::AccountId account, const w::DroppedItem&) {
    ++attempts;
    if (attempts == 1) {
      return false;
    }
    winner = account;
    return true;
  });
  step(*instance, 7);
  check(attempts == 1 && instance->drops().size() == 1 && events(*instance, "pickup") == 0,
        "failed durable commit leaves drop visible and emits no pickup");
  step(*instance, 11);
  check(instance->drops().empty() && attempts == 2 && winner == core::AccountId(1),
        "simultaneous contenders select one deterministic claimant, retrying boundedly");
  check(events(*instance, "pickup") == 1, "two nearby players receive only one pickup event");
}

void orbit_rose_and_projectile() {
  auto instance = make_world();
  auto basic = entity_named(*instance, w::EntityKind::petal, "Basic");
  action(*instance, 1, sim::input_baseline_bit | sim::input_attack_bit);
  check(std::abs(instance->profile(basic)->orbit_radius - 130) < 1e-9,
        "attack expands the same authoritative orbit");
  action(*instance, 2, sim::input_baseline_bit | sim::input_defend_bit);
  check(std::abs(instance->profile(basic)->orbit_radius - 40) < 1e-9,
        "defend retracts the orbit independently from attack");
  action(*instance, 3, sim::input_baseline_bit);
  instance->profile(player(*instance).body)->health = 50;
  instance->spawn_petal_from_catalog(
      player(*instance).life, w::Petal::rose, w::Rarity::common,
      instance->bodies().find(player(*instance).body)->position, 65, 3.14);
  const auto old_rose = entity_named(*instance, w::EntityKind::petal, "Rose");
  step(*instance, 29);
  check(instance->profile(player(*instance).body)->health == 50 &&
            instance->bodies().find(old_rose),
        "Rose waits its exported 1.5-second activation delay before seeking an injured owner");
  step(*instance, 10);
  check(instance->profile(player(*instance).body)->health == 57.5,
        "Rose applies a bounded authoritative heal to an injured owner");
  check(!instance->bodies().find(old_rose) && events(*instance, "petal-broken", old_rose) == 1,
        "Rose activation enters its own reload state");
  step(*instance, 60);
  check(!entity_named(*instance, w::EntityKind::petal, "Rose").valid(),
        "Rose cannot recharge before its separate 3.5-second cooldown ends");
  step(*instance, 12);
  check(entity_named(*instance, w::EntityKind::petal, "Rose").valid(),
        "Rose returns after a separate cooldown");

  auto shots = make_world();
  shots->spawn_petal_from_catalog(
      player(*shots).life, w::Petal::missile, w::Rarity::common,
      shots->bodies().find(player(*shots).body)->position, 65, 0);
  action(*shots, 1, sim::input_baseline_bit | sim::input_attack_bit);
  step(*shots, 9);
  const auto projectile = entity_named(*shots, w::EntityKind::projectile, "Missile");
  check(projectile.valid(), "held attack launches a genuine Missile entity");
  if (projectile.valid()) {
    // Place the small target along the cruise path after launch inertia decays.
    step(*shots, 12);
    const auto position = shots->bodies().find(projectile)->position;
    const auto velocity = shots->profile(projectile)->velocity;
    const auto target = shots->spawn_mob(w::Mob::rock, position + velocity * 0.15, 3, 20);
    shots->step(.25);
    check(!shots->bodies().find(projectile) && !shots->bodies().find(target),
          "flying Missile sweeps its path and breaks when target damage depletes its durability");
    check(events(*shots, "projectile-hit", projectile) == 1 && events(*shots, "death", target) == 1,
          "projectile and target settle once");
  }
  action(*shots, 2, sim::input_baseline_bit);
  step(*shots, 50);
  check(entity_named(*shots, w::EntityKind::petal, "Missile").valid(),
        "Missile emitter recharges independently from its launched shot");

  auto lifetime = make_world();
  lifetime->spawn_petal_from_catalog(
      player(*lifetime).life, w::Petal::missile, w::Rarity::common,
      lifetime->bodies().find(player(*lifetime).body)->position, 65, 0);
  action(*lifetime, 1, sim::input_baseline_bit | sim::input_attack_bit);
  step(*lifetime, 9);
  const auto expired = entity_named(*lifetime, w::EntityKind::projectile, "Missile");
  action(*lifetime, 2, sim::input_baseline_bit);
  step(*lifetime, 40);
  check(!lifetime->bodies().find(expired) && events(*lifetime, "projectile-expired", expired) == 1,
        "a missed projectile has a bounded lifetime");
}

void sparse_equipment_orbit() {
  auto instance = make_world();
  const auto life = player(*instance).life;
  w::Loadout loadout{};
  loadout[0].kind = w::Petal::basic;
  loadout[2].kind = w::Petal::rose;
  loadout[4].kind = w::Petal::basic;
  instance->enqueue_loadout(player(*instance).account, loadout);
  step(*instance, 1);

  const auto check_spacing = [&](const auto& slots) {
    auto ordered = slots;
    std::sort(ordered.begin(), ordered.end(), [](const auto& a, const auto& b) {
      return a.loadout_slot < b.loadout_slot;
    });
    constexpr double turn = 2 * std::numbers::pi;
    for (std::size_t i = 0; i < ordered.size(); ++i) {
      const double gap = ordered[(i + 1) % ordered.size()].phase - ordered[i].phase;
      check(std::abs(std::fmod(gap + turn, turn) - turn / 3) < 1e-9,
            "Sparse active slots divide the orbit into three equal arcs");
    }
  };
  const auto recharging = instance->petal_states();
  check(recharging.size() == 3, "Empty active slots have no orbit positions");
  check(std::count_if(recharging.begin(), recharging.end(), [](const auto& slot) {
          return !slot.entity.valid() && slot.reload_remaining > 0;
        }) == 1,
        "The replacement petal reserves its angle while recharging");
  check_spacing(recharging);
  step(*instance, 80);
  const auto ready = instance->petal_states();
  check(std::all_of(ready.begin(), ready.end(), [](const auto& slot) { return slot.entity.valid(); }) &&
            instance->petal_slot_status(life)[2].recharge_progress == 1,
        "The replacement petal materializes once recharge reaches completion");
  check_spacing(ready);
}

void continuous_contacts_knockback_and_death_life() {
  auto instance = make_world();
  instance->enqueue_fixture("wall");
  instance->step(0.05);
  const auto body = player(*instance).body;
  const auto mob = entity_named(*instance, w::EntityKind::mob, "Rock");
  check(instance->profile(body)->health == 190, "first wall contact damages once");
  for (unsigned contact = 0; contact < 3; ++contact) {
    instance->bodies().find(body)->position = {20736, 22360};
    instance->bodies().find(mob)->position = {20736, 22405};
    instance->profile(body)->knockback = {};
    instance->profile(mob)->knockback = {};
    instance->step(0.05);
  }
  check(instance->profile(body)->health == 160 && events(*instance, "collision", mob) == 4,
        "overlap damages on every simulation step without a contact cooldown");
  step(*instance, 80);
  const auto position = instance->bodies().find(body)->position;
  check(position.finite() && !instance->map().blocked(position, 25),
        "repeated knockback toward a real Garden wall remains finite and outside collision");

  auto rebound = make_world();
  // Use a nonlethal contact with both bodies free to move in the spawn clearing.
  // Orbiting petals have independent contact impulses; exclude them from this
  // body-rebound fixture so a later petal hit cannot reverse the pushed mob.
  rebound->enqueue_loadout(core::AccountId(1), {});
  rebound->step(0.05);
  const auto rebound_body = player(*rebound).body;
  const auto center = rebound->bodies().find(rebound_body)->position;
  const auto pushed = rebound->spawn_mob(w::Mob::ant_soldier, center + core::Vec2{45, 0}, 35, 10000);
  rebound->profile(pushed)->damage = 0;
  rebound->profile(pushed)->status.shock_until = rebound->elapsed() + 10;
  rebound->profile(rebound_body)->knockback = {100, 0};
  rebound->step(0.05);
  const auto flower_at_contact = rebound->bodies().find(rebound_body)->position;
  const auto mob_at_contact = rebound->bodies().find(pushed)->position;
  check(flower_at_contact.x < center.x && mob_at_contact.x > center.x + 45,
        "body collision separates both the flower and mob");
  rebound->step(0.05);
  check(rebound->bodies().find(rebound_body)->position.x < flower_at_contact.x &&
            rebound->bodies().find(pushed)->position.x > mob_at_contact.x,
        "rebound keeps moving both bodies after contact ends");

  auto death = make_world();
  const auto old_life = player(*death).life;
  const auto old_body = player(*death).body;
  death->enqueue_fixture("death");
  death->step(0.05);
  check(player(*death).phase == sim::PlayerPhase::dead && death->profile(old_body)->health == 0,
        "normal mob combat sets the original death UI's corpse health to zero");
  check(death->view(old_body).has_value() && !death->view(old_body)->alive,
        "dead player body remains projected until Continue creates a new life");
  check(!entity_named(*death, w::EntityKind::petal, "Basic").valid(),
        "death removes owned petals and stops future attacks");
  const auto dead_position = death->bodies().find(old_body)->position;
  action(*death, 1, sim::input_baseline_bit | sim::input_attack_bit, 0, 100);
  check(death->bodies().find(old_body)->position == dead_position &&
            events(*death, "death", old_body) == 1,
        "held dead inputs do not move or settle another death");
  death->enqueue_respawn(core::ConnectionId(1), old_life);
  death->step(0.05);
  check(player(*death).life != old_life && player(*death).body != old_body,
        "Continue response allocates a new life and generation");
  check(player(*death).phase == sim::PlayerPhase::alive &&
            death->profile(player(*death).body)->health == 200,
        "Continue selects an unoccupied spawn away from the remaining hazard");
  for (const auto& entity : death->visible_entities()) {
    if (entity.kind == w::EntityKind::mob) {
      death->bodies().find(entity.id)->position =
          death->bodies().find(player(*death).body)->position;
    }
  }
  death->step(0.05);
  check(player(*death).phase == sim::PlayerPhase::alive &&
            death->profile(player(*death).body)->health == 200 &&
            events(*death, "damage-blocked") == 1,
        "respawn protection prevents the remaining contact hazard from killing the new life");
  const auto new_position = death->bodies().find(player(*death).body)->position;
  death->profile(player(*death).body)->knockback = {};
  for (const auto& entity : death->visible_entities()) {
    if (entity.kind == w::EntityKind::mob) death->erase_entity(entity.id);
  }
  death->enqueue_input(core::ConnectionId(1), old_life,
                       {2, sim::input_baseline_bit, 0, 100, 255, 1});
  death->step(0.05);
  check(death->bodies().find(player(*death).body)->position == new_position,
        "queued old-life controls cannot act on the respawn");
}
void entry_transfer_and_respawn_protection() {
  const auto map = [] {
    return w::GardenMap::load_from_text(R"({
      "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"entry-protection"},
      "grid":{"width":100,"height":100,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
      "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000],
                      "shape":{"kind":"rectangle","points":[[2900,2900],[3100,2900],[3100,3100],[2900,3100]]}}]
    })");
  };
  w::WorldInstance instance(core::WorldInstanceId(81), map(), 42, content_catalog());
  w::Loadout loadout{};
  loadout[0] = {w::Petal::basic, w::Rarity::common};
  instance.enqueue_loadout(core::AccountId(1), loadout);
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  instance.step(.05);
  const auto body = player(instance).body;
  const double health = instance.profile(body)->health;
  const auto until = instance.profile(body)->status.invulnerable_until;
  check(std::abs(until - instance.elapsed() - 3) < 1e-9 &&
            instance.view(body)->invulnerable && (instance.view(body)->effect_flags & 32),
        "entry grants exactly three seconds of immunity with the native yellow health bar");
  check(!instance.petal_states()[0].entity.valid() &&
            std::abs(instance.petal_states()[0].reload_remaining -
                     instance.petal_states()[0].reload_seconds + .05) < 1e-9,
        "entry starts the complete equipped petal cooldown");
  const auto center = instance.bodies().find(body)->position;
  instance.profile(body)->status.poison_dps = 10;
  instance.profile(body)->status.poison_until = until + 10;
  const auto sponge = instance.spawn_entity(w::EntityKind::petal, "Sponge debt",
      center + core::Vec2{1000, 0}, 1, 100, core::AccountId(1), player(instance).life);
  instance.profile(sponge)->petal = w::Petal::sponge;
  instance.profile(sponge)->sponge_damage.push_back({100, 10, false});
  const auto uranium = instance.spawn_entity(w::EntityKind::petal, "Radiation",
      center, 1, 100, core::AccountId(1), player(instance).life);
  instance.profile(uranium)->petal = w::Petal::uranium;
  instance.profile(uranium)->effect_radius = 220;
  instance.profile(uranium)->lifetime = until + 10;
  for (const auto kind : {w::Petal::missile, w::Petal::blueberries}) {
    const auto shot = instance.spawn_entity(w::EntityKind::projectile, "Incoming",
                                            center, 1, 100);
    auto* payload = instance.profile(shot);
    payload->petal = kind;
    payload->hostile = true;
    payload->damage = 50;
    payload->lifetime = until + 10;
  }
  while (instance.elapsed() + .05 < until - 1e-9) {
    instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    instance.step(.05);
  }
  check(instance.profile(body)->health == health && instance.view(body)->invulnerable,
        "immunity blocks physical, lightning, poison, radiation and true Sponge debt damage");
  instance.step(.05);
  check(instance.profile(body)->health < health && !instance.view(body)->invulnerable &&
            !(instance.view(body)->effect_flags & 32),
        "damage resumes and the yellow health bar clears at the three-second boundary");
  instance.erase_entity(sponge);
  instance.erase_entity(uranium);
  instance.profile(body)->status = {};
  const auto old_petal = instance.petal_states()[0].entity;
  check(old_petal.valid(), "the initial petal has finished recharging");
  const auto life = player(instance).life;
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(2));
  instance.step(.05);
  check(player(instance).life == life && player(instance).body == body &&
            !instance.view(body)->invulnerable &&
            instance.profile(body)->status.invulnerable_until == 0 &&
            instance.petal_states()[0].entity == old_petal,
        "a controller handoff preserves the same life, charged petals and expired protection");
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  instance.step(.05);
  instance.enqueue_talents(core::AccountId(1), {32});
  instance.step(.05);
  const auto reset = instance.petal_states()[0];
  check(!instance.profile(old_petal) && !reset.entity.valid() &&
            std::abs(reset.reload_remaining - reset.reload_seconds * .9 + .05) < 1e-9,
        "talent changes restart cooldown using the new reload multiplier");
  step(instance, 10);
  instance.enqueue_talents(core::AccountId(1), {});
  instance.step(.05);
  check(std::abs(instance.petal_states()[0].reload_remaining -
                 instance.petal_states()[0].reload_seconds + .05) < 1e-9,
        "a second talent change restarts even a partly completed cooldown");
  const auto incoming = *instance.transfer_snapshot(core::AccountId(1));
  w::WorldInstance destination(core::WorldInstanceId(82), map(), 42, content_catalog());
  check(destination.accept_transfer(incoming, center), "protection test transfer accepted");
  check(destination.view(player(destination).body)->invulnerable &&
            std::abs(destination.profile(player(destination).body)->status.invulnerable_until -
                     destination.elapsed() - 3) < 1e-9 &&
            !destination.petal_states()[0].entity.valid() &&
            destination.petal_states()[0].reload_remaining ==
                destination.petal_states()[0].reload_seconds,
        "map transfer restarts full petal cooldown and a fresh three-second immunity");
  destination.enqueue_kill(player(destination).life);
  destination.step(.05);
  destination.enqueue_respawn(core::ConnectionId(1), player(destination).life);
  destination.step(.05);
  check(player(destination).phase == sim::PlayerPhase::alive &&
            destination.view(player(destination).body)->invulnerable &&
            std::abs(destination.profile(player(destination).body)->status.invulnerable_until -
                     destination.elapsed() - 3) < 1e-9,
        "respawning also starts a fresh three-second immunity window");
}

void summon_body_contacts() {
  auto instance = make_world();
  const auto owner = player(*instance).account;
  const auto owner_life = player(*instance).life;
  const auto origin = instance->spawn_point();
  const auto position = origin + core::Vec2{300, 0};
  const auto summon = instance->spawn_mob(w::Mob::ant_soldier, position, 30, 100);
  auto* summoned = instance->profile(summon);
  summoned->owner = owner;
  summoned->owner_life = owner_life;
  summoned->damage = 15;
  summoned->armor = 0;
  summoned->status.shock_until = instance->elapsed() + 2;
  check(instance->bodies().find(summon)->life != owner_life,
        "summoned mob retains its own body life separately from its owner's life");
  const auto target = instance->spawn_mob(w::Mob::ant_worker, position, 30, 100);
  instance->profile(target)->damage = 7;
  instance->profile(target)->armor = 0;
  instance->profile(target)->status.shock_until = instance->elapsed() + 2;
  instance->step(0.05);
  check(instance->profile(target)->health == 85 && instance->profile(summon)->health == 93,
        "summon and hostile mob exchange body damage exactly once per contact");
  check(std::ranges::any_of(instance->events(), [&](const auto& event) {
          const auto* health = event.template get<w::event::HealthChange>();
          return health && event.entity == target && health->hit.source.entity == summon &&
                 health->hit.source.account == owner && health->hit.source.life == owner_life &&
                 health->delta == -15;
        }),
        "summon damage records its owner's account and life for credit");
  instance->profile(target)->status.shock_until = instance->elapsed();
  instance->profile(target)->aggro_radius = 40;
  instance->bodies().find(target)->position = position;
  instance->bodies().find(summon)->position = position + core::Vec2{0, 150};
  instance->step(0.05);
  const auto retaliation = instance->bodies().find(target)->position - position;
  check(retaliation.y > 0.01 && std::abs(retaliation.x) < 0.01,
        "provoked wild mob pursues the living summon beyond aggro range instead of its owner");
  instance->profile(target)->health = 10;
  instance->bodies().find(target)->position = position;
  instance->bodies().find(summon)->position = position;
  instance->step(0.05);
  check(!instance->bodies().find(target), "a summon can kill its hostile contact target");
  check(std::ranges::any_of(instance->events(), [&](const auto& event) {
          const auto* death = event.template get<w::event::Death>();
          return death && event.entity == target && death->source.entity == summon &&
                 death->source.account == owner && death->source.life == owner_life;
        }) && std::ranges::any_of(instance->events(), [&](const auto& event) {
          const auto* reward = event.template get<w::event::RewardContribution>();
          return reward && event.entity == target && reward->contributor == owner &&
                 reward->damage == 25;
        }),
        "summon kills preserve owner attribution and applied-damage contribution");

  auto peaceful = make_world();
  peaceful->set_squad_handler([](core::AccountId) {
    return std::vector{core::AccountId(1), core::AccountId(2)};
  });
  peaceful->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  peaceful->enqueue_fixture("empty");
  peaceful->step(0.05);
  const auto center = peaceful->spawn_point();
  const auto second_player = peaceful->players().find_account(core::AccountId(2));
  peaceful->bodies().find(second_player->body)->position = center;
  std::vector<core::EntityId> friends;
  for (const auto account : {core::AccountId(1), core::AccountId(1), core::AccountId(2)}) {
    const auto* record = peaceful->players().find_account(account);
    const auto ally = peaceful->spawn_mob(w::Mob::ant_soldier, center, 30, 100);
    auto* value = peaceful->profile(ally);
    value->owner = account;
    value->owner_life = record->life;
    value->damage = 15;
    value->status.shock_until = peaceful->elapsed() + 2;
    friends.push_back(ally);
  }
  const auto digger_position = center + core::Vec2{600, 0};
  const auto digger = peaceful->spawn_mob(w::Mob::digger, digger_position, 30, 100);
  peaceful->profile(digger)->damage = 15;
  peaceful->profile(digger)->status.shock_until = peaceful->elapsed() + 2;
  friends.push_back(digger);
  const auto near_digger = peaceful->spawn_mob(w::Mob::ant_soldier, digger_position, 30, 100);
  peaceful->profile(near_digger)->owner = core::AccountId(1);
  peaceful->profile(near_digger)->owner_life = player(*peaceful).life;
  peaceful->profile(near_digger)->damage = 15;
  peaceful->profile(near_digger)->status.shock_until = peaceful->elapsed() + 2;
  friends.push_back(near_digger);
  std::vector<core::EntityId> wild;
  for (unsigned index = 0; index < 2; ++index) {
    const auto mob = peaceful->spawn_mob(w::Mob::ant_worker, center + core::Vec2{300, 0}, 30, 100);
    peaceful->profile(mob)->damage = 15;
    peaceful->profile(mob)->status.shock_until = peaceful->elapsed() + 2;
    wild.push_back(mob);
  }
  for (unsigned tick = 0; tick < 8; ++tick) {
    peaceful->step(0.05);
    for (const auto& [account, record] : peaceful->players().records()) {
      (void)account;
      check(peaceful->profile(record.body)->health == 200,
            "summon body contacts do not hurt their owner or another flower");
    }
    for (const auto ally : friends) {
      const double expected = ally == digger ? 100 * (1 - (tick + 1) * .05 / 180) : 100;
      check(std::abs(peaceful->profile(ally)->health - expected) < 1e-8,
            "summons sharing an owner or squad do not damage each other");
    }
    for (std::size_t index = 0; index < wild.size(); ++index) {
      check(peaceful->profile(wild[index])->health == 100,
            "wild mobs do not damage one another while their bodies separate");
      check(peaceful->profile(wild[index])->knockback == core::Vec2{},
            "stationary wild mob overlap adds an artificial rebound velocity");
    }
  }
  check((peaceful->bodies().find(wild[0])->position -
         peaceful->bodies().find(wild[1])->position).length() >= 60,
        "wild mobs fully separate over successive ticks");
}

void opposing_summon_contacts_and_targets() {
  for (const bool reverse : {false, true}) {
    auto instance = make_world();
    instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    instance->enqueue_fixture("empty");
    instance->step(0.05);
    const auto center = instance->spawn_point();
    std::array<core::EntityId, 2> summons;
    for (unsigned order = 0; order < summons.size(); ++order) {
      const unsigned index = reverse ? 1 - order : order;
      const auto account = core::AccountId(index + 1);
      const auto* owner = instance->players().find_account(account);
      const auto entity = instance->spawn_mob(w::Mob::ant_soldier, center, 30, 100);
      auto* value = instance->profile(entity);
      value->owner = account;
      value->owner_life = owner->life;
      value->damage = index == 0 ? 15 : 7;
      value->armor = 0;
      value->status.shock_until = instance->elapsed() + 2;
      summons[index] = entity;
    }
    instance->step(0.05);
    check(instance->profile(summons[0])->health == 93 &&
              instance->profile(summons[1])->health == 85,
          "opposing summons exchange body damage once in either entity order");
    for (unsigned index = 0; index < summons.size(); ++index) {
      const auto account = core::AccountId(index + 1);
      const auto* owner = instance->players().find_account(account);
      const auto target = summons[1 - index];
      const auto damage = index == 0 ? 15 : 7;
      check(std::ranges::count_if(instance->events(), [&](const auto& event) {
              const auto* health = event.template get<w::event::HealthChange>();
              return health && event.entity == target && health->hit.source.entity == summons[index] &&
                     health->hit.source.account == account && health->hit.source.life == owner->life &&
                     health->delta == -damage;
            }) == 1,
            "each side of opposing summon contact retains its own owner attribution");
      check(instance->profile(owner->body)->health == 200,
            "opposing summons do not damage either flower");
    }
  }

  auto instance = make_world();
  instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  instance->enqueue_fixture("empty");
  instance->step(0.05);
  const auto* opponent_owner = instance->players().find_account(core::AccountId(2));
  instance->profile(opponent_owner->body)->status.invulnerable_until = 0;
  bool allied = false;
  unsigned squad_queries = 0;
  instance->set_squad_handler([&](core::AccountId) {
    ++squad_queries;
    return allied ? std::vector{core::AccountId(1), core::AccountId(2)}
                  : std::vector<core::AccountId>{};
  });
  const auto origin = instance->spawn_point() + core::Vec2{300, 0};
  const auto seeker = instance->spawn_mob(w::Mob::ant_soldier, origin, 30, 100);
  const auto opponent = instance->spawn_mob(
      w::Mob::ant_soldier, origin + core::Vec2{0, 200}, 30, 100);
  for (const auto& [entity, account] :
       {std::pair{seeker, core::AccountId(1)}, std::pair{opponent, core::AccountId(2)}}) {
    auto* value = instance->profile(entity);
    value->owner = account;
    value->owner_life = instance->players().find_account(account)->life;
    value->damage = 0;
  }
  instance->profile(opponent)->status.shock_until = instance->elapsed() + 2;
  instance->step(0.05);
  const auto acquired = instance->bodies().find(seeker)->position;
  check(acquired.y > origin.y + 0.01 && std::abs(acquired.x - origin.x) < 0.01,
        "summon acquires and pursues another player's summon");
  instance->step(0.05);
  const auto retained = instance->bodies().find(seeker)->position;
  check(retained.y > acquired.y + 0.01,
        "summon retains an opposing summon as its target on the next tick");
  allied = true;
  squad_queries = 0;
  instance->step(0.05);
  const auto disengaged = instance->bodies().find(seeker)->position;
  check(disengaged.x < retained.x - 0.01 && disengaged.y < retained.y,
        "joining the target owner's squad invalidates a retained summon target");
  check(squad_queries <= 4,
        "squad membership queries are bounded by owners across AI and contact passes");
}

void summoned_projectile_contacts() {
  for (const bool allied : {false, true}) {
    auto instance = make_world();
    instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    instance->enqueue_fixture("empty");
    instance->step(0.05);
    if (allied) {
      instance->set_squad_handler([](core::AccountId) {
        return std::vector{core::AccountId(1), core::AccountId(2)};
      });
    }
    const auto owner_life = player(*instance).life;
    const auto center = instance->spawn_point() + core::Vec2{400, 0};
    const auto source = instance->spawn_mob(
        w::Mob::ant_soldier, center + core::Vec2{500, 0}, 30, 100);
    instance->profile(source)->owner = core::AccountId(1);
    instance->profile(source)->owner_life = owner_life;
    instance->profile(source)->damage = 0;
    instance->profile(source)->status.shock_until = instance->elapsed() + 2;
    const auto target = instance->spawn_mob(w::Mob::ant_soldier, center, 30, 100);
    instance->profile(target)->owner = core::AccountId(2);
    instance->profile(target)->owner_life =
        instance->players().find_account(core::AccountId(2))->life;
    instance->profile(target)->damage = 0;
    instance->profile(target)->armor = 0;
    instance->profile(target)->status.shock_until = instance->elapsed() + 2;
    const auto ordinary = instance->spawn_entity(w::EntityKind::projectile, "Flower missile",
        center, 4, 100, core::AccountId(1), owner_life);
    instance->profile(ordinary)->petal = w::Petal::missile;
    instance->profile(ordinary)->damage = 9;
    instance->profile(ordinary)->lifetime = 1;
    instance->step(0.05);
    check(instance->profile(target)->health == 100 && instance->profile(ordinary),
          "ordinary flower missiles still pass through another player's summon");
    instance->erase_entity(ordinary);
    const auto shot = instance->spawn_entity(w::EntityKind::projectile, "Summoned missile",
        center, 4, 100, core::AccountId(1), owner_life);
    auto* missile = instance->profile(shot);
    missile->petal = w::Petal::missile;
    missile->projectile_source = source;
    missile->native_projectile_type = 2;
    missile->damage = 9;
    missile->lifetime = 1;
    // Native projectile identity survives the mob that launched it.
    instance->erase_entity(source);
    instance->step(0.05);
    check(instance->profile(target)->health == (allied ? 100 : 91),
          "summoned missile hits an opponent once and spares squad summons");
    check(instance->profile(shot) && instance->profile(shot)->health == 100,
          "summoned missile retains its durability after a nonlethal hostile contact");
    if (!allied) {
      check(std::ranges::count_if(instance->events(), [&](const auto& event) {
              const auto* health = event.template get<w::event::HealthChange>();
              return health && event.entity == target && health->hit.source.entity == shot &&
                     health->hit.source.account == core::AccountId(1) &&
                     health->hit.source.life == owner_life && health->delta == -9;
            }) == 1,
            "summoned missile damage preserves owner attribution after its source dies");
    }
  }
}

void sandstorm_phase_retains_contact_damage() {
  auto instance = make_world();
  const auto center = instance->spawn_point() + core::Vec2{300, 0};
  const auto sandstorm = instance->spawn_mob(w::Mob::sandstorm, center, 30, 1000);
  instance->profile(sandstorm)->owner = player(*instance).account;
  instance->profile(sandstorm)->owner_life = player(*instance).life;
  instance->profile(sandstorm)->damage = 15;
  const auto target = instance->spawn_mob(w::Mob::ant_worker, center, 30, 1000);
  instance->profile(target)->damage = 7;
  for (const auto entity : {sandstorm, target}) {
    instance->profile(entity)->armor = 0;
    instance->profile(entity)->status.shock_until = instance->elapsed() + 2;
  }
  for (unsigned tick = 1; tick <= 4; ++tick) {
    instance->step(0.05);
    check(instance->bodies().find(sandstorm)->position == center &&
              instance->bodies().find(target)->position == center,
          "Sandstorm keeps phasing through a stationary non-flower contact");
    check(instance->profile(sandstorm)->health == 1000 - 7 * tick &&
              instance->profile(target)->health == 1000 - 15 * tick,
          "phasing Sandstorm and wild mob retain one damage exchange per touching tick");
  }
}

void retaliation_targets_current_owner() {
  enum class OwnerState { alive, dead, respawned, departed };
  for (const auto source_kind : {w::EntityKind::petal, w::EntityKind::projectile}) {
    for (const auto owner_state : {OwnerState::alive, OwnerState::dead,
                                  OwnerState::respawned, OwnerState::departed}) {
      auto instance = make_world();
      const auto source_life = player(*instance).life;
      if (owner_state == OwnerState::dead || owner_state == OwnerState::respawned) {
        instance->enqueue_kill(source_life);
        instance->step(0.05);
      }
      if (owner_state == OwnerState::respawned) {
        instance->enqueue_respawn(core::ConnectionId(1), source_life);
        instance->step(0.05);
        check(player(*instance).life != source_life, "retaliation fixture has an old life");
      }
      if (owner_state == OwnerState::departed) {
        instance->enqueue_leave(core::ConnectionId(1), sim::LeaveKind::transfer);
        instance->step(0.05);
      }
      instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
      instance->enqueue_fixture("empty");
      instance->enqueue_loadout(core::AccountId(1), {});
      instance->enqueue_loadout(core::AccountId(2), {});
      instance->step(0.05);
      const auto origin = instance->spawn_point();
      const auto mob_position = origin + core::Vec2{300, 0};
      const auto bystander = instance->players().find_account(core::AccountId(2))->body;
      instance->bodies().find(bystander)->position = mob_position + core::Vec2{0, 150};
      instance->profile(bystander)->knockback = {};
      if (owner_state == OwnerState::alive || owner_state == OwnerState::respawned) {
        instance->bodies().find(player(*instance).body)->position = origin;
        instance->profile(player(*instance).body)->knockback = {};
      }
      const auto mob = instance->spawn_mob_from_catalog(
          w::Mob::ant_worker, w::Rarity::common, mob_position);
      instance->profile(mob)->health = instance->profile(mob)->max_health = 10000;
      instance->profile(mob)->damage = 0;
      instance->profile(mob)->aggro_radius = 200;
      const auto source = instance->spawn_entity(source_kind, "Retaliation source", mob_position,
                                                 4, 100, core::AccountId(1), source_life);
      instance->profile(source)->orbit = source_kind == w::EntityKind::petal;
      instance->profile(source)->damage = 10;
      instance->profile(source)->lifetime = 1;
      instance->step(0.05);
      check(instance->profile(mob)->health < 10000,
            "petal/projectile damage reaches the neutral ant");
      instance->erase_entity(source);
      // Isolate target selection from the source's physical contact impulse.
      instance->profile(mob)->knockback = {};
      const auto before = instance->bodies().find(mob)->position;
      instance->step(0.05);
      const auto movement = instance->bodies().find(mob)->position - before;
      if (owner_state == OwnerState::alive) {
        check(movement.x < -0.01 && std::abs(movement.y) < 0.01,
              "neutral ant pursues the actual owner beyond aggro range, ignoring a nearer flower");
        const auto* rival = instance->players().find_account(core::AccountId(2));
        const auto hit = instance->spawn_entity(w::EntityKind::projectile, "Rival hit",
            instance->bodies().find(mob)->position, 4, 100, rival->account, rival->life);
        instance->profile(hit)->damage = 10;
        instance->profile(hit)->lifetime = instance->elapsed() + 1;
        const auto health = instance->profile(mob)->health;
        instance->step(.05);
        check(instance->profile(mob)->health < health, "The rival hit reached the pursuing ant");
        instance->erase_entity(hit);
        instance->profile(mob)->knockback = {};
        const auto after_hit = instance->bodies().find(mob)->position;
        instance->step(.05);
        const auto pursuit = instance->bodies().find(mob)->position - after_hit;
        check(pursuit.x < -.01 && std::abs(pursuit.y) < .01,
              "A hit from another flower must not redirect an active pursuit");
      } else {
        check(movement.x > 0.01 && std::abs(movement.y) < 0.01,
              "damage from a dead, old-life or departed owner cannot aggro a nearby bystander");
      }
    }
  }
}

void pursuit_determinism_and_event_bounds() {
  auto first = make_world();
  auto second = make_world();
  const auto start = first->bodies().find(player(*first).body)->position;
  // Beetles are aggressive at every rarity, so an idle flower is a valid target
  // without a provocation step. Start both facing the target: the calibrated
  // 1.4 rad/s turn limit otherwise needs over two seconds to reverse a beetle
  // spawned facing away, independently of whether target acquisition succeeded.
  const auto mob = first->spawn_mob(w::Mob::beetle, start + core::Vec2{300, 0}, 30, 60);
  const auto second_mob = second->spawn_mob(w::Mob::beetle, start + core::Vec2{300, 0}, 30, 60);
  first->bodies().find(mob)->facing = {-1, 0};
  second->bodies().find(second_mob)->facing = {-1, 0};
  const auto before = first->bodies().find(mob)->position;
  step(*first, 10);
  step(*second, 10);
  check(first->bodies().find(mob)->position.x < before.x,
        "pursuing mob changes authoritative position toward a living target");
  for (std::uint32_t index = 1; index <= 240; ++index) {
    const auto buttons = static_cast<std::uint8_t>(sim::input_baseline_bit |
                                                   (index % 2 ? sim::input_attack_bit : 0));
    action(*first, index, buttons, 0.1, index < 12 ? 50 : 0);
    action(*second, index, buttons, 0.1, index < 12 ? 50 : 0);
  }
  check(first->digest() == second->digest(),
        "combat replay includes health, reload and contact state");
  for (std::uint32_t index = 241; index < 2400; ++index) {
    action(*first, index, sim::input_baseline_bit);
  }
  check(first->events().size() == 2048 && first->events().front().sequence > 1,
        "events retain several ticks in a bounded ring with monotonic cursors");
  for (std::size_t index = 1; index < first->events().size(); ++index) {
    check(first->events()[index].sequence == first->events()[index - 1].sequence + 1,
          "snapshot repetition cannot rewind the world event cursor");
  }
}
}  // namespace

int main() {
  try {
    catalog_enum_rarity_lifecycle();
    collision_death_recharge_and_pickup();
    centipede_body_rewards();
    petals_follow_all_movement();
    depleted_petal_recharge();
    inherited_petal_recharge();
    commit_failure_and_two_player_race();
    orbit_rose_and_projectile();
    sparse_equipment_orbit();
    continuous_contacts_knockback_and_death_life();
    entry_transfer_and_respawn_protection();
    summon_body_contacts();
    opposing_summon_contacts_and_targets();
    summoned_projectile_contacts();
    sandstorm_phase_retains_contact_damage();
    retaliation_targets_current_owner();
    pursuit_determinism_and_event_bounds();
  } catch (const std::exception& error) {
    std::cerr << "combat test threw: " << error.what() << '\n';
    return 1;
  }
  if (failures != 0) {
    std::cerr << failures << " combat failure(s)\n";
    return 1;
  }
  std::cout << "Combat, reload, pickup handoff and life contracts passed\n";
}
