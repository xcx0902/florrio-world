#include "world/world_instance.hpp"
#include "world/world_event_debug.hpp"
#include "core/npc_rules.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;
namespace {
int failures{};
void check(bool value, const std::string& message) {
  if (!value) {
    ++failures;
    std::cerr << "FAIL " << message << '\n';
  }
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return result;
}
w::GardenMap fixture(std::string name = "fixture", bool dummy = false, unsigned rarity = 0) {
  std::string text = R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
    "source":{"sha256":"0000000000000000000000000000000000000000000000000000000000000000"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[256,256],"collision":[],
    "spawnAreas":[
      {"id":"point-a","points":[[3000,3000]],"shape":{"kind":"point","points":[[3000,3000]]},
       "mobs":"rock","density":0,"difficulty":75,"team":2,"extraSpawnDelay":0,"forceRarity":0},
      {"id":"point-b","points":[[3000,3000]],"shape":{"kind":"point","points":[[3000,3000]]},
       "mobs":"rock","density":0,"difficulty":75,"team":0,"extraSpawnDelay":0,"maxRarity":0}
    ],
    "checkpoints":[
      {"id":"a","x":768,"y":768,"width":512,"height":512,"center":[1024,1024],"level":2,
       "shape":{"kind":"rectangle","points":[[768,768],[1280,768],[1280,1280],[768,1280]]}},
      {"id":"b","x":1792,"y":768,"width":512,"height":512,"center":[2048,1024],"level":2,
       "shape":{"kind":"rectangle","points":[[1792,768],[2304,768],[2304,1280],[1792,1280]]}},
      {"id":"c","x":2816,"y":768,"width":512,"height":512,"center":[3072,1024],"level":1,
       "shape":{"kind":"rectangle","points":[[2816,768],[3328,768],[3328,1280],[2816,1280]]}}
    ],"warps":[],"respawnAreas":[{"x":128,"y":128,"width":512,"height":512,"center":[256,256],
                                  "shape":{"kind":"rectangle","points":[[128,128],[640,128],[640,640],[128,640]]}}]})";
  if (dummy) {
    for (std::size_t position = 0;
         (position = text.find("\"mobs\":\"rock\"", position)) != std::string::npos;) {
      text.replace(position, 13, "\"mobs\":\"dummy\"");
      position += 14;
    }
    const auto forced = text.find("\"forceRarity\":0");
    text.replace(forced, 15, "\"forceRarity\":" + std::to_string(rarity));
  }
  return w::GardenMap::load_from_text(text);
}
const sim::PlayerRecord& player(const w::WorldInstance& world, std::uint64_t account = 1) {
  const auto* result = world.players().find_account(core::AccountId(account));
  if (!result) {
    throw std::runtime_error("missing fixture player");
  }
  return *result;
}
void move_to(w::WorldInstance& world, core::Vec2 position, std::uint64_t account = 1) {
  world.bodies().find(player(world, account).body)->position = position;
}
std::size_t events(const w::WorldInstance& world, std::string_view kind) {
  return static_cast<std::size_t>(
      std::ranges::count_if(world.events(), [&](const auto& event) { return world_event_name(event) == kind; }));
}
void all_original_maps_load() {
  const auto directory = std::filesystem::path(WORLD_SOURCE_ROOT) / "data/maps/world";
  std::size_t maps{}, point_spawns{}, spawn_zones{};
  for (const auto& file : std::filesystem::recursive_directory_iterator(directory)) {
    if (file.path().extension() != ".json") {
      continue;
    }
    const auto map = w::GardenMap::load(file.path());
    ++maps;
    for (const auto& area : map.spawn_areas()) {
      check(!area.id.empty(), "every original zone has stable identity");
      check(!area.mobs.empty(), "every original zone resolves mob/pool members");
      if (area.point_spawn) {
        ++point_spawns;
      }
      ++spawn_zones;
    }
    for (const auto& checkpoint : map.checkpoints()) {
      check(!checkpoint.id.empty(), "checkpoint identity retained");
    }
  }
  check(maps == 29, "all 29 original maps load without dropping semantics");
  check(point_spawns == 11, "all 11 zero-density point spawners preserved");
  check(spawn_zones > 250, "complete original spawn zone denominator retained");
}
void original_npc_spawners_and_authority() {
  const auto root = std::filesystem::path(WORLD_SOURCE_ROOT) / "data/maps/world";
  for (const auto& [map, kind, expected] :
       std::array{std::tuple{"crystal_room", w::MapObjectKind::crystal, 1U},
                  std::tuple{"desert", w::MapObjectKind::trader, 1U},
                  std::tuple{"ocean", w::MapObjectKind::oracle, 1U},
                  std::tuple{"jungle", w::MapObjectKind::titan, 1U},
                  std::tuple{"factory", w::MapObjectKind::assembler, 8U}}) {
    w::WorldInstance world(core::WorldInstanceId(1),
        w::GardenMap::load(root / (std::string(map) + ".compiled.json")), 123, catalog());
    world.step(.05);
    std::size_t found{};
    for (const auto& entity : world.visible_entities()) {
      if (entity.kind != w::EntityKind::npc || entity.map_object != kind) continue;
      ++found;
      const auto* value = world.profile(entity.id);
      check(entity.invulnerable && value && value->spawn_area.has_value(),
            std::string(map) + ": the original spawn owns an invulnerable NPC");
      if (value && value->spawn_area) {
        const auto& area = world.map().spawn_areas().at(*value->spawn_area);
        check(area.contains(value->npc_origin) &&
                  world.spawn_area_status().at(*value->spawn_area).population == 1,
              std::string(map) + ": one NPC occupies its original map region");
        check(!area.force_rarity || entity.rarity == *area.force_rarity,
              std::string(map) + ": forced NPC rarity is retained");
      }
      if (kind == w::MapObjectKind::assembler)
        check(entity.assembler_recipe < core::assembler_recipes.size() &&
                  entity.rarity <= w::Rarity::super,
              "Assembler uses a published recipe and a natural rarity");
    }
    check(found == expected, std::string(map) + ": every original NPC spawner is populated");
  }

  w::WorldInstance world(core::WorldInstanceId(1), fixture(), 1, catalog());
  world.enqueue_fixture("empty");
  world.enqueue_loadout(core::AccountId(1), {});
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(.05);
  const auto trader = world.spawn_npc(w::MapObjectKind::trader, w::Rarity::common, {1000, 1000});
  move_to(world, {1000, 1000});
  check(world.nearby_npc(core::AccountId(1), w::MapObjectKind::trader).has_value() &&
            !world.nearby_npc(core::AccountId(1), w::MapObjectKind::oracle),
        "NPC commands select the nearby requested service");
  const auto attack = world.spawn_entity(
      w::EntityKind::projectile, "NPC immunity probe", {1000, 1000}, 2, 100,
      core::AccountId(1), player(world).life);
  auto* projectile = world.profile(attack);
  projectile->damage = 1e30;
  projectile->lifetime = world.elapsed() + 1;
  projectile->poison_on_hit = 1000;
  projectile->poison_seconds = 60;
  const auto initial_position = world.bodies().find(trader)->position;
  world.step(.05);
  check(world.profile(trader)->health == 1 && !world.profile(trader)->status.poisoned(world.elapsed()),
        "NPCs reject projectile targeting and its poison payload");
  world.erase_entity(attack);
  world.profile(trader)->status.poison_dps = 1000;
  world.profile(trader)->status.poison_until = world.elapsed() + 1;
  world.step(.05);
  check(world.profile(trader)->health == 1, "NPC health settlement rejects ongoing poison damage");
  world.profile(trader)->status = {};
  check((world.bodies().find(trader)->position - initial_position).length() > 0,
        "Trader wanders independently of hostile mob brains");
  move_to(world, {3000, 1000});
  check(!world.nearby_npc(core::AccountId(1)), "distant NPC commands have no authority");
  move_to(world, {1000, 1000});
  world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::disconnected);
  world.step(.05);
  check(!world.nearby_npc(core::AccountId(1)), "a disconnected controller cannot use an NPC");
  world.enqueue_join(core::AccountId(1), core::ConnectionId(2));
  world.step(.05);
  world.enqueue_kill(player(world).life);
  world.step(.05);
  check(!world.nearby_npc(core::AccountId(1)), "a dead player cannot use an NPC");

  const auto titan = world.spawn_npc(w::MapObjectKind::titan, w::Rarity::unique, {2000, 2000});
  const auto hostile = world.spawn_mob(w::Mob::rock, {2000, 2000}, 25, 1000);
  (void)hostile;
  world.step(.05);
  check(world.profile(titan) && !world.profile(hostile),
        "Titan removes a hostile mob touching its body and remains invulnerable");
  const auto oracle = world.spawn_npc(w::MapObjectKind::oracle, w::Rarity::common, {1500, 2500});
  auto* oracle_profile = world.profile(oracle);
  oracle_profile->next_action_time = world.elapsed() + 100;
  oracle_profile->velocity = {};
  oracle_profile->knockback = {1000, 0};
  const auto oracle_position = world.bodies().find(oracle)->position;
  world.step(.05);
  check((world.bodies().find(oracle)->position - oracle_position).length() < 1 &&
            world.profile(oracle)->knockback == core::Vec2{},
        "Oracle ignores external impulses while retaining a physical body");
  world.profile(trader)->next_action_time = world.elapsed() + 100;
  world.profile(trader)->velocity = {};
  world.profile(trader)->knockback = {1000, 0};
  const auto trader_position = world.bodies().find(trader)->position;
  world.step(.05);
  check((world.bodies().find(trader)->position - trader_position).length() > 20 &&
            world.profile(trader)->health == 1,
        "Trader can be displaced by a body impulse without taking damage");
}
core::EntityId spawn_titan_with(w::WorldInstance& world, w::Petal kind) {
  std::vector<std::uint32_t> forbidden;
  for (const auto& item : w::petal_registry) {
    if (item.kind != kind) forbidden.push_back(item.client_id);
  }
  world.set_forged_unique_types(forbidden);
  return world.spawn_npc(w::MapObjectKind::titan, w::Rarity::unique, {2048, 2048});
}

