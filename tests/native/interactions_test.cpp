#include "world/interactions.hpp"
#include "world/world_instance.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace core = florr::core;
namespace w = florr::world;

namespace {
using Rules = w::InteractionRules;
using Source = w::AttackSource;
using Response = Rules::Response;
using Kind = w::EntityKind;
using Id = core::EntityId;
constexpr core::AccountId alice(1), bob(2);

void check(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto data = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return data;
}

struct Fixture {
  explicit Fixture(const std::string& map)
      : world(core::WorldInstanceId(1),
              w::GardenMap::load_from_text(R"({"schema":"world.compiled-map/1","mapId":")" + map +
                                           R"(",
                  "source":{"sha256":"test"},"grid":{"width":16,"height":16,"tileWidth":64},
                  "bounds":{"minX":0,"minY":0,"maxX":1024,"maxY":1024},
                  "playableRegion":{"minX":0,"minY":0,"maxX":1024,"maxY":1024},
                  "spawn":[512,512],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
                  "respawnAreas":[]})"),
              7, catalog()),
        rules(world) {}

  Id add(Kind kind, core::AccountId owner = {}) {
    const auto id = world.spawn_entity(kind, "test", {512, 512}, 10, 100, owner);
    auto& value = profile(id);
    value.orbit = kind == Kind::petal;
    value.lifetime = 10;
    if (kind == Kind::mob) {
      value.mob = w::Mob::beetle;
    }
    return id;
  }

  w::EntityProfile& profile(Id id) { return *world.profile(id); }
  const florr::sim::Body& body(Id id) const { return *world.bodies().find(id); }
  bool hits(Id a, Id b) {
    const auto role = rules.contact_source(body(a), profile(a));
    return rules.damage_contact(role, body(a), profile(a), body(b), profile(b)).has_value();
  }
  void pair(Id a, Id b, Response expected, int exchanges) {
    const auto left = rules.collider(body(a), profile(a));
    const auto right = rules.collider(body(b), profile(b));
    if (left && right) {
      check(rules.collision(*left, *right) == expected &&
                rules.collision(*right, *left) == expected,
            "unexpected or asymmetric physical response");
    } else {
      check(expected == Response::ignore, "missing physical collider");
    }
    check(hits(a, b) + hits(b, a) == exchanges, "wrong number of reciprocal exchanges");
  }

  w::WorldInstance world;
  Rules rules;
};

void owner_relations() {
  for (const auto& map : {std::string("garden"), std::string("rift"), std::string("hel")}) {
    Fixture f(map);
    const bool pvp = map == "hel";
    const auto a = f.add(Kind::player, alice);
    const auto b = f.add(Kind::player, bob);
    const auto summon = f.add(Kind::mob, alice);
    const auto sibling = f.add(Kind::mob, alice);
    const auto other = f.add(Kind::mob, bob);
    f.pair(a, b, Response::impulse, pvp);
    f.pair(a, summon, Response::ignore, 0);
    f.pair(summon, sibling, Response::impulse, 0);
    f.pair(summon, b, Response::ignore, pvp);
    f.pair(summon, other, Response::impulse, 1);
    check(f.rules.shares_damage(f.profile(a), f.profile(b)) == (map == "garden"),
          "ordinary players share damage only on cooperative maps");

    int reads = 0;
    f.world.set_squad_handler([&](core::AccountId) {
      ++reads;
      return std::vector{alice, bob};
    });
    check(f.rules.summon_target(f.profile(summon), f.profile(other)) == pvp,
          "summon AI must respect the map's squad policy");
    f.pair(summon, other, Response::ignore, pvp);
    check(f.rules.shares_damage(f.profile(a), f.profile(b)) == !pvp,
          "squad membership never enables damage sharing in Hel");
    check(reads == 2, "squad membership must be read at most once per owner per pass");
    Rules next(f.world);
    const auto left = next.collider(f.body(summon), f.profile(summon));
    const auto right = next.collider(f.body(other), f.profile(other));
    check(left && right && next.collision(*left, *right) == Response::ignore && reads == 3,
          "a new pass must not reuse stale squad data");
  }
}

