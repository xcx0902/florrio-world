#include "world/world_instance.hpp"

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
void check(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(w::WorldCatalog::load(
      std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}

std::unique_ptr<w::WorldInstance> world(w::Loadout equipment = {}, w::TalentSet talents = {},
                                       double initial_mana = 0, const std::string& map_id = "fixture") {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":")" + map_id + R"(","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[],
    "shortcuts":[{"bounds":{"minX":400,"minY":100,"maxX":500,"maxY":500},
                   "shape":{"kind":"rectangle","points":[[400,100],[500,100],[500,500],[400,500]]}}]
  })");
  auto shared_map = std::make_shared<const w::GardenMap>(std::move(map));
  auto result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(92), shared_map,
                                                   7, catalog());
  result->enqueue_loadout(core::AccountId(1), equipment);
  result->enqueue_talents(core::AccountId(1), talents);
  result->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  result->enqueue_fixture("empty");
  result->step(.05);
  if (initial_mana > 0) {
    auto incoming = *result->transfer_snapshot(core::AccountId(1));
    incoming.mana = initial_mana;
    result = std::make_unique<w::WorldInstance>(core::WorldInstanceId(93), shared_map, 7, catalog());
    check(result->accept_transfer(incoming, {3000, 3000}), "mana-seeded fixture transfer");
    result->enqueue_fixture("empty");
    result->step(.05);
  }
  const auto* owner = result->players().find_account(core::AccountId(1));
  check(owner != nullptr, "fixture player joins the requested map");
  result->profile(owner->body)->status.invulnerable_until = 0;
  return result;
}

const sim::PlayerRecord& player(const w::WorldInstance& instance) {
  return *instance.players().find_account(core::AccountId(1));
}

void steps(w::WorldInstance& instance, unsigned count) {
  while (count--) instance.step(.05);
}

core::EntityId petal(w::WorldInstance& instance, w::Petal kind, core::Vec2 position,
                     w::Rarity rarity = w::Rarity::common) {
  return instance.spawn_petal_from_catalog(player(instance).life, kind, rarity, position, 65, 0);
}

void projectile_hit(w::WorldInstance& instance, core::EntityId target, double damage,
                    bool hostile = false, w::Petal kind = w::Petal::basic) {
  const auto point = instance.bodies().find(target)->position;
  const auto source = instance.spawn_entity(w::EntityKind::projectile, "test hit", point, 1, 100,
      hostile ? core::AccountId{} : player(instance).account,
      hostile ? core::LifeId{} : player(instance).life);
  auto* value = instance.profile(source);
  value->petal = kind;
  value->hostile = hostile;
  value->damage = damage;
  value->lifetime = instance.elapsed() + 1;
}

void bean_fixed_damage_and_allied_bonus() {
  auto instance = world();
  for (const auto& tier : w::rarity_registry) {
    const auto& rules = catalog()->petal(w::Petal::bean).rarities[tier.kind];
    const auto scale = std::pow(3., std::min(tier.client_id, 8u));
    check(rules && rules->damage == 20 * scale && rules->damage_alone == 30 * scale &&
              !rules->damage_range,
          "Bean loads two fixed damage values, including inherited Unique");
    const auto bean = petal(*instance, w::Petal::bean, {3065, 3000}, tier.kind);
    const auto* value = instance->profile(bean);
    const auto state = instance->petal_states().back();
    check(value && state.entity == bean && state.damage == value->damage &&
              value->damage == 20 * scale,
          "Bean starts at its fixed default damage in both the entity and orbit slot");
  }

  for (const std::string map : {"garden", "hel", "battle_royale", "br/fixture", "pvp1"}) {
    auto battle = world({}, {}, 0, map);
    battle->enqueue_loadout(core::AccountId(2), {});
    battle->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    battle->step(.05);
    const auto owner = player(*battle).body;
    const auto other = battle->players().find_account(core::AccountId(2))->body;
    const auto bean = petal(*battle, w::Petal::bean, {3065, 3000});
    const auto base = battle->profile(bean)->damage;
    const auto target = battle->spawn_mob(w::Mob::rock, {3065, 3000}, 15, 1e6);
    battle->profile(target)->armor = battle->profile(target)->damage = 0;
    const auto hit = [&](double distance, double damage) {
      battle->bodies().find(owner)->position = {3000, 3000};
      battle->bodies().find(other)->position = {3000 - distance, 3000};
      battle->bodies().find(target)->position = battle->bodies().find(bean)->position;
      battle->step(.001);
      unsigned hits{};
      for (const auto& event : battle->events()) {
        const auto* change = event.get<w::event::HealthChange>();
        if (event.tick != battle->tick() || event.entity != target || !change ||
            change->hit.source.entity != bean) continue;
        ++hits;
        check(std::abs(-change->delta - damage) < 1e-6,
              "Bean selects fixed damage based on all nearby allied flowers");
      }
      check(hits == 10 && battle->profile(bean)->damage == base,
            "Bean's ten durability exchanges leave its base unchanged");
    };
    const bool cooperative = map == "garden";
    hit(300, cooperative ? 20 : 30);  // A non-squad allied flower counts.
    hit(500, cooperative ? 20 : 30);  // Distance is measured from the wearer.
    hit(501, 30);
    hit(300, cooperative ? 20 : 30);
    battle->set_squad_handler([](core::AccountId) {
      return std::vector{core::AccountId(1), core::AccountId(2)};
    });
    hit(500, cooperative ? 20 : 30);
    if (!cooperative) continue;
    const auto summon = battle->spawn_mob(w::Mob::rock, {3000, 3200}, 15, 1e6);
    battle->profile(summon)->owner = core::AccountId(2);
    battle->profile(summon)->owner_life = battle->players().find_account(core::AccountId(2))->life;
    hit(501, 30);  // A teammate's summon alone is not an allied flower.
    hit(300, 20);
    battle->profile(other)->status.corrupted_until = battle->elapsed() + 5;
    hit(300, 30);
    battle->profile(other)->status.corrupted_until = 0;
    hit(300, 20);
    battle->profile(owner)->status.corrupted_until = battle->elapsed() + 5;
    hit(300, 30);
    battle->profile(owner)->status.corrupted_until = 0;
    hit(300, 20);
    battle->enqueue_leave(core::ConnectionId(2), sim::LeaveKind::disconnected);
    hit(300, 30);
  }
}

void tomato_damage_grows_after_activation() {
  for (const auto& tier : w::rarity_registry) {
    auto instance = world();
    const auto& rules = catalog()->petal(w::Petal::tomato).rarities[tier.kind];
    check(rules && rules->damage_range, "Tomato exports a damage range at every rarity");
    const double low = rules->damage_range->front();
    const double high = rules->damage_range->back();
    const double base_radius = catalog()->petal(w::Petal::tomato).simulation_radius;
    const auto tomato = petal(*instance, w::Petal::tomato, {3065, 3000}, tier.kind);
    auto* value = instance->profile(tomato);
    check(value && std::abs(value->damage - low) < 1e-6 &&
              std::abs(value->radius - base_radius) < 1e-6 &&
              std::abs(value->display_radius - base_radius) < 1e-6,
          "Tomato starts at its rarity's low damage and base radius");
    check(std::abs(high - low * 14) < std::max(1e-6, high * 1e-12),
          "Tomato's upper damage endpoint is fourteen times its lower endpoint");

    for (int i = 0; i < 20; ++i) instance->step(.05);
    check(std::abs(value->damage - low) < 1e-6 &&
              std::abs(value->radius - base_radius) < 1e-6,
          "Tomato waits through its one-second activation delay before growing");
    for (int i = 0; i < 10; ++i) instance->step(.05);
    const double middle = (low + high) / 2;
    check(std::abs(value->damage - middle) < 1e-5 &&
              std::abs(value->radius - base_radius * 1.75) < 1e-6 &&
              std::abs(value->display_radius - value->radius) < 1e-9,
          "Tomato damage and collision/display radius grow together halfway through");
    for (int i = 0; i < 10; ++i) instance->step(.05);
    check(std::abs(value->damage - high) < 1e-5 &&
              std::abs(value->radius - base_radius * 2.5) < 1e-6 &&
              std::abs(value->display_radius - value->radius) < 1e-9,
          "Tomato reaches and clamps at maximum damage and radius after one growth second");
    for (int i = 0; i < 20; ++i) instance->step(.05);
    check(std::abs(value->damage - high) < 1e-5 &&
              std::abs(value->radius - base_radius * 2.5) < 1e-6,
          "A fully grown Tomato keeps its maximum values");

    const auto target = instance->spawn_mob(w::Mob::rock,
        instance->bodies().find(tomato)->position + core::Vec2{34, 0}, 15, 1e6);
    instance->profile(target)->armor = 0;
    instance->profile(target)->damage = 0;
    instance->step(.001);
    check(std::any_of(instance->events().begin(), instance->events().end(), [&](const auto& event) {
            const auto* change = event.template get<w::event::HealthChange>();
            return event.entity == target && change && change->hit.source.entity == tomato &&
                   change->delta < 0;
          }),
          "A grown Tomato produces a real positive-damage contact against a mob");
  }
}

void attraction_eligibility() {
  for (const auto kind : {w::Petal::wing, w::Petal::lightning, w::Petal::heavy,
                          w::Petal::bean, w::Petal::triangle, w::Petal::domino,
                          w::Petal::privet, w::Petal::golden_leaf, w::Petal::lentil,
                          w::Petal::starfish, w::Petal::yucca}) {
    auto instance = world();
    auto rules = instance->combat_rules();
    rules.orbit_speed = .001;
    instance->set_combat_rules(rules);
    const auto source = petal(*instance, kind, {3065, 3000}, w::Rarity::ultra);
    const auto target = instance->spawn_mob(w::Mob::rock, {3140, 3000}, 50, 1e9);
    instance->profile(target)->damage = 0;
    instance->step(.001);
    const auto* value = instance->profile(source);
    check(value && value->attraction_target == target,
          "eligible orbiting petals acquire a nearby mob");
  }
  for (const auto kind : {w::Petal::magnet, w::Petal::shell, w::Petal::plank,
                          w::Petal::compass, w::Petal::laser, w::Petal::rubber, w::Petal::jelly}) {
    auto instance = world();
    auto rules = instance->combat_rules();
    rules.orbit_speed = .001;
    instance->set_combat_rules(rules);
    const auto source = petal(*instance, kind, {3065, 3000}, w::Rarity::ultra);
    const auto target = instance->spawn_mob(w::Mob::rock, {3140, 3000}, 50, 1e9);
    instance->profile(target)->damage = 0;
    instance->step(.001);
    const auto* value = instance->profile(source);
    check(value && !value->attraction_target.valid(),
          "defensive, utility, Laser and Jelly petals do not acquire petal attraction");
  }
}

