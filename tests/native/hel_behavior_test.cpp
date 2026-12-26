#include "core/clock.hpp"
#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"
#include "wire/combat_projection.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;
namespace {
int failures{};
void check(bool condition, const std::string& message) {
  if (!condition) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
bool near(double a, double b, double tolerance = 1e-6) { return std::abs(a - b) <= tolerance; }
const sim::PlayerRecord& player(const w::WorldInstance& world) {
  return *world.players().find_account(core::AccountId(1));
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
std::unique_ptr<w::WorldInstance> make_world(
    w::Loadout loadout = {}, std::shared_ptr<const w::WorldCatalog> content = catalog()) {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"hel","source":{"sha256":"test"},
    "grid":{"width":200,"height":200,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
    "playableRegion":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
    "spawn":[6000,6000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":5900,"y":5900,"width":200,"height":200,"center":[6000,6000],
                    "shape":{"kind":"rectangle","points":[[5900,5900],[6100,5900],[6100,6100],[5900,6100]]}}]
  })");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(94), std::move(map), 17,
                                                 content);
  world->enqueue_loadout(core::AccountId(1), loadout);
  world->enqueue_level(core::AccountId(1), 55);
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->enqueue_fixture("empty");
  world->step(.05);
  world->profile(player(*world).body)->status.invulnerable_until = 0;
  return world;
}
void until(w::WorldInstance& world, double time) {
  while (world.elapsed() + 1e-9 < time) world.step(std::min(.05, time - world.elapsed()));
}
std::vector<w::WorldEntityView> effects(const w::WorldInstance& world, std::uint8_t type) {
  std::vector<w::WorldEntityView> result;
  for (const auto& value : world.visible_entities()) {
    if (value.native_projectile_type == type) result.push_back(value);
  }
  return result;
}
std::vector<w::WorldEntityView> owned_petals(const w::WorldInstance& world, core::EntityId owner) {
  std::vector<w::WorldEntityView> result;
  for (const auto& value : world.visible_entities()) {
    if (value.kind == w::EntityKind::petal && value.projectile_source == owner) result.push_back(value);
  }
  return result;
}
void beetle_warning_and_fixed_destination() {
  auto world = make_world();
  const auto flower = player(*world).body;
  const auto beetle = world->spawn_mob_from_catalog(w::Mob::beetle_hel, w::Rarity::common,
                                                   {6500, 6000});
  world->profile(beetle)->damage = 0;
  for (int tick = 0; tick < 100 && effects(*world, 10).empty(); ++tick) {
    // Keep the approach observable without letting contact move the flower.
    world->bodies().find(beetle)->position = {6500, 6000};
    world->step(.05);
  }
  const auto warnings = effects(*world, 10);
  check(warnings.size() == 1, "Hel Beetle creates one native pentagram before teleporting");
  if (warnings.empty()) return;
  const auto warning = warnings.front();
  check(warning.projectile_source == beetle && !warning.projectile_attached &&
            near(warning.radius, world->profile(beetle)->radius),
        "pentagram uses native type10, Beetle owner and Beetle radius");
  const double started = world->elapsed();
  world->bodies().find(flower)->position = {10000, 10000};
  until(*world, started + 1.1);
  check(world->profile(warning.id) &&
            (world->bodies().find(warning.id)->position - warning.position).length() < 1e-6,
        "the warned destination stays fixed after the victim changes direction");
  until(*world, started + 1.2);
  world->bodies().find(beetle)->position = warning.position + core::Vec2{1600, 0};
  world->bodies().find(flower)->position = warning.position + core::Vec2{800, 0};
  world->profile(flower)->status.invulnerable_until = 0;
  const auto flower_health = world->profile(flower)->health;
  world->profile(beetle)->damage = 30;
  world->profile(beetle)->knockback = {6000, 0};
  until(*world, started + 1.25);
  check(!world->profile(warning.id), "native pentagram retires at the end of its 1.25-second windup");
  check((world->bodies().find(beetle)->position - warning.position).length() < 1e-6,
        "Beetle lands exactly on its warning without steering during the jump tick");
  check(near(world->profile(flower)->health, flower_health),
        "Beetle teleport never damages a flower between its source and destination");
  check(world->profile(beetle)->previous_position == warning.position &&
            world->profile(beetle)->knockback.squared_length() == 0 &&
            world->profile(beetle)->knockback_displacement.squared_length() == 0,
        "teleport clears old recoil and travel before contact velocity recovery");
  check(world->view(beetle)->teleport_revision == 1,
        "teleport publishes a durable revision for native interpolation snapping");
  const auto teleported = std::ranges::find_if(world->events(), [&](const auto& event) {
    return event.template is<florr::world::event::MobTeleport>() && event.entity == beetle &&
           (event.position - warning.position).length() < 1e-6;
  });
  check(teleported != world->events().end(), "Beetle lands at its warned point after losing the target");
  world->step(.05);
  const auto resumed_travel = (world->bodies().find(beetle)->position - warning.position).length();
  check(resumed_travel > 0 && resumed_travel <= 18.1,
        "ordinary Beetle movement resumes on the next tick without teleport velocity");
  check(!florr::wire::mob_projectile_appearance_delta(1, 10, 2).empty(),
        "native wire accepts the recorded pentagram renderer");
}
void wasp_physical_five_shot_fan() {
  auto world = make_world();
  const auto wasp = world->spawn_mob_from_catalog(w::Mob::wasp_hel, w::Rarity::common,
                                                 {6500, 6000});
  world->step(.01);
  auto shots = effects(*world, 9);
  check(shots.size() == 5, "Hel Wasp mounts five physical native type9 tooth missiles");
  for (const auto& shot : shots) {
    const auto* value = world->profile(shot.id);
    check(shot.projectile_attached && shot.projectile_source == wasp && near(shot.radius, 4) &&
              near(shot.health, 2.5) && near(value->damage, 5),
          "each tooth missile has recorded radius and already-halved catalog health/damage");
  }
  until(*world, .8);
  shots = effects(*world, 9);
  const auto count = std::ranges::count_if(shots, [](const auto& shot) { return !shot.projectile_attached; });
  check(count == 5, "a Hel Wasp volley detaches all five mounted missiles");
  for (const auto& shot : shots) {
    if (shot.projectile_attached) continue;
    const auto* value = world->profile(shot.id);
    const auto aim = core::normalized_or(core::Vec2{6000, 6000} - shot.position, {-1, 0}, 1e-9);
    check(value->velocity.dot(aim) > 450 && near(value->velocity.length(), 600, .1) &&
              value->projectile_curve_amplitude == 0 && near(value->damage, 5),
          "the recorded shotgun fan travels forward and straight at600 without double-halving damage");
  }
  check(!florr::wire::mob_projectile_appearance_delta(1, 9, 2, true).empty(),
        "native wire accepts attached Hel Wasp missiles");
}
void spider_immunity_poison_and_spin() {
  auto world = make_world();
  auto* flower = world->profile(player(*world).body);
  flower->status.shield = flower->status.shield_max = 1e12;
  const auto spider = world->spawn_mob_from_catalog(w::Mob::spider_hel, w::Rarity::common,
                                                   {6400, 6000});
  const auto* value = world->profile(spider);
  check(near(value->poison_on_hit, 30) && near(value->poison_seconds, 8.0 / 3, 1e-5),
        "Hel Spider contact poison preserves exported80 total at30 per second");
  const auto web = world->spawn_entity(w::EntityKind::petal, "Electric Web fixture", {6400, 6000},
                                        800, 1, player(*world).account, player(*world).life);
  auto* web_profile = world->profile(web);
  web_profile->petal = w::Petal::electric_web;
  web_profile->native_web = true;
  web_profile->effect_radius = 800;
  web_profile->lifetime = 10;
  web_profile->damage = 1000;
  world->step(.05);
  check(near(world->profile(spider)->status.web_slow_factor, 1) &&
            near(world->profile(spider)->health, value->max_health),
        "Hel Spider ignores both slowdown and damage from Electric Web");
  world->erase_entity(web);
  const auto super = world->spawn_mob_from_catalog(w::Mob::spider_hel, w::Rarity::super,
                                                  {7500, 6000});
  until(*world, 11);
  bool giant{};
  for (const auto& effect : world->visible_entities()) {
    giant = giant || (effect.native_web && effect.projectile_source == super && effect.radius >= 500);
  }
  check(giant, "Super Hel Spider runs the native stationary-spin giant-Web attack");
}
void centipede_independent_links_and_split() {
  auto world = make_world();
  const auto head = world->spawn_mob_from_catalog(w::Mob::centipede_hel, w::Rarity::epic,
                                                  {8000, 6000});
  world->step(.01);
  std::vector<w::WorldEntityView> links;
  for (const auto& value : world->visible_entities()) {
    if (value.mob == w::Mob::centipede_hel || value.mob == w::Mob::centipede_hel_body) links.push_back(value);
  }
  check(links.size() == 10, "ordinary Hel Centipede has ten independently damageable links");
  std::size_t distinct{};
  for (const auto& link : links) {
    check(near(link.health, world->profile(head)->health), "each Hel body inherits complete per-link health");
    if (!near(link.radius, world->profile(head)->radius)) ++distinct;
  }
  check(distinct > 0, "Hel Centipede samples each link's variable radius independently");
  auto middle = std::ranges::find_if(links, [](const auto& link) { return link.segment_leader.valid(); });
  if (middle == links.end()) return;
  const auto dead = middle->id;
  world->profile(dead)->health = 0;
  world->step(.05);
  const auto promotions = std::ranges::count_if(world->events(), [](const auto& event) {
    return event.template is<florr::world::event::MobPromoted>();
  });
  check(promotions > 0, "destroying a middle link promotes its surviving tail into an independent chain");
}
void player_domino_damage_matches_face_for_every_rarity() {
  const auto& definition = catalog()->petal(w::Petal::domino);
  unsigned supported{};
  for (std::size_t tier = 0; tier < w::rarity_count; ++tier) {
    const auto rarity = static_cast<w::Rarity>(tier);
    const auto& rules = definition.rarities[rarity];
    if (!rules) continue;
    ++supported;
    check(rules->damage_range.has_value(),
          "every supported Domino rarity exports a damage range");
    if (!rules->damage_range) continue;

    w::Loadout loadout{};
    loadout[0] = {w::Petal::domino, rarity};
    auto world = make_world(loadout);
    const auto states = world->petal_states();
    const auto slot = std::ranges::find_if(states, [](const auto& state) {
      return state.kind == w::Petal::domino;
    });
    check(slot != states.end() && slot->entity.valid(),
          "player Domino materializes for every supported rarity");
    if (slot == states.end() || !slot->entity.valid()) continue;

    const auto* value = world->profile(slot->entity);
    check(value && value->domino_tile && *value->domino_tile < 28,
          "player Domino publishes one native tile in the double-six range");
    if (!value || !value->domino_tile || *value->domino_tile >= 28) continue;

    unsigned remainder = *value->domino_tile, first{}, second{};
    for (; first <= 6; ++first) {
      if (remainder <= first) {
        second = remainder;
        break;
      }
      remainder -= first + 1;
    }
    const double expected =
        rules->damage_range->at(1) * static_cast<double>(first * second) / 36;
    check(near(value->damage, expected),
          "player Domino entity damage matches its displayed pips and rarity range");
    check(near(slot->damage, expected),
          "player Domino slot damage matches its entity for Lentil attraction");
    check(first * second == 0 ? near(value->damage, 0) : value->damage > 0,
          "blank Domino is zero damage and every nonblank Domino deals positive damage");
  }
  check(supported == w::rarity_count,
        "Domino damage behavior is covered at every exported catalog rarity");
}

