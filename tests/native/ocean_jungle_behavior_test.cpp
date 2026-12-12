#include "world/world_catalog.hpp"
#include "world/world_instance.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <set>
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
std::unique_ptr<w::WorldInstance> make_world(w::Loadout loadout = {}) {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[3000,3000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":2900,"y":2900,"width":200,"height":200,"center":[3000,3000]}]
  })");
  auto world = std::make_unique<w::WorldInstance>(core::WorldInstanceId(94), std::move(map),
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
void steps(w::WorldInstance& world, unsigned count, double dt = .05) {
  while (count--) world.step(dt);
}
void until(w::WorldInstance& world, double time) {
  while (world.elapsed() + 1e-9 < time) world.step(std::min(.5, time - world.elapsed()));
}
core::EntityId contact(w::WorldInstance& world, core::Vec2 position, double damage_per_hit) {
  const auto id = world.spawn_entity(w::EntityKind::petal, "contact fixture", position, 1, 1000,
                                     player(world).account, player(world).life);
  auto* value = world.profile(id);
  value->petal = w::Petal::basic;
  value->orbit = true;
  value->damage = damage_per_hit;
  return id;
}
bool has_event(const w::WorldInstance& world, std::string_view type, core::EntityId entity) {
  return std::ranges::any_of(world.events(), [&](const auto& event) {
    return event.type == type && event.entity == entity;
  });
}
std::size_t pearls(const w::WorldInstance& world, core::EntityId shell) {
  return static_cast<std::size_t>(std::ranges::count_if(world.visible_entities(),
      [&](const auto& value) {
        return value.native_projectile_type == 8 && value.projectile_source == shell;
      }));
}

// Ocean: one native head and ten body records, with one health/status/reward owner.
void leech_shared_health_and_status() {
  auto world = make_world();
  const auto head = world->spawn_mob_from_catalog(w::Mob::leech, w::Rarity::common,
                                                  center(*world) + core::Vec2{1400, 0});
  std::vector<core::EntityId> segments;
  for (const auto& view : world->visible_entities()) {
    if (view.mob == w::Mob::leech_body) segments.push_back(view.id);
    if (view.mob == w::Mob::leech || view.mob == w::Mob::leech_body) {
      auto* value = world->profile(view.id);
      value->damage = value->armor = 0;
      value->status.shock_until = 100;
    }
  }
  check(segments.size() == 10, "a catalog Leech has ten bodies in addition to its head");
  if (segments.empty()) return;
  for (const auto id : segments) {
    check(world->profile(id)->health_owner == head &&
              near(world->profile(id)->max_health, world->profile(head)->max_health),
          "each Leech body shares the head's complete health pool");
  }

  const auto body = segments.back();
  // Ten one-damage contacts preserve a small ten-damage status-test volley.
  const auto hit = contact(*world, world->bodies().find(body)->position, 1);
  auto* source = world->profile(hit);
  source->slow_on_hit = .4;
  source->slow_seconds = 2;
  source->poison_on_hit = 5;
  source->poison_seconds = 1;
  const double initial = world->profile(head)->health;
  world->step(.05);
  world->erase_entity(hit);
  check(world->profile(head) != nullptr,
        "the small Leech contact volley leaves its shared health pool alive");
  if (!world->profile(head)) return;
  check(near(world->profile(head)->health, initial - 10) &&
            near(world->profile(head)->status.slow_factor, .4),
        "damage and slow applied to a Leech body reach its head");
  for (const auto id : segments) {
    const auto* value = world->profile(id);
    check(near(value->health, initial - 10) && near(value->status.slow_factor, .4) &&
              near(value->status.poison_dps, world->profile(head)->status.poison_dps),
          "Leech head health, slow and poison are mirrored to all bodies");
  }
  world->step(.1);
  check(near(world->profile(head)->health, initial - 10.5),
        "poison on a segmented Leech integrates once for the whole shared pool");

  std::vector<w::MobDefeat> rewards;
  world->set_mob_defeat_handler([&](const w::MobDefeat& defeat) {
    rewards.push_back(defeat);
    return true;
  });
  const auto fatal = contact(*world, world->bodies().find(body)->position, 10000);
  world->step(.05);
  world->erase_entity(fatal);
  check(!world->profile(head) && std::ranges::all_of(segments, [&](const auto id) {
          return world->profile(id) == nullptr;
        }), "killing any Leech body removes the complete chain");
  check(rewards.size() == 1 && rewards.front().kind == w::Mob::leech &&
            rewards.front().account == player(*world).account,
        "a Leech death awards XP exactly once to the flower that hit its body");
  check(std::ranges::count_if(world->events(), [&](const auto& event) {
          return event.type == "death" && (event.entity == head ||
              std::ranges::find(segments, event.entity) != segments.end());
        }) == 1, "Leech bodies never settle independent mob deaths or loot rolls");
}

void leech_tail_web_and_lightning_chain() {
  auto world = make_world();
  const auto head = world->spawn_mob_from_catalog(w::Mob::leech, w::Rarity::common,
                                                  center(*world) + core::Vec2{1400, 0});
  std::vector<core::EntityId> segments;
  for (const auto& view : world->visible_entities()) {
    if (view.mob != w::Mob::leech && view.mob != w::Mob::leech_body) continue;
    auto* value = world->profile(view.id);
    value->damage = value->armor = 0;
    value->status.shock_until = 100;
    if (view.mob == w::Mob::leech_body) segments.push_back(view.id);
  }
  check(segments.size() == 10, "the Leech status fixture has its complete chain");
  if (segments.size() != 10) return;
  const auto tail = segments.back();
  const auto tail_position = world->bodies().find(tail)->position;
  const auto web = world->spawn_entity(w::EntityKind::petal, "tail web fixture",
      tail_position, 1, 1, player(*world).account, player(*world).life);
  auto* ground = world->profile(web);
  ground->petal = w::Petal::web;
  ground->native_web = true;
  ground->effect_radius = 1;
  ground->lifetime = world->elapsed() + 1;
  check((world->bodies().find(head)->position - tail_position).length() >
            1 + world->profile(head)->radius,
        "the tail Web does not geometrically cover the Leech head");
  world->step(.001);
  world->erase_entity(web);
  check(near(world->profile(head)->status.web_slow_factor, .7),
        "a ground Web covering only the Leech tail slows its head at the equal-rarity factor");
  for (const auto id : segments) {
    check(near(world->profile(id)->status.web_slow_factor, .7),
          "tail Web slow is mirrored from the shared owner to every Leech segment");
  }

  // Actual Lightning contact uses individual segment collision targets, while
  // every arc must contribute to the same health pool and shock owner.
  world->profile(head)->status.shock_until = 0;
  for (const auto id : segments) world->profile(id)->status.shock_until = 0;
  world->profile(head)->knockback = {100, 40};
  const auto hit = contact(*world, world->bodies().find(tail)->position, 0);
  auto* lightning = world->profile(hit);
  lightning->petal = w::Petal::lightning;
  const auto& attrs = catalog()->petal(w::Petal::lightning).rarities[w::Rarity::common]
                          ->attributes;
  lightning->chain_damage = attrs.at("lightning");
  lightning->chain_bounces = static_cast<int>(attrs.at("bounces"));
  const double initial = world->profile(head)->health;
  const auto cursor = world->event_cursor();
  world->step(.001);
  world->erase_entity(hit);
  std::set<core::EntityId> struck;
  for (const auto& event : world->events()) {
    if (event.sequence > cursor && event.type == "lightning-arc") struck.insert(event.entity);
  }
  check(struck.size() == 2 && struck.contains(tail) && !struck.contains(head),
        "Common Lightning chains through two distinct tail segments without directly reaching the head");
  check(near(world->profile(head)->health, initial - attrs.at("lightning") * 2),
        "each segment struck by one Lightning chain contributes damage to the shared head pool");
  check(world->profile(head)->status.shock_until > world->elapsed() &&
            near(world->profile(head)->knockback.length(), 0),
        "Lightning hitting Leech tail segments shocks their head and cancels its knockback");
  for (const auto id : segments) {
    check(near(world->profile(id)->health, world->profile(head)->health) &&
              near(world->profile(id)->status.shock_until,
                   world->profile(head)->status.shock_until),
          "multi-segment Lightning damage and shock stay synchronized across the full Leech");
  }
}

void shell_shield_provocation_and_pearls() {
  auto world = make_world();
  const auto shell = world->spawn_mob_from_catalog(w::Mob::shell, w::Rarity::common,
                                                   center(*world) + core::Vec2{1400, 0});
  auto* value = world->profile(shell);
  check(near(value->status.shield, value->health) &&
            near(value->status.shield_max, value->max_health),
        "Shell starts with a shield equal to its catalog health");
  steps(*world, 12, .5);
  check(pearls(*world, shell) == 0, "a passive Shell does not lay pearls");

  value->status.shock_until = world->elapsed() + 1;
  const double health = value->health;
  const double shield = value->status.shield;
  const auto hit = contact(*world, world->bodies().find(shell)->position, 5);
  world->step(.05);
  world->erase_entity(hit);
  check(near(value->health, health) && value->status.shield < shield &&
            world->view(shell)->mob_state == 1,
        "a hit absorbed entirely by Shell's shield still provokes its owner");
  value->status.shock_until = 0;
  world->bodies().find(player(*world).body)->position = {700, 700};
  steps(*world, 16, .5);
  check(world->view(shell)->mob_state == 1 && !has_event(*world, "mob-disengage", shell),
        "a provoked Shell retains a living target beyond its ordinary aggro radius and memory");
  check(pearls(*world, shell) > 0,
        "an aggressive Shell lays pearls using the client's native projectile type 8");
  world->enqueue_kill(player(*world).life);
  world->step(.05);
  check(world->view(shell)->mob_state == 0,
        "Shell returns to its passive state when the flower that provoked it dies");
}

void shell_regeneration_and_dash_decay() {
  auto regeneration = make_world();
  const auto resting = regeneration->spawn_mob_from_catalog(w::Mob::shell, w::Rarity::common,
                                                            {4500, 3000});
  auto* value = regeneration->profile(resting);
  value->health = value->max_health * .5;
  value->status.shield = 0;
  steps(*regeneration, 16, .5);
  check(value->status.shield > 0 && near(value->health, value->max_health * .5),
        "Shell can regenerate its shield while its health remains below maximum");

  auto world = make_world();
  const auto shell = world->spawn_mob_from_catalog(w::Mob::shell, w::Rarity::common,
                                                   center(*world) + core::Vec2{1400, 0});
  const auto hit = contact(*world, world->bodies().find(shell)->position, 5);
  world->step(.04);
  world->erase_entity(hit);
  bool dashed = false;
  double first{};
  for (int tick = 0; tick < 100; ++tick) {
    const auto before = world->bodies().find(shell)->position;
    world->step(.04);
    if (has_event(*world, "mob-dash", shell)) {
      first = (world->bodies().find(shell)->position - before).length();
      dashed = true;
      break;
    }
  }
  check(dashed, "a provoked Shell starts a dash");
  if (!dashed) return;
  const auto before_second = world->bodies().find(shell)->position;
  world->step(.04);
  const double second = (world->bodies().find(shell)->position - before_second).length();
  const auto before_third = world->bodies().find(shell)->position;
  world->step(.04);
  const double third = (world->bodies().find(shell)->position - before_third).length();
  check(first > 50 && second > 0 && second / first > .6 && second / first < .85 &&
            near(second / first, third / second, .005),
        "Shell's split-second dash slows geometrically, matching the recorded impulse decay");
}

void starfish_defensive_latch() {
  auto world = make_world();
  const auto id = world->spawn_mob_from_catalog(w::Mob::starfish, w::Rarity::common,
                                                center(*world) + core::Vec2{400, 0});
  auto* value = world->profile(id);
  value->health = value->max_health * .49;
  const auto position = world->bodies().find(id)->position;
  world->step(.05);
  check(world->view(id)->mob_state == 3 && value->health > value->max_health * .5,
        "Starfish enters native state 3 below half health and retains it after healing above half");
  check(near((world->bodies().find(id)->position - position).length() / .05, 125),
        "a defensive Starfish flees at 125 world units per second");
  world->step(.1);
  check(world->view(id)->mob_state == 3,
        "Starfish's defensive state stays latched while its health is between half and full");
  until(*world, world->elapsed() + 1.5);
  world->step(.05);
  check(near(value->health, value->max_health) && world->view(id)->mob_state == 1,
        "Starfish leaves its defensive state once fully healed");
  value->health = value->max_health * .3;
  value->status.heal_reduction = 1;
  value->status.heal_reduction_until = world->elapsed() + 10;
  world->step(.05);
  check(world->view(id)->mob_state == 1 && near(value->health, value->max_health * .3),
        "complete healing reduction keeps a damaged Starfish aggressive and prevents regeneration");
}

void jellyfish_lightning_and_rubber() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{1000, 0};
  const auto jelly = world->spawn_mob_from_catalog(w::Mob::jellyfish, w::Rarity::common, point);
  auto* mob = world->profile(jelly);
  check(near(mob->damage, 25),
        "Jellyfish body damage loads the exported damage_lightning attribute");
  mob->status.shock_until = 100;
  const auto petal = contact(*world, point, 0);
  auto* target = world->profile(petal);
  target->armor = 100000;
  target->evasion = 1;
  world->step(.05);
  check(near(target->health, target->max_health - 10 * 25),
        "each Jellyfish contact retaliation bypasses flat armor and guaranteed physical evasion");

  w::Loadout loadout{};
  loadout[0] = {w::Petal::rubber, w::Rarity::common};
  auto rubber_world = make_world(loadout);
  core::EntityId rubber;
  for (const auto& slot : rubber_world->petal_states()) {
    if (slot.loadout_slot == 0) rubber = slot.entity;
  }
  check(rubber.valid() && near(rubber_world->profile(rubber)->health, 30),
        "Common Rubber has the exported thirty-health absorption pool");
  if (!rubber.valid()) return;
  const auto attacker = rubber_world->spawn_mob_from_catalog(w::Mob::jellyfish,
      w::Rarity::common, center(*rubber_world));
  rubber_world->profile(attacker)->health = rubber_world->profile(attacker)->max_health = 10000;
  rubber_world->profile(attacker)->status.shock_until = 100;
  const double health = rubber_world->profile(player(*rubber_world).body)->health;
  for (int hit = 0; hit < 2; ++hit) {
    // Keep the absorber clear of direct body contact, isolating flower damage.
    rubber_world->bodies().find(rubber)->position = center(*rubber_world) + core::Vec2{1000, 0};
    rubber_world->profile(rubber)->orbit_velocity = {};
    rubber_world->bodies().find(attacker)->position = center(*rubber_world);
    rubber_world->step(.001);
    if (hit == 0) {
      check(near(rubber_world->profile(rubber)->health, 5) &&
                near(rubber_world->profile(player(*rubber_world).body)->health, health),
            "Rubber spends its own health to absorb Jellyfish lightning aimed at the flower");
    }
  }
  check(!rubber_world->profile(rubber) &&
            near(rubber_world->profile(player(*rubber_world).body)->health, health - 20),
        "lightning beyond Rubber's remaining health overflows to the flower and breaks Rubber");
}