void starfish_and_yucca_attract_to_dummy() {
  for (const auto kind : {w::Petal::starfish, w::Petal::yucca}) {
    auto instance = world();
    const auto center = instance->bodies().find(player(*instance).body)->position;
    const auto radius = instance->combat_rules().attack_radius;
    const auto rarity = kind == w::Petal::starfish ? w::Rarity::ultra : w::Rarity::super;
    const auto source = petal(*instance, kind, center + core::Vec2{radius, 0}, rarity);
    // Jungle: the dummy is just beyond the attack orbit and off the petal's radial axis.
    const auto dummy_radius =
        w::map_object_radius_for_rarity(w::MapObjectKind::target_dummy, w::Rarity::super);
    const auto dummy = instance->spawn_entity(w::EntityKind::mob, "Target Dummy",
        center + core::Vec2{radius + dummy_radius + 30, -50}, dummy_radius, 1e10);
    instance->profile(dummy)->map_object = w::MapObjectKind::target_dummy;
    instance->profile(dummy)->rarity = w::Rarity::super;
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {1, sim::input_attack_bit, 0, 0, 255, 1});
    instance->step(.015);
    const auto* body = instance->bodies().find(source);
    const auto* value = instance->profile(source);
    check(body && value && value->attraction_target == dummy,
          "Starfish and Yucca acquire a training dummy without Lentil");
    const auto radial = body->position - center;
    check(radial.length() > radius, "attraction pulls the petal beyond its attack orbit");
    if (kind == w::Petal::starfish) {
      const auto phase = value->orbit_phase;
      check((body->facing - core::Vec2{std::cos(phase), std::sin(phase)}).length() < 1e-6,
            "Starfish follows its orbit phase during attraction without Lentil");
    }
    bool hit = false;
    for (int i = 0; i < 10 && !hit; ++i) {
      instance->step(.015);
      for (const auto& event : instance->events()) {
        const auto* change = event.get<w::event::HealthChange>();
        if (event.entity == dummy && change && change->hit.source.entity == source &&
            change->delta < 0) hit = true;
      }
    }
    check(hit, "the attracted petal reaches and damages the dummy");
  }
}

void starfish_facing_with_lentil() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::starfish, w::Rarity::ultra};
  loadout[1] = {w::Petal::lentil, w::Rarity::ultra};
  auto instance = world(loadout);
  instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                          {1, sim::input_defend_bit, 0, 0, 255, 1});
  steps(*instance, 10);
  core::EntityId starfish, lentil;
  for (const auto& slot : instance->petal_states()) {
    if (slot.kind == w::Petal::starfish) starfish = slot.entity;
    if (slot.kind == w::Petal::lentil) lentil = slot.entity;
  }
  check(starfish.valid() && lentil.valid(), "Starfish and Lentil materialize");
  // Jungle: only Starfish is pulled off the defense orbit. Lentil gives an
  // independent reference for the direction the narrow end should face.
  const auto center = instance->bodies().find(player(*instance).body)->position;
  const auto angle = instance->profile(starfish)->orbit_phase + std::numbers::pi / 3;
  const auto radius =
      w::map_object_radius_for_rarity(w::MapObjectKind::target_dummy, w::Rarity::super);
  // The edge is outside natural reach but within one Ultra Lentil's bonus.
  const auto dummy = instance->spawn_entity(w::EntityKind::mob, "Target Dummy",
      center + core::Vec2{std::cos(angle), std::sin(angle)} * (radius + 94), radius, 1e10);
  instance->profile(dummy)->map_object = w::MapObjectKind::target_dummy;
  instance->profile(dummy)->rarity = w::Rarity::super;
  bool pulled_off_axis = false;
  for (int i = 0; i < 4; ++i) {
    instance->step(.015);
    const auto* body = instance->bodies().find(starfish);
    const auto* opposite = instance->profile(lentil);
    check(body && opposite && instance->profile(starfish)->attraction_target == dummy &&
              !opposite->attraction_target.valid(), "only Starfish is drawn to the dummy");
    const auto phase = opposite->orbit_phase;
    const core::Vec2 expected{-std::cos(phase), -std::sin(phase)};
    const auto radial = core::normalized_or(body->position - center, expected, 1e-9);
    pulled_off_axis |= radial.dot(expected) < .98;
    check((body->facing - expected).length() < 1e-6,
          "the displaced Starfish keeps turning opposite Lentil's orbit phase");
  }
  check(pulled_off_axis, "the pull separates Starfish's actual bearing from its orbit phase");
}

void non_extending_attack_petals_stay_neutral() {
  w::Loadout magic_support{};
  magic_support[0] = {w::Petal::orb, w::Rarity::ultra};
  for (const auto kind : {w::Petal::yggdrasil,
                          w::Petal::mark, w::Petal::ankh, w::Petal::magic_cotton,
                          w::Petal::magic_bubble, w::Petal::amulet, w::Petal::basil,
                          w::Petal::lotus, w::Petal::rubber, w::Petal::compass,
                          w::Petal::stick,
                          w::Petal::magic_stick, w::Petal::web, w::Petal::electric_web,
                          w::Petal::honey, w::Petal::monstera, w::Petal::uranium}) {
    auto instance = world(magic_support, {}, 1e6);
    const auto entity = petal(*instance, kind, {3065, 3000}, w::Rarity::ultra);
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {1, sim::input_attack_bit, 0, 0, 255, 1});
    instance->step(.001);
    const auto* attacked = instance->profile(entity);
    if (!attacked || std::abs(attacked->orbit_radius - instance->combat_rules().neutral_radius) >= 1e-6) {
      throw std::runtime_error(std::string("attack radius mismatch for ") + std::string(w::petal_sid(kind)) +
                               " entity=" + std::to_string(entity.valid()) +
                               " radius=" + std::to_string(attacked ? attacked->orbit_radius : -1.0));
    }
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {2, sim::input_defend_bit, 0, 0, 255, 1});
    instance->step(.001);
    const auto* defended = instance->profile(entity);
    if (!defended || std::abs(defended->orbit_radius - instance->combat_rules().defend_radius) >= 1e-6) {
      throw std::runtime_error(std::string("defend radius mismatch for ") + std::string(w::petal_sid(kind)) +
                               " radius=" + std::to_string(defended ? defended->orbit_radius : -1.0));
    }
  }
  {
    auto instance = world();
    const auto shovel = petal(*instance, w::Petal::shovel, {3065, 3000}, w::Rarity::ultra);
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {1, sim::input_attack_bit, 0, 0, 255, 1});
    instance->step(.001);
    const auto* attacked = instance->profile(shovel);
    check(attacked && std::abs(attacked->orbit_radius - instance->combat_rules().neutral_radius) < 1e-6,
          "Shovel stays at neutral radius while attacking");
  }
}

void extending_support_petals_follow_stance() {
  for (const auto kind : {w::Petal::yucca, w::Petal::starfish,
                          w::Petal::beetle_egg, w::Petal::ant_egg}) {
    auto instance = world();
    const auto entity = petal(*instance, kind, {3065, 3000}, w::Rarity::ultra);
    std::uint32_t sequence = 1;
    const auto verify_radius = [&](std::uint8_t buttons, double radius) {
      instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                              {sequence++, buttons, 0, 0, 255, 1});
      instance->step(.001);
      const auto* value = instance->profile(entity);
      if (!value || std::abs(value->orbit_radius - radius) >= 1e-6) {
        throw std::runtime_error(std::string("stance radius mismatch for ") +
                                 std::string(w::petal_sid(kind)));
      }
    };
    verify_radius(0, instance->combat_rules().neutral_radius);
    verify_radius(sim::input_attack_bit, instance->combat_rules().attack_radius);
    verify_radius(sim::input_defend_bit, instance->combat_rules().defend_radius);
    verify_radius(0, instance->combat_rules().neutral_radius);
  }
}

void dandelion_copies_follow_the_orbit() {
  w::Loadout equipment{};
  equipment[0] = {w::Petal::dandelion, w::Rarity::ultra};
  equipment[1] = {w::Petal::basic, w::Rarity::common};
  auto instance = world(equipment);
  steps(*instance, 60);
  std::vector<core::Vec2> positions;
  for (const auto& state : instance->petal_states()) {
    if (state.kind == w::Petal::dandelion) {
      const auto* body = instance->bodies().find(state.entity);
      check(body != nullptr, "every recharged Dandelion copy has a body");
      positions.push_back(body->position);
    }
  }
  check(positions.size() == 3, "Ultra Dandelion has three copies");
  for (std::size_t i = 0; i < positions.size(); ++i) {
    for (std::size_t j = i + 1; j < positions.size(); ++j) {
      check((positions[i] - positions[j]).length() > 70,
            "Dandelion copies occupy successive orbit positions instead of a tight cluster");
    }
  }
}

void poo_changes_acquisition_only() {
  auto instance = world();
  const auto soldier = instance->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common,
                                                        {3320, 3000});
  instance->profile(soldier)->damage = 0;
  instance->step(.05);
  check(instance->view(soldier)->mob_state & 1, "Soldier acquires a flower before Poo is equipped");
  petal(*instance, w::Petal::poo, {2935, 3000}, w::Rarity::ultra);
  for (unsigned tick = 0; tick < 160; ++tick) {
    instance->bodies().find(soldier)->position = {3320, 3000};
    instance->profile(soldier)->knockback = {};
    instance->step(.05);
  }
  check(instance->player_stats(player(*instance).life).aggro_multiplier < .2,
        "Ultra Poo reduces the acquisition range");
  check(instance->view(soldier)->mob_state & 1,
        "equipping Poo preserves an existing lock beyond the sight-memory window");
  const auto second = instance->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common,
                                                       {3000, 3280});
  instance->step(.05);
  check(!(instance->view(second)->mob_state & 1), "Poo still prevents new distant acquisition");
}

void moon_orbit_and_bubble_recipient() {
  for (const auto bubble_kind : {w::Petal::bubble, w::Petal::magic_bubble}) {
    w::Loadout equipment{};
    equipment[0] = {w::Petal::magic_cactus, w::Rarity::common};
    auto instance = world(equipment, {}, 100);
    auto rules = instance->combat_rules();
    rules.orbit_speed = .001;
    instance->set_combat_rules(rules);
    const auto flower = player(*instance).body;
    const double mythic_moon_radius = 6 * 28.5714286;
    const auto moon = petal(*instance, w::Petal::moon, {3400, 3000}, w::Rarity::mythic);
    const auto basic = petal(*instance, w::Petal::basic, {3400 + mythic_moon_radius + 40, 3000});
    const auto bubble = petal(*instance, bubble_kind, {3400 + mythic_moon_radius + 40, 3000});
    check(bubble.valid(), "the Bubble materializes before activation");
    steps(*instance, 40);
    check(std::abs(instance->profile(moon)->radius - mythic_moon_radius) < 1e-4,
          "Moon uses the native client.wasm rarity-dependent radius");
    const auto moon_before = instance->bodies().find(moon)->position;
    const auto flower_before = instance->bodies().find(flower)->position;
    const auto offset = instance->bodies().find(basic)->position - moon_before;
    check(std::abs(offset.length() - (mythic_moon_radius + 40)) < 3 &&
              (moon_before - core::Vec2{3400, 3000}).length() < 1e-6,
          "ordinary petals clear Moon's native rendered surface while the anchor stays independent of the flower");
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
        {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_defend_bit), 0, 0, 255, 1});
    // Magic Bubble follows the flower's aim when its controller is stationary.
    if (bubble_kind == w::Petal::magic_bubble) {
      instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
          {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_defend_bit), 0, .01, 255, 1});
    }
    instance->step(.05);
    check(!instance->bodies().find(bubble), "defending pops the Bubble");
    check((instance->bodies().find(moon)->position - moon_before).length() > 1,
          "Bubble pushes the Moon orbit anchor");
    check(instance->profile(flower)->knockback == core::Vec2{} &&
              (instance->bodies().find(flower)->position - flower_before).length() < .01,
          "Bubble does not apply recoil to the flower while Moon is active");
  }
}