void titan_equipment_scale() {
  struct Case {
    w::Petal kind;
    double radius, orbit, cluster_radius;
  };
  for (const auto sample : {Case{w::Petal::basic, 450, 1455, 0},
                            Case{w::Petal::rose, 450, 1390, 0},
                            Case{w::Petal::stinger, 315, 1455, 425.25},
                            Case{w::Petal::light, 315, 1455, 0}}) {
    w::WorldInstance world(core::WorldInstanceId(891), fixture(), 2026, catalog());
    const auto titan = spawn_titan_with(world, sample.kind);
    world.profile(titan)->next_action_time = 1000;
    world.profile(titan)->velocity = {25, 0};
    world.step(.05);
    check(world.view(titan)->radius == 1350 && world.profile(titan)->radius == 1350,
          "Titan's native display and contact body are forty-five times their original radius");
    const auto origin = world.profile(titan)->previous_position;
    unsigned petals{};
    double maximum_error{};
    for (const auto& entity : world.visible_entities()) {
      if (entity.projectile_source != titan || entity.kind != w::EntityKind::petal) continue;
      ++petals;
      const auto* value = world.profile(entity.id);
      check(entity.petal == sample.kind && entity.radius == sample.radius &&
                value->radius == sample.radius && value->orbit_radius == sample.orbit,
            "Titan adds the normal attack/neutral orbit extension to its real body radius");
      const auto center = origin + core::Vec2{std::cos(value->orbit_phase),
                                              std::sin(value->orbit_phase)} * sample.orbit;
      maximum_error = std::max(maximum_error,
          std::abs((value->previous_position - center).length() - sample.cluster_radius));
      check((entity.position - value->previous_position).length() < 9,
            "new Titan petals retain threefold-scaled initial spring motion");
    }
    check(petals > 0, "each Titan scaling case materializes its real native petals");
    check(maximum_error < 1e-8,
          "Titan scales actual orbit positions, including clustered-copy spacing: " +
              std::string(w::petal_sid(sample.kind)) + " error " + std::to_string(maximum_error));
    if (sample.kind == w::Petal::basic) {
      for (unsigned tick = 0; tick < 100; ++tick) world.step(.05);
      for (const auto& entity : world.visible_entities()) {
        if (entity.projectile_source != titan || entity.kind != w::EntityKind::petal) continue;
        const auto distance = (entity.position - world.bodies().find(titan)->position).length();
        check(distance > sample.orbit * .9 && distance < sample.orbit * 1.1,
              "Titan petals sustain their body-relative orbit at the native angular speed");
      }
    }
    auto rules = world.combat_rules();
    rules.attack_radius += 20;
    rules.neutral_radius += 20;
    world.set_combat_rules(rules);
    world.profile(titan)->radius += 100;
    world.step(.001);
    for (const auto& entity : world.visible_entities()) {
      if (entity.projectile_source != titan || entity.kind != w::EntityKind::petal) continue;
      check(world.profile(entity.id)->orbit_radius == sample.orbit + 120,
            "Titan orbit follows changes to its actual radius and normal combat radii");
    }
  }
}

void titan_support_petals() {
  for (const auto kind : {w::Petal::fang, w::Petal::rose, w::Petal::shell, w::Petal::monstera}) {
    w::WorldInstance world(core::WorldInstanceId(892), fixture(), 2026, catalog());
    const auto titan = spawn_titan_with(world, kind);
    world.profile(titan)->next_action_time = 1000;
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    // Put every copy in contact on the same tick that Rose and Shell activate.
    for (int tick = 0; tick < 29; ++tick) world.step(.05);
    const auto point = world.bodies().find(titan)->position + core::Vec2{1400, 0};
    move_to(world, point);
    auto* flower = world.profile(player(world).body);
    flower->health = 1;
    if (kind == w::Petal::rose) {
      const auto heal = *catalog()->petal(kind).rarities[w::Rarity::unique]->heal;
      const double received = .6 * (flower->max_health - flower->health) / heal;
      flower->status.healing_debuffs.emplace_back(1 - received, world.elapsed() + 10);
    }
    const auto equipped = [&](const auto& petal) {
      return petal.projectile_source == titan && petal.petal == kind;
    };
    for (const auto& petal : world.visible_entities()) {
      if (!equipped(petal)) continue;
      world.bodies().find(petal.id)->position = point;
      world.profile(petal.id)->orbit_velocity = {};
    }
    world.step(.05);
    const auto remaining = std::ranges::count_if(world.visible_entities(), equipped);
    if (kind == w::Petal::fang) {
      check(events(world, "petal-heal") == 0 && remaining == 10,
            "Titan's on-hit Fang never consumes itself as a Rose");
    } else if (kind == w::Petal::rose) {
      check(events(world, "petal-heal") == 2 && remaining == 8 && flower->health == flower->max_health,
            "Titan counts reduced pending heals and consumes only the two necessary Roses");
    } else if (kind == w::Petal::shell) {
      check(events(world, "petal-shield") == 10 && remaining == 0 && flower->status.shield > 0,
            "Titan's Shell shields a nearby player and starts reloading");
    } else {
      check(remaining == 1 && flower->health > 1 && flower->status.monstera_heal_until > world.elapsed(),
            "Non-stackable Monstera retains one active healing aura on Titan");
    }
  }
}