void bur_petal_attraction() {
  for (const bool lentil : {false, true}) {
    w::Loadout equipment{};
    equipment[0] = {w::Petal::bur, w::Rarity::common};
    if (lentil) {
      equipment[1] = {w::Petal::lentil, w::Rarity::mythic};
    }
    auto world = make_world(equipment);
    auto control = make_world(equipment);
    const auto petal = world->petal_states().front().entity;
    const auto control_petal = control->petal_states().front().entity;
    const auto phase = world->petal_states().front().phase;
    const auto direction = core::Vec2{std::cos(phase), std::sin(phase)};
    for (const auto& fixture :
         {std::pair{world.get(), petal}, std::pair{control.get(), control_petal}}) {
      fixture.first->bodies().find(fixture.second)->position =
          center(*fixture.first) + direction * 65;
      fixture.first->profile(fixture.second)->orbit_velocity = {};
    }
    const auto target = world->spawn_mob(
        w::Mob::rock, center(*world) + direction * (65 + 30 + (lentil ? 60 : 20)), 30, 1e9);
    world->profile(target)->damage = 0;
    world->step(.05);
    control->step(.05);
    check(world->profile(petal)->attraction_target == target,
          lentil ? "Lentil extends Bur's petal attraction beyond its base reach"
                 : "Bur acquires a mob within ordinary petal attraction reach");
    check((world->bodies().find(petal)->position - control->bodies().find(control_petal)->position)
                  .length() > 1,
          "petal attraction pulls Bur away from its free orbit toward the mob");
  }
}