void moon_anchor_petal_reload_and_radial_direction() {
  // 1. Player stands to the right of Moon while Bubble's orbit slot is on the left.
  //    Reloading Bubble while holding defend must materialize at Moon and keep pushing
  //    Moon right instead of spawning on the distant player and pushing Moon left.
  {
    auto instance = world();
    auto rules = instance->combat_rules();
    rules.orbit_speed = .001;
    instance->set_combat_rules(rules);
    const auto flower = player(*instance).body;
    instance->bodies().find(flower)->position = {3900, 3000};
    instance->profile(flower)->previous_position = {3900, 3000};
    const double eternal_moon_radius = 9 * 28.5714286;
    const auto moon = petal(*instance, w::Petal::moon, {3000, 3000}, w::Rarity::eternal);
    const auto leaf = instance->spawn_petal_from_catalog(
        player(*instance).life, w::Petal::basic, w::Rarity::eternal,
        {3000, 3000 + eternal_moon_radius + 40}, 65, std::numbers::pi / 2);
    const auto initial_bubble = instance->spawn_petal_from_catalog(
        player(*instance).life, w::Petal::bubble, w::Rarity::eternal,
        {3000 - eternal_moon_radius - 40, 3000}, 65, std::numbers::pi);
    check(initial_bubble.valid(), "initial Eternal Bubble materializes on the left of Moon");
    steps(*instance, 4);
    check(instance->profile(leaf)->orbit_radius > eternal_moon_radius + 39 &&
              (instance->bodies().find(leaf)->position - instance->bodies().find(moon)->position)
                      .length() > eternal_moon_radius + 35,
          "neutral orbit clears Eternal Moon's native 257.14 rendered radius");
    double previous_x = instance->bodies().find(moon)->position.x;
    int pops = 0;
    bool reloaded_away_from_moon = false;
    bool pushed_left = false;
    bool defend_cleared_moon = false;
    std::uint32_t seq = 1;
    for (int tick = 0; tick < 16; ++tick) {
      instance->enqueue_input(
          core::ConnectionId(1), player(*instance).life,
          {seq++, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_defend_bit), 0, 0,
           255, 1});
      const auto cursor = instance->events().size();
      instance->step(.05);
      if (instance->profile(leaf)->orbit_radius > eternal_moon_radius + 14) {
        defend_cleared_moon = true;
      }
      const double moon_x = instance->bodies().find(moon)->position.x;
      if (moon_x + 1e-6 < previous_x) {
        pushed_left = true;
      }
      previous_x = moon_x;
      for (std::size_t i = cursor; i < instance->events().size(); ++i) {
        const auto& ev = instance->events()[i];
        if (std::holds_alternative<w::event::PetalPropel>(ev.payload)) {
          ++pops;
        }
        if (std::holds_alternative<w::event::PetalRecharged>(ev.payload)) {
          if (std::abs(ev.position.x - moon_x) > 150) {
            reloaded_away_from_moon = true;
          }
        }
      }
    }
    check(defend_cleared_moon,
          "defending orbit stays outside Eternal Moon's native 257.14 rendered radius");
    check(pops >= 3, "holding defend triggers multiple Eternal Bubble reload-and-propel cycles");
    check(!reloaded_away_from_moon,
          "reloaded Bubble materializes at the active Moon anchor rather than the distant flower");
    check(!pushed_left && instance->bodies().find(moon)->position.x > 3150,
          "Bubble on the left of Moon continuously propels Moon right even when the player stands right of Moon");
  }

  // 2. Web, Missile, Laser, and Pearl orbiting on the right of Moon (between Moon and a
  //    distant player further right) must orient, launch, and leash radially away from Moon.
  {
    auto instance = world();
    auto rules = instance->combat_rules();
    rules.orbit_speed = .001;
    instance->set_combat_rules(rules);
    const auto flower = player(*instance).body;
    instance->bodies().find(flower)->position = {4200, 3000};
    instance->profile(flower)->previous_position = {4200, 3000};
    const auto moon = petal(*instance, w::Petal::moon, {3000, 3000}, w::Rarity::mythic);
    const auto web = instance->spawn_petal_from_catalog(
        player(*instance).life, w::Petal::web, w::Rarity::common, {3212, 3000}, 65, 0);
    const auto missile = instance->spawn_petal_from_catalog(
        player(*instance).life, w::Petal::missile, w::Rarity::common, {3212, 3000}, 65, 0);
    const auto laser = instance->spawn_petal_from_catalog(
        player(*instance).life, w::Petal::laser, w::Rarity::common, {3212, 3000}, 65, 0);
    const auto pearl = instance->spawn_petal_from_catalog(
        player(*instance).life, w::Petal::pearl, w::Rarity::common, {3160, 3000}, 65, 0);
    steps(*instance, 20);
    check(instance->bodies().find(laser)->facing.x > 0.9,
          "Laser on the right of Moon aims radially outward from Moon, not left away from the player");
    const double pearl_before = instance->bodies().find(pearl)->position.x;
    instance->enqueue_input(
        core::ConnectionId(1), player(*instance).life,
        {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_attack_bit), 0, 0, 255,
         1});
    instance->step(.05);
    check(instance->profile(web)->web_flight && instance->profile(web)->velocity.x > 100,
          "Web on the right of Moon launches rightward away from Moon");
    check(instance->profile(missile)->kind == w::EntityKind::projectile &&
              instance->profile(missile)->velocity.x > 100,
          "Missile on the right of Moon launches rightward away from Moon");
    check(instance->bodies().find(pearl)->position.x > pearl_before,
          "Pearl deployed on the right of Moon is pushed rightward away from Moon");
    (void)moon;
  }
}

void moon_and_shortcut_collision_boxes() {
  auto instance = world();
  const auto moon = petal(*instance, w::Petal::moon, {3400, 3000}, w::Rarity::mythic);
  const auto rock = instance->spawn_mob(w::Mob::rock, {3500, 3000}, 60, 1e9);
  instance->profile(rock)->damage = 0;
  instance->step(.05);
  const double expected_separation = 6 * 28.5714286 + 60;
  check((instance->bodies().find(moon)->position - instance->bodies().find(rock)->position).length() >=
            expected_separation - 1e-4,
        "Moon's full native body separates from a solid mob");

  instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  instance->step(.05);
  const auto first = player(*instance).body;
  const auto second = instance->players().find_account(core::AccountId(2))->body;
  instance->bodies().find(first)->position = {445, 300};
  instance->bodies().find(second)->position = {455, 300};
  instance->step(.05);
  check((instance->bodies().find(first)->position - instance->bodies().find(second)->position).length() >= 50 - 1e-5,
        "flowers retain their collision boxes inside a shortcut");
}

void second_chance_resets_after_continuing() {
  for (const bool return_to_menu : {false, true}) {
    auto instance = world({}, {68});
    const auto flower = player(*instance).body;
    const auto enemy = instance->spawn_mob(w::Mob::rock, {3035, 3000}, 35, 1e9);
    instance->profile(enemy)->damage = 1e6;
    instance->step(.05);
    check(player(*instance).phase == sim::PlayerPhase::alive && instance->profile(flower)->health == 1,
          "the first lethal hit consumes Second Chance");
    instance->profile(flower)->status.invulnerable_until = 0;
    instance->profile(flower)->status.second_chance_until = 0;
    instance->profile(flower)->knockback = {};
    instance->bodies().find(flower)->position = {3000, 3000};
    instance->bodies().find(enemy)->position = {3035, 3000};
    instance->step(.05);
    check(player(*instance).phase == sim::PlayerPhase::dead, "the cooldown prevents a second use in one run");
    instance->bodies().find(enemy)->position = {5000, 5000};
    if (return_to_menu) {
      instance->enqueue_leave(core::ConnectionId(1), sim::LeaveKind::voluntary);
      instance->step(.05);
      instance->enqueue_join(core::AccountId(1), core::ConnectionId(1));
    } else {
      instance->enqueue_respawn(core::ConnectionId(1), player(*instance).life);
    }
    instance->step(.05);
    const auto next = player(*instance).body;
    instance->profile(next)->status.invulnerable_until = 0;
    instance->profile(next)->health = 10;
    instance->bodies().find(enemy)->position = instance->bodies().find(next)->position + core::Vec2{35, 0};
    instance->step(.05);
    check(player(*instance).phase == sim::PlayerPhase::alive && instance->profile(next)->health == 1,
          "continuing after death resets Second Chance before its old cooldown expires");
  }
}

void privet_bursts_existing_poison_once() {
  for (const bool poisoned : {false, true}) {
    auto instance = world();
    const auto berry = petal(*instance, w::Petal::privet, {3160, 3000});
    const auto target = instance->spawn_mob(w::Mob::rock, {3160, 3000}, 40, 10000);
    instance->profile(target)->damage = 0;
    if (poisoned) {
      instance->profile(target)->status.poison_dps = 100;
      instance->profile(target)->status.poison_until = instance->elapsed() + 10;
    }
    instance->step(.001);
    double burst{};
    unsigned hits{};
    for (const auto& event : instance->events()) {
      const auto* health = event.get<w::event::HealthChange>();
      if (health && event.entity == target && health->hit.cause == w::DamageCause::privet) {
        burst -= health->delta;
        ++hits;
      }
    }
    check(poisoned ? hits == 1 && std::abs(burst - 20) < 1e-6 : hits == 0,
          "Privet bursts one fifth of existing poison DPS exactly once and has no base damage");
    check(!instance->profile(berry), "Privet breaks on contact even against a zero-damage mob");
  }
}

void chip_evades_damage_except_lightning() {
  auto instance = world();
  const auto chip = petal(*instance, w::Petal::chip, {3065, 3000});
  check(std::abs(instance->profile(chip)->evasion - .9) < 1e-6,
        "Chip receives its own catalog evasion");
  check(instance->profile(player(*instance).body)->evasion == 0,
        "Chip does not grant evasion to the flower");
  for (const auto kind : {w::DamageKind::physical, w::DamageKind::poison,
                          w::DamageKind::lightning}) {
    instance->profile(chip)->health = 1;
    const auto cursor = instance->event_cursor();
    for (unsigned hit = 0; hit < 200; ++hit) {
      if (kind == w::DamageKind::poison) {
        instance->profile(chip)->status.poison_dps = 1;
        instance->profile(chip)->status.poison_until = instance->elapsed() + .002;
      } else {
        projectile_hit(*instance, chip, .001, true,
                       kind == w::DamageKind::lightning ? w::Petal::blueberries : w::Petal::basic);
      }
      instance->step(.001);
    }
    instance->profile(chip)->status.poison_until = 0;
    unsigned dodges{};
    for (auto event = instance->events_after(cursor); event != instance->events().end(); ++event) {
      if (event->template is<florr::world::event::DamageDodged>() && event->entity == chip) ++dodges;
    }
    check(kind == w::DamageKind::lightning ? dodges == 0 : dodges > 150 && dodges < 200,
          "Chip evades about 90 percent of physical and poison hits, but never lightning");
  }
}

void card_keeps_type_and_uses_suit_stats() {
  auto instance = world();
  auto card = petal(*instance, w::Petal::card, {3065, 3000});
  check(instance->profile(card)->card_suit == 0 && instance->profile(card)->max_health == 30 &&
            instance->profile(card)->damage == 5,
        "a newly equipped Card starts as Spades");
  std::array<bool, 4> seen{};
  for (unsigned cycle = 0; cycle < 24; ++cycle) {
    const auto* value = instance->profile(card);
    check(value && value->petal == w::Petal::card && value->card_suit < 4,
          "Card remains a Card after recharging");
    const auto suit = value->card_suit;
    seen[suit] = true;
    check(value->max_health == std::array{30., 25., 20., 15.}[suit] &&
              value->damage == std::array{5., 10., 15., 20.}[suit],
          "Card health and damage match the visible suit");
    instance->profile(card)->health = 0;
    instance->step(.001);
    check(!instance->profile(card), "a lethal hit starts Card's recharge");
    steps(*instance, 52);
    card = {};
    for (const auto& state : instance->petal_states()) {
      if (state.kind == w::Petal::card) card = state.entity;
    }
  }
  check(std::all_of(seen.begin(), seen.end(), [](bool value) { return value; }),
        "Card can reroll all four suits after death");
}