void contact_channels() {
  Fixture f("garden");
  const auto petal = f.add(Kind::petal, alice);
  const auto wild = f.add(Kind::mob);
  const auto dummy = f.add(Kind::mob);
  f.profile(dummy).map_object = w::MapObjectKind::target_dummy;
  f.pair(petal, wild, Response::impulse, 1);
  f.pair(petal, dummy, Response::separate, 1);
  f.profile(petal).petal = w::Petal::glass;
  f.pair(petal, wild, Response::ignore, 1);
  f.profile(petal).contact_cooldowns[wild] = 1;
  f.pair(petal, wild, Response::ignore, 0);

  const auto shot = f.add(Kind::projectile);
  f.profile(shot).native_projectile_type = 1;
  f.profile(shot).hostile = true;
  f.profile(shot).projectile_attached = true;
  f.pair(petal, shot, Response::ignore, 1);
  f.profile(shot).native_projectile_type = 10;
  f.pair(petal, shot, Response::ignore, 0);

  const auto summon = f.add(Kind::mob, alice);
  f.profile(wild).mob = w::Mob::sandstorm;
  f.pair(summon, wild, Response::ignore, 1);
  f.profile(wild).mob = w::Mob::assembler;
  check(!f.rules.summon_target(f.profile(summon), f.profile(wild)) && !f.hits(summon, wild),
        "AI and contact must both exclude the Assembler");
}

void moon_allied_collisions() {
  for (const auto& map : {"garden", "hel"}) {
    Fixture f(map);
    const bool pvp = std::string(map) == "hel";
    const auto moon = f.add(Kind::petal, alice);
    f.profile(moon).petal = w::Petal::moon;
    for (const auto kind : {Kind::player, Kind::petal, Kind::mob, Kind::projectile}) {
      const auto own = f.add(kind, alice);
      f.pair(moon, own, Response::ignore, 0);
      const auto other = f.add(kind, bob);
      if (kind == Kind::petal) {
        f.profile(other).petal = w::Petal::moon;
      }
      f.pair(moon, other, pvp && kind != Kind::projectile ? Response::impulse : Response::ignore,
             pvp);
    }
    const auto digger = f.add(Kind::mob);
    f.profile(digger).mob = w::Mob::digger;
    f.pair(moon, digger, Response::ignore, 0);
    const auto wild = f.add(Kind::mob);
    f.pair(moon, wild, Response::impulse, 1);
  }
}

void targeting() {
  Fixture f("hel");
  const auto flower = f.add(Kind::player, bob);
  const auto petal = f.add(Kind::petal, alice);
  const auto shot = f.add(Kind::projectile, bob);
  f.pair(flower, petal, Response::impulse, 1);
  check(f.hits(petal, flower) && f.hits(shot, petal) && !f.hits(petal, shot),
        "contact priority must override entity slot order");
  for (auto attack : {Rules::Attack::attraction, Rules::Attack::area, Rules::Attack::ground}) {
    const auto& target = f.profile(flower);
    check(f.rules.can_target(Source::any_player(), target, attack) &&
              f.rules.can_target(Source::player(alice), target, attack) &&
              !f.rules.can_target(Source::player(bob), target, attack) &&
              !f.rules.can_target(Source::player({}), target, attack),
          "owner-agnostic prefilter must not enable friendly fire");
  }
  const auto& target = f.profile(shot);
  check(f.rules.can_target(Source::player(alice), target, Rules::Attack::area) &&
            !f.rules.can_target(Source::player(alice), target, Rules::Attack::ground),
        "a beam can hit a projectile, a ground patch cannot");
  f.profile(shot).native_web = true;
  check(!f.rules.pvp_target(alice, target), "native webs cannot be PvP targets");

  const auto wild = Source::owned_or_wild({});
  auto& value = f.profile(petal);
  check(f.rules.can_target(wild, value, Rules::Attack::direct) &&
            !f.rules.can_target(wild, value, Rules::Attack::mob_laser),
        "wild shots and mob lasers have distinct hitboxes");
  value.orbit = false;
  value.petal = w::Petal::honey;
  check(!Rules::in_contact_index(value, false) &&
            !f.rules.can_target(wild, value, Rules::Attack::direct) &&
            f.rules.can_target(wild, value, Rules::Attack::mob_aura),
        "ground Honey only initiates contacts, but remains vulnerable to auras");
  value.petal = w::Petal::wax;
  check(Rules::in_contact_index(value, true) &&
            f.rules.can_target(wild, value, Rules::Attack::direct),
        "ground Wax has a damageable body");
  const auto digger = f.add(Kind::mob);
  f.profile(digger).mob = w::Mob::digger;
  check(!f.rules.can_target(Source::player(alice), f.profile(digger), Rules::Attack::direct) &&
            f.rules.can_target(wild, f.profile(digger), Rules::Attack::ground),
        "the unowned Digger is on the player side");
}
}  // namespace

int main() {
  try {
    owner_relations();
    contact_channels();
    moon_allied_collisions();
    targeting();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