core::EntityId bur_hit(w::WorldInstance& world, core::Vec2 position, w::Rarity rarity) {
  const auto petal = world.spawn_petal_from_catalog(player(world).life, w::Petal::bur, rarity,
                                                     center(world), 65, 0);
  const auto payload = *world.profile(petal);
  check(near(payload.armor_debuff_on_hit,
             std::abs(catalog()->petal(w::Petal::bur).rarities[rarity]->attributes.at("armor_debuff"))),
        "a catalog-spawned Bur carries the armor reduction of its selected rarity");
  world.erase_entity(petal);
  const auto id = contact(world, position, 0);
  auto* source = world.profile(id);
  source->armor_debuff_on_hit = payload.armor_debuff_on_hit;
  source->armor_debuff_seconds = payload.armor_debuff_seconds;
  source->armor_debuff_stacks = payload.armor_debuff_stacks;
  return id;
}

void bur_uses_strongest_reduction_and_independent_expiry() {
  auto world = make_world();
  const auto point = center(*world) + core::Vec2{1000, 0};
  const auto target = world->spawn_mob(w::Mob::rock, point, 5, 1000);
  auto* value = world->profile(target);
  value->damage = 0;
  value->armor = 1;
  const double common = std::abs(catalog()->petal(w::Petal::bur).rarities[w::Rarity::common]
                                   ->attributes.at("armor_debuff"));
  const double unusual = std::abs(catalog()->petal(w::Petal::bur).rarities[w::Rarity::unusual]
                                    ->attributes.at("armor_debuff"));
  for (int index = 0; index < 2; ++index) {
    const auto hit = bur_hit(*world, point, w::Rarity::common);
    world->step(.05);
    world->erase_entity(hit);
  }
  check(near(value->status.armor_debuff, common),
        "repeated Bur hits of the same rarity do not add their armor reductions");
  const auto strong = bur_hit(*world, point, w::Rarity::unusual);
  world->step(.05);
  world->erase_entity(strong);
  const double stronger_until = value->status.armor_debuff_until;
  check(near(value->status.armor_debuff, unusual), "the strongest active Bur reduction wins");
  world->step(.5);
  const auto weak = bur_hit(*world, point, w::Rarity::common);
  world->step(.05);
  world->erase_entity(weak);
  check(near(value->status.armor_debuff, unusual),
        "a later weaker Bur cannot replace or add to an active stronger reduction");
  const double health = value->health;
  const auto basic = contact(*world, point, 10);
  world->step(.05);
  world->erase_entity(basic);
  check(near(value->health, health - 10 * (10 - (1 - unusual))),
        "Bur's negative effective armor increases every subsequent hit in the contact volley");
  until(*world, stronger_until + .01);
  check(near(value->status.armor_debuff, common),
        "a weaker Bur's independent duration survives expiry of the stronger hit");
  until(*world, value->status.armor_debuff_until + .01);
  check(near(value->status.armor_debuff, 0), "Bur's armor reduction disappears after all hits expire");
}