void nazar_absorbs_physical_lightning_and_poison_per_tick() {
  auto instance = world();
  const auto nazar = petal(*instance, w::Petal::nazar, {3065, 3000});
  const auto flower = player(*instance).body;
  auto* value = instance->profile(flower);

  // Charge 1: lightning damage is reduced by 98%.
  const auto before_lightning = value->health;
  projectile_hit(*instance, flower, 10, true, w::Petal::blueberries);
  instance->step(.001);
  check(std::abs(before_lightning - value->health - .2) < 1e-6 &&
            instance->absorb_charges(player(*instance).life) == 2,
        "Nazar mitigates lightning damage by 98% and consumes one charge");

  // Charge 2: multiple poison sources and a mid-tick expiry boundary in the same tick
  // must be reduced by 98% while consuming only ONE Nazar charge for that tick.
  const double before_poison = value->health;
  value->status.poison_effects.push_back(
      w::PoisonEffect{.dps = 100.0, .until = instance->elapsed() + .025, .mob = w::Mob::spider});
  value->status.poison_effects.push_back(
      w::PoisonEffect{.dps = 100.0, .until = instance->elapsed() + .10, .mob = w::Mob::scorpion});
  instance->step(.05);
  // Raw poison in this tick: spider 100*0.025=2.5 + scorpion 100*0.05=5.0 -> 7.5 total; 2% = 0.15.
  check(std::abs(before_poison - value->health - .15) < 1e-6 &&
            instance->absorb_charges(player(*instance).life) == 1,
        "Nazar absorbs all poison sub-events in one tick using a single charge");

  // Charge 3: next tick's poison consumes the third charge and breaks Nazar.
  const double before_last_charge = value->health;
  instance->step(.05);
  // Raw poison in tick 2: scorpion 100*0.05=5.0 -> 2% = 0.10.
  check(std::abs(before_last_charge - value->health - .10) < 1e-6 &&
            !instance->profile(nazar) && instance->absorb_charges(player(*instance).life) == 0,
        "third charge absorbs the next poison tick and breaks Nazar into reload");

  // Unmitigated hit after Nazar breaks.
  const double before_full = value->health;
  projectile_hit(*instance, flower, 10, true);
  instance->step(.001);
  check(std::abs(before_full - value->health - 10) < 1e-6,
        "after Nazar breaks, subsequent damage is no longer mitigated");
}

void lightning_chain_measures_body_edges() {
  for (const double gap : {299., 301.}) {
    auto instance = world();
    petal(*instance, w::Petal::lightning, {3160, 3000});
    const auto first = instance->spawn_mob(w::Mob::rock, {3160, 3000}, 50, 1e9);
    const auto next = instance->spawn_mob(w::Mob::rock, {3160 + 50 + 100 + gap, 3000}, 100, 1e9);
    instance->profile(first)->damage = instance->profile(next)->damage = 0;
    instance->step(.001);
    const bool chained = std::any_of(instance->events().begin(), instance->events().end(),
        [&](const auto& event) { return event.template is<florr::world::event::LightningArc>() && event.entity == next; });
    check(chained == (gap < 300), "Lightning shares Battery's 300-unit edge-to-edge chain range");
  }
}

void egg_hatch_probability_position_and_target() {
  for (const auto egg_kind : {w::Mob::ant_egg, w::Mob::fire_ant_egg, w::Mob::termite_egg}) {
    auto instance = world();
    const auto baby_kind = egg_kind == w::Mob::fire_ant_egg ? w::Mob::fire_ant_baby
                           : egg_kind == w::Mob::termite_egg ? w::Mob::termite_baby : w::Mob::ant_baby;
    std::vector<core::EntityId> eggs;
    for (unsigned index = 0; index < 200; ++index) {
      const core::Vec2 center{500. + (index % 20) * 250., 500. + (index / 20) * 250.};
      const auto egg = instance->spawn_mob_from_catalog(egg_kind, w::Rarity::common, center);
      eggs.push_back(egg);
      projectile_hit(*instance, egg, 1e9);
    }
    instance->step(.001);
    std::vector<core::Vec2> centers;
    for (const auto& event : instance->events()) {
      if (event.template is<florr::world::event::Death>() && std::find(eggs.begin(), eggs.end(), event.entity) != eggs.end()) {
        centers.push_back(event.position);
      }
    }
    std::vector<std::pair<core::EntityId, double>> babies;
    const auto flower = instance->bodies().find(player(*instance).body)->position;
    for (const auto& body : instance->bodies().snapshot()) {
      const auto* value = instance->profile(body.id);
      if (!value || value->mob != baby_kind) continue;
      check(std::any_of(centers.begin(), centers.end(), [&](const auto center) {
              return (center - body.position).length() < 1e-6;
            }), "a defeated egg hatches at its exact center");
      check(instance->view(body.id)->mob_state & 1, "a newly hatched baby is already angry");
      babies.emplace_back(body.id, (body.position - flower).length());
    }
    check(babies.size() >= 8 && babies.size() <= 35,
          "every egg family rolls a ten-percent hatch chance instead of guaranteed hatching");
    steps(*instance, 10);
    unsigned chasing{};
    for (const auto& [id, distance] : babies) {
      if (const auto* body = instance->bodies().find(id);
          body && (body->position - flower).length() < distance - 5) ++chasing;
    }
    check(chasing == babies.size(), "all egg hatchlings chase the player who broke their egg");
  }
}

void crown_summon_and_mummy_totem_exclusion() {
  auto instance = world();
  petal(*instance, w::Petal::pharaoh_crown, {3065, 3000}, w::Rarity::unique);
  steps(*instance, 100);
  bool summoned{};
  for (const auto& body : instance->bodies().snapshot()) {
    const auto* value = instance->profile(body.id);
    if (!value || value->mob != w::Mob::beetle_mummy || !value->owner.valid()) continue;
    check(value->rarity == w::Rarity::mythic, "Unique Pharaoh Crown summons Mythic Mummy Beetles");
    summoned = true;
  }
  check(summoned, "Pharaoh Crown produces its summons");
  const auto totem = petal(*instance, w::Petal::totem, {3065, 3000});
  const auto mummy = instance->spawn_mob_from_catalog(w::Mob::beetle_mummy, w::Rarity::common,
                                                     {4000, 3000});
  projectile_hit(*instance, mummy, 1e9);
  steps(*instance, 50);
  check(instance->profile(totem)->petal_counter == 0,
        "Mummy Beetle deaths retain the existing Totem exclusion");
  const auto rock = instance->spawn_mob(w::Mob::rock, {4200, 3000}, 30, 10);
  projectile_hit(*instance, rock, 100);
  instance->step(.001);
  check(instance->profile(totem)->petal_counter == 1, "ordinary kills still add Totem stacks");
}

void defeated_summons_transfer_aggro_to_their_living_owner() {
  for (const auto kind : {w::Mob::ant_soldier}) {
    for (unsigned owner_state = 0; owner_state < 3; ++owner_state) {
      auto instance = world();
      const auto flower = player(*instance).body;
      const auto enemy = instance->spawn_mob(kind, {3300, 3000}, 15, 1e6);
      const auto summoned = instance->spawn_mob(w::Mob::beetle, {3305, 3000}, 15, 1e6);
      auto* ally = instance->profile(summoned);
      ally->owner = player(*instance).account;
      ally->owner_life = player(*instance).life;
      ally->petal = w::Petal::beetle_egg;
      ally->damage = 1;
      instance->profile(enemy)->damage = 0;
      instance->step(.001);
      check(instance->view(enemy)->mob_state & 1, "the enemy retaliates against a living summon");
      instance->bodies().find(flower)->position = {2300, 3000};
      instance->bodies().find(enemy)->position = {3300, 3000};
      instance->profile(enemy)->knockback = {};
      projectile_hit(*instance, summoned, 1e9, true);
      if (owner_state == 1) instance->profile(flower)->health = 0;
      if (owner_state == 2) instance->profile(flower)->status.invulnerable_until = 100;
      steps(*instance, 6);
      check(!instance->profile(summoned), "the defeated summon is removed");
      if (owner_state == 0) {
        check((instance->view(enemy)->mob_state & 1) &&
                  instance->bodies().find(enemy)->position.x < 3290,
              "both neutral and aggressive pursuers inherit the distant summon owner's target");
      } else {
        check(!(instance->view(enemy)->mob_state & 1),
              "a dead or invulnerable summon owner does not inherit aggro");
      }
    }
  }
}

void invulnerability_prevents_aggro() {
  for (const auto kind : {w::Mob::ant_soldier}) {
    for (const bool summon_attack : {false, true}) {
      auto instance = world();
      const auto flower = player(*instance).body;
      instance->profile(flower)->status.invulnerable_until = 100;
      const auto enemy = instance->spawn_mob(kind, {3250, 3000}, 15, 1e6);
      instance->profile(enemy)->damage = 0;
      if (summon_attack) {
        const auto summoned = instance->spawn_mob(w::Mob::beetle, {3255, 3000}, 15, 1e6);
        auto* ally = instance->profile(summoned);
        ally->owner = player(*instance).account;
        ally->owner_life = player(*instance).life;
        ally->damage = 1;
      } else {
        projectile_hit(*instance, enemy, 1);
      }
      instance->step(.001);
      check(!(instance->view(enemy)->mob_state & 1),
            "an invulnerable flower's damage and summons do not provoke nearby enemies");
      instance->profile(flower)->status.invulnerable_until = instance->elapsed() + .05;
      instance->bodies().find(enemy)->position = {3250, 3000};
      if (!summon_attack) projectile_hit(*instance, enemy, 1);
      instance->step(.05);
      check(instance->view(enemy)->mob_state & 1,
            "ordinary aggression resumes exactly when invulnerability ends");
      instance->profile(flower)->status.invulnerable_until = 100;
      instance->step(.05);
      check(!(instance->view(enemy)->mob_state & 1),
            "invulnerability also releases an existing hostile lock");
    }
  }

  auto instance = world();
  instance->profile(player(*instance).body)->status.invulnerable_until = 100;
  const auto rock = instance->spawn_mob(w::Mob::rock, {3100, 3000}, 15, 1e6);
  instance->profile(rock)->damage = 0;
  const auto uranium = instance->spawn_entity(w::EntityKind::petal, "test radiation",
      {3000, 3000}, 1, 100, player(*instance).account, player(*instance).life);
  auto* radiation = instance->profile(uranium);
  radiation->petal = w::Petal::uranium;
  radiation->effect_radius = 220;
  radiation->damage = 10;
  radiation->lifetime = instance->elapsed() + 10;
  steps(*instance, 20);
  check(instance->profile(rock)->health < 1e6 && !(instance->view(rock)->mob_state & 1),
        "forced radiation provocation also respects the owner's invulnerability");
  const auto burrow = instance->spawn_mob_from_catalog(w::Mob::fire_ant_burrow,
      w::Rarity::common, {3200, 3000});
  instance->step(.05);
  check(std::none_of(instance->events().begin(), instance->events().end(), [&](const auto& event) {
          return event.template is<w::event::MobBurrowTrigger>() && event.entity == burrow;
        }), "an invulnerable flower cannot trigger a Fire Ant Burrow");
  instance->profile(player(*instance).body)->status.invulnerable_until = 0;
  instance->step(.05);
  check(std::any_of(instance->events().begin(), instance->events().end(), [&](const auto& event) {
          return event.template is<w::event::MobBurrowTrigger>() && event.entity == burrow;
        }), "a Fire Ant Burrow can trigger after invulnerability ends");
}
void dust_fans_out_when_attacking() {
  w::Loadout equipment{};
  equipment[0] = {w::Petal::wing, w::Rarity::ultra};
  equipment[1] = {w::Petal::wing, w::Rarity::ultra};
  equipment[2] = {w::Petal::wing, w::Rarity::ultra};
  equipment[3] = {w::Petal::wing, w::Rarity::legendary};
  equipment[4] = {w::Petal::dust, w::Rarity::ultra};
  auto instance = world(equipment);
  auto rules = instance->combat_rules();
  rules.orbit_speed = .001;
  instance->set_combat_rules(rules);
  steps(*instance, 40);

  const auto dust_positions = [&] {
    std::vector<core::Vec2> positions;
    for (const auto& state : instance->petal_states()) {
      if (state.kind == w::Petal::dust) {
        const auto* body = instance->bodies().find(state.entity);
        check(body != nullptr, "every recharged Dust copy has a body");
        positions.push_back(body->position);
      }
    }
    return positions;
  };

  auto neutral = dust_positions();
  check(neutral.size() == 3, "Ultra Dust has three copies");
  for (std::size_t i = 0; i < neutral.size(); ++i) {
    for (std::size_t j = i + 1; j < neutral.size(); ++j) {
      check((neutral[i] - neutral[j]).length() < 35,
            "Dust copies clump together like Sand while neutral");
    }
  }

  instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
      {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_attack_bit), 0, 0, 255, 1});
  steps(*instance, 60);
  auto attacking = dust_positions();
  check(attacking.size() == 3, "all three Dust copies remain active while attacking");
  for (std::size_t i = 0; i < attacking.size(); ++i) {
    for (std::size_t j = i + 1; j < attacking.size(); ++j) {
      check((attacking[i] - attacking[j]).length() > 90,
            "Dust copies fan out into separate orbit positions like Light while attacking");
    }
  }

  instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
      {2, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_defend_bit), 0, 0, 255, 1});
  steps(*instance, 60);
  auto defending = dust_positions();
  for (std::size_t i = 0; i < defending.size(); ++i) {
    for (std::size_t j = i + 1; j < defending.size(); ++j) {
      check((defending[i] - defending[j]).length() < 35,
            "Dust copies re-clump together while defending");
    }
  }
}