void npc_equipment_and_allied_effects() {
  w::WorldInstance world(core::WorldInstanceId(890), fixture(), 2026, catalog());
  const auto trader = world.spawn_npc(w::MapObjectKind::trader, w::Rarity::common, {1000, 1000});
  const auto titan = world.spawn_npc(w::MapObjectKind::titan, w::Rarity::unique, {2048, 2048});
  world.step(.05);
  const auto trader_life = world.bodies().find(trader)->life;
  const auto titan_life = world.bodies().find(titan)->life;
  auto trader_view = *world.view(trader);
  auto titan_view = *world.view(titan);
  check(trader_view.npc_equipment && titan_view.npc_equipment && titan_view.attack &&
            trader_view.orbit_speed > 0 && titan_view.orbit_speed != 0,
        "NPC views expose their native equipment, rotation and Titan stance");
  check(trader_view.radius == 30, "Titan's size multiplier preserves Trader's native radius");
  for (std::size_t index = 0; index < 8; ++index) {
    check((*trader_view.npc_equipment)[index] ==
              w::NpcEquipmentPetal{w::Petal::coin, *w::rarity_from_client(index)},
          "Trader equips one Coin at each Common through Super rarity");
  }
  std::size_t coins{};
  core::EntityId coin;
  for (const auto& entity : world.visible_entities()) {
    if (entity.owner_life == trader_life && entity.kind == w::EntityKind::petal) {
      ++coins;
      coin = entity.id;
      check(entity.petal == w::Petal::coin && entity.projectile_source == trader &&
                world.profile(entity.id)->damage == 0,
            "Trader Coin is a native child petal with no combat damage");
    }
  }
  check(coins == 8, "Trader materializes exactly eight orbiting Coins");
  const auto before_coin = world.bodies().find(coin)->position;
  world.step(.1);
  check((world.bodies().find(coin)->position - before_coin).length() > 1,
        "NPC equipment advances its orbit in the simulation");
  const auto coin_position = std::as_const(world).bodies().find(coin)->position;
  const auto boundary_interest = world.interest_ids(coin_position, 1);
  check(std::ranges::find(boundary_interest, coin) != boundary_interest.end() &&
            std::ranges::find(boundary_interest, trader) != boundary_interest.end(),
        "A visible NPC petal retains its parent outside the interest boundary");
  const auto target = world.spawn_mob(w::Mob::ladybug, world.bodies().find(coin)->position, 2, 100);
  world.profile(target)->damage = 0;
  world.step(.01);
  check(world.profile(target) && world.profile(target)->health == 100,
        "NPC orbiting petals leave overlapping hostile mobs unharmed");
  world.erase_entity(target);
  for (const auto& item : *titan_view.npc_equipment) {
    check(item.kind != w::Petal::none && item.rarity == w::Rarity::unique &&
              item.kind != w::Petal::stick && item.kind != w::Petal::magic_stick &&
              item.kind != w::Petal::beetle_egg && item.kind != w::Petal::ant_egg &&
              item.kind != w::Petal::corruption && item.kind != w::Petal::sacrifice &&
              item.kind != w::Petal::pharaoh_crown && item.kind != w::Petal::champion_crown &&
              item.kind != w::Petal::square,
          "Titan's ten Unique slots respect every wiki equipment exclusion");
  }
  const auto original_equipment = titan_view.npc_equipment;
  const std::array forged{w::client_petal((*original_equipment)[0].kind)};
  world.set_forged_unique_types(forged);
  titan_view = *world.view(titan);
  for (std::size_t index = 0; index < original_equipment->size(); ++index) {
    check(w::client_petal((*titan_view.npc_equipment)[index].kind) != forged[0],
          "Forging a Unique removes every corresponding Titan slot");
    if ((*original_equipment)[index].kind != (*original_equipment)[0].kind) {
      check((*titan_view.npc_equipment)[index] == (*original_equipment)[index],
            "Forging one type preserves unrelated Titan equipment");
    }
  }
  const auto hold_types = [&](std::span<const w::Petal> allowed) {
    std::vector<std::uint32_t> forbidden;
    for (const auto& item : w::petal_registry) {
      if (std::ranges::find(allowed, item.kind) == allowed.end()) {
        forbidden.push_back(item.client_id);
      }
    }
    world.set_forged_unique_types(forbidden);
    for (const auto& item : *world.view(titan)->npc_equipment) {
      check(std::ranges::find(allowed, item.kind) != allowed.end() &&
                item.rarity == w::Rarity::unique,
            "Titan equipment uses the current globally unclaimed Unique pool");
    }
  };
  const auto hold_only = [&](w::Petal allowed) {
    const std::array types{allowed};
    hold_types(types);
  };
  hold_only(w::Petal::rose);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(.05);
  move_to(world, world.bodies().find(titan)->position + core::Vec2{100, 0});
  auto* injured = world.profile(player(world).body);
  injured->health = 1;
  world.profile(titan)->next_action_time = world.elapsed() + 100;
  world.profile(titan)->velocity = {};
  for (int tick = 0; tick < 120; ++tick) world.step(.05);
  check(world.profile(player(world).body)->health > 1 && events(world, "petal-heal") > 0,
        "Titan Unique Roses use native rarity healing and reload for nearby flowers");
  hold_only(w::Petal::yggdrasil);
  const auto before_death = player(world).life;
  move_to(world, world.bodies().find(titan)->position + core::Vec2{100, 0});
  const auto corpse_position = world.bodies().find(player(world).body)->position;
  world.enqueue_kill(before_death);
  for (int tick = 0; tick < 240 && player(world).life == before_death; ++tick) world.step(.05);
  check(player(world).phase == sim::PlayerPhase::alive && player(world).life != before_death &&
            std::ranges::any_of(world.events(), [&](const auto& event) {
              const auto* rescue = event.template get<w::event::Rescue>();
              return rescue && rescue->rescuer.entity == titan && rescue->rescuer.life == titan_life &&
                     event.position == corpse_position;
            }),
        "Titan Unique Yggdrasil revives at the corpse through the authoritative player lifecycle");
  check((world.bodies().find(player(world).body)->position -
         world.bodies().find(titan)->position).length() >=
            world.profile(titan)->radius + world.profile(player(world).body)->radius,
        "Normal collision separates a flower revived beneath Titan's enlarged body");
  const std::array mimic_pool{w::Petal::light, w::Petal::mimic};
  hold_types(mimic_pool);
  const auto mimic_equipment = *world.view(titan)->npc_equipment;
  unsigned light_slots{}, mimicked_slots{};
  for (std::size_t index = 0; index < mimic_equipment.size(); ++index) {
    if (mimic_equipment[index].kind == w::Petal::light) ++light_slots;
    if (mimic_equipment[index].kind == w::Petal::mimic &&
        mimic_equipment[(index + mimic_equipment.size() - 1) %
                        mimic_equipment.size()].kind == w::Petal::light) ++mimicked_slots;
  }
  world.step(.05);
  const auto light_copies = static_cast<unsigned>(std::clamp(
      catalog()->petal(w::Petal::light).rarities[w::Rarity::unique]->num_copies.value_or(1),
      1.0, 32.0));
  const auto visible_after_mimic = world.visible_entities();
  check(mimicked_slots > 0 &&
            std::ranges::count_if(visible_after_mimic, [&](const auto& entity) {
              return entity.owner_life == titan_life && entity.kind == w::EntityKind::petal &&
                     entity.petal == w::Petal::light;
            }) == (light_slots + mimicked_slots) * light_copies,
        "Titan Mimic copies its circular predecessor's native petal count and appearance");
  world.bodies().find(trader)->position = world.bodies().find(player(world).body)->position +
                                           core::Vec2{100, 0};
  world.profile(trader)->npc_next_chat = 0;
  world.step(.05);
  check(std::ranges::any_of(world.events(), [&](const auto& event) {
          const auto* chat = event.template get<w::event::NpcChat>();
          return chat && event.entity == trader &&
                 chat->topic == w::event::NpcChat::Topic::trader_idle && chat->line < 3;
        }), "Nearby live controllers receive canonical NPC ambient chat events");
  const auto oracle = world.spawn_npc(w::MapObjectKind::oracle, w::Rarity::common, {3200, 3200});
  const auto super_cursor = world.event_cursor();
  world.announce_super_craft();
  check(std::ranges::any_of(world.events(), [&](const auto& event) {
          const auto* chat = event.template get<w::event::NpcChat>();
          return chat && event.sequence > super_cursor && event.entity == oracle &&
                 chat->topic == w::event::NpcChat::Topic::oracle_prediction && chat->line < 3;
        }), "Oracle reacts to a committed Super craft with its dedicated native chat line");
  world.erase_entity(trader);
  check(std::ranges::none_of(world.visible_entities(), [&](const auto& entity) {
          return entity.owner_life == trader_life;
        }), "Erasing an NPC removes all of its orbiting child petals");
}

void oracle_periodic_reposition() {
  const auto verify = [&](w::WorldInstance& world, core::EntityId oracle, const auto& inside) {
    unsigned fast_steps{}, relocations{};
    bool stayed_inside = true, straight = true;
    for (unsigned tick = 0; tick < 1500; ++tick) {
      const auto before = std::as_const(world).bodies().find(oracle)->position;
      const auto cursor = world.event_cursor();
      world.step(.05);
      const auto after = std::as_const(world).bodies().find(oracle)->position;
      stayed_inside = stayed_inside && inside(after);
      for (const auto& event : world.events()) {
        if (event.sequence > cursor && event.template is<florr::world::event::NpcReposition>() &&
            event.entity == oracle) ++relocations;
      }
      const auto velocity = world.profile(oracle)->velocity;
      if (velocity.squared_length() > 18 * 18 + 1) {
        ++fast_steps;
        const auto motion = after - before;
        straight = straight && std::abs(motion.x * velocity.y - motion.y * velocity.x) < 1e-6;
      }
    }
    check(relocations > 0 && fast_steps > 2 && straight,
          "Oracle periodically makes a faster straight-line reposition between sine drifts");
    check(stayed_inside, "Oracle movement remains inside its original spawn region");
  };
  w::WorldInstance point(core::WorldInstanceId(891), fixture(), 517, catalog());
  const core::Vec2 origin{2048, 2048};
  const auto point_oracle = point.spawn_npc(w::MapObjectKind::oracle, w::Rarity::common, origin);
  verify(point, point_oracle, [&](core::Vec2 candidate) {
    return (candidate - origin).squared_length() <= 350 * 350 + 1e-6;
  });

  auto polygon_map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"oracle-polygon",
    "source":{"sha256":"0000000000000000000000000000000000000000000000000000000000000000"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[256,256],"collision":[],
    "spawnAreas":[{"id":"oracle-area","points":[[1024,1024],[3072,1024],[3072,3072],[1024,3072]],
                   "shape":{"kind":"polygon","points":[[1024,1024],[3072,1024],[3072,3072],[1024,3072]]},
                   "mobs":"oracle","density":0,"difficulty":0,"forceRarity":0,
                   "team":0,"extraSpawnDelay":0}],
    "checkpoints":[],"warps":[],"respawnAreas":[]})");
  w::WorldInstance polygon(core::WorldInstanceId(892), std::move(polygon_map), 518, catalog());
  polygon.step(.05);
  const auto polygon_entities = polygon.visible_entities();
  const auto spawned = std::ranges::find_if(polygon_entities, [](const auto& entity) {
    return entity.map_object == w::MapObjectKind::oracle;
  });
  check(spawned != polygon_entities.end(), "Original polygon region naturally spawns an Oracle");
  if (spawned != polygon_entities.end()) {
    verify(polygon, spawned->id, [&](core::Vec2 candidate) {
      return polygon.map().spawn_areas()[0].contains(candidate);
    });
  }
}