void mantis_stacking_and_negative_armor() {
  auto world = make_world();
  const auto mantis = world->spawn_mob_from_catalog(w::Mob::mantis, w::Rarity::common,
                                                    center(*world) + core::Vec2{400, 0});
  core::EntityId pea;
  for (int tick = 0; tick < 100 && !pea.valid(); ++tick) {
    world->step(.01);
    for (const auto& view : world->visible_entities()) {
      if (view.native_projectile_type == 6 && view.projectile_source == mantis) pea = view.id;
    }
  }
  check(pea.valid(), "a Common Mantis emits its native pea projectile");
  if (!pea.valid()) return;
  const auto payload = *world->profile(pea);
  world->erase_entity(pea);
  world->erase_entity(mantis);
  check(near(payload.damage, 2) && near(payload.armor_debuff_on_hit, 4) &&
            near(payload.armor_debuff_seconds, 10) && payload.armor_debuff_stacks,
        "Mantis peas carry the exported damage, stacking armor reduction and ten-second duration");
  const auto incoming = [&](double damage, bool debuff) {
    const auto id = world->spawn_entity(w::EntityKind::projectile, "Mantis pea fixture",
                                        center(*world), 1, 100);
    auto* source = world->profile(id);
    source->petal = w::Petal::peas;
    source->hostile = true;
    source->lifetime = 2;
    source->damage = damage;
    source->armor_debuff_on_hit = debuff ? payload.armor_debuff_on_hit : 0;
    source->armor_debuff_seconds = payload.armor_debuff_seconds;
    source->armor_debuff_stacks = payload.armor_debuff_stacks;
    world->step(.01);
  };
  auto* target = world->profile(player(*world).body);
  const double initial = target->health;
  incoming(payload.damage, true);
  check(near(target->health, initial - 2) && near(target->status.armor_debuff, 4),
        "the first Mantis pea applies its armor reduction after dealing damage");
  incoming(payload.damage, true);
  check(near(target->health, initial - 8) && near(target->status.armor_debuff, 8),
        "a second Mantis pea adds its reduction and benefits from the existing negative armor");
  incoming(10, false);
  check(near(target->health, initial - 26),
        "stacked Mantis reductions amplify subsequent physical hits using negative effective armor");
  until(*world, target->status.armor_debuff_until + .01);
  check(near(target->status.armor_debuff, 0), "Mantis armor reductions expire after ten seconds");
}