void honey_attracts_mobs_across_range_and_pursuits() {
  w::Loadout equipment{};
  equipment[0] = {w::Petal::honey, w::Rarity::mythic};
  auto instance = world(equipment);
  const auto flower = player(*instance).body;
  // Ground Honey should still lure mobs even while the flower is briefly spawn-invulnerable.
  instance->profile(flower)->status.invulnerable_until = 100;
  steps(*instance, 12);
  instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
      {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_attack_bit), 0, 0, 255, 1});
  instance->step(.05);
  const auto status = instance->petal_slot_status(player(*instance).life)[0];
  const auto honey = status.petals[0];
  check(honey.valid() && instance->profile(honey) && !instance->profile(honey)->orbit &&
            instance->profile(honey)->knockback.length() > 1000,
        "activated Honey throws outward radially like Web");
  check(instance->profile(honey)->effect_radius >= 2200,
        "ground Honey has a 2200-unit attraction radius");
  instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
      {2, sim::input_baseline_bit, 0, 0, 255, 1});
  steps(*instance, 25);
  const auto ground = instance->bodies().find(honey)->position;
  instance->bodies().find(flower)->position = ground + core::Vec2{1500, 0};

  // Mobs far beyond the old 1000-unit radius, including standoff/strafe, stationary-idle,
  // and previously uncalibrated mobs (ant_baby, ladybug_shiny), must approach Honey at full speed.
  const auto scorpion = instance->spawn_mob_from_catalog(
      w::Mob::scorpion, w::Rarity::common, ground + core::Vec2{0, 1500});
  const auto starfish = instance->spawn_mob_from_catalog(
      w::Mob::starfish, w::Rarity::common, ground + core::Vec2{750, 0});
  const auto crab = instance->spawn_mob_from_catalog(
      w::Mob::crab, w::Rarity::common, ground + core::Vec2{-400, 0});
  const auto baby_ant = instance->spawn_mob_from_catalog(
      w::Mob::ant_baby, w::Rarity::common, ground + core::Vec2{420, -420});
  const auto shiny_bug = instance->spawn_mob_from_catalog(
      w::Mob::ladybug_shiny, w::Rarity::common, ground + core::Vec2{-420, -420});
  const auto jellyfish = instance->spawn_mob_from_catalog(
      w::Mob::jellyfish, w::Rarity::common, ground + core::Vec2{0, -400});
  const auto square = instance->spawn_mob_from_catalog(
      w::Mob::square, w::Rarity::common, ground + core::Vec2{0, 200});
  for (const auto mob : {scorpion, starfish, crab, baby_ant, shiny_bug, jellyfish, square}) {
    instance->profile(mob)->damage = 0;
  }
  steps(*instance, 40);
  check((instance->bodies().find(scorpion)->position - ground).length() < 1100,
        "Scorpion is lured across the expanded 2200-unit radius");
  check((instance->bodies().find(starfish)->position - ground).length() < 550,
        "Starfish is attracted by Honey despite stationary idle behavior");
  check((instance->bodies().find(crab)->position - ground).length() < 200,
        "Crab walks directly to Honey instead of holding standoff");
  check((instance->bodies().find(baby_ant)->position - ground).length() < 150 &&
            (instance->bodies().find(shiny_bug)->position - ground).length() < 150,
        "Baby Ant and Shiny Ladybug chase Honey at full ~300 speed instead of 65");
  check((instance->view(jellyfish)->mob_state & 1) == 0,
        "Jellyfish remains immune to Honey");
  check((instance->view(square)->mob_state & 1) == 0,
        "Square remains immune to Honey");

  // Confirm 15s Honey immunity cadence: still attracted past 6s, immune after 15s.
  steps(*instance, 120);  // +6s (total 8s)
  check((instance->view(baby_ant)->mob_state & 1) != 0,
        "Honey lure persists past the old 6-second immunity cutoff");
  steps(*instance, 160);  // +8s (total 16s > 15s)
  check(std::any_of(instance->events().begin(), instance->events().end(), [&](const auto& event) {
          return event.template is<w::event::MobHoneyImmune>() && event.entity == baby_ant;
        }),
        "Honey immunity develops after 15 seconds of cumulative exposure");

  // Verify Web, Electric Web, Monstera, and Uranium respect A+B activation delay and throw outward.
  for (const auto kind : {w::Petal::web, w::Petal::electric_web, w::Petal::monstera, w::Petal::uranium}) {
    w::Loadout throw_eq{};
    throw_eq[0] = {kind, w::Rarity::common};
    auto w_throw = world(throw_eq);
    const auto entity = w_throw->petal_states().front().entity;
    w_throw->enqueue_input(
        core::ConnectionId(1), player(*w_throw).life,
        {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_attack_bit), 0, 0, 255, 1});
    w_throw->step(.05);
    check(w_throw->profile(entity) && w_throw->profile(entity)->orbit,
          "throwable petal waits for its A+B activation delay before launching");
    steps(*w_throw, kind == w::Petal::uranium ? 28 : 8);
    const auto* prof = w_throw->profile(entity);
    check(prof && !prof->orbit &&
              (kind == w::Petal::web || kind == w::Petal::electric_web
                   ? prof->web_flight && prof->velocity.length() > 1000
                   : prof->knockback.length() > 1000),
          "throwable petal launches radially outward once A+B activation delay finishes");
  }
}

void carrot_radial_launch_range_and_bounces() {
  w::Loadout equipment{};
  equipment[0] = {w::Petal::carrot, w::Rarity::common};
  auto instance = world(equipment);
  const auto flower = player(*instance).body;
  steps(*instance, 12);
  const auto carrot = instance->petal_slot_status(player(*instance).life)[0].petals[0];
  check(carrot.valid() && instance->bodies().find(carrot) != nullptr, "Carrot materializes in orbit");
  const auto radial =
      core::normalized_or(instance->bodies().find(carrot)->position -
                              instance->bodies().find(flower)->position,
                          {1, 0}, 1e-9);
  const auto orbit_facing = instance->bodies().find(carrot)->facing;
  check(orbit_facing.dot(radial) > 0.9,
        "orbiting Carrot faces radially outward from the flower");

  // Aim mouse opposite to radial facing; Carrot must launch along its radial facing like Missile.
  const double opposite_angle = std::atan2(-radial.y, -radial.x);
  instance->enqueue_input(
      core::ConnectionId(1), player(*instance).life,
      {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_attack_bit),
       opposite_angle, 0, 255, 1});
  instance->step(.05);
  check(instance->profile(carrot) && instance->profile(carrot)->kind == w::EntityKind::projectile,
        "Carrot launches its native body into a projectile");
  const auto launch_dir = core::normalized_or(instance->profile(carrot)->velocity, {1, 0}, 1e-9);
  check(launch_dir.dot(radial) > 0.9,
        "launched Carrot flies radially outward instead of turning toward mouse aim");
  const auto start_pos = instance->bodies().find(carrot)->position;
  // Place Carrot flying east in open space to confirm extended range > 1500 units.
  const auto center = instance->bodies().find(flower)->position;
  instance->bodies().find(carrot)->position = center;
  instance->profile(carrot)->projectile_heading = {1, 0};
  instance->profile(carrot)->velocity = {600, 0};
  instance->profile(carrot)->petal_projectile_inertia = {};
  steps(*instance, 50);
  check(instance->bodies().find(carrot) != nullptr &&
            (instance->bodies().find(carrot)->position.x - center.x) > 1400,
        "Carrot travels well past the old short range during its extended lifetime");
  (void)start_pos;

  // Test bouncing off a map boundary wall cleanly.
  const auto bounds = instance->map().bounds();
  const auto near_right = core::Vec2{bounds.max_x - 50, center.y};
  instance->bodies().find(carrot)->position = near_right;
  instance->profile(carrot)->previous_position = near_right;
  instance->profile(carrot)->projectile_heading = {1, 0};
  instance->profile(carrot)->velocity = {600, 0};
  instance->profile(carrot)->petal_projectile_inertia = {};
  instance->profile(carrot)->lifetime = 2.0;
  steps(*instance, 3);
  check(instance->profile(carrot) && instance->profile(carrot)->projectile_heading.x < -0.9 &&
            instance->bodies().find(carrot)->facing.x < -0.9,
        "Carrot bounces off walls and flips its velocity and facing");

  // Test bouncing off a mob without instantly dying to 10x multihit.
  const auto mob = instance->spawn_mob_from_catalog(w::Mob::ladybug, w::Rarity::common,
                                                    center + core::Vec2{300, 0});
  instance->profile(mob)->damage = 10;
  instance->profile(mob)->health = 200;
  instance->profile(mob)->max_health = 200;
  const auto carrot_start = center + core::Vec2{260, 0};
  instance->bodies().find(carrot)->position = carrot_start;
  instance->profile(carrot)->previous_position = carrot_start;
  instance->profile(carrot)->projectile_heading = {1, 0};
  instance->profile(carrot)->velocity = {600, 0};
  instance->profile(carrot)->petal_projectile_inertia = {};
  instance->profile(carrot)->health = 18;
  instance->profile(carrot)->max_health = 18;
  instance->profile(carrot)->lifetime = 2.0;
  instance->step(.05);
  check(instance->profile(carrot) && instance->profile(carrot)->health > 0 &&
            instance->profile(carrot)->projectile_heading.x < -0.5,
        "Carrot survives single contact hit and bounces off a mob");
}