void ecology_is_continuous() {
  w::WorldInstance first(core::WorldInstanceId(1), fixture(), 123, catalog());
  w::WorldInstance replay(core::WorldInstanceId(1), fixture(), 123, catalog());
  for (int tick = 0; tick < 30; ++tick) {
    first.step(0.05);
    replay.step(0.05);
  }
  check(first.digest() == replay.digest(), "fixed-seed ecology replays without observers");
  const auto status = first.spawn_area_status();
  check(status.size() == 2 && status[0].capacity == 1 && status[1].capacity == 1,
        "same-location point spawners remain distinct with one-mob zero density capacity");
  check(status[0].population == 1 && status[1].population == 0 && status[1].blocked_attempts > 0,
        "point spawns do not overlap and blocked positions are counted");
  const auto mobs = first.visible_entities();
  check(mobs.size() == 1 && mobs[0].rarity == w::Rarity::common,
        "force rarity overrides high difficulty");
  const auto original = mobs[0].id;
  (void)first.entities_in_interest({0, 0}, 10);
  first.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  first.step(0.05);
  first.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::voluntary);
  first.step(0.05);
  check(first.bodies().find(original) != nullptr,
        "AOI/last observer departure does not kill the natural mob");
  check(first.erase_entity(original), "natural death frees exactly its owning population slot");
  for (int tick = 0; tick < 160; ++tick) {
    first.step(0.05);
  }
  check(first.spawn_area_status()[0].population + first.spawn_area_status()[1].population == 1,
        "vacated natural point is repopulated while nobody observes");
}

void player_cleanup_preserves_wild_mobs() {
  for (const std::string action : {"death", "respawn", "leave", "expire", "transfer",
                                  "rescue", "orphan", "disconnect"}) {
    w::WorldInstance world(core::WorldInstanceId(1), fixture(), 123, catalog());
    w::Loadout equipped{};
    equipped[0] = {w::Petal::basic, w::Rarity::common};
    world.enqueue_loadout(core::AccountId(1), equipped);
    world.enqueue_loadout(core::AccountId(2), {});
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.step(.03);
    const auto life = player(world).life;
    const auto original_body = player(world).body;
    const auto rescuer_life = player(world, 2).life;
    std::vector<core::EntityId> wild;
    for (const auto& entity : world.visible_entities())
      if (entity.kind == w::EntityKind::mob) wild.push_back(entity.id);
    check(wild.size() == 1, action + ": fixture has one natural mob");
    const auto natural = wild.front();
    const w::Mob kinds[]{w::Mob::ant_baby, w::Mob::ant_worker, w::Mob::ant_soldier,
                         w::Mob::fire_ant_soldier, w::Mob::fire_ant_burrow,
                         w::Mob::centipede, w::Mob::ant_queen, w::Mob::rock};
    for (std::size_t index = 0; index < std::size(kinds); ++index)
      wild.push_back(world.spawn_mob(kinds[index],
          {1500.0 + 200.0 * (index % 4), 2500.0 + 200.0 * (index / 4)}, 24, 1000));
    std::vector<double> health;
    for (const auto entity : wild) {
      auto* value = world.profile(entity);
      value->damage = 0;
      value->status.shock_until = 1000;
      // A stale lifetime must not turn an unowned mob into an expired summon.
      value->lifetime = world.elapsed() + .01;
      health.push_back(value->health);
    }
    const auto summon = world.spawn_mob(w::Mob::ant_soldier, {768, 256}, 24, 1000);
    world.profile(summon)->owner = core::AccountId(1);
    world.profile(summon)->owner_life = life;
    const auto other_summon = world.spawn_mob(w::Mob::ant_soldier, {768, 512}, 24, 1000);
    world.profile(other_summon)->owner = core::AccountId(2);
    world.profile(other_summon)->owner_life = rescuer_life;
    const auto check_wild = [&] {
      for (std::size_t index = 0; index < wild.size(); ++index) {
        const auto* value = world.profile(wild[index]);
        check(world.bodies().find(wild[index]) && value && value->health == health[index],
              action + ": cleanup preserves every unrelated wild mob and its health");
      }
      const auto status = world.spawn_area_status();
      check(world.profile(natural) && status[0].population == 1 &&
                status[0].successful_spawns == 1 && status[1].population == 0,
            action + ": natural mob keeps its identity and population slot");
      check(world.profile(other_summon) != nullptr,
            action + ": cleanup preserves another player's summon");
    };
    if (action == "death" || action == "respawn" || action == "rescue") {
      world.enqueue_kill(life);
      world.step(.03);
      check_wild();
      if (action == "respawn") world.enqueue_respawn(core::ConnectionId(1), life);
      if (action == "rescue")
        world.enqueue_rescue(core::ConnectionId(2), rescuer_life, life);
    } else if (action == "leave" || action == "disconnect") {
      world.enqueue_leave(core::ConnectionId(1), action == "leave" ? sim::LeaveKind::voluntary
                                                                 : sim::LeaveKind::disconnected);
    } else if (action == "expire") {
      world.enqueue_expire(core::AccountId(1));
    } else if (action == "transfer") {
      check(world.detach_transfer(core::AccountId(1), life), "transfer detaches a valid life");
    } else {
      check(world.players().leave(core::ConnectionId(1), sim::LeaveKind::voluntary).ok,
            "orphan fixture removes its player before world cleanup");
    }
    world.step(.03);
    check_wild();
    check((world.profile(summon) != nullptr) == (action == "disconnect"),
          action + ": cleanup applies only to the departing life");
    const bool body_replaced = action == "leave" || action == "expire" || action == "transfer" ||
                               action == "orphan" || action == "respawn" || action == "rescue";
    check((world.profile(original_body) == nullptr) == body_replaced,
          action + ": body profile cleanup matches the PlayerRegistry erase notification");
    if (action == "respawn" || action == "rescue")
      check(player(world).phase == sim::PlayerPhase::alive && player(world).life != life,
            action + ": the requested new life was created");
    world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::voluntary);
    world.enqueue_expire(core::AccountId(1));
    world.enqueue_expire(core::AccountId(1));
    world.enqueue_expire(core::AccountId(999));
    world.enqueue_kill(life);
    world.enqueue_respawn(core::ConnectionId(1), life);
    world.step(.03);
    check_wild();
  }
}

void ecology_indexes_segments() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"segments","source":{"sha256":"test"},
    "grid":{"width":4,"height":4,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":2048,"maxY":2048},
    "playableRegion":{"minX":0,"minY":0,"maxX":2048,"maxY":2048},
    "spawn":[256,256],"collision":[],
    "spawnAreas":[
      {"id":"head","points":[[1000,1000]],"shape":{"kind":"point","points":[[1000,1000]]},
       "mobs":"centipede","density":0,
       "difficulty":0,"team":0,"extraSpawnDelay":0,"forceRarity":0},
      {"id":"tail","points":[[930,1000]],"shape":{"kind":"point","points":[[930,1000]]},
       "mobs":"rock","density":0,
       "difficulty":0,"team":0,"extraSpawnDelay":0,"forceRarity":0}
    ],"checkpoints":[],"warps":[],"respawnAreas":[]
  })");
  w::WorldInstance world(core::WorldInstanceId(1), std::move(map), 123, catalog());
  world.step(0.05);
  const auto status = world.spawn_area_status();
  check(events(world, "mob-segment") > 0, "ecology creates centipede segments");
  check(status[0].population == 1 && status[1].population == 0 && status[1].blocked_attempts == 1,
        "a new segment blocks the next spawn area in the same tick");
}