void firefly_lightning_requires_body_contact() {
  for (const auto kind : {w::Mob::firefly, w::Mob::firefly_magic}) {
    auto world = make_world();
    const auto point = center(*world) + core::Vec2{150, 0};
    const auto firefly = world->spawn_mob_from_catalog(kind, w::Rarity::common, point);
    auto* mob = world->profile(firefly);
    mob->health = mob->max_health = 10000;
    for (int tick = 0; tick < 40; ++tick) {
      world->bodies().find(firefly)->position = point;
      world->step(.05);
    }
    check(!std::ranges::any_of(world->events(), [](const auto& event) {
            return event.type == "lightning-arc";
          }), "a nearby Firefly does not discharge periodic lightning without body contact");

    const auto petal = contact(*world, world->bodies().find(firefly)->position, 0);
    world->step(.001);
    world->erase_entity(petal);
    check(!std::ranges::any_of(world->events(), [](const auto& event) {
            return event.type == "lightning-arc";
          }), "petal contact alone does not trigger a Firefly's body-contact discharge");

    const auto friend_id = world->spawn_mob(w::Mob::rock,
        world->bodies().find(firefly)->position + core::Vec2{200, 0}, 5, 1000);
    auto* friendly = world->profile(friend_id);
    friendly->owner = player(*world).account;
    friendly->owner_life = player(*world).life;
    friendly->armor = friendly->damage = 0;
    world->bodies().find(player(*world).body)->position = world->bodies().find(firefly)->position;
    const double health = world->profile(player(*world).body)->health;
    world->step(.001);
    check(near(world->profile(player(*world).body)->health, health - 18) &&
              near(friendly->health, 987),
          "even a passive Common Firefly discharges its separate 13-damage lightning on body contact");
    check(std::ranges::count_if(world->events(), [](const auto& event) {
            return event.type == "lightning-arc";
          }) == 2, "Firefly contact lightning hits the flower and chains to a nearby friendly unit");
  }
}

