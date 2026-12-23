#include "world/interactions.hpp"
#include "world/level_stats.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"
#include "wire/projection.hpp"
#include "wire/scoreboard_projection.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

void check(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/rift.json"));
  return value;
}

w::GardenMap map(std::string_view id, bool spawner = false) {
  const std::string spawn = spawner
      ? R"({"id":"rift/rocks","shape":{"kind":"rectangle",
          "points":[[100,100],[8100,100],[8100,8100],[100,8100]]},
          "points":[[100,100],[8100,100],[8100,8100],[100,8100]],"area":64000000,
          "density":1,"difficulty":0,"mobs":"rock","team":0,"extraSpawnDelay":0})"
      : "";
  return w::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + std::string(id) +
      R"(","source":{"sha256":"rift-world-test"},
      "grid":{"width":128,"height":128,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "spawn":[512,512],"collision":[],"spawnAreas":[)" + spawn +
      R"(],"checkpoints":[],"warps":[],"respawnAreas":[]})");
}

void fixed_stats_slots_and_travel() {
  w::WorldInstance first(core::WorldInstanceId(1), map("br/main"), 41, catalog());
  const core::AccountId account(1);
  const core::ConnectionId connection(1);
  w::Loadout initial{};
  initial[0] = {w::Petal::basic, w::Rarity::common};
  initial[5] = {w::Petal::rose, w::Rarity::common};
  first.enqueue_level(account, 200);
  first.enqueue_talents(account, {7, 8, 12, 47, 85});
  first.enqueue_loadout(account, initial);
  first.enqueue_join(account, connection);
  first.step(.05);
  const auto* player = first.players().find_account(account);
  check(player, "Rift player joins");
  const auto* flower = first.profile(player->body);
  check(first.player_level(account) == 1 && first.player_talents(account).empty(),
        "Rift ignores level and talents");
  check(flower->max_health == w::level_base_stats(1).health &&
            flower->damage == w::level_base_stats(1).body_damage &&
            first.talent_stats(account).duplicator == 0,
        "Rift uses fixed level-one stats");
  check(first.talent_stats(account).slots == 5 && first.petal_states().size() == 1,
        "Rift starts with five usable slots");
  const auto petal = first.petal_states().front().entity;
  first.enqueue_level(account, 150);
  first.enqueue_talents(account, {7, 85});
  first.step(.05);
  check(first.petal_states().front().entity == petal && first.player_level(account) == 1,
        "Rift progression updates do not reset live petal cooldowns");
  const auto position = first.bodies().find(player->body)->position;
  check((position - first.map().spawn_point()).length() > 256 &&
            !first.map().blocked(position, flower->radius),
        "Rift main spawn is random and clear");
  first.set_rift_slots(account, 8);
  first.step(.05);
  check(first.talent_stats(account).slots == 8 &&
            (*first.loadout(account))[8].kind == w::Petal::rose &&
            (*first.loadout(account))[5].kind == w::Petal::none,
        "Rift slot growth preserves secondary loadout layout");
  auto next = *first.loadout(account);
  next[7] = {w::Petal::basic, w::Rarity::common};
  first.enqueue_loadout(account, next);
  first.step(.05);
  check(first.petal_states().size() == 2, "new Rift slots equip real petals");
  first.profile(player->body)->hel_score = 12345;
  const auto transfer = first.transfer_snapshot(account);
  check(transfer && transfer->rift_slots == 8 && transfer->hel_score == 12345,
        "Rift transfer retains slots and score");
  check(first.detach_transfer(account, player->life), "Rift transfer detaches");
  w::WorldInstance second(core::WorldInstanceId(2), map("br/ocean"), 42, catalog());
  check(second.accept_transfer(*transfer, {1000, 1000}), "Rift transfer arrives");
  const auto* arrived = second.players().find_account(account);
  check(second.talent_stats(account).slots == 8 &&
            second.profile(arrived->body)->hel_score == 12345 && second.player_level(account) == 1,
        "Rift state survives a subarea change");
  second.set_rift_slots(account, 5);
  second.step(.05);
  check(second.petal_states().size() == 1 && (*second.loadout(account))[5].kind == w::Petal::rose,
        "Rift slot shrink removes excess orbit petals and preserves secondary layout");
}