void map_only_targets() {
  check(w::mob_registry.size() == 83 && !w::mob_from_client(57),
        "map-only target keeps the normal mob denominator unchanged");
  w::WorldInstance world(core::WorldInstanceId(9), fixture("dummy", true), 123, catalog());
  world.step(0.05);
  const auto entities = world.visible_entities();
  check(entities.size() == 1 && entities.front().map_object == w::MapObjectKind::target_dummy,
        "original dummy source spawns a real map-only training target");
  if (entities.empty()) {
    return;
  }
  const auto target = entities.front();
  check(w::client_entity_type(target.kind, target.petal, target.mob, target.map_object) == 57,
        "training target uses frozen client render kind 57");
  check(world.spawn_area_status().front().unsupported_spawns == 0,
        "training target is represented instead of discarded as unsupported");
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(0.05);
  const auto projectile =
      world.spawn_entity(w::EntityKind::projectile, "training-test", target.position, 5, 1,
                         core::AccountId(1), player(world).life);
  world.profile(projectile)->damage = 1000;
  world.profile(projectile)->lifetime = 1;
  world.step(0.05);
  check(world.profile(target.id) && world.profile(target.id)->health < 10'000'000'000,
        "training projectile deals real damage to the map-only target");
  world.step(0.05);
  check(world.profile(target.id) && world.profile(target.id)->health == 10'000'000'000 &&
            (world.bodies().find(target.id)->position - target.position).length() < 1e-9,
        "training target heals every tick and remains fixed at its original point");
  for (int hit = 0; hit < 2; ++hit) {
    world.profile(target.id)->health = 5'000'000'000;
    world.step(.05);
  }
  for (int line = 1; line <= 4; ++line) {
    check(events(world, "npc-chat") == static_cast<std::size_t>(line) &&
              std::ranges::any_of(world.events(), [&](const auto& event) {
                const auto* chat = event.template get<w::event::NpcChat>();
                return chat && event.entity == target.id &&
                       chat->topic == w::event::NpcChat::Topic::dummy_damaged &&
                       chat->line == static_cast<std::uint32_t>(line);
              }), "dummy speech must follow cumulative damage at one-second intervals");
    for (int tick = 0; tick < 20; ++tick) world.step(.05);
  }
  const auto extreme =
      world.spawn_entity(w::EntityKind::projectile, "training-overflow-test", target.position, 5, 1,
                         core::AccountId(1), player(world).life);
  world.profile(extreme)->damage = 100'000'000'000;
  world.profile(extreme)->lifetime = 1;
  world.step(0.05);
  check(!world.bodies().find(target.id) && events(world, "map-object-destroyed") == 1 &&
            events(world, "drop-created") == 0 && events(world, "reward-contribution") == 0,
        "extreme test damage cannot grant catalogue mob rewards from a map-only target");
}