void move_up(w::WorldInstance& world, std::uint32_t sequence) {
  // Pointer distance 32 gives a 100 units/s flower, comfortably below projectile speed.
  world.enqueue_input(core::ConnectionId(1), player(world).life,
      {sequence, sim::input_baseline_bit, std::acos(-1.0) / 2, 32, 255, 1});
}

struct PeaSample {
  double time{};
  core::Vec2 source;
  core::Vec2 target;
  core::Vec2 velocity;
};

void mantis_sequential_burst_and_aim() {
  constexpr double dt = 1.0 / 120;
  for (const auto [rarity, radius_scale] : {
           std::pair{w::Rarity::common, 1.0}, std::pair{w::Rarity::unusual, 1.2},
           std::pair{w::Rarity::epic, 1.9}, std::pair{w::Rarity::mythic, 5.0}}) {
    auto world = make_world();
    world->profile(player(*world).body)->status.invulnerable_until = 100;
    const auto mantis = world->spawn_mob_from_catalog(w::Mob::mantis, rarity,
                                                       center(*world) - core::Vec2{350, 0});
    // Immobilize the shooter while preserving its actual targeting/attack pipeline.
    world->profile(mantis)->status.slow_factor = 0;
    world->profile(mantis)->status.slow_until = 100;
    const auto& attributes = catalog()->mob(w::Mob::mantis).rarities[rarity]->attributes;
    std::vector<PeaSample> shots;
    std::set<core::EntityId> observed;
    const int ticks = rarity == w::Rarity::common ? 570 : 180;
    for (int tick = 1; tick <= ticks; ++tick) {
      move_up(*world, static_cast<std::uint32_t>(tick));
      world->step(dt);
      unsigned new_shots = 0;
      std::vector<core::EntityId> consumed;
      for (const auto& view : world->visible_entities()) {
        if (view.native_projectile_type != 6 || view.projectile_source != mantis ||
            !observed.insert(view.id).second) continue;
        ++new_shots;
        const auto* payload = world->profile(view.id);
        check(near(view.radius, 7 * radius_scale) && near(payload->velocity.length(), 600) &&
                  near(payload->damage, attributes.at("mantis_pea_damage")) &&
                  near(payload->max_health, attributes.at("mantis_pea_health")),
              "Mantis peas use recorded radius/speed and their own rarity's exported damage/health");
        shots.push_back({world->elapsed(), world->bodies().find(mantis)->position,
                         center(*world), payload->velocity});
        consumed.push_back(view.id);
      }
      check(new_shots <= 1, "Mantis fires its burst sequentially instead of a simultaneous radial volley");
      for (const auto id : consumed) world->erase_entity(id);
    }
    const std::size_t expected = rarity == w::Rarity::common ? 6 : 3;
    check(shots.size() == expected, "Mantis emits three peas per burst and waits before its next burst");
    if (shots.size() != expected) continue;
    for (std::size_t index = 0; index < shots.size(); ++index) {
      const auto& shot = shots[index];
      const auto direction = shot.velocity / shot.velocity.length();
      const double x_distance = shot.target.x - shot.source.x;
      const double y_at_target_x = shot.source.y + direction.y * x_distance / direction.x;
      const double lead = y_at_target_x - shot.target.y;
      check(index % 3 == 0 ? std::abs(lead) < 1e-5
                          : index % 3 == 1 ? lead > 40 : lead < -40,
            "Mantis aims first at the current flower, then ahead of its motion, then against that motion");
      if (index % 3 != 0) {
        check(near(shot.time - shots[index - 1].time, 1.0 / 3, dt + 1e-6),
              "successive peas within a Mantis burst are about one third of a second apart");
      } else if (index >= 3) {
        check(near(shot.time - shots[index - 3].time, 10.0 / 3, 2 * dt + 1e-6),
              "Mantis burst starts repeat about every ten thirds of a second");
      }
    }
  }
}

std::vector<core::EntityId> mounted_missiles(const w::WorldInstance& world,
                                            core::EntityId source) {
  std::vector<core::EntityId> result;
  for (const auto& view : world.visible_entities()) {
    if (view.projectile_source == source && view.native_projectile_type == 7 &&
        view.projectile_attached) result.push_back(view.id);
  }
  return result;
}