void pvp_is_mode_scoped() {
  for (const auto name : {"br/main", "br/ocean", "br/ant_hell", "br/hel", "br/victory"}) {
    w::WorldInstance instance(core::WorldInstanceId(1), map(name), 1, catalog());
    w::InteractionRules rules(instance);
    check(rules.relation(core::AccountId(1), core::AccountId(2)) ==
              w::InteractionRules::Relation::enemy,
          "Rift uses PvP in each subarea");
    w::EntityProfile a, b;
    a.owner = core::AccountId(1);
    b.owner = core::AccountId(2);
    check(!rules.shares_damage(a, b), "Rift does not share healing or damage across flowers");
  }
}

void full_pvp_petal_damage() {
  w::WorldInstance instance(core::WorldInstanceId(1), map("br/main"), 1, catalog());
  for (unsigned i = 1; i <= 2; ++i) {
    instance.enqueue_loadout(core::AccountId(i), {});
    instance.enqueue_join(core::AccountId(i), core::ConnectionId(i));
  }
  instance.step(.05);
  const auto* attacker = instance.players().find_account(core::AccountId(1));
  const auto* target = instance.players().find_account(core::AccountId(2));
  instance.bodies().find(attacker->body)->position = {1000, 1000};
  instance.bodies().find(target->body)->position = {2000, 1000};
  auto* flower = instance.profile(target->body);
  flower->status.invulnerable_until = 0;
  const auto before = flower->health;
  const auto petal = instance.spawn_petal_from_catalog(
      attacker->life, w::Petal::basic, w::Rarity::common, {2000, 1000}, 0, 0);
  instance.profile(petal)->damage = 10;
  instance.step(.000001);
  check(std::abs(instance.profile(target->body)->health - (before - 10)) < .001,
        "Rift flower/petal contact uses full petal damage, without the Hel 0.2 multiplier");
}

void shared_elapsed_changes_spawns() {
  double early{}, late{};
  for (unsigned pass = 0; pass < 2; ++pass) {
    w::WorldInstance instance(core::WorldInstanceId(pass + 1), map("br/main", true), 15, catalog());
    instance.set_spawn_area_settings(1000000, {});
    instance.set_rift_elapsed(pass ? 3600 : 0);
    instance.step(.05);
    double total{};
    std::size_t count{};
    for (const auto& entity : instance.visible_entities()) {
      if (entity.kind != w::EntityKind::mob) continue;
      total += w::client_rarity(entity.rarity);
      ++count;
    }
    check(count > 10, "Rift ecology fixture has enough samples");
    (pass ? late : early) = total / static_cast<double>(count);
  }
  check(late > early + 2, "Rift mob rarities increase with shared match elapsed");
}