void grapes_and_peas_cluster_defend_and_poison() {
  // Normal orbit must show all 4 clustered copies spread around the slot orbit point.
  for (const auto kind : {w::Petal::peas, w::Petal::grapes}) {
    w::Loadout equipment{};
    equipment[0] = {kind, w::Rarity::common};
    auto instance = world(equipment);
    steps(*instance, 12);
    const auto status = instance->petal_slot_status(player(*instance).life)[0];
    std::vector<core::Vec2> positions;
    for (std::size_t i = 0; i < 4; ++i) {
      check(status.petals[i].valid() && instance->bodies().find(status.petals[i]) != nullptr,
            "Peas/Grapes materialize all four orbiting copies in normal state");
      positions.push_back(instance->bodies().find(status.petals[i])->position);
    }
    double min_gap = 1e9;
    for (std::size_t i = 0; i < positions.size(); ++i) {
      for (std::size_t j = i + 1; j < positions.size(); ++j) {
        min_gap = std::min(min_gap, (positions[i] - positions[j]).length());
      }
    }
    check(min_gap > 5.0, "Peas/Grapes orbiting copies are spread into a cluster instead of stacked");
  }

  // Grapes must fire on defend AND inflict poison damage on hit.
  w::Loadout equipment{};
  equipment[0] = {w::Petal::grapes, w::Rarity::common};
  auto instance = world(equipment);
  steps(*instance, 12);
  instance->enqueue_input(
      core::ConnectionId(1), player(*instance).life,
      {1, static_cast<std::uint8_t>(sim::input_baseline_bit | sim::input_defend_bit), 0, 0, 255, 1});
  instance->step(.05);
  std::vector<core::EntityId> shots;
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind == w::EntityKind::projectile && entity.petal == w::Petal::grapes) {
      shots.push_back(entity.id);
    }
  }
  check(shots.size() == 4, "Grapes launches four projectiles when defending");
  check(instance->profile(shots.front())->poison_on_hit > 30.0 &&
            instance->profile(shots.front())->poison_seconds > 0.5,
        "launched Grapes carries exported poison_per_second and poison_duration_seconds");

  const auto target = instance->spawn_mob_from_catalog(w::Mob::rock, w::Rarity::common,
                                                       instance->bodies().find(player(*instance).body)->position +
                                                           core::Vec2{400, 0});
  instance->profile(target)->damage = 0;
  instance->profile(target)->armor = 0;
  instance->profile(target)->health = 1000;
  instance->profile(target)->max_health = 1000;
  const auto hit_pos = instance->bodies().find(target)->position;
  instance->bodies().find(shots.front())->position = hit_pos;
  instance->profile(shots.front())->previous_position = hit_pos;
  instance->profile(shots.front())->velocity = {};
  instance->step(.05);
  check(instance->profile(target)->status.poisoned(instance->elapsed()),
        "Grapes projectile inflicts poison status on hit");
  const double after_hit_hp = instance->profile(target)->health;
  steps(*instance, 15);
  check(instance->profile(target)->health < after_hit_hp - 15.0,
        "Grapes poison deals sustained poison damage over its duration");
}

void status_corrupted_players_pvp_without_corruption_petal() {
  auto make_coop = [](w::Loadout first_eq = {}, w::Loadout second_eq = {}) {
    auto instance = world(first_eq, {}, 0, "garden");
    instance->set_squad_handler([](core::AccountId) {
      return std::vector{core::AccountId(1), core::AccountId(2)};
    });
    instance->enqueue_loadout(core::AccountId(2), second_eq);
    instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    instance->step(.05);
    const auto p1 = instance->players().find_account(core::AccountId(1))->body;
    const auto p2 = instance->players().find_account(core::AccountId(2))->body;
    for (const auto body : {p1, p2}) {
      instance->profile(body)->status.invulnerable_until = 0;
      instance->profile(body)->armor = 0;
    }
    return instance;
  };
  auto collide_and_damage = [](w::WorldInstance& instance) {
    const auto p1 = instance.players().find_account(core::AccountId(1))->body;
    const auto p2 = instance.players().find_account(core::AccountId(2))->body;
    instance.bodies().find(p1)->position = {3000, 3000};
    instance.profile(p1)->previous_position = {3000, 3000};
    instance.bodies().find(p2)->position = {3025, 3000};
    instance.profile(p2)->previous_position = {3025, 3000};
    const double hp1 = instance.profile(p1)->health;
    const double hp2 = instance.profile(p2)->health;
    instance.step(.05);
    return std::pair{hp1 - instance.profile(p1)->health, hp2 - instance.profile(p2)->health};
  };

  // 1. Two status-corrupted players (e.g. Gambler aura) PvP each other on cooperative maps.
  {
    auto instance = make_coop();
    const auto p1 = instance->players().find_account(core::AccountId(1))->body;
    const auto p2 = instance->players().find_account(core::AccountId(2))->body;
    instance->profile(p1)->status.corrupted_until = instance->elapsed() + 10;
    instance->profile(p2)->status.corrupted_until = instance->elapsed() + 10;
    const auto [d1, d2] = collide_and_damage(*instance);
    check(d1 > 0 && d2 > 0,
          "two status-corrupted players can PvP each other even on cooperative maps");
  }
  // 2. One status-corrupted player and one normal player cannot PvP.
  {
    auto instance = make_coop();
    const auto p1 = instance->players().find_account(core::AccountId(1))->body;
    instance->profile(p1)->status.corrupted_until = instance->elapsed() + 10;
    const auto [d1, d2] = collide_and_damage(*instance);
    check(d1 == 0 && d2 == 0,
          "a status-corrupted player cannot PvP a non-corrupted player");
  }
  // 3. Two players with Corruption petal equipped (no Gambler status) must NOT PvP.
  {
    w::Loadout corr{};
    corr[0] = {w::Petal::corruption, w::Rarity::ultra};
    auto instance = make_coop(corr, corr);
    const auto [d1, d2] = collide_and_damage(*instance);
    check(d1 == 0 && d2 == 0,
          "players corrupted only by the Corruption petal cannot PvP each other");
  }
  // 4. One status-corrupted player and one Corruption-petal player must NOT PvP.
  {
    w::Loadout corr{};
    corr[0] = {w::Petal::corruption, w::Rarity::ultra};
    auto instance = make_coop({}, corr);
    const auto p1 = instance->players().find_account(core::AccountId(1))->body;
    instance->profile(p1)->status.corrupted_until = instance->elapsed() + 10;
    const auto [d1, d2] = collide_and_damage(*instance);
    check(d1 == 0 && d2 == 0,
          "Corruption petal does not opt a player into status-corrupted PvP");
  }
}

void duplicator_split_petals_apply_effects() {
  const w::TalentSet super_dup{85, 90, 91};
  // 1. Lentil split 1 -> 2 doubles petal attraction range.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::lentil, w::Rarity::ultra};
    auto single = world(loadout);
    auto duplicated = world(loadout, super_dup);
    const double one = single->player_stats(player(*single).life).petal_attraction;
    const double two = duplicated->player_stats(player(*duplicated).life).petal_attraction;
    check(one > 0 && std::abs(two - one * 2.0) < 1e-6,
          "Duplicated Lentil doubles petal attraction range");
  }
  // 2. Faster split 1 -> 2 doubles orbit speed bonus.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::faster, w::Rarity::ultra};
    auto single = world(loadout);
    auto duplicated = world(loadout, super_dup);
    const double one = single->player_stats(player(*single).life).orbit_speed_multiplier - 1.0;
    const double two =
        duplicated->player_stats(player(*duplicated).life).orbit_speed_multiplier - 1.0;
    check(one > 0 && std::abs(two - one * 2.0) < 1e-6,
          "Duplicated Faster doubles orbit speed bonus");
  }
  // 3. Leaf split 1 -> 2 doubles equipped healing rate.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::leaf, w::Rarity::common};
    auto single = world(loadout);
    auto duplicated = world(loadout, super_dup);
    steps(*single, 40);
    steps(*duplicated, 40);
    const auto single_body = player(*single).body;
    const auto dup_body = player(*duplicated).body;
    single->profile(single_body)->health = 50;
    duplicated->profile(dup_body)->health = 50;
    single->step(.05);
    duplicated->step(.05);
    const double healed_one = single->profile(single_body)->health - 50;
    const double healed_two = duplicated->profile(dup_body)->health - 50;
    check(healed_one > 0 && std::abs(healed_two - healed_one * 2.0) < 1e-4,
          "Duplicated Leaf heals at twice the single-copy rate");
  }
  // 4. Lotus split 1 -> 2 doubles poison negation budget.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::lotus, w::Rarity::common};
    auto single = world(loadout);
    auto duplicated = world(loadout, super_dup);
    steps(*single, 60);
    steps(*duplicated, 60);
    const auto one_neg = single->player_stats(player(*single).life).poison_negation_per_second;
    const auto two_neg =
        duplicated->player_stats(player(*duplicated).life).poison_negation_per_second;
    check(one_neg > 0 && std::abs(two_neg - one_neg * 2.0) < 1e-6,
          "Duplicated Lotus doubles poison negation stat");
    const auto sb = player(*single).body;
    const auto db = player(*duplicated).body;
    const double start_hp = single->profile(sb)->max_health;
    single->profile(sb)->health = start_hp;
    duplicated->profile(db)->health = start_hp;
    single->profile(sb)->status.poison_dps = one_neg * 2.5;
    single->profile(sb)->status.poison_until = single->elapsed() + 2.0;
    duplicated->profile(db)->status.poison_dps = one_neg * 2.5;
    duplicated->profile(db)->status.poison_until = duplicated->elapsed() + 2.0;
    single->step(.05);
    duplicated->step(.05);
    const double lost_one = start_hp - single->profile(sb)->health;
    const double lost_two = start_hp - duplicated->profile(db)->health;
    check(lost_one > lost_two && std::abs((lost_one - lost_two) - one_neg * 0.05) < 1e-4,
          "Duplicated Lotus copies each absorb their own poison DPS budget");
  }
  // 5. Triangle split 1 -> 2 grants the second Triangle bonus damage.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::triangle, w::Rarity::common};
    auto duplicated = world(loadout, super_dup);
    steps(*duplicated, 60);
    auto rules = duplicated->combat_rules();
    rules.orbit_speed = .001;
    duplicated->set_combat_rules(rules);
    const auto tri = duplicated->petal_states().front().entity;
    check(tri.valid(), "Duplicated Triangle finishes recharging");
    const auto pos = duplicated->bodies().find(tri)->position;
    const auto target = duplicated->spawn_mob(w::Mob::rock, pos, 50, 1e6);
    duplicated->profile(target)->armor = 0;
    duplicated->profile(target)->damage = 0;
    const auto& row = *catalog()->petal(w::Petal::triangle).rarities[w::Rarity::common];
    const double expected =
        row.attributes.at("triangle_base_damage") + row.attributes.at("triangle_bonus_damage");
    duplicated->step(.05);
    double dealt = 0;
    for (const auto& event : duplicated->events()) {
      const auto* change = event.get<w::event::HealthChange>();
      if (event.entity == target && change && change->hit.source.entity == tri &&
          change->delta < 0) {
        dealt = -change->delta;
        break;
      }
    }
    check(std::abs(dealt - expected) < 1e-4,
          "Duplicated Triangle counts its split copy toward bonus damage");
  }
}