void wasp_mounted_release_prediction_and_flight() {
  constexpr double dt = .01;
  for (const auto rarity : {w::Rarity::common, w::Rarity::epic}) {
    auto world = make_world();
    world->profile(player(*world).body)->status.invulnerable_until = 100;
    const auto wasp = world->spawn_mob_from_catalog(w::Mob::wasp, rarity,
                                                    center(*world) - core::Vec2{400, 0});
    auto* mob = world->profile(wasp);
    mob->status.slow_factor = 0;
    mob->status.slow_until = 100;
    move_up(*world, 1);
    world->step(dt);
    const auto mounted = mounted_missiles(*world, wasp);
    check(mounted.size() == 1, "Wasp begins with one native type 7 missile attached to its back");
    if (mounted.size() != 1) continue;
    const auto missile = mounted.front();
    const auto initial = world->view(missile);
    const auto offset = initial->position - world->bodies().find(wasp)->position;
    check(near(initial->radius, mob->radius * 11 / 30) &&
              near(offset.length(), mob->radius * 47 / 30) &&
              offset.dot(world->bodies().find(wasp)->facing) < 0,
          "the mounted Wasp missile has the recorded body-relative radius and rear offset");

    bool released = false;
    for (std::uint32_t tick = 2; tick <= 150; ++tick) {
      move_up(*world, tick);
      world->step(dt);
      const auto* payload = world->profile(missile);
      if (payload && !payload->projectile_attached) {
        released = true;
        break;
      }
    }
    check(released, "Wasp releases the same native missile entity that was mounted on its back");
    if (!released) continue;
    const double release_time = world->elapsed();
    const auto* payload = world->profile(missile);
    const auto direction = payload->projectile_heading;
    const auto source = world->bodies().find(wasp)->position;
    const auto target = center(*world);
    const double y_at_target_x = source.y + direction.y * (target.x - source.x) / direction.x;
    const double lead = y_at_target_x - target.y;
    check(rarity == w::Rarity::epic ? lead > 40 : std::abs(lead) < 1e-5,
          "Epic Wasp leads a moving flower while a Common Wasp aims at its current position");
    const auto& attrs = catalog()->mob(w::Mob::wasp).rarities[rarity]->attributes;
    check(!world->view(missile)->projectile_attached &&
              near(world->view(missile)->radius, initial->radius) &&
              near(payload->velocity.length(), 600) &&
              near(payload->health, attrs.at("missile_health")) &&
              near(payload->damage, attrs.at("missile_damage")),
          "release clears attachment, retains the native missile identity/radius, and loads catalog combat stats");
    check(mob->knockback.dot(direction) < -100 &&
              world->bodies().find(wasp)->facing.dot(direction) < -.99,
          "Wasp turns away and receives recoil opposite its shot");

    // Remove the flower from the flight path so trajectory and reload can be observed.
    world->bodies().find(player(*world).body)->position = {5000, 5000};
    const auto first_velocity = payload->velocity;
    const auto first_position = world->bodies().find(missile)->position;
    double path_length = 0;
    for (int tick = 0; tick < 20; ++tick) {
      const auto previous = world->bodies().find(missile)->position;
      const auto wasp_position = world->bodies().find(wasp)->position;
      world->step(dt);
      path_length += (world->bodies().find(missile)->position - previous).length();
      check(near(world->profile(missile)->velocity.length(), 600),
            "the released Wasp missile maintains its recorded 600-unit travel speed");
      if (tick == 0) {
        check((world->bodies().find(wasp)->position - wasp_position).dot(direction) < 0,
              "Wasp's recoil produces actual displacement away from the shot");
      }
    }
    const auto endpoint = world->bodies().find(missile)->position;
    check(near(path_length, 120) && (endpoint - first_position).length() < path_length - .05 &&
              first_velocity.dot(world->profile(missile)->velocity) < 600 * 600 * .999,
          "Wasp's native missile follows a curved path rather than a straight ray");
    double remounted_at = 0;
    core::EntityId replacement;
    while (world->elapsed() < release_time + .65) {
      world->step(dt);
      const auto next = mounted_missiles(*world, wasp);
      if (!next.empty()) {
        replacement = next.front();
        remounted_at = world->elapsed();
        break;
      }
    }
    check(replacement.valid() && replacement != missile &&
              remounted_at - release_time >= .55 - 1e-6 &&
              remounted_at - release_time <= .55 + dt + 1e-6,
          "Wasp remounts a fresh missile only after the observed roughly .55-second reload delay");
  }
}