void mob_score_public_loot_and_revive() {
  auto source = std::make_shared<w::WorldCatalog>(*catalog());
  auto& rock = const_cast<w::MobDefinition&>(source->mob(w::Mob::rock));
  for (auto& drop : rock.drops) for (auto& row : drop.chances) {
    row.fill(0);
    row[0] = 1;
  }
  check(!rock.drops.empty(), "Rift score fixture requires mob loot");
  w::WorldInstance instance(core::WorldInstanceId(1), map("br/main"), 42, source);
  for (unsigned i = 1; i <= 6; ++i) {
    instance.enqueue_loadout(core::AccountId(i), {});
    instance.enqueue_join(core::AccountId(i), core::ConnectionId(i));
  }
  instance.step(.05);
  const auto player = [&](unsigned i) {
    return instance.players().find_account(core::AccountId(i));
  };
  for (unsigned i = 1; i <= 6; ++i) {
    const auto* entry = player(i);
    instance.bodies().find(entry->body)->position = {512 + i * 100., 512};
    instance.profile(entry->body)->status.invulnerable_until = 1e9;
  }
  const auto stale_squad = [](core::AccountId) {
    return std::vector{core::AccountId(1), core::AccountId(2), core::AccountId(3),
                       core::AccountId(4), core::AccountId(5), core::AccountId(6)};
  };
  instance.set_squad_handler(stale_squad);
  instance.set_loot_squad_reader(stale_squad);
  std::vector<w::MobDefeat> defeats;
  instance.set_mob_defeat_handler([&](const auto& defeat) {
    defeats.push_back(defeat);
    return true;
  });
  const auto mob = instance.spawn_mob(w::Mob::rock, {4096, 4096}, 30, 1000);
  instance.profile(mob)->damage = instance.profile(mob)->armor = 0;
  const std::array damage{300., 250., 200., 150., 50., 49.};
  for (unsigned i = 1; i <= damage.size(); ++i) {
    const auto shot = instance.spawn_entity(w::EntityKind::projectile, "Score fixture",
        instance.bodies().find(mob)->position, 1, 1, core::AccountId(i), player(i)->life);
    instance.profile(shot)->damage = damage[i - 1];
    instance.profile(shot)->lifetime = instance.elapsed() + 1;
    instance.step(.01);
  }
  instance.profile(mob)->health = 0;
  instance.step(.01);
  check(defeats.size() == 4 && defeats.front().experience > 0,
        "Rift retains normal contribution thresholds without squad sharing");
  const auto xp = defeats.front().experience;
  for (unsigned i = 1; i <= 6; ++i) {
    check(instance.profile(player(i)->body)->hel_score == (i <= 4 ? xp : 0),
          "Rift score agrees with mob defeat eligibility");
  }
  std::uint64_t quantity{};
  for (const auto& drop : instance.drops()) {
    check(!drop.owner.valid(), "Rift mob loot must be public");
    quantity += drop.count;
  }
  check(quantity == rock.drops.size(), "Rift rolls one shared loot set, not one per contributor");
  for (const auto& event : instance.events()) {
    if (const auto* drop = event.get<w::event::DropCreated>()) {
      check(!drop->owner.valid(), "Rift drop event must expose the public owner");
    }
  }
  std::uint64_t picked{};
  instance.set_pickup_handler([&](core::AccountId account, const w::DroppedItem& drop) {
    check(account == core::AccountId(6), "a non-contributor can collect Rift mob loot");
    picked += drop.count;
    return true;
  });
  instance.bodies().find(player(6)->body)->position = {4096, 4096};
  for (unsigned i = 0; i < 4; ++i) instance.step(1);
  for (unsigned i = 0; i < 8 && !instance.drops().empty(); ++i) {
    instance.bodies().find(player(6)->body)->position = instance.drops().front().position;
    instance.step(1);
  }
  check(picked == quantity && instance.drops().empty(), "public Rift loot is collectible once");
  const auto life = player(1)->life;
  instance.enqueue_kill(life);
  instance.step(.01);
  check(player(1)->phase == sim::PlayerPhase::dead &&
            instance.profile(player(1)->body)->hel_score == xp &&
            instance.hel_scoreboard().alive == 5,
        "Rift corpse retains score for match settlement but leaves the alive table");
  const auto death_position = instance.bodies().find(player(1)->body)->position;
  instance.enqueue_respawn(core::ConnectionId(1), life);
  instance.step(.01);
  check(player(1)->phase == sim::PlayerPhase::alive &&
            instance.profile(player(1)->body)->hel_score == 0 &&
            instance.hel_scoreboard().alive == 6,
        "a revived Rift flower starts a fresh score");
  check((instance.bodies().find(player(1)->body)->position - death_position).length() < 1e-9,
        "Rift respawn must retain the corpse position instead of selecting another spawn");
}