void wild_sandstorm_wanders_randomly_and_super_pulls() {
  // 1. Wild Sandstorm periodically changes heading instead of flying straight forever.
  {
    auto instance = world();
    const auto storm = instance->spawn_mob_from_catalog(
        w::Mob::sandstorm, w::Rarity::common, {4500, 4500});
    instance->profile(storm)->max_health = instance->profile(storm)->health = 1e6;
    instance->profile(storm)->damage = 0;
    unsigned heading_changes = 0;
    core::Vec2 last_window_dir{};
    core::Vec2 window_start = instance->bodies().find(storm)->position;
    for (int window = 0; window < 8; ++window) {
      steps(*instance, 20);  // 1.0s
      const auto* body = instance->bodies().find(storm);
      check(body != nullptr, "Wild Sandstorm remains alive while wandering");
      const auto now = body->position;
      const auto dir = core::normalized_or(now - window_start, {1, 0}, 1e-9);
      if (window > 0 && dir.dot(last_window_dir) < 0.85) {
        ++heading_changes;
      }
      last_window_dir = dir;
      window_start = now;
    }
    check(heading_changes >= 2,
          "Wild Sandstorm periodically changes its wandering heading");
  }
  // 2. Super+ wild Sandstorm pulls nearby players and movable mobs, not petals or stationary mobs;
  //    Soil increases mass to resist the pull; Ultra Sandstorm does not pull.
  {
    auto instance = world();
    const auto flower = player(*instance).body;
    instance->profile(flower)->status.invulnerable_until = 100;
    instance->bodies().find(flower)->position = {3400, 3000};
    const auto petal_id = petal(*instance, w::Petal::basic, {3465, 3000});
    const auto beetle = instance->spawn_mob_from_catalog(
        w::Mob::beetle, w::Rarity::common, {3000, 3400});
    const auto rock = instance->spawn_mob_from_catalog(
        w::Mob::rock, w::Rarity::common, {3000, 2600});
    const auto storm = instance->spawn_mob(w::Mob::sandstorm, {3000, 3000}, 100, 1e9);
    instance->profile(storm)->rarity = w::Rarity::super;
    instance->profile(storm)->damage = 0;
    instance->profile(beetle)->damage = 0;
    instance->profile(beetle)->max_health = instance->profile(beetle)->health = 1e6;
    const auto rock_start = instance->bodies().find(rock)->position;
    steps(*instance, 6);
    check(instance->bodies().find(flower)->position.x < 3380,
          "Super Sandstorm pulls nearby player inward");
    check(instance->profile(beetle) && instance->profile(beetle)->knockback.y < -10,
          "Super Sandstorm pulls nearby movable mob inward");
    check(instance->bodies().find(rock)->position == rock_start &&
              instance->profile(rock)->knockback == core::Vec2{},
          "Super Sandstorm does not pull stationary immovable mobs");
    check(instance->profile(petal_id) && instance->profile(petal_id)->knockback == core::Vec2{},
          "Super Sandstorm does not pull petals");
  }
  {
    w::Loadout soil_loadout{};
    soil_loadout[0] = {w::Petal::soil, w::Rarity::ultra};
    auto bare = world();
    auto heavy = world(soil_loadout);
    bare->bodies().find(player(*bare).body)->position = {3400, 3000};
    heavy->bodies().find(player(*heavy).body)->position = {3400, 3000};
    const auto s1 = bare->spawn_mob(w::Mob::sandstorm, {3000, 3000}, 100, 1e9);
    const auto s2 = heavy->spawn_mob(w::Mob::sandstorm, {3000, 3000}, 100, 1e9);
    bare->profile(s1)->rarity = w::Rarity::super;
    heavy->profile(s2)->rarity = w::Rarity::super;
    bare->step(.05);
    heavy->step(.05);
    const double bare_pull = -bare->profile(player(*bare).body)->knockback.x;
    const double heavy_pull = -heavy->profile(player(*heavy).body)->knockback.x;
    check(bare_pull > 50 && heavy_pull > 0 && heavy_pull < bare_pull * 0.6,
          "Soil reduces Super Sandstorm pull acceleration on heavier flowers");
  }
  {
    auto instance = world();
    const auto flower = player(*instance).body;
    instance->bodies().find(flower)->position = {3400, 3000};
    const auto storm = instance->spawn_mob(w::Mob::sandstorm, {3000, 3000}, 100, 1e9);
    instance->profile(storm)->rarity = w::Rarity::ultra;
    instance->step(.05);
    check(instance->profile(flower)->knockback == core::Vec2{},
          "Ultra Sandstorm does not pull nearby players");
  }
}

void super_bush_summons_diverse_ultra_jungle_mobs() {
  auto instance = world();
  instance->profile(player(*instance).body)->status.invulnerable_until = 1000;
  const auto bush = instance->spawn_mob(w::Mob::bush, {3200, 3200}, 80, 1e9);
  instance->profile(bush)->rarity = w::Rarity::super;
  instance->profile(bush)->armor = 0;
  std::set<w::Mob> seen_species;
  for (int wave = 0; wave < 25; ++wave) {
    // Keep damaging the Bush and clearing earlier summons so multiple summon rolls occur.
    for (const auto& entity : instance->visible_entities()) {
      if (entity.kind == w::EntityKind::mob && entity.id != bush) {
        check(entity.rarity == w::Rarity::ultra,
              "Super Bush summons Ultra jungle mobs");
        seen_species.insert(entity.mob);
        instance->erase_entity(entity.id);
      }
    }
    projectile_hit(*instance, bush, 100);
    steps(*instance, 22);
  }
  for (const auto& entity : instance->visible_entities()) {
    if (entity.kind == w::EntityKind::mob && entity.id != bush) {
      check(entity.rarity == w::Rarity::ultra, "Super Bush summons Ultra jungle mobs");
      seen_species.insert(entity.mob);
    }
  }
  check(seen_species.size() >= 3,
        "Super Bush summons multiple Jungle mob species instead of only Firefly");
  for (const auto kind : seen_species) {
    check(kind == w::Mob::firefly || kind == w::Mob::leafbug || kind == w::Mob::mantis ||
              kind == w::Mob::termite_soldier || kind == w::Mob::wasp,
          "Super Bush only summons its configured Jungle species");
  }
}
}  // namespace

void summon_and_mecha_missile_prioritize_player_nearest() {
  // 1. Summon prefers a mob closer to the owner flower over one closer to the summon itself.
  {
    auto instance = world();
    const auto owner = player(*instance);
    const auto center = instance->bodies().find(owner.body)->position;
    const auto summon = instance->spawn_mob_from_catalog(w::Mob::ant_soldier, w::Rarity::common,
                                                         center + core::Vec2{300, 0});
    instance->profile(summon)->owner = owner.account;
    instance->profile(summon)->owner_life = owner.life;
    instance->profile(summon)->damage = 0;
    const auto near_owner = instance->spawn_mob_from_catalog(
        w::Mob::fire_ant_soldier, w::Rarity::common, center + core::Vec2{-150, 0});
    const auto near_summon = instance->spawn_mob_from_catalog(
        w::Mob::fire_ant_soldier, w::Rarity::common, center + core::Vec2{380, 0});
    instance->profile(near_owner)->damage = instance->profile(near_summon)->damage = 0;
    const double before_x = instance->bodies().find(summon)->position.x;
    instance->step(.05);
    instance->step(.05);
    check(instance->bodies().find(summon)->position.x < before_x,
          "summon moves left toward the hostile mob closer to its owner instead of the mob closer to itself");
  }

  // 2. Guided Mecha Missile steers toward the mob closest to its owner flower,
  //    not a distant mob closer to the missile body.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::mecha_missile, w::Rarity::rare};
    loadout[1] = {w::Petal::mecha_antennae, w::Rarity::rare};
    auto instance = world(loadout);
    steps(*instance, 12);
    const auto owner = player(*instance);
    const auto center = instance->bodies().find(owner.body)->position;
    const auto missile_id = instance->petal_states().front().entity;
    instance->bodies().find(missile_id)->position = center + core::Vec2{260, 0};
    instance->profile(missile_id)->orbit_velocity = {};
    const auto near_owner = instance->spawn_mob(w::Mob::rock, center + core::Vec2{-120, 0}, 20, 1e6);
    const auto near_missile = instance->spawn_mob(w::Mob::rock, center + core::Vec2{360, 0}, 20, 1e6);
    instance->profile(near_owner)->damage = instance->profile(near_missile)->damage = 0;
    instance->enqueue_input(core::ConnectionId(1), owner.life,
                            {1, sim::input_attack_bit, 0, 0, 255, 1});
    instance->step(.05);
    instance->step(.05);
    // Missile started at +260 moving right; steering toward near_owner (-120) must pull velocity leftward.
    const auto* launched = instance->profile(missile_id);
    check(launched && launched->homing && launched->velocity.x < 1000,
          "Mecha Missile prioritizes steering toward the mob closest to the player");
  }
}

void players_do_not_collide_near_portals() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"garden","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],
    "warps":[{"id":"w1","name":"to_desert","kind":"warp","x":1500,"y":1500,"map":"desert","warpPoint":"from_garden",
              "shape":{"kind":"point","points":[[1500,1500]]}}],
    "respawnAreas":[]
  })");
  auto instance = std::make_unique<w::WorldInstance>(core::WorldInstanceId(95), std::move(map), 7, catalog());
  instance->enqueue_loadout(core::AccountId(1), {});
  instance->enqueue_loadout(core::AccountId(2), {});
  instance->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
  instance->enqueue_fixture("empty");
  instance->step(.05);
  const auto p1 = instance->players().find_account(core::AccountId(1))->body;
  const auto p2 = instance->players().find_account(core::AccountId(2))->body;

  // Near the portal (within 260 units of {1500, 1500}), overlapping players do not push each other.
  instance->bodies().find(p1)->position = {1520, 1500};
  instance->bodies().find(p2)->position = {1530, 1500};
  instance->profile(p1)->knockback = instance->profile(p2)->knockback = {};
  instance->step(.05);
  check(std::abs((instance->bodies().find(p2)->position - instance->bodies().find(p1)->position).x - 10) < 1e-6,
        "players near a portal pass through each other without collision separation");

  // Away from portals, overlapping players still collide and separate normally.
  instance->bodies().find(p1)->position = {3000, 3000};
  instance->bodies().find(p2)->position = {3010, 3000};
  instance->profile(p1)->knockback = instance->profile(p2)->knockback = {};
  instance->step(.05);
  check((instance->bodies().find(p2)->position - instance->bodies().find(p1)->position).length() > 15,
        "players away from portals still collide and separate normally");
}