void gambler_equipment_targets_and_corruption() {
  for (const auto rarity : {w::Rarity::common, w::Rarity::rare, w::Rarity::mythic}) {
    auto world = make_world();
    const auto gambler = world->spawn_mob_from_catalog(w::Mob::gambler, rarity, {6500, 6000});
    world->step(.01);
    const auto petals = owned_petals(*world, gambler);
    const auto expected = std::min(10u, 5 + w::client_rarity(rarity));
    check(petals.size() == expected, "Gambler's physical equipment ring follows recorded5+rarity cap10");
    std::map<w::Petal, unsigned> counts;
    for (const auto& petal : petals) {
      ++counts[petal.petal];
      check(petal.rarity == rarity && world->profile(petal.id)->hostile,
            "Gambler carries hostile same-rarity gambling petals");
      const auto radius = petal.petal == w::Petal::clover ? 10
                          : petal.petal == w::Petal::dice ? 14 : 13;
      check(near(petal.radius, radius),
            "Gambler's gambling petals retain their recorded native collider radii");
      if (petal.petal == w::Petal::domino) {
        check(petal.domino_tile && *petal.domino_tile < 28,
              "Gambler Domino publishes the native tile used for its damage roll");
        if (petal.domino_tile) {
          unsigned second = *petal.domino_tile, first{};
          while (second > first) second -= ++first;
          const auto& rules = catalog()->petal(w::Petal::domino).rarities[rarity];
          check(rules && rules->damage_range &&
                    near(world->profile(petal.id)->damage,
                         rules->damage_range->at(1) * first * second / 36),
                "Gambler Domino damage matches the product of its native displayed pips");
        }
      }
    }
    check(counts[w::Petal::clover] == 1 && counts.size() == 5,
          "Gambler carries all five recorded gambling kinds and exactly one Clover");
    if (rarity != w::Rarity::common) continue;
    world->profile(gambler)->status.shock_until = 100;
    const auto& rules = *catalog()->petal(w::Petal::card).rarities[rarity];
    const auto card = std::ranges::find(petals, w::Petal::card, &w::WorldEntityView::petal);
    if (card == petals.end()) continue;
    world->erase_entity(card->id);
    world->step(.01);
    until(*world, world->elapsed() + *rules.reload_seconds - .01);
    check(owned_petals(*world, gambler).size() == expected - 1,
          "A broken Gambler Card leaves its place empty during reload");
    world->step(.02);
    const auto reloaded = owned_petals(*world, gambler);
    const auto next = std::ranges::find(reloaded, w::Petal::card, &w::WorldEntityView::petal);
    check(next != reloaded.end() && next->id != card->id && next->card_suit < 4 &&
              world->profile(next->id)->hostile &&
              near(world->profile(next->id)->max_health, rules.health4->at(next->card_suit)) &&
              near(world->profile(next->id)->damage, rules.damage4->at(next->card_suit)),
          "Gambler Card reloads with the health and damage of its displayed suit");
  }
  auto world = make_world();
  const auto flower = player(*world).body;
  auto& status = world->profile(flower)->status;
  status.shield = status.shield_max = 1e12;
  const auto gambler = world->spawn_mob_from_catalog(w::Mob::gambler, w::Rarity::common,
                                                     {6260, 6000});
  const auto target = world->spawn_mob_from_catalog(w::Mob::wasp_hel, w::Rarity::common,
                                                    {6460, 6000});
  world->profile(target)->status.shock_until = 1e9;
  const auto before = world->bodies().find(gambler)->position;
  world->step(.05);
  check(world->bodies().find(gambler)->position.x > before.x && (world->view(gambler)->mob_state & 1),
        "Gambler proactively selects a nearer wild Hel mob as its target");
  check((world->view(flower)->appearance_flags & 512u) == 0,
        "Common through Ultra Gamblers do not apply the Super corruption aura");
  world->erase_entity(gambler);
  const auto super = world->spawn_mob_from_catalog(w::Mob::gambler, w::Rarity::super,
                                                   {6300, 6000});
  world->profile(super)->status.shock_until = 100;
  world->step(.01);
  check((world->view(flower)->appearance_flags & 512u) != 0,
        "Super Gambler aura uses native corruption flower appearance while shocked");
  world->erase_entity(super);
  until(*world, world->elapsed() + 1.2);
  check((world->view(flower)->appearance_flags & 512u) == 0,
        "temporary Gambler aura corruption expires after leaving its source");
  const auto distant_super = world->spawn_mob_from_catalog(
      w::Mob::gambler, w::Rarity::super, {7100, 6000});
  world->profile(distant_super)->status.shock_until = 100;
  world->step(.01);
  check((world->view(flower)->appearance_flags & 512u) != 0,
        "Super Gambler aura corrupts flowers well beyond the old 350-unit radius");
  world->erase_entity(distant_super);
  until(*world, world->elapsed() + 1.2);
  const auto far_super = world->spawn_mob_from_catalog(
      w::Mob::gambler, w::Rarity::super, {8200, 6000});
  world->profile(far_super)->status.shock_until = 100;
  world->step(.01);
  check((world->view(flower)->appearance_flags & 512u) == 0,
        "Super Gambler aura stops outside its configured edge radius");
}
void gambler_rewards_require_player_damage() {
  auto content = std::make_shared<w::WorldCatalog>(*catalog());
  for (const auto kind : {w::Mob::gambler, w::Mob::beetle_hel}) {
    auto& definition = const_cast<w::MobDefinition&>(content->mob(kind));
    for (auto& loot : definition.drops) {
      for (auto& row : loot.chances) {
        row.fill(0);
        row[0] = 1;
      }
    }
  }
  enum class Kill { gambler_body, wild_body, wild_petal };
  for (const auto mode : {Kill::gambler_body, Kill::wild_body, Kill::wild_petal}) {
    for (const double player_damage : {0.0, 4.99, 5.0}) {
      auto world = make_world({}, content);
      const auto owner = player(*world).account;
      const auto life = player(*world).life;
      world->bodies().find(player(*world).body)->position = {1000, 1000};
      std::vector<w::MobDefeat> defeats;
      world->set_mob_defeat_handler([&](const auto& defeat) {
        defeats.push_back(defeat);
        return true;
      });
      world->set_base_drop_multiplier_handler([] { return 2u; });
      world->set_drop_multiplier_handler([](auto) { return 3u; });
      const auto gambler = world->spawn_mob_from_catalog(
          w::Mob::gambler, w::Rarity::common, {7000, 7000});
      const auto other = world->spawn_mob_from_catalog(
          w::Mob::beetle_hel, w::Rarity::common, {9000, 9000});
      for (const auto id : {gambler, other}) {
        auto* value = world->profile(id);
        value->health = value->max_health = 100;
        value->damage = value->armor = 0;
        value->status.shock_until = 1e9;
      }
      world->step(.01);
      const auto victim = mode == Kill::gambler_body ? gambler : other;
      const auto victim_kind = world->profile(victim)->mob;
      if (player_damage > 0) {
        const auto shot = world->spawn_entity(w::EntityKind::projectile, "Contribution fixture",
            world->bodies().find(victim)->position, 1, 1, owner, life);
        world->profile(shot)->damage = player_damage;
        world->profile(shot)->lifetime = world->elapsed() + 1;
        world->step(.01);
        check(near(world->profile(victim)->health, 100 - player_damage),
              "the player contributes exactly the fixture damage before a wild mob finishes it");
      }
      auto attacker = mode == Kill::gambler_body ? other : gambler;
      if (mode == Kill::wild_petal) {
        for (const auto& petal : owned_petals(*world, gambler)) {
          if (petal.petal == w::Petal::chip) attacker = petal.id;
        }
        check(attacker != gambler, "Gambler's real Chip petal must exist for the loot fixture");
        if (attacker == gambler) continue;
        world->bodies().find(other)->position = world->bodies().find(attacker)->position;
      } else {
        world->bodies().find(other)->position = world->bodies().find(gambler)->position;
      }
      world->profile(attacker)->damage = 1000;
      world->step(.01);
      check(!world->profile(victim), "wild body or Gambler petal contact must kill the fixture mob");
      check(std::ranges::any_of(world->events(), [&](const auto& event) {
        const auto* death = event.template get<w::event::Death>();
        return death && event.entity == victim && death->source.entity == attacker &&
               !death->source.account.valid();
      }), "the final blow must belong to the wild mob rather than the player");
      unsigned contributions{};
      for (const auto& event : world->events()) {
        const auto* reward = event.get<w::event::RewardContribution>();
        if (!reward || event.entity != victim) continue;
        ++contributions;
        check(reward->contributor == owner && near(reward->damage, player_damage),
              "damage ranking must contain only the player's own applied damage");
      }
      check(contributions == (player_damage > 0 ? 1u : 0u),
            "Gambler damage and wild retaliation must never add contribution entries");
      if (player_damage < 5) {
        check(world->drops().empty() && defeats.empty(),
              "no player or sub-threshold player damage must not create public or private loot");
      } else {
        std::uint64_t quantity{};
        for (const auto& drop : world->drops()) {
          quantity += drop.count;
          check(drop.owner == owner && drop.rarity == w::Rarity::common,
                "a qualifying contributor retains private loot after a wild mob's final blow");
        }
        check(quantity == content->mob(victim_kind).drops.size() * 6 &&
                  defeats.size() == 1 && defeats.front().account == owner,
              "wild final blows preserve the ordinary loot table, base and personal multipliers");
      }
    }
  }
}
void corruption_preserves_egg_stats() {
  w::Loadout loadout{};
  loadout[0] = {w::Petal::beetle_egg, w::Rarity::common};
  auto world = make_world(loadout);
  world->profile(player(*world).body)->status.corrupted_until = 100;
  for (const auto& egg : world->petal_states()) world->profile(egg.entity)->health = 0;
  world->step(.05);
  bool summoned{};
  for (const auto& entity : world->visible_entities()) {
    if (entity.mob != w::Mob::beetle_hel || entity.owner != player(*world).account) continue;
    summoned = true;
    const auto& egg = catalog()->petal(w::Petal::beetle_egg).rarities[w::Rarity::common];
    check(near(world->profile(entity.id)->max_health, w::rarity_attribute(egg, "mob_health", 0)) &&
              near(world->profile(entity.id)->damage, w::rarity_attribute(egg, "mob_damage", 0)),
          "corrupted egg summons gain Hel teleportation while retaining exported egg health/damage");
  }
  check(summoned, "corrupted Beetle Egg materializes a friendly Hel Beetle");

  auto converted_world = make_world(loadout);
  auto& status = converted_world->profile(player(*converted_world).body)->status;
  status.shield = status.shield_max = 1e12;
  for (const auto& egg : converted_world->petal_states()) converted_world->profile(egg.entity)->health = 0;
  converted_world->step(.05);
  core::EntityId existing;
  for (const auto& entity : converted_world->visible_entities()) {
    if (entity.mob == w::Mob::beetle && entity.owner == player(*converted_world).account) {
      existing = entity.id;
      break;
    }
  }
  check(existing.valid(), "ordinary Beetle Egg first creates a normal friendly Beetle");
  if (!existing.valid()) return;
  converted_world->bodies().find(existing)->position = {10000, 10000};
  const auto before = *converted_world->profile(existing);
  const auto gambler = converted_world->spawn_mob_from_catalog(
      w::Mob::gambler, w::Rarity::super, {6300, 6000});
  converted_world->profile(gambler)->status.shock_until = 100;
  converted_world->step(.01);
  const auto* converted = converted_world->profile(existing);
  check(converted && converted->mob == w::Mob::beetle_hel &&
            near(converted->health, before.health) && near(converted->max_health, before.max_health) &&
            near(converted->damage, before.damage) && near(converted->radius, before.radius),
        "a shocked Gambler's aura converts an existing owned Beetle in the same tick without rerolling stats");
}
void mobs_retaliate_against_gambler_without_sight_aggro() {
  // 1. Hel mobs are neutral on sight toward Gambler, but immediately retaliate when hit by Gambler's petals.
  {
    auto world = make_world();
    world->bodies().find(player(*world).body)->position = {1000, 1000};
    const auto gambler =
        world->spawn_mob_from_catalog(w::Mob::gambler, w::Rarity::common, {6000, 6000});
    const auto beetle =
        world->spawn_mob_from_catalog(w::Mob::beetle_hel, w::Rarity::common, {6450, 6000});
    world->profile(gambler)->health = world->profile(gambler)->max_health = 1e6;
    world->profile(gambler)->status.shock_until = 1e9;
    world->profile(beetle)->health = world->profile(beetle)->max_health = 1e6;
    world->profile(beetle)->damage = 0;
    for (int i = 0; i < 10; ++i) world->step(.05);
    check((world->view(beetle)->mob_state & 1) == 0 && effects(*world, 10).empty(),
          "Hel Beetle does not proactively aggro on an idle Gambler before being attacked");

    // Touch Hel Beetle with one of Gambler's real orbiting petals.
    core::EntityId chip;
    for (const auto& petal : owned_petals(*world, gambler)) {
      if (petal.petal == w::Petal::chip) chip = petal.id;
    }
    check(chip.valid(), "Gambler Chip petal must exist for retaliation fixture");
    if (chip.valid()) {
      world->bodies().find(beetle)->position = world->bodies().find(chip)->position;
      world->profile(beetle)->previous_position = world->bodies().find(beetle)->position;
      world->step(.05);
      // Move Beetle away facing Gambler after the initial petal hit so retention, movement, and teleport are verified.
      world->bodies().find(beetle)->position = {6500, 6000};
      world->bodies().find(beetle)->facing = {-1, 0};
      world->profile(beetle)->previous_position = {6500, 6000};
      const double before_x = world->bodies().find(beetle)->position.x;
      for (int tick = 0; tick < 60 && effects(*world, 10).empty(); ++tick) world->step(.05);
      check((world->view(beetle)->mob_state & 1) != 0,
            "Hel Beetle acquires and retains aggro after being struck by Gambler's petal");
      check(world->bodies().find(beetle)->position.x < before_x && !effects(*world, 10).empty(),
            "Provoked Hel Beetle pursues and teleports toward the attacking Gambler");
    }
  }

  // 2. Provoked Hel Wasp shoots tooth missiles that hit and damage the Gambler.
  {
    auto world = make_world();
    world->bodies().find(player(*world).body)->position = {1000, 1000};
    const auto gambler =
        world->spawn_mob_from_catalog(w::Mob::gambler, w::Rarity::common, {6000, 6000});
    const auto wasp =
        world->spawn_mob_from_catalog(w::Mob::wasp_hel, w::Rarity::common, {6350, 6000});
    world->profile(gambler)->health = world->profile(gambler)->max_health = 10000;
    world->profile(gambler)->armor = 0;
    world->profile(gambler)->status.shock_until = 1e9;
    world->profile(wasp)->health = world->profile(wasp)->max_health = 1e6;
    world->profile(wasp)->damage = 0;
    world->step(.05);
    check((world->view(wasp)->mob_state & 1) == 0,
          "Hel Wasp stays neutral to Gambler before being attacked");
    // Trigger body contact so Wasp is provoked by Gambler.
    world->bodies().find(wasp)->position = world->bodies().find(gambler)->position;
    world->profile(wasp)->previous_position = world->bodies().find(wasp)->position;
    world->step(.05);
    // Erase Gambler petals so Wasp's volley hits Gambler's body directly.
    for (const auto& petal : owned_petals(*world, gambler)) world->erase_entity(petal.id);
    world->bodies().find(wasp)->position = {6300, 6000};
    world->profile(wasp)->previous_position = {6300, 6000};
    const double hp_before = world->profile(gambler)->health;
    bool launched{};
    for (int tick = 0; tick < 60 && world->profile(gambler)->health >= hp_before; ++tick) {
      world->step(.05);
      for (const auto& shot : effects(*world, 9)) {
        if (!shot.projectile_attached) launched = true;
      }
    }
    check((world->view(wasp)->mob_state & 1) != 0 && launched,
          "Provoked Hel Wasp locks onto Gambler and fires its tooth missiles");
    check(world->profile(gambler)->health < hp_before,
          "Hel Wasp tooth missiles collide with and damage Gambler");
  }

  // 3. Provoked Legendary+ Hel Spider weaves a native web that slows Gambler.
  {
    auto world = make_world();
    world->bodies().find(player(*world).body)->position = {1000, 1000};
    const auto gambler =
        world->spawn_mob_from_catalog(w::Mob::gambler, w::Rarity::legendary, {6000, 6000});
    const auto spider =
        world->spawn_mob_from_catalog(w::Mob::spider_hel, w::Rarity::legendary, {6000, 6000});
    world->profile(gambler)->health = world->profile(gambler)->max_health = 1e6;
    world->profile(gambler)->status.shock_until = 1e9;
    world->profile(spider)->health = world->profile(spider)->max_health = 1e6;
    world->profile(spider)->damage = 0;
    world->profile(spider)->poison_on_hit = 0;
    core::EntityId web_id;
    core::Vec2 web_pos{};
    for (int tick = 0; tick < 40 && !web_id.valid(); ++tick) {
      world->step(.05);
      for (const auto& e : world->visible_entities()) {
        if (e.native_web && e.projectile_source == spider) {
          web_id = e.id;
          web_pos = e.position;
          break;
        }
      }
    }
    check((world->view(spider)->mob_state & 1) != 0 && web_id.valid(),
          "Provoked Hel Spider locks onto Gambler and weaves native webs");
    if (web_id.valid()) {
      world->bodies().find(gambler)->position = web_pos;
      world->profile(gambler)->previous_position = web_pos;
      world->step(.05);
      check(world->profile(gambler)->status.web_slow_factor < 1.0,
            "Hel Spider native web slows Gambler when stepped on");
    }
  }

  // 4. Hel Centipede head retaliates when struck by Gambler, trailing hits keep the head
  // unprovoked, and cutting a middle segment with a breaking Gambler petal promotes the
  // successor to retaliate against Gambler.
  {
    auto world = make_world();
    world->bodies().find(player(*world).body)->position = {1000, 1000};
    const auto head =
        world->spawn_mob_from_catalog(w::Mob::centipede_hel, w::Rarity::epic, {6000, 6000});
    world->step(.05);
    std::vector<core::EntityId> chain{head};
    while (chain.size() < 10) {
      const auto entities = world->visible_entities();
      const auto next = std::ranges::find_if(entities, [&](const auto& entity) {
        return entity.segmented && entity.segment_leader == chain.back();
      });
      if (next == entities.end()) break;
      chain.push_back(next->id);
    }
    check(chain.size() >= 4, "Hel Centipede chain spawns with trailing segments");
    if (chain.size() >= 4) {
      const auto tail = chain.back();
      const auto gambler = world->spawn_mob_from_catalog(
          w::Mob::gambler, w::Rarity::epic, world->bodies().find(tail)->position);
      world->profile(gambler)->health = world->profile(gambler)->max_health = 1e6;
      world->profile(gambler)->status.shock_until = 1e9;
      for (const auto seg : chain) {
        world->profile(seg)->health = world->profile(seg)->max_health = 1e6;
        world->profile(seg)->damage = 0;
        world->profile(seg)->armor = 0;
      }
      world->step(.05);
      check((world->view(head)->mob_state & 1) == 0,
            "Attacking only a trailing Hel Centipede segment leaves an unprovoked head passive");

      // Hitting the head directly provokes the head against Gambler.
      world->bodies().find(gambler)->position = world->bodies().find(head)->position;
      world->profile(gambler)->previous_position = world->bodies().find(head)->position;
      world->step(.05);
      check((world->view(head)->mob_state & 1) != 0,
            "Attacking a Hel Centipede head provokes it against Gambler");

      // Kill a middle segment with a Gambler petal that breaks on the same tick and verify
      // the promoted successor resolves Gambler and retaliates.
      const auto cut = chain[1], successor = chain[2];
      world->bodies().find(gambler)->position = {6800, 6000};
      world->profile(gambler)->previous_position = {6800, 6000};
      world->step(.05);
      core::EntityId dice;
      for (const auto& petal : owned_petals(*world, gambler)) {
        if (petal.petal == w::Petal::dice) dice = petal.id;
      }
      check(dice.valid(), "Epic Gambler Dice petal must exist for Centipede cut fixture");
      if (dice.valid()) {
        world->profile(cut)->health = 1;
        world->profile(cut)->damage = 1e6;
        world->profile(dice)->health = 1;
        world->bodies().find(cut)->position = world->bodies().find(dice)->position;
        world->profile(cut)->previous_position = world->bodies().find(cut)->position;
        world->step(.05);
        check(!world->profile(cut) && !world->profile(dice) && world->profile(successor) &&
                  (world->view(successor)->mob_state & 1) != 0,
              "Hel Centipede segment promoted after a breaking Gambler petal kill retaliates against Gambler");
      }
    }
  }
}
void corruption_disables_bandage() {
  for (const bool corrupted : {false, true}) {
    w::Loadout loadout{};
    loadout[0] = {w::Petal::bandage, w::Rarity::common};
    auto world = make_world(loadout);
    auto* flower = world->profile(player(*world).body);
    flower->status.invulnerable_until = 0;
    flower->status.corrupted_until = corrupted ? 100 : 0;
    const auto attacker = world->spawn_mob(w::Mob::beetle, {6000, 6000}, 40, 1e9);
    auto* hostile = world->profile(attacker);
    hostile->damage = 1e9;
    hostile->status.shock_until = 100;
    world->step(.01);
    check((player(*world).phase == sim::PlayerPhase::dead) == corrupted,
          "Corruption prevents Bandage's fatal-damage Undead while an ordinary flower keeps it");
  }
}
void hel_daily_eternal_sacrifice_spawn_and_announcement() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"hel","source":{"sha256":"test"},
    "grid":{"width":200,"height":200,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
    "playableRegion":{"minX":0,"minY":0,"maxX":12800,"maxY":12800},
    "spawn":[6000,6000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":5900,"y":5900,"width":200,"height":200,"center":[6000,6000],
                    "shape":{"kind":"rectangle","points":[[5900,5900],[6100,5900],[6100,6100],[5900,6100]]}}]
  })");
  // 144000s = 1970-01-03 00:00:00 UTC+8.
  core::ManualWallClock clock(144'000'000);
  const auto set_clock = [&](std::int64_t ms) { clock.advance(ms - clock.unix_milliseconds()); };
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(99), std::move(map), 42,
                                                  catalog());
  world->set_wall_clock(&clock);
  world->set_pickup_handler([](core::AccountId, const w::DroppedItem&) { return true; });
  world->enqueue_loadout(core::AccountId(1), {});
  world->enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world->step(.05);
  const auto first_time = world->hel_daily_sacrifice_spawn_at();
  check(first_time.has_value() && *first_time >= 144'000 && *first_time < 144'000 + 86'400,
        "Hel schedules a daily Eternal Blood Sacrifice at a random time inside the UTC+8 day");
  if (!first_time) return;
  if (*first_time > 144'000) {
    set_clock((*first_time - 1) * 1000);
    world->step(.05);
    check(world->drops().empty(), "No Eternal Blood Sacrifice spawns before its random daily time");
  }
  set_clock(*first_time * 1000);
  world->step(.05);
  check(world->drops().size() == 1 && world->drops().front().kind == w::Petal::sacrifice &&
            world->drops().front().rarity == w::Rarity::eternal &&
            !world->drops().front().owner.valid(),
        "Hel spawns one public Eternal Blood Sacrifice drop once the scheduled time is reached");
  if (world->drops().empty()) return;
  const auto drop = world->drops().front();
  check(world->profile(drop.entity) && near(world->profile(drop.entity)->lifetime, 0),
        "Daily Hel Eternal Blood Sacrifice has infinite lifetime until picked up");
  // Advancing elapsed simulation time must not despawn it, nor spawn a second one on Day 1.
  set_clock((144'000 + 86'399) * 1000);
  for (int i = 0; i < 40; ++i) world->step(.05);
  check(world->drops().size() == 1, "Only one Eternal Blood Sacrifice spawns per UTC+8 day");
  // Moving player onto the drop collects it and queues PetalFoundAnnouncement.
  world->bodies().find(player(*world).body)->position = world->drops().front().position;
  world->step(.05);
  const auto events = world->take_chat_events();
  const bool announced = std::ranges::any_of(events, [](const w::ChatEvent& event) {
    const auto* found = std::get_if<w::PetalFoundAnnouncement>(&event);
    return found && found->petal == w::Petal::sacrifice && found->rarity == w::Rarity::eternal &&
           found->finder == core::AccountId(1);
  });
  check(world->drops().empty() && announced,
        "Picking up the Hel Eternal Blood Sacrifice removes the drop and queues a global PetalFound announcement");
  // Next UTC+8 day schedules a fresh random spawn and produces one more Eternal Blood Sacrifice.
  set_clock((144'000 + 86'400) * 1000);
  world->step(.05);
  const auto second_time = world->hel_daily_sacrifice_spawn_at();
  check(second_time.has_value() && *second_time >= 144'000 + 86'400 &&
            *second_time < 144'000 + 2 * 86'400,
        "Next UTC+8 day schedules a fresh random spawn window for Eternal Blood Sacrifice");
  if (second_time) {
    set_clock(*second_time * 1000);
    world->step(.05);
    check(world->drops().size() == 1 && world->drops().front().kind == w::Petal::sacrifice &&
              world->drops().front().rarity == w::Rarity::eternal,
          "Day 2 spawns a new public Eternal Blood Sacrifice drop");
  }
}
}  // namespace
int main() {
  player_domino_damage_matches_face_for_every_rarity();
  beetle_warning_and_fixed_destination();
  wasp_physical_five_shot_fan();
  spider_immunity_poison_and_spin();
  centipede_independent_links_and_split();
  gambler_equipment_targets_and_corruption();
  gambler_rewards_require_player_damage();
  mobs_retaliate_against_gambler_without_sight_aggro();
  corruption_preserves_egg_stats();
  corruption_disables_bandage();
  hel_daily_eternal_sacrifice_spawn_and_announcement();
  return failures ? 1 : 0;
}