void mark_cannot_bypass_rift_revive() {
  w::WorldInstance instance(core::WorldInstanceId(1), map("br/ocean"), 42, catalog());
  w::Loadout petals{};
  petals[0] = {w::Petal::mark, w::Rarity::unique};
  instance.enqueue_loadout(core::AccountId(1), petals);
  instance.enqueue_loadout(core::AccountId(2), {});
  instance.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  instance.enqueue_join(core::AccountId(2), core::ConnectionId(2));
  instance.step(.05);
  const auto* caster = instance.players().find_account(core::AccountId(1));
  const auto* corpse = instance.players().find_account(core::AccountId(2));
  const auto position = instance.bodies().find(caster->body)->position + core::Vec2{80, 0};
  instance.bodies().find(corpse->body)->position = position;
  instance.enqueue_kill(corpse->life);
  for (unsigned i = 0; i < 200; ++i) instance.step(.05);
  check(instance.take_mark_requests().empty() &&
            !instance.mark_transfer_snapshot(corpse->account, corpse->life) &&
            corpse->phase == sim::PlayerPhase::dead,
        "Mark cannot revive or transfer a Rift corpse on a subarea");
  const auto states = instance.petal_states();
  check(std::ranges::any_of(states, [&](const auto& slot) {
    const auto* body = instance.bodies().find(slot.entity);
    return slot.kind == w::Petal::mark && body && (body->position - position).length() < .01;
  }), "the native Rift Mark remains attached without completing");
}

void pyramid_identity_and_lifecycle() {
  auto resource = w::GardenMap::generate_pyramid(17, true);
  check(resource.map_id() == "br/pyramid" && resource.warps().size() == 1 &&
            resource.warps().front().name == "to_br_main" &&
            resource.warps().front().map == "br/main" &&
            resource.warps().front().warp_point == "to_br_pyramid",
        "Rift Pyramid uses its own map and portal destinations");
  w::WorldInstance instance(core::WorldInstanceId(1), std::move(resource), 23, catalog());
  const auto entity = instance.spawn_map_pickup(instance.map().spawn_point());
  check(instance.profile(entity)->map_pickup, "Rift Pyramid retains native map pickups");
  instance.begin_pyramid_shift();
  check(instance.pyramid_changing(), "Rift Pyramid participates in the native shift lifecycle");
  for (unsigned i = 0; i < 15; ++i) instance.step(1);
  check(instance.map().map_id() == "br/pyramid" && instance.map_revision() > 1,
        "Rift Pyramid remains in Rift after a randomized reset");
}

void fixtures() {
  const auto emit = [](std::string_view name, const auto& bytes, bool comma) {
    std::ostringstream hex;
    hex << std::hex << std::setfill('0');
    for (const auto value : bytes) hex << std::setw(2) << unsigned(value);
    std::cout << (comma ? "," : "") << '"' << name << "\":\"" << hex.str() << '"';
  };
  const std::array enabled{florr::wire::rift_mode_delta(32775, true)};
  const std::array disabled{florr::wire::rift_mode_delta(32775, false)};
  const std::array timer{florr::wire::scoreboard_timer_delta(32775, 3599, 3600)};
  const std::array timer_updated{florr::wire::scoreboard_timer_delta(32775, 59, 3600)};
  const std::array timer_ended{florr::wire::scoreboard_timer_delta(32775, 0, 3600)};
  std::cout << '{';
  emit("enabled", florr::wire::snapshot_frame(1, 1, 0, {}, enabled), false);
  emit("timer", florr::wire::snapshot_frame(1, 2, 0, {}, timer), true);
  emit("timerUpdated", florr::wire::snapshot_frame(1, 3, 0, {}, timer_updated), true);
  emit("timerEnded", florr::wire::snapshot_frame(1, 4, 0, {}, timer_ended), true);
  emit("disabled", florr::wire::snapshot_frame(1, 5, 0, {}, disabled), true);
  emit("deleted", florr::wire::snapshot_frame(
      1, 6, 0, std::array<std::uint32_t, 1>{32775}, {}), true);
  std::cout << "}\n";
}
}  // namespace

int main(int argc, char** argv) {
  try {
    if (argc == 2 && std::string_view(argv[1]) == "--emit-fixtures") {
      fixtures();
      return 0;
    }
    fixed_stats_slots_and_travel();
    pvp_is_mode_scoped();
    full_pvp_petal_damage();
    shared_elapsed_changes_spawns();
    mob_score_public_loot_and_revive();
    mark_cannot_bypass_rift_revive();
    pyramid_identity_and_lifecycle();
    std::cout << "Rift world rules: passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