void missile_auto_aim_leads_moving_targets_and_pvp() {
  const auto find_petal = [](const w::WorldInstance& instance, w::Petal kind) {
    for (const auto& s : instance.petal_states()) {
      if (s.owner_life == player(instance).life && s.kind == kind && s.entity.valid()) {
        return s.entity;
      }
    }
    return core::EntityId{};
  };
  for (const auto kind : {w::Petal::missile, w::Petal::magic_missile}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::magic_cactus, w::Rarity::common};
    loadout[1] = {kind, w::Rarity::common};
    auto instance = world(loadout, {}, 100);
    // Decoy player south of the beetle so the beetle moves perpendicular (+y) to player 1.
    instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    instance->step(.05);
    const auto decoy_body = instance->players().find_account(core::AccountId(2))->body;
    instance->bodies().find(decoy_body)->position = {3565, 3350};
    instance->profile(decoy_body)->status.invulnerable_until = 0;

    // Place a moving hostile Beetle at 500 units (beyond the old 340 limit) and a closer side mob.
    const auto mover = instance->spawn_mob_from_catalog(w::Mob::beetle, w::Rarity::common, {3565, 2980});
    instance->profile(mover)->health = instance->profile(mover)->max_health = 1e6;
    const auto side = instance->spawn_mob_from_catalog(w::Mob::rock, w::Rarity::common, {3065, 2920});
    instance->profile(side)->health = instance->profile(side)->max_health = 1e6;

    steps(*instance, 12);
    const auto id = find_petal(*instance, kind);
    check(id.valid(), "Missile variant spawns into its slot");
    const auto owner_pos = instance->bodies().find(player(*instance).body)->position;
    const auto launch_point = owner_pos + core::Vec2{65, 0};
    instance->bodies().find(id)->position = launch_point;
    instance->profile(id)->orbit_velocity = {};
    const auto target_before = instance->bodies().find(mover)->position;
    check(target_before.y > 2990, "moving Beetle actually travels south toward decoy before launch");

    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {1, sim::input_attack_bit, 0.0, 0.0});
    instance->step(.05);
    const auto* shot = instance->bodies().find(id);
    check(shot && instance->profile(id)->kind == w::EntityKind::projectile,
          "Missile variant launches as a projectile");
    const auto direct = core::normalized_or(target_before - launch_point, {1, 0}, 1e-9);
    check(shot->facing.x > 0.5 && shot->facing.y > direct.y + 0.05,
          "Missile auto-aim locks beyond 340 units and leads moving mob ahead of current position");
  }

  // Edge distance: a giant Super mob centered beyond 1000 units whose hitbox edge is within 1000.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::missile, w::Rarity::common};
    auto instance = world(loadout);
    steps(*instance, 12);
    const auto id = find_petal(*instance, w::Petal::missile);
    const auto owner_pos = instance->bodies().find(player(*instance).body)->position;
    const auto launch_point = owner_pos + core::Vec2{65, 0};
    instance->bodies().find(id)->position = launch_point;
    instance->profile(id)->orbit_velocity = {};
    const auto giant = instance->spawn_mob(w::Mob::rock, launch_point + core::Vec2{1150, 180}, 350, 1e6);
    instance->profile(giant)->rarity = w::Rarity::super;
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {1, sim::input_attack_bit, 0.0, 0.0});
    instance->step(.05);
    const auto expected = core::normalized_or(core::Vec2{1150, 180}, {1, 0}, 1e-9);
    check((instance->bodies().find(id)->facing - expected).length() < 1e-4,
          "Missile auto-aim measures target edge distance so large Super mobs within range still lock");
  }

  // PvP enemy flower moving perpendicular in Hel: Missile locks onto and leads the enemy player.
  {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::missile, w::Rarity::common};
    auto instance = world(loadout, {}, 0, "hel");
    instance->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    instance->step(.05);
    const auto enemy_life = instance->players().find_account(core::AccountId(2))->life;
    const auto enemy_body = instance->players().find_account(core::AccountId(2))->body;
    instance->profile(enemy_body)->status.invulnerable_until = 0;
    const auto owner_pos = instance->bodies().find(player(*instance).body)->position;
    const auto launch_point = owner_pos + core::Vec2{65, 0};
    instance->bodies().find(enemy_body)->position = launch_point + core::Vec2{450, 0};
    steps(*instance, 12);
    const auto id = find_petal(*instance, w::Petal::missile);
    check(id.valid(), "Hel Missile spawns into its slot");
    instance->bodies().find(id)->position = launch_point;
    instance->profile(id)->orbit_velocity = {};
    // Enemy moves south (+y) at full speed on the same tick Player 1 fires Missile.
    instance->enqueue_input(core::ConnectionId(2), enemy_life,
                            {1, 0, std::numbers::pi * 0.5, 100.0});
    instance->enqueue_input(core::ConnectionId(1), player(*instance).life,
                            {1, sim::input_attack_bit, 0.0, 0.0});
    instance->step(.05);
    const auto* shot = instance->bodies().find(id);
    const auto enemy_pos = instance->bodies().find(enemy_body)->position;
    const auto direct = core::normalized_or(enemy_pos - launch_point, {1, 0}, 1e-9);
    check(shot && shot->facing.x > 0.5 && shot->facing.y > direct.y + 0.05,
          "Missile auto-aim locks onto and leads moving PvP enemy players");
  }
}

void compass_ignores_super_and_eternal_target_dummies() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::compass, w::Rarity::super};
  auto instance = world(loadout);
  const auto owner_pos = instance->bodies().find(player(*instance).body)->position;

  // Spawn closer Super and Eternal Target Dummies (clear of flower radius) plus a farther real Super Rock.
  const auto super_dummy = instance->spawn_entity(w::EntityKind::mob, "Target Dummy",
                                                  owner_pos + core::Vec2{600, 0}, 344.5, 1e10);
  instance->profile(super_dummy)->map_object = w::MapObjectKind::target_dummy;
  instance->profile(super_dummy)->rarity = w::Rarity::super;
  const auto eternal_dummy = instance->spawn_entity(w::EntityKind::mob, "Target Dummy",
                                                    owner_pos + core::Vec2{0, 600}, 477.0, 1e10);
  instance->profile(eternal_dummy)->map_object = w::MapObjectKind::target_dummy;
  instance->profile(eternal_dummy)->rarity = w::Rarity::eternal;
  const auto real_super = instance->spawn_mob(w::Mob::rock, owner_pos + core::Vec2{0, -1500}, 100, 1e6);
  instance->profile(real_super)->rarity = w::Rarity::super;

  steps(*instance, 45);
  core::EntityId compass_id{};
  for (const auto& s : instance->petal_states()) {
    if (s.owner_life == player(*instance).life && s.kind == w::Petal::compass && s.entity.valid()) {
      compass_id = s.entity;
    }
  }
  check(compass_id.valid(), "Super Compass spawns");
  const auto facing_real = instance->bodies().find(compass_id)->facing;
  check((facing_real - core::Vec2{0, -1}).length() < 1e-4,
        "Compass ignores closer Super and Eternal Target Dummies and points to real Super mob");

  // Remove the real Super mob; with only Target Dummies left, Compass must spin randomly instead of locking.
  instance->profile(real_super)->health = 0;
  steps(*instance, 45);
  const auto first_idle = instance->bodies().find(compass_id)->facing;
  steps(*instance, 45);
  const auto second_idle = instance->bodies().find(compass_id)->facing;
  check((first_idle - core::Vec2{1, 0}).length() > 1e-3 &&
            (first_idle - core::Vec2{0, 1}).length() > 1e-3 &&
            (first_idle - second_idle).length() > 1e-3,
        "Compass does not lock onto Super or Eternal Target Dummies when no real Super mob exists");
}

void jungle_spawns_eternal_target_dummy_above_super() {
  const auto jungle = std::make_shared<const w::GardenMap>(w::GardenMap::load(
      std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/jungle.compiled.json"));
  w::WorldInstance instance(core::WorldInstanceId(99), jungle, 42, catalog());
  for (int i = 0; i < 40; ++i) {
    instance.step(.05);
    const auto entities = instance.visible_entities();
    if (std::ranges::any_of(entities, [](const auto& e) {
          return e.map_object == w::MapObjectKind::target_dummy && e.rarity == w::Rarity::eternal;
        })) {
      break;
    }
  }
  const auto entities = instance.visible_entities();
  const w::WorldEntityView* super_dummy = nullptr;
  const w::WorldEntityView* eternal_dummy = nullptr;
  for (const auto& entity : entities) {
    if (entity.map_object != w::MapObjectKind::target_dummy) continue;
    if (entity.rarity == w::Rarity::super) super_dummy = &entity;
    if (entity.rarity == w::Rarity::eternal) eternal_dummy = &entity;
  }
  check(super_dummy != nullptr && eternal_dummy != nullptr,
        "Jungle spawns both the original Super Target Dummy and the new Eternal Target Dummy");
  check(eternal_dummy->position.y < super_dummy->position.y &&
            std::abs(eternal_dummy->position.x - 24550.0) < 1e-6 &&
            std::abs(eternal_dummy->position.y - 11920.0) < 1e-6,
        "Eternal Target Dummy spawns directly above Super Target Dummy at the calibrated coordinates");
  const double edge_gap = (eternal_dummy->position - super_dummy->position).length() -
                          eternal_dummy->radius - super_dummy->radius;
  check(edge_gap > 1950.0 && edge_gap < 2050.0,
        "Eternal-to-Super Target Dummy edge spacing matches the Ultra-to-Super spacing");
  const auto* eternal_profile = instance.profile(eternal_dummy->id);
  check(eternal_profile && std::abs(eternal_dummy->radius - 477.0) < 1e-6 &&
            eternal_profile->armor == 583.0 && eternal_profile->damage == 65610.0 &&
            eternal_profile->max_health == 10'000'000'000.0 &&
            w::client_entity_type(eternal_dummy->kind, eternal_dummy->petal, eternal_dummy->mob,
                                  eternal_dummy->map_object) == 57 &&
            !jungle->blocked(eternal_dummy->position, eternal_dummy->radius),
        "Eternal Target Dummy uses 18x radius, Eternal stats, native dummy kind 57, and clear wall bounds");
  const auto rare = instance.rare_mobs();
  check(std::ranges::none_of(rare, [&](const auto& entry) {
          return entry.id == eternal_dummy->id || entry.id == super_dummy->id;
        }),
        "Target Dummies are excluded from rare_mobs tracking");
  const auto chat = instance.take_chat_events();
  check(std::ranges::none_of(chat, [](const auto& event) {
          return std::holds_alternative<w::MobSpawnAnnouncement>(event);
        }),
        "Spawning Target Dummies never emits a Super/Eternal spawn announcement");
}

int main() {
  try {
    bean_fixed_damage_and_allied_bonus();
    tomato_damage_grows_after_activation();
    starfish_facing_with_lentil();
    starfish_and_yucca_attract_to_dummy();
    attraction_eligibility();
    non_extending_attack_petals_stay_neutral();
    extending_support_petals_follow_stance();
    dandelion_copies_follow_the_orbit();
    dust_fans_out_when_attacking();
    honey_attracts_mobs_across_range_and_pursuits();
    duplicator_split_petals_apply_effects();
    wild_sandstorm_wanders_randomly_and_super_pulls();
    super_bush_summons_diverse_ultra_jungle_mobs();
    carrot_radial_launch_range_and_bounces();
    grapes_and_peas_cluster_defend_and_poison();
    status_corrupted_players_pvp_without_corruption_petal();
    poo_changes_acquisition_only();
    moon_orbit_and_bubble_recipient();
    moon_anchor_petal_reload_and_radial_direction();
    moon_and_shortcut_collision_boxes();
    second_chance_resets_after_continuing();
    privet_bursts_existing_poison_once();
    chip_evades_damage_except_lightning();
    card_keeps_type_and_uses_suit_stats();
    nazar_absorbs_physical_lightning_and_poison_per_tick();
    lightning_chain_measures_body_edges();
    egg_hatch_probability_position_and_target();
    crown_summon_and_mummy_totem_exclusion();
    defeated_summons_transfer_aggro_to_their_living_owner();
    invulnerability_prevents_aggro();
    summon_and_mecha_missile_prioritize_player_nearest();
    players_do_not_collide_near_portals();
    missile_auto_aim_leads_moving_targets_and_pvp();
    compass_ignores_super_and_eternal_target_dummies();
    jungle_spawns_eternal_target_dummy_above_super();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  std::cout << "Gameplay fixes passed\n";
}