void recorded_training_radii() {
  constexpr std::array<double, 8> radii{26.5, 31.8, 39.75, 50.35, 79.5, 132.5, 212, 344.5};
  for (unsigned rarity = 0; rarity < radii.size(); ++rarity) {
    w::WorldInstance world(core::WorldInstanceId(10), fixture("dummy-radius", true, rarity), 123,
                           catalog());
    world.step(0.05);
    bool observed = false;
    for (const auto& entity : world.visible_entities()) {
      if (entity.map_object != w::MapObjectKind::target_dummy ||
          w::client_rarity(entity.rarity) != rarity) {
        continue;
      }
      observed = true;
      check(std::abs(entity.radius - radii[rarity]) < 1e-9 &&
                entity.collision_radius == entity.radius &&
                world.profile(entity.id)->radius == entity.radius,
            "dummy point spawns use recorded display and collision radius");
      check(!world.map().blocked(entity.position, entity.collision_radius),
            "recorded-radius dummy is placed using its actual collision bounds");
    }
    check(observed, "each recorded dummy rarity spawns through the map-only ecology path");
  }
  for (const auto rarity : {w::Rarity::eternal, w::Rarity::unique}) {
    check(w::map_object_radius_for_rarity(w::MapObjectKind::target_dummy, rarity) == 26.5 * 18.0,
          "Eternal and Unique Target Dummies use the configured 18x radius");
  }
}
void ecology_sampling() {
  const auto map = std::make_shared<const w::GardenMap>(w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"sampling",
    "source":{"sha256":"0000000000000000000000000000000000000000000000000000000000000000"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[256,256],"collision":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "spawnAreas":[{"id":"weighted","points":[[1024,1024],[3024,1024],[3024,3024],[1024,3024]],
      "shape":{"kind":"rectangle","points":[[1024,1024],[3024,1024],[3024,3024],[1024,3024]]},
      "mobs":"rock:1;ladybug:3;","density":2,"difficulty":10,"team":0,"extraSpawnDelay":0}]
  })"));
  std::size_t samples{}, ladybugs{};
  std::array<std::size_t, 10> rarities{};
  for (std::uint64_t seed = 1; seed <= 512; ++seed) {
    w::WorldInstance world(core::WorldInstanceId(10), map, seed, catalog());
    world.step(0.05);
    check(world.spawn_area_status().front().capacity == 8,
          "area and density yield the documented local population capacity");
    for (const auto& entity : world.visible_entities()) {
      ++samples;
      ladybugs += entity.mob == w::Mob::ladybug;
      ++rarities.at(w::client_rarity(entity.rarity));
    }
  }
  check(samples == 4096, "sampling reaches the expected population without observers");
  const auto fraction = [samples](std::size_t count) { return double(count) / double(samples); };
  check(fraction(ladybugs) > 0.72 && fraction(ladybugs) < 0.78,
        "4096 local samples preserve explicit 1:3 species weights");
  check(fraction(rarities[0]) > 0.01 && fraction(rarities[0]) < 0.05 &&
            fraction(rarities[1]) > 0.7 && fraction(rarities[1]) < 0.86 &&
            fraction(rarities[2]) > 0.12 && fraction(rarities[2]) < 0.24,
        "local difficulty10 distribution stays within its declared broad sampling bounds");
  std::cout << "Local ecology samples=" << samples << " ladybugs=" << ladybugs
            << " common=" << rarities[0] << " unusual=" << rarities[1] << " rare=" << rarities[2]
            << '\n';
}
void checkpoint_lifecycle() {
  w::WorldInstance world(core::WorldInstanceId(2), fixture(), 7, catalog());
  world.enqueue_fixture("empty");
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(0.05);
  std::size_t commits{};
  bool accept = true;
  world.set_checkpoint_handler([&](auto, const auto&) {
    ++commits;
    return accept;
  });
  move_to(world, {1024, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "a",
        "touch records exact original checkpoint id");
  const auto once = commits;
  world.step(0.05);
  check(commits == once, "repeated touch is idempotent");
  move_to(world, {2048, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "same-tier point can replace earlier point");
  move_to(world, {3072, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "local no-regression policy retains higher-tier checkpoint");
  for (int cycle = 0; cycle < 2; ++cycle) {
    const auto old_life = player(world).life;
    world.enqueue_kill(old_life);
    world.step(0.05);
    world.enqueue_respawn(core::ConnectionId(1), old_life);
    world.step(0.05);
    const auto* body = world.bodies().find(player(world).body);
    check(player(world).life != old_life &&
              (body->position - core::Vec2{2048, 1024}).length() < 257,
          "consecutive deaths spawn a new life at the last eligible checkpoint");
    world.enqueue_input(core::ConnectionId(1), old_life,
                        {900, sim::input_baseline_bit, 0, 100, 255, 1});
    const auto before = body->position;
    world.step(0.05);
    check((world.bodies().find(player(world).body)->position - before).length() < 1e-9,
          "old-life input never controls the replacement body");
  }
  check(world.checkpoint_progress(core::AccountId(1))->death_count == 2,
        "deaths recorded once per committed death");
  const auto life = player(world).life;
  world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::disconnected);
  world.step(0.05);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(9));
  world.step(0.05);
  check(player(world).life == life &&
            world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "physical reconnect rebinds the same life and checkpoint");
  accept = false;
  move_to(world, {1024, 1024});
  world.step(0.05);
  check(world.checkpoint_progress(core::AccountId(1))->checkpoint_id == "b",
        "failed durable commit leaves checkpoint unchanged");
  auto stale = *world.checkpoint_progress(core::AccountId(1));
  stale.checkpoint_id = "map-generation-no-longer-present";
  world.restore_checkpoint(core::AccountId(1), stale);
  world.enqueue_kill(player(world).life);
  world.step(0.05);
  world.enqueue_respawn(core::ConnectionId(9), player(world).life);
  world.step(0.05);
  check((world.bodies().find(player(world).body)->position - world.spawn_point()).length() < 1,
        "removed checkpoint falls back to a safe ordinary spawn");
}
void transfer_ownership() {
  w::WorldInstance source(core::WorldInstanceId(3), fixture("source"), 1, catalog());
  w::WorldInstance destination(core::WorldInstanceId(4), fixture("destination"), 1, catalog());
  source.enqueue_fixture("empty");
  destination.enqueue_fixture("empty");
  source.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  source.step(0.05);
  destination.step(0.05);
  move_to(source, {1024, 1024});
  source.step(0.05);
  source.profile(player(source).body)->health = 42;
  destination.restore_checkpoint(core::AccountId(1), {"destination", "safe", 2, 0, 0, true});
  const auto snapshot = source.transfer_snapshot(core::AccountId(1));
  check(snapshot.has_value() && snapshot->checkpoint.has_value(),
        "snapshot contains authoritative life and checkpoint");
  check(!destination.can_receive_transfer(core::AccountId(1), {-10, -10}),
        "blocked destination fails before source detach");
  check(source.players().live_count() == 1, "failed reservation leaves source alive");
  const auto old_life = snapshot->life;
  check(source.detach_transfer(snapshot->account, old_life), "source ownership detached once");
  check(!source.detach_transfer(snapshot->account, old_life),
        "duplicate detach has no side effects");
  check(destination.accept_transfer(*snapshot, {1024, 1024}),
        "destination accepts reserved player");
  check(!destination.accept_transfer(*snapshot, {1024, 1024}),
        "duplicate transfer cannot create another player");
  check(source.players().live_count() == 0 && destination.players().live_count() == 1,
        "only destination owns a live body");
  check(player(destination).life != old_life &&
            destination.profile(player(destination).body)->health == 42,
        "new cross-world life preserves health and does not reuse source identity");
  check(snapshot->checkpoint->map_id == "source" &&
            destination.checkpoint_progress(core::AccountId(1))->map_id == "destination" &&
            destination.checkpoint_progress(core::AccountId(1))->checkpoint_id == "safe",
        "cross-map transfer discards the source checkpoint and preserves the destination checkpoint");
  destination.enqueue_input(core::ConnectionId(1), old_life,
                            {10, sim::input_baseline_bit, 0, 100, 255, 1});
  destination.step(0.05);
  check((destination.bodies().find(player(destination).body)->position - core::Vec2{1024, 1024})
                .length() < 1e-9,
        "late source input cannot move the destination life");
}
void yggdrasil_rescue() {
  w::WorldInstance world(core::WorldInstanceId(5), fixture(), 1, catalog());
  world.enqueue_fixture("empty");
  w::Loadout equipped{};
  equipped[0] = {w::Petal::yggdrasil, w::Rarity::legendary};
  world.enqueue_loadout(core::AccountId(1), equipped);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world.step(0.05);
  move_to(world, {1000, 1000});
  move_to(world, {1070, 1000}, 2);
  const auto old_life = player(world, 2).life;
  world.enqueue_kill(old_life);
  world.step(0.05);
  for (int tick = 0; tick < 110; ++tick) world.step(0.05);
  check(player(world, 2).phase == sim::PlayerPhase::dead,
        "Yggdrasil must not skip the activation delay after attaching to a corpse");
  const auto petals = world.petal_states();
  check(std::ranges::any_of(petals, [&](const auto& petal) {
          return petal.kind == w::Petal::yggdrasil &&
                 (world.bodies().find(petal.entity)->position -
                  world.bodies().find(player(world, 2).body)->position).length() < 5 &&
                 world.bodies().find(petal.entity)->facing == core::Vec2{1, 0};
        }), "Recharged Yggdrasil must attach to a revivable corpse before activation finishes");
  move_to(world, {2000, 2000});
  for (int tick = 0; tick < 130 && player(world, 2).phase != sim::PlayerPhase::alive; ++tick) {
    world.step(0.05);
  }
  check(player(world, 2).phase == sim::PlayerPhase::alive && player(world, 2).life != old_life,
        "equipped Yggdrasil autonomously rescues a nearby corpse through the petal pipeline");
  check(events(world, "rescue") == 1 && events(world, "pickup") == 0,
        "rescue creates one new life and grants no economic reward");
  check(world.profile(player(world, 2).body)->health ==
            world.profile(player(world, 2).body)->max_health,
        "rescued player receives full health");
  check(world.view(player(world, 2).body)->invulnerable &&
            world.view(player(world, 2).body)->unrevivable_remaining > 599,
        "Yggdrasil applies five-second protection and its rarity-specific revival lockout");
  const auto next_life = player(world, 2).life;
  world.enqueue_kill(next_life);
  world.step(0.05);
  world.enqueue_rescue(core::ConnectionId(1), player(world).life, next_life);
  world.step(0.05);
  check(player(world, 2).phase == sim::PlayerPhase::dead && events(world, "rescue") == 1,
        "catalog unrevivable duration rejects repeated rescue");
  const auto rescuer_life = player(world).life;
  world.enqueue_kill(rescuer_life);
  world.step(0.05);
  check(player(world).phase == sim::PlayerPhase::dead,
        "carrying Yggdrasil does not cancel its owner's death");
}

void yggdrasil_moon_overlap_and_rarity_priority() {
  // 1. A corpse covered by a large friendly Moon (radius 225 > 128) must still
  // revive instead of silently consuming Yggdrasil and failing placement.
  {
    w::WorldInstance world(core::WorldInstanceId(51), fixture(), 1, catalog());
    world.enqueue_fixture("empty");
    w::Loadout moon_loadout{};
    moon_loadout[0] = {w::Petal::moon, w::Rarity::eternal};
    w::Loadout ygg_loadout{};
    ygg_loadout[0] = {w::Petal::yggdrasil, w::Rarity::legendary};
    world.enqueue_loadout(core::AccountId(1), moon_loadout);
    world.enqueue_loadout(core::AccountId(2), {});
    world.enqueue_loadout(core::AccountId(3), ygg_loadout);
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.enqueue_join(core::AccountId(3), core::ConnectionId(3));
    world.step(0.05);
    move_to(world, {1000, 1000}, 1);
    move_to(world, {1000, 1000}, 2);
    move_to(world, {1060, 1000}, 3);
    // Position the Eternal Moon right over the corpse so the old 128-unit search fails.
    for (const auto& petal : world.petal_states()) {
      if (petal.kind == w::Petal::moon) {
        world.bodies().find(petal.entity)->position = {1000, 1000};
      }
    }
    const auto old_life = player(world, 2).life;
    world.enqueue_kill(old_life);
    world.step(0.05);
    check(player(world, 2).phase == sim::PlayerPhase::dead,
          "Target player must enter dead phase before Moon-covered Yggdrasil test");
    for (int tick = 0; tick < 240 && player(world, 2).phase != sim::PlayerPhase::alive; ++tick) {
      for (const auto& petal : world.petal_states()) {
        if (petal.kind == w::Petal::moon) {
          world.bodies().find(petal.entity)->position = {1000, 1000};
        }
      }
      world.step(0.05);
    }
    check(player(world, 2).phase == sim::PlayerPhase::alive && player(world, 2).life != old_life,
          "Yggdrasil must revive a corpse covered by a large friendly Moon");
    check(std::ranges::any_of(world.events(), [&](const auto& event) {
            return event.template is<w::event::Rescue>() &&
                   event.entity == player(world, 2).body && event.position == core::Vec2{1000, 1000};
          }), "Moon-covered Yggdrasil revival must use the exact corpse position");
  }

  // 2. When a lower-rarity and higher-rarity Yggdrasil are both reviving the
  // same corpse (even if the lower-rarity petal attached earlier), the
  // higher-rarity petal takes priority and only the higher-rarity petal is consumed.
  {
    w::WorldInstance world(core::WorldInstanceId(52), fixture(), 1, catalog());
    world.enqueue_fixture("empty");
    w::Loadout low_loadout{};
    low_loadout[0] = {w::Petal::yggdrasil, w::Rarity::legendary};
    w::Loadout high_loadout{};
    high_loadout[0] = {w::Petal::yggdrasil, w::Rarity::eternal};
    world.enqueue_loadout(core::AccountId(1), low_loadout);
    world.enqueue_loadout(core::AccountId(2), high_loadout);
    world.enqueue_loadout(core::AccountId(3), {});
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.enqueue_join(core::AccountId(3), core::ConnectionId(3));
    world.step(0.05);
    move_to(world, {1040, 1000}, 1);
    move_to(world, {1500, 1000}, 2);
    move_to(world, {1000, 1000}, 3);
    const auto old_life = player(world, 3).life;
    world.enqueue_kill(old_life);
    // Let Legendary attach and charge for ~1.5s first.
    for (int tick = 0; tick < 40; ++tick) world.step(0.05);
    // Now move Eternal rescuer in range while Legendary is still charging.
    move_to(world, {960, 1000}, 2);
    for (int tick = 0; tick < 240 && player(world, 3).phase != sim::PlayerPhase::alive; ++tick) {
      world.step(0.05);
    }
    check(player(world, 3).phase == sim::PlayerPhase::alive && player(world, 3).life != old_life,
          "Higher-rarity Yggdrasil must complete the revival");
    const auto revived = world.view(player(world, 3).body);
    check(revived && revived->unrevivable_duration < 10.0 && revived->unrevivable_remaining > 5.0,
          "Unrevivable lockout must use the higher-rarity Eternal Yggdrasil duration (~7.4s)");
    const auto low_life = player(world, 1).life;
    const auto high_life = player(world, 2).life;
    bool low_ready{}, high_reloading{};
    for (const auto& petal : world.petal_states()) {
      if (petal.owner_life == low_life && petal.kind == w::Petal::yggdrasil) {
        low_ready = petal.entity.valid() && petal.reload_remaining <= 0;
      }
      if (petal.owner_life == high_life && petal.kind == w::Petal::yggdrasil) {
        high_reloading = !petal.entity.valid() && petal.reload_remaining > 0;
      }
    }
    check(low_ready && high_reloading,
          "Only the winning higher-rarity Yggdrasil may be consumed");
  }

  // 3. If the higher-rarity Yggdrasil breaks before finishing, the waiting
  // lower-rarity Yggdrasil immediately completes the rescue without extra delay.
  {
    w::WorldInstance world(core::WorldInstanceId(53), fixture(), 1, catalog());
    world.enqueue_fixture("empty");
    w::Loadout low_loadout{};
    low_loadout[0] = {w::Petal::yggdrasil, w::Rarity::legendary};
    w::Loadout high_loadout{};
    high_loadout[0] = {w::Petal::yggdrasil, w::Rarity::eternal};
    world.enqueue_loadout(core::AccountId(1), low_loadout);
    world.enqueue_loadout(core::AccountId(2), high_loadout);
    world.enqueue_loadout(core::AccountId(3), {});
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.enqueue_join(core::AccountId(3), core::ConnectionId(3));
    world.step(0.05);
    move_to(world, {1040, 1000}, 1);
    move_to(world, {1500, 1000}, 2);
    move_to(world, {1000, 1000}, 3);
    const auto old_life = player(world, 3).life;
    world.enqueue_kill(old_life);
    for (int tick = 0; tick < 60; ++tick) world.step(0.05);
    move_to(world, {960, 1000}, 2);
    // Advance until Legendary has finished its 5s charge and is holding for Eternal.
    for (int tick = 0; tick < 70; ++tick) world.step(0.05);
    check(player(world, 3).phase == sim::PlayerPhase::dead,
          "Legendary Yggdrasil must wait while Eternal Yggdrasil is still charging");
    // Unequip Eternal Yggdrasil (simulating it breaking/being removed); Legendary takes over immediately.
    world.enqueue_loadout(core::AccountId(2), {});
    world.step(0.05);
    check(player(world, 3).phase == sim::PlayerPhase::alive && player(world, 3).life != old_life,
          "Waiting lower-rarity Yggdrasil must immediately revive once higher-rarity Yggdrasil is gone");
    check(world.view(player(world, 3).body)->unrevivable_duration == 600,
          "Fallback revival must apply the lower-rarity Yggdrasil lockout");
  }

  // 4. Two same-rarity Yggdrasils finishing on the exact same tick must only
  // consume one petal.
  {
    w::WorldInstance world(core::WorldInstanceId(54), fixture(), 1, catalog());
    world.enqueue_fixture("empty");
    w::Loadout dual_ygg{};
    dual_ygg[0] = {w::Petal::yggdrasil, w::Rarity::eternal};
    dual_ygg[1] = {w::Petal::yggdrasil, w::Rarity::eternal};
    world.enqueue_loadout(core::AccountId(1), dual_ygg);
    world.enqueue_loadout(core::AccountId(2), {});
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.step(0.05);
    move_to(world, {1000, 1000}, 1);
    move_to(world, {1000, 1000}, 2);
    for (const auto& petal : world.petal_states()) {
      if (petal.kind == w::Petal::yggdrasil) {
        world.bodies().find(petal.entity)->position = {1000, 1000};
      }
    }
    const auto old_life = player(world, 2).life;
    world.enqueue_kill(old_life);
    world.step(0.05);
    check(player(world, 2).phase == sim::PlayerPhase::dead,
          "Target player must enter dead phase before dual-Yggdrasil test");
    for (int tick = 0; tick < 240 && player(world, 2).phase != sim::PlayerPhase::alive; ++tick) {
      world.step(0.05);
    }
    check(player(world, 2).phase == sim::PlayerPhase::alive && player(world, 2).life != old_life,
          "Dual same-rarity Yggdrasils must revive the corpse");
    unsigned consumed{}, remaining{};
    for (const auto& petal : world.petal_states()) {
      if (petal.kind == w::Petal::yggdrasil) {
        if (!petal.entity.valid() && petal.reload_remaining > 0) ++consumed;
        if (petal.entity.valid() && petal.reload_remaining <= 0) ++remaining;
      }
    }
    check(consumed == 1 && remaining == 1,
          "Two same-rarity Yggdrasils completing together must consume only one petal");
  }
}

void revival_at_corpse_with_overlapping_mobs() {
  for (const auto kind : {w::Mob::ladybug, w::Mob::rock}) {
    w::WorldInstance world(core::WorldInstanceId(55), fixture(), 1, catalog());
    world.enqueue_fixture("empty");
    world.enqueue_loadout(core::AccountId(1), {});
    world.enqueue_loadout(core::AccountId(2), {});
    world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
    world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world.step(0.05);
    const core::Vec2 corpse_position{1000, 1000};
    move_to(world, {1200, 1000}, 1);
    move_to(world, corpse_position, 2);
    const auto old_life = player(world, 2).life;
    world.enqueue_kill(old_life);
    world.step(0.05);
    const auto mob = world.spawn_mob(kind, corpse_position, 225, 1000);
    world.profile(mob)->damage = 0;
    world.enqueue_rescue(core::ConnectionId(1), player(world, 1).life, old_life);
    world.step(0.05);
    check(player(world, 2).phase == sim::PlayerPhase::alive && player(world, 2).life != old_life,
          "An overlapping mob must not prevent revival");
    const auto revived_body = player(world, 2).body;
    check(std::ranges::any_of(world.events(), [&](const auto& event) {
            return event.template is<w::event::Rescue>() && event.entity == revived_body &&
                   event.position == corpse_position;
          }), "Revival must use the exact corpse position even inside a solid mob");
    check((world.bodies().find(revived_body)->position - world.bodies().find(mob)->position).length() +
                  1e-3 >= world.profile(revived_body)->radius + world.profile(mob)->radius,
          "Normal collision must separate the revived flower and the overlapping mob");
    check(world.profile(revived_body)->health == world.profile(revived_body)->max_health &&
              world.view(revived_body)->invulnerable,
          "Revival protection must survive collision separation");
  }
}

void bandage_death_and_revival() {
  w::WorldInstance world(core::WorldInstanceId(6), fixture(), 1, catalog());
  world.enqueue_fixture("empty");
  w::Loadout equipped{};
  equipped[0] = {w::Petal::bandage, w::Rarity::common};
  equipped[1] = {w::Petal::shell, w::Rarity::legendary};
  world.enqueue_loadout(core::AccountId(1), equipped);
  world.enqueue_loadout(core::AccountId(2), {});
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.enqueue_join(core::AccountId(2), core::ConnectionId(2));
  world.step(.05);
  move_to(world, {1000, 1000});
  move_to(world, {1100, 1000}, 2);
  const auto flower = player(world).body;
  const auto life = player(world).life;
  const auto target = world.spawn_mob(w::Mob::rock, {1500, 1000}, 25, 1000);
  world.profile(target)->armor = 0;
  world.profile(target)->damage = 0;
  move_to(world, {1480, 1000});
  world.step(.05);
  const auto ordinary_damage = 1000 - world.profile(target)->health;
  check(ordinary_damage > 0, "Body contact fixture must damage its target");
  move_to(world, {1000, 1000});
  world.profile(flower)->status.invulnerable_until = 0;
  const auto incoming = world.spawn_entity(w::EntityKind::projectile, "incoming",
      world.bodies().find(flower)->position, 1, 100);
  world.profile(incoming)->petal = w::Petal::missile;
  world.profile(incoming)->hostile = true;
  world.profile(incoming)->damage = 10000;
  world.profile(incoming)->lifetime = 1;
  world.step(.05);
  check(player(world).phase == sim::PlayerPhase::alive && world.profile(flower)->health == 1,
        "Bandage delays lethal damage while retaining an active flower");
  world.profile(target)->health = 1000;
  move_to(world, {1480, 1000});
  world.step(.05);
  check(std::abs(world.profile(target)->health - (1000 - ordinary_damage * .25)) < 1e-6,
        "Undead reduces outgoing flower body damage by seventy-five percent");
  move_to(world, {1000, 1000});
  world.enqueue_kill(player(world, 2).life);
  world.step(.05);
  world.enqueue_rescue(core::ConnectionId(1), life, player(world, 2).life);
  world.step(.05);
  check(player(world, 2).phase == sim::PlayerPhase::alive,
        "An Undead flower can still rescue another fallen player");
  for (int tick = 0; tick < 30; ++tick) world.step(.05);
  check(player(world).phase == sim::PlayerPhase::dead &&
            world.view(flower)->unrevivable_remaining > 29 &&
            world.view(flower)->unrevivable_duration == 30,
        "Bandage expiration starts the thirty-second revival lockout");
  world.enqueue_rescue(core::ConnectionId(2), player(world, 2).life, life);
  world.step(.05);
  check(player(world).phase == sim::PlayerPhase::dead,
        "Yggdrasil cannot revive a Bandage corpse during its lockout");
  for (int tick = 0; tick < 610; ++tick) world.step(.05);
  world.enqueue_rescue(core::ConnectionId(2), player(world, 2).life, life);
  world.step(.05);
  check(player(world).phase == sim::PlayerPhase::alive,
        "A Bandage corpse becomes revivable when its lockout expires");
}

void revival_state_survives_transfer() {
  w::WorldInstance source(core::WorldInstanceId(7), fixture("source"), 1, catalog());
  w::WorldInstance destination(core::WorldInstanceId(8), fixture("destination"), 2, catalog());
  source.enqueue_fixture("empty");
  destination.enqueue_fixture("empty");
  w::Loadout equipped{};
  equipped[0] = {w::Petal::bandage, w::Rarity::common};
  source.enqueue_loadout(core::AccountId(1), equipped);
  source.enqueue_loadout(core::AccountId(2), {});
  source.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  source.enqueue_join(core::AccountId(2), core::ConnectionId(2));
  source.step(.05);
  destination.step(.8);
  move_to(source, {1000, 1000});
  move_to(source, {1100, 1000}, 2);
  source.enqueue_kill(player(source, 2).life);
  source.step(.05);
  source.enqueue_rescue(core::ConnectionId(1), player(source).life, player(source, 2).life);
  source.step(.05);
  const auto rescued = source.transfer_snapshot(core::AccountId(2));
  if (!rescued) throw std::runtime_error("Missing revived transfer snapshot");
  check(source.detach_transfer(core::AccountId(2), rescued->life) &&
            destination.accept_transfer(*rescued, {1000, 1000}),
        "A rescued flower can transfer between worlds");
  const auto rescued_view = destination.view(player(destination, 2).body);
  check(std::abs(rescued_view->unrevivable_remaining - rescued->unrevivable_remaining) < 1e-6 &&
            rescued_view->unrevivable_duration == 600,
        "A transfer preserves revival cooldown progress across different world clocks");
  destination.enqueue_leave(core::ConnectionId(2), sim::LeaveKind::disconnected);
  destination.step(.05);
  destination.enqueue_join(core::AccountId(2), core::ConnectionId(22));
  destination.step(.05);
  check(destination.view(player(destination, 2).body)->unrevivable_remaining > 599,
        "Automatic reconnect must retain the current run's revival lockout");
  destination.enqueue_leave(core::ConnectionId(22), sim::LeaveKind::voluntary);
  destination.step(.05);
  destination.enqueue_join(core::AccountId(2), core::ConnectionId(2));
  destination.step(.05);
  check(destination.view(player(destination, 2).body)->unrevivable_remaining == 0,
        "Leaving a run must clear revival lockout before the next run");

  const auto flower = player(source).body;
  source.profile(flower)->status.invulnerable_until = 0;
  const auto incoming = source.spawn_entity(w::EntityKind::projectile, "incoming",
      source.bodies().find(flower)->position, 1, 100);
  source.profile(incoming)->petal = w::Petal::missile;
  source.profile(incoming)->hostile = true;
  source.profile(incoming)->damage = 10000;
  source.profile(incoming)->lifetime = 1;
  source.step(.05);
  const auto undead = source.transfer_snapshot(core::AccountId(1));
  if (!undead) throw std::runtime_error("Missing Undead transfer snapshot");
  check(undead->undead_remaining > 0 &&
            source.detach_transfer(core::AccountId(1), undead->life) &&
            destination.accept_transfer(*undead, {1500, 1000}),
        "An Undead flower transfers without ending its Bandage state");
  const auto transferred = player(destination).body;
  check(destination.profile(transferred)->health == 1 &&
            destination.locked_bandage_slot(core::AccountId(1)) == 0 &&
            destination.petal_slot_status(player(destination).life)[0].locked &&
            std::abs(destination.view(transferred)->undead_remaining -
                     undead->undead_remaining) < 1e-6,
        "A transfer preserves the Bandage lifetime rather than restarting it");
  for (int tick = 0; tick < 31; ++tick) destination.step(.05);
  check(player(destination).phase == sim::PlayerPhase::dead &&
            (destination.view(transferred)->effect_flags & 20) == 20 &&
            destination.view(transferred)->unrevivable_remaining > 29,
        "Transferred Bandage expires into its original corpse effect and revival lockout");
}

void bandage_slot_lock() {
  w::WorldInstance world(core::WorldInstanceId(9), fixture(), 1, catalog());
  world.enqueue_fixture("empty");
  world.enqueue_talents(core::AccountId(1), {7, 8, 9, 10, 11});
  w::Loadout equipped{};
  equipped[7] = {w::Petal::bandage, w::Rarity::legendary};
  equipped[10] = {w::Petal::rose, w::Rarity::common};
  world.enqueue_loadout(core::AccountId(1), equipped);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.step(.05);
  const auto flower = player(world).body;
  const auto life = player(world).life;
  world.profile(flower)->status.invulnerable_until = 0;
  const auto incoming = world.spawn_entity(w::EntityKind::projectile, "incoming",
      world.bodies().find(flower)->position, 1, 100);
  world.profile(incoming)->petal = w::Petal::missile;
  world.profile(incoming)->hostile = true;
  world.profile(incoming)->damage = 10000;
  world.profile(incoming)->lifetime = 1;
  world.step(.05);
  check(world.locked_bandage_slot(core::AccountId(1)) == 7 &&
            world.petal_slot_status(life)[7].locked,
        "The Bandage that actually triggers must lock its own slot");
  equipped[7] = {};
  equipped[0] = {w::Petal::basic, w::Rarity::common};
  world.enqueue_loadout(core::AccountId(1), equipped);
  world.step(.05);
  check(world.loadout(core::AccountId(1))->at(7).kind == w::Petal::bandage &&
            world.loadout(core::AccountId(1))->at(0).kind == w::Petal::basic,
        "A full world loadout switches every unlocked slot");
  world.enqueue_talents(core::AccountId(1), {});
  world.profile(flower)->status.burrow_until = world.elapsed() + 100;
  world.step(.05);
  check(world.talent_stats(core::AccountId(1)).slots == 8 &&
            world.loadout(core::AccountId(1))->at(8).kind == w::Petal::rose &&
            world.petal_slot_status(life)[7].recharge_progress == 1 &&
            world.petal_slot_status(life)[7].locked &&
            (world.view(flower)->appearance_flags & 32768) &&
            (world.view(flower)->effect_flags & 20) == 20,
        "Refund and burrow must preserve the locked active Bandage and its native appearance");
  world.profile(flower)->status.undead_until = world.elapsed() + .01;
  world.step(.05);
  check(player(world).phase == sim::PlayerPhase::dead &&
            !world.locked_bandage_slot(core::AccountId(1)) &&
            world.talent_stats(core::AccountId(1)).slots == 5 &&
            world.loadout(core::AccountId(1))->at(5).kind == w::Petal::rose &&
            (world.view(flower)->appearance_flags & 32768),
        "Death must complete the deferred shrink while preserving the disabled corpse's bandages");
}
}
int main() {
  try {
    all_original_maps_load();
    original_npc_spawners_and_authority();
    titan_equipment_scale();
    titan_support_petals();
    npc_equipment_and_allied_effects();
    oracle_periodic_reposition();
    ecology_is_continuous();
    player_cleanup_preserves_wild_mobs();
    ecology_indexes_segments();
    ecology_sampling();
    map_only_targets();
    recorded_training_radii();
    checkpoint_lifecycle();
    transfer_ownership();
    yggdrasil_rescue();
    yggdrasil_moon_overlap_and_rarity_priority();
    revival_at_corpse_with_overlapping_mobs();
    bandage_death_and_revival();
    revival_state_survives_transfer();
    bandage_slot_lock();
  } catch (const std::exception& error) {
    ++failures;
    std::cerr << error.what() << '\n';
  }
  if (failures) {
    return 1;
  }
  std::cout << "World continuity, ecology, checkpoint, transfer and Yggdrasil invariants passed\n";
}