void bubble_death_force_has_no_invented_damage() {
  auto world = make_world();
  const auto origin = center(*world) + core::Vec2{120, 0};
  const auto bubble = world->spawn_mob_from_catalog(w::Mob::bubble, w::Rarity::common, origin);
  world->profile(bubble)->status.shock_until = 100;
  const auto nearby = world->spawn_mob(w::Mob::ladybug, origin + core::Vec2{0, 150}, 5, 1000);
  const auto far = world->spawn_mob(w::Mob::ladybug, origin + core::Vec2{500, 0}, 5, 1000);
  const auto sponge = world->spawn_mob(w::Mob::sponge, origin + core::Vec2{200, 0}, 25, 1000);
  for (const auto id : {nearby, far, sponge}) {
    world->profile(id)->damage = 0;
    world->profile(id)->status.shock_until = 100;
  }
  const double health = world->profile(player(*world).body)->health;
  const auto fatal = contact(*world, origin, 100);
  world->step(.001);
  world->erase_entity(fatal);
  check(!world->profile(bubble) && has_event(*world, "mob-knockback-burst", bubble),
        "a destroyed Bubble emits its radial knockback burst");
  check(world->profile(player(*world).body)->knockback.x < 0,
        "Bubble's death force pushes the nearby flower away from its center");
  const auto burst = std::ranges::find_if(world->events(), [&](const auto& event) {
    return event.type == "mob-knockback-burst" && event.entity == bubble;
  });
  if (burst != world->events().end()) {
    // Fatal contact can displace Bubble before death; use the actual burst center.
    const auto outward = world->bodies().find(nearby)->position - burst->position;
    const auto impulse = world->profile(nearby)->knockback;
    check(impulse.dot(outward) > 0 &&
              near(impulse.x * outward.y - impulse.y * outward.x, 0, 1e-4),
          "Bubble's death force pushes a nearby mob radially away from its center");
  }
  check(near(world->profile(far)->knockback.length(), 0),
        "Bubble's death force leaves a distant mob alone");
  check(near(world->profile(sponge)->knockback.length(), 0),
        "Bubble's death force leaves fixed Sponge alone");
  check(near(world->profile(player(*world).body)->health, health) &&
            near(world->profile(nearby)->health, 1000),
        "Bubble death applies force without adding unverified explosion damage");
}

double collision_impulse(bool rubber, bool other_flower) {
  w::Loadout loadout{};
  if (rubber) loadout[0] = {w::Petal::rubber, w::Rarity::common};
  auto world = make_world(loadout);
  if (rubber) {
    for (const auto& slot : world->petal_states()) {
      if (slot.loadout_slot == 0) world->profile(slot.entity)->health = 0;
    }
    world->step(.001);
    check(std::ranges::none_of(world->petal_states(), [](const auto& slot) {
            return slot.loadout_slot == 0 && slot.entity.valid();
          }), "the Rubber collision fixture is in reload after its petal body breaks");
  }
  const auto flower = player(*world).body;
  core::EntityId other;
  if (other_flower) {
    world->enqueue_join(core::AccountId(2), core::ConnectionId(2));
    world->step(.001);
    other = world->players().find_account(core::AccountId(2))->body;
  } else {
    other = world->spawn_mob(w::Mob::rock, center(*world) + core::Vec2{100, 0}, 10, 10000);
    world->profile(other)->damage = 0;
  }
  world->profile(flower)->knockback = {};
  world->profile(other)->knockback = {};
  world->bodies().find(flower)->position = {3000, 3000};
  const double gap = world->profile(flower)->radius + world->profile(other)->radius - 1;
  world->bodies().find(other)->position = {3000 + gap, 3000};
  world->step(.001);
  return world->profile(flower)->knockback.length();
}

void rubber_collision_bonus_survives_breakage() {
  const double plain = collision_impulse(false, false);
  const double broken = collision_impulse(true, false);
  const double bonus = catalog()->petal(w::Petal::rubber).rarities[w::Rarity::common]
                           ->attributes.at("flower_knockback");
  check(plain > 0 && near(broken - plain, 1000 * bonus),
        "Rubber's exported flower-knockback bonus remains active while its body is broken and reloading");
  check(near(collision_impulse(true, true), collision_impulse(false, true)),
        "Rubber's collision bonus excludes collisions between flowers");
}
}  // namespace

int main() {
  leech_shared_health_and_status();
  leech_tail_web_and_lightning_chain();
  shell_shield_provocation_and_pearls();
  shell_regeneration_and_dash_decay();
  starfish_defensive_latch();
  jellyfish_lightning_and_rubber();
  bur_petal_attraction();
  bur_uses_strongest_reduction_and_independent_expiry();
  mantis_stacking_and_negative_armor();
  firefly_lightning_requires_body_contact();
  mantis_sequential_burst_and_aim();
  wasp_mounted_release_prediction_and_flight();
  bubble_death_force_has_no_invented_damage();
  rubber_collision_bonus_survives_breakage();
  if (failures) return 1;
  std::cout << "ocean and jungle behavior tests passed\n";
  return 0;
}
