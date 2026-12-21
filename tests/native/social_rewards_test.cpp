#include "world/world_instance.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
void require(bool condition, const std::string& message) {
  if (!condition) throw std::runtime_error(message);
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}
w::GardenMap map() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"garden",
    "source":{"sha256":"social-rewards-test"},
    "grid":{"width":128,"height":128,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
    "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
    "spawn":[512,512],"collision":[],"spawnAreas":[],
    "checkpoints":[],"warps":[],"respawnAreas":[]})");
}
struct Fixture {
  w::WorldInstance world{core::WorldInstanceId(1), map(), 42, catalog()};
  std::vector<w::MobDefeat> defeats;
  std::map<core::AccountId, std::vector<core::AccountId>> squads;

  explicit Fixture(std::initializer_list<std::uint64_t> accounts) {
    for (const auto value : accounts) {
      const core::AccountId account(value);
      world.enqueue_loadout(account, w::Loadout{});
      world.enqueue_join(account, core::ConnectionId(value));
    }
    world.step(.05);
    for (const auto& [account, player] : world.players().records()) {
      world.bodies().find(player.body)->position = {512 + account.value() * 64.0, 512};
    }
    world.set_mob_defeat_handler([this](const auto& defeat) {
      defeats.push_back(defeat);
      return true;
    });
  }
  const sim::PlayerRecord& player(std::uint64_t account) const {
    const auto* result = world.players().find_account(core::AccountId(account));
    require(result != nullptr, "Reward fixture player is missing");
    return *result;
  }
  void social() {
    world.set_squad_handler([this](core::AccountId account) {
      const auto found = squads.find(account);
      return found == squads.end() ? std::vector<core::AccountId>{} : found->second;
    });
  }
  void squad(std::initializer_list<std::uint64_t> members) {
    std::vector<core::AccountId> accounts;
    for (const auto member : members) accounts.emplace_back(member);
    for (const auto account : accounts) squads[account] = accounts;
    social();
  }
  core::EntityId mob() {
    const auto result = world.spawn_mob(w::Mob::rock, {4096, 4096}, 30, 100);
    world.profile(result)->damage = 0;
    world.profile(result)->armor = 0;
    return result;
  }
  void damage(std::uint64_t account, core::EntityId target, double amount) {
    const auto* body = world.bodies().find(target);
    require(body != nullptr, "Reward fixture target is missing");
    const auto shot = world.spawn_entity(w::EntityKind::projectile, "Reward test",
        body->position, 1, 1, core::AccountId(account), player(account).life);
    world.profile(shot)->damage = amount;
    world.profile(shot)->lifetime = 1;
    world.step(.05);
  }
  std::set<std::uint64_t> rewarded() const {
    std::set<std::uint64_t> result;
    for (const auto& defeat : defeats) {
      require(defeat.experience > 0, "Every loot-qualified defeat must grant XP");
      result.insert(defeat.account.value());
    }
    return result;
  }
};
using Loot = std::vector<std::pair<w::Petal, w::Rarity>>;
Loot loot_since(const Fixture& fixture, std::size_t start, core::AccountId account) {
  Loot result;
  for (std::size_t index = start; index < fixture.world.drops().size(); ++index) {
    const auto& drop = fixture.world.drops()[index];
    if (drop.owner == account) result.emplace_back(drop.kind, drop.rarity);
  }
  return result;
}
void qualifying_damage_and_nonattacking_member() {
  Fixture contested{1, 2, 3};
  contested.squad({1, 2});
  const auto target = contested.mob();
  contested.damage(1, target, 30);
  contested.damage(2, target, 30);
  contested.damage(3, target, 40);
  require(!contested.world.bodies().find(target), "Contributed damage did not kill the mob");
  require(contested.rewarded() == std::set<std::uint64_t>({1, 2, 3}),
          "All qualifying contributors and their squad members must receive rewards");

  Fixture shared{1, 2, 3};
  shared.squad({1, 2});
  const auto shared_target = shared.mob();
  shared.damage(1, shared_target, 80);
  shared.damage(3, shared_target, 20);
  require(shared.rewarded() == std::set<std::uint64_t>({1, 2, 3}) && shared.defeats.size() == 3,
          "A nonattacking squad member or another qualifying contributor missed its reward");
  const auto full_xp = w::mob_experience(catalog()->mob(w::Mob::rock), w::Rarity::common);
  require(full_xp > 0 && std::all_of(shared.defeats.begin(), shared.defeats.end(),
              [&](const auto& defeat) { return defeat.experience == full_xp; }),
          "Local squad policy must grant the full mob XP and gallery event to each winner");
  require(shared.defeats[0].key != shared.defeats[1].key,
          "Two squad rewards shared a durable defeat key");

  Fixture normalized{1, 2, 3};
  normalized.squads[core::AccountId(1)] = {core::AccountId(2), core::AccountId(1), core::AccountId(2)};
  normalized.squads[core::AccountId(2)] = {core::AccountId(1), core::AccountId(2), core::AccountId(1)};
  normalized.social();
  const auto normalized_target = normalized.mob();
  normalized.damage(1, normalized_target, 40);
  normalized.damage(2, normalized_target, 40);
  normalized.damage(3, normalized_target, 20);
  require(normalized.rewarded() == std::set<std::uint64_t>({1, 2, 3}) &&
              normalized.defeats.size() == 3,
          "Duplicate or overlapping squad qualification repeated a recipient");
}
void rarity_thresholds_and_rank_limits() {
  for (const auto rarity : {w::Rarity::ultra, w::Rarity::super, w::Rarity::eternal,
                            w::Rarity::unique}) {
    Fixture threshold{1, 2, 3};
    threshold.squad({2, 3});
    const auto target = threshold.mob();
    threshold.world.profile(target)->rarity = rarity;
    const double minimum = rarity < w::Rarity::super ? 5 : 1;
    threshold.damage(1, target, minimum - .001);
    threshold.damage(2, target, minimum);
    threshold.world.profile(target)->health = 0;
    threshold.world.step(.05);
    require(threshold.rewarded() == std::set<std::uint64_t>({2, 3}),
            "The exact rarity damage threshold must qualify and share with the squad");
  }
  Fixture low{1, 2, 3, 4, 5, 6};
  low.squad({1, 6});
  const auto target = low.mob();
  for (std::uint64_t account = 1; account <= 5; ++account)
    low.damage(account, target, 35 - static_cast<double>(account) * 5);
  require(low.rewarded() == std::set<std::uint64_t>({1, 2, 3, 4, 6}),
          "Below Super only the top four individuals qualify before squad expansion");

  Fixture high{};
  for (std::uint64_t account = 1; account <= 17; ++account) {
    high.world.enqueue_loadout(core::AccountId(account), {});
    high.world.enqueue_join(core::AccountId(account), core::ConnectionId(account));
  }
  high.world.step(.05);
  high.squad({15, 17});
  const auto boss = high.mob();
  high.world.profile(boss)->rarity = w::Rarity::super;
  for (std::uint64_t account = 1; account <= 16; ++account) high.damage(account, boss, 1);
  high.world.profile(boss)->health = 0;
  high.world.step(.05);
  std::set<std::uint64_t> expected{17};
  for (std::uint64_t account = 1; account <= 15; ++account) expected.insert(account);
  require(high.rewarded() == expected && high.defeats.size() == expected.size(),
          "Super must take fifteen individual places, break ties consistently and share once");

  Fixture eternal{};
  for (std::uint64_t account = 1; account <= 17; ++account) {
    eternal.world.enqueue_loadout(core::AccountId(account), {});
    eternal.world.enqueue_join(core::AccountId(account), core::ConnectionId(account));
  }
  eternal.world.step(.05);
  const auto eternal_boss = eternal.mob();
  eternal.world.profile(eternal_boss)->rarity = w::Rarity::eternal;
  for (std::uint64_t account = 1; account <= 17; ++account)
    eternal.damage(account, eternal_boss, 1);
  eternal.world.profile(eternal_boss)->health = 0;
  eternal.world.step(.05);
  std::set<std::uint64_t> all_contributors;
  for (std::uint64_t account = 1; account <= 17; ++account) all_contributors.insert(account);
  require(eternal.rewarded() == all_contributors &&
              eternal.defeats.size() == all_contributors.size(),
          "Eternal must reward every contributor meeting the threshold without a top-15 cap");
}
void current_active_world_members() {
  Fixture fixture{1, 2, 3, 4, 5};
  Fixture other_world{99};
  fixture.squad({1, 2, 3, 4, 99});
  fixture.world.enqueue_leave(core::ConnectionId(3), sim::LeaveKind::disconnected);
  fixture.world.enqueue_kill(fixture.player(4).life);
  fixture.world.step(.05);
  require(!fixture.player(3).controller.valid() &&
              fixture.player(4).phase == sim::PlayerPhase::dead &&
              other_world.player(99).phase == sim::PlayerPhase::alive,
          "Reward eligibility fixture did not establish offline, dead and other-world members");
  fixture.world.set_base_drop_multiplier_handler([] { return 64u; });
  const auto target = fixture.mob();
  fixture.damage(1, target, 80);
  fixture.damage(5, target, 20);
  require(fixture.rewarded() == std::set<std::uint64_t>({1, 2, 3, 4, 5}) &&
              fixture.defeats.size() == 5,
          "Gallery eligibility must match loot for dead and offline squad members");
  for (const auto& defeat : fixture.defeats) {
    require(defeat.experience > 0, "XP must match loot for dead and offline squad members");
  }

  for (const auto account : {1, 2, 3, 4, 5}) {
    require(!loot_since(fixture, 0, core::AccountId(account)).empty(),
            "A qualifying player or offline/dead squad member missed private loot");
  }
  require(loot_since(fixture, 0, core::AccountId(99)).empty(), "Loot crossed worlds");

  Fixture leaving{1, 2, 3};
  leaving.squad({1, 2});
  const auto pending = leaving.mob();
  leaving.damage(1, pending, 55);
  leaving.squads.clear();
  leaving.damage(3, pending, 45);
  require(leaving.rewarded() == std::set<std::uint64_t>({1, 3}),
          "Settlement used historical squad membership after a member left");

  Fixture disconnected{1, 2};
  disconnected.squad({1, 2});
  const auto damaged = disconnected.mob();
  disconnected.damage(1, damaged, 60);
  disconnected.world.enqueue_leave(core::ConnectionId(1), sim::LeaveKind::disconnected);
  disconnected.world.step(.05);
  disconnected.damage(2, damaged, 40);
  require(disconnected.rewarded() == std::set<std::uint64_t>({1, 2}) &&
              disconnected.defeats.front().experience > 0,
          "An offline contributor must retain loot, gallery credit and XP");

  Fixture dead_contributor{1};
  dead_contributor.world.set_base_drop_multiplier_handler([] { return 64u; });
  const auto abandoned = dead_contributor.mob();
  dead_contributor.damage(1, abandoned, 60);
  dead_contributor.world.enqueue_kill(dead_contributor.player(1).life);
  dead_contributor.world.step(.05);
  dead_contributor.world.profile(abandoned)->health = 0;
  dead_contributor.world.step(.05);
  require(dead_contributor.defeats.size() == 1 &&
              dead_contributor.defeats.front().experience > 0 &&
              !loot_since(dead_contributor, 0, core::AccountId(1)).empty(),
          "A dead contributor must receive private loot, gallery credit and XP");
}
void independent_private_rolls_and_solo_compatibility() {
  Fixture squad{1, 2};
  squad.squad({1, 2});
  std::size_t first_drops{}, second_drops{};
  bool independent{};
  std::set<std::string> drop_keys;
  for (unsigned kill = 0; kill < 24; ++kill) {
    const auto start = squad.world.drops().size();
    squad.damage(1, squad.mob(), 100);
    const auto first = loot_since(squad, start, squad.player(1).account);
    const auto second = loot_since(squad, start, squad.player(2).account);
    first_drops += first.size();
    second_drops += second.size();
    independent |= first != second;
    for (std::size_t index = start; index < squad.world.drops().size(); ++index) {
      const auto& drop = squad.world.drops()[index];
      require(drop.owner == squad.player(1).account || drop.owner == squad.player(2).account,
              "A winning squad's generated drop had no private recipient");
      require(drop_keys.insert(drop.key).second, "Independent rolls reused a durable pickup key");
    }
  }
  std::set<std::string> defeat_keys;
  const auto full_xp = w::mob_experience(catalog()->mob(w::Mob::rock), w::Rarity::common);
  for (const auto& defeat : squad.defeats) {
    require(defeat_keys.insert(defeat.key).second && defeat.experience == full_xp,
            "Repeated mob deaths reused reward keys or divided per-member XP");
  }
  require(first_drops > 0 && second_drops > 0 && independent && squad.defeats.size() == 48,
          "Fixed-seed squad kills did not produce independent private rolls and full member credit");

  Fixture original{1, 2}, empty_roster{1, 2}, single_roster{1, 2};
  empty_roster.social();
  single_roster.squad({1});
  for (unsigned kill = 0; kill < 24; ++kill) {
    for (auto* fixture : {&original, &empty_roster, &single_roster}) {
      const auto target = fixture->mob();
      fixture->damage(1, target, 60);
      fixture->damage(2, target, 40);
    }
    require(loot_since(original, 0, original.player(1).account) ==
                loot_since(empty_roster, 0, empty_roster.player(1).account) &&
                loot_since(original, 0, original.player(1).account) ==
                loot_since(single_roster, 0, single_roster.player(1).account),
            "Installing a squad provider changed solo RNG or drop behavior");
  }
  require(original.rewarded() == std::set<std::uint64_t>({1, 2}) && original.defeats.size() == 48,
          "Independent solo contributors must each receive their qualifying rewards");

  Fixture uncredited{1, 2};
  for (unsigned kill = 0; kill < 24; ++kill) {
    uncredited.world.profile(uncredited.mob())->health = 0;
    uncredited.world.step(.05);
  }
  require(uncredited.world.drops().empty() && uncredited.defeats.empty(),
          "Deaths without player contributions must not reward bystanders or create public loot");
}
void retry_keys_and_overlapping_pickups() {
  Fixture fixture{1, 2};
  fixture.squad({1, 2});
  std::vector<w::MobDefeat> attempts;
  fixture.world.set_mob_defeat_handler([&](const auto& defeat) {
    attempts.push_back(defeat);
    return attempts.size() != 1;
  });
  fixture.damage(1, fixture.mob(), 100);
  require(attempts.size() == 1, "A failed reward commit did not pause its queue");
  fixture.world.step(.5);
  require(attempts.size() == 3 && attempts[0].key == attempts[1].key &&
              attempts[1].key != attempts[2].key &&
              attempts[1].account == core::AccountId(1) &&
              attempts[2].account == core::AccountId(2),
          "Retry changed the reward key or dropped the next squad member's credit");
  fixture.world.step(.5);
  require(attempts.size() == 3, "A committed squad reward remained queued");

  // Lowest AccountId is examined first. Put account 2's drop first so the
  // ownership check must skip account 1 before invoking the commit handler.
  Fixture pickup{1, 2};
  const core::Vec2 same_point{1024, 1024};
  for (const auto account : {1u, 2u})
    pickup.world.bodies().find(pickup.player(account).body)->position = same_point;
  pickup.world.spawn_drop(w::Petal::basic, w::Rarity::common, same_point, pickup.player(2).account);
  pickup.world.spawn_drop(w::Petal::light, w::Rarity::common, same_point, pickup.player(1).account);
  std::vector<core::AccountId> received;
  pickup.world.set_pickup_handler([&](auto account, const auto& drop) {
    require(drop.owner == account,
            "A private drop reached another member's inventory commit handler");
    received.push_back(account);
    return true;
  });
  pickup.world.step(.5);
  require(received == std::vector<core::AccountId>({core::AccountId(2), core::AccountId(1)}) &&
              pickup.world.drops().empty(),
          "Overlapping members did not each collect their own private drop");
}
void offline_contributor_can_return_for_loot() {
  Fixture fixture{7, 42};
  auto& world = fixture.world;
  const auto account = core::AccountId(42);
  const auto old_life = fixture.player(42).life;
  const auto target = fixture.mob();
  fixture.damage(42, target, 60);
  world.enqueue_leave(core::ConnectionId(42), sim::LeaveKind::expired);
  world.step(.05);
  require(!fixture.player(42).life.valid(), "Expired contributor retained a life");
  world.set_base_drop_multiplier_handler([] { return 64u; });
  world.profile(target)->health = 0;
  world.step(.05);
  require(!world.drops().empty(), "Offline damage failed to qualify for loot");
  for (const auto& drop : world.drops()) {
    const auto view = world.view(drop.entity);
    require(drop.owner == account && view && view->owner == account && !view->owner_life.valid(),
            "Offline loot must be private to the contributing account");
  }
  const auto point = world.drops().front().position;
  std::vector<core::AccountId> received;
  world.set_pickup_handler([&](auto collector, const auto&) {
    received.push_back(collector);
    return true;
  });
  world.bodies().find(fixture.player(7).body)->position = point;
  world.step(.4);
  require(received.empty(), "A bystander took offline loot");
  world.enqueue_join(account, core::ConnectionId(123));
  world.step(.05);
  require(fixture.player(42).life != old_life, "Rejoin reused the old life");
  world.bodies().find(fixture.player(42).body)->position = world.drops().front().position;
  world.step(.05);
  require(!received.empty() && std::ranges::all_of(received, [account](auto collector) {
            return collector == account;
          }), "A new connection and life could not collect the account's loot");
}
void death_pickup() {
  for (const auto& talents : {w::TalentSet{}, w::TalentSet{73}}) {
    Fixture fixture{1, 2};
    auto& world = fixture.world;
    const auto owner = fixture.player(1);
    const core::Vec2 center{3000, 3000};
    world.bodies().find(owner.body)->position = center;
    world.enqueue_talents(owner.account, talents);
    const auto spawn = [&](core::Vec2 offset, core::AccountId account) {
      return world.spawn_drop(w::Petal::basic, w::Rarity::common, center + offset, account);
    };
    const auto boundary = spawn({600, 800}, owner.account);
    const auto outside = spawn({601, 800}, owner.account);
    const auto nearby = spawn({100, 0}, owner.account);
    const auto other = spawn({0, 100}, fixture.player(2).account);
    const auto shared = spawn({0, -100}, {});
    std::vector<core::EntityId> attempts;
    bool retry_nearby = true;
    world.set_pickup_handler([&](auto account, const auto& drop) {
      require(account == owner.account && drop.owner == account, "Death claimed another owner's loot");
      attempts.push_back(drop.entity);
      return drop.entity != nearby || !std::exchange(retry_nearby, false);
    });
    world.enqueue_kill(owner.life);
    world.step(.05);
    require(attempts == std::vector{boundary, nearby} && !world.profile(boundary) &&
                world.profile(nearby) && world.profile(outside) && world.profile(other) &&
                world.profile(shared),
            "Death must claim only private loot within 1000 units, including fresh drops");
    const auto later = spawn({0, 900}, owner.account);
    world.step(.4);
    require(attempts == std::vector{boundary, nearby, later} && !world.profile(later) &&
                world.profile(nearby) && world.profile(outside) && world.profile(other) &&
                world.profile(shared),
            "A dead player must keep collecting nearby private loot until Continue");
    world.enqueue_leave(owner.controller, sim::LeaveKind::voluntary);
    const auto after_leave = spawn({0, 0}, owner.account);
    world.step(.4);
    require(attempts == std::vector{boundary, nearby, later, nearby} && !world.profile(nearby) &&
                world.profile(after_leave) && world.profile(outside),
            "A failed death pickup must retry after Continue without claiming new loot");
  }
}
void simultaneous_death_pickup() {
  Fixture fixture{1};
  auto& world = fixture.world;
  const auto owner = fixture.player(1);
  const auto target = fixture.mob();
  fixture.damage(1, target, 60);
  world.bodies().find(owner.body)->position = {3500, 4096};
  world.set_base_drop_multiplier_handler([] { return 64u; });
  std::vector<core::AccountId> received;
  world.set_pickup_handler([&](auto account, const auto&) {
    received.push_back(account);
    return true;
  });
  world.profile(owner.body)->health = 0;
  world.profile(target)->health = 0;
  world.step(.05);
  require(fixture.player(1).phase == sim::PlayerPhase::dead && !received.empty() &&
              std::ranges::all_of(received, [&](auto account) { return account == owner.account; }) &&
              world.drops().empty(),
          "A mob dying in the same combat tick must contribute to the death pickup");
}
void distant_private_drops_survive_death() {
  Fixture fixture{1, 2};
  auto& world = fixture.world;
  const auto life = fixture.player(2).life;
  const core::Vec2 point{1024, 1024};
  const auto item = world.spawn_drop(w::Petal::basic, w::Rarity::common, point, core::AccountId(2));
  const auto key = world.drops().front().key;
  const auto distant = world.spawn_drop(w::Petal::light, w::Rarity::common, {4096, 4096}, core::AccountId(2));
  const auto expiry = world.elapsed() + 90;
  world.bodies().find(fixture.player(1).body)->position = point;
  world.bodies().find(fixture.player(2).body)->position = {2600, 2600};
  std::vector<core::AccountId> received;
  world.set_pickup_handler([&](auto account, const auto& drop) {
    require(drop.key == key, "Respawn changed the pickup key");
    received.push_back(account);
    return true;
  });
  world.enqueue_kill(life);
  world.step(.5);
  require(world.drops().size() == 2 && received.empty(), "Death exposed or erased private loot");
  world.enqueue_respawn(core::ConnectionId(2), life);
  world.step(.05);
  const auto& owner = fixture.player(2);
  require(owner.life != life && world.view(item) && world.view(item)->owner == owner.account &&
              !world.view(item)->owner_life.valid() &&
              world.profile(distant) && world.profile(distant)->lifetime == expiry,
          "Respawn lost private loot visibility or reset its deadline");
  world.bodies().find(owner.body)->position = point;
  world.step(.05);
  require(received == std::vector{owner.account} && world.drops().size() == 1,
          "Only the respawned owner should collect the original drop");
  world.enqueue_leave(core::ConnectionId(2), sim::LeaveKind::expired);
  for (int second = 0; second < 89; ++second) world.step(1);
  require(world.profile(distant) && world.elapsed() < expiry, "Logout removed loot early");
  world.step(.5);
  require(world.drops().empty() && received.size() == 1, "Uncollected loot failed to expire");
}
void reward_capacities() {
  Fixture drops{1, 2, 3, 4};
  drops.squad({1, 2, 3, 4});
  drops.world.set_base_drop_multiplier_handler([] { return 5u; });
  for (std::size_t index = 0; index + 1 < w::maximum_drops; ++index)
    drops.world.spawn_drop(w::Petal::basic, w::Rarity::common,
        {100 + static_cast<double>(index % 32) * 200,
         100 + static_cast<double>(index / 32) * 200});
  for (unsigned kill = 0; kill < 24; ++kill) drops.damage(1, drops.mob(), 100);
  require(drops.world.drops().size() == w::maximum_drops && drops.defeats.size() == 96,
          "Squad loot exceeded drop capacity or prevented XP when the drop pool was full");
  require(std::any_of(drops.world.events().begin(), drops.world.events().end(),
                      [](const auto& event) { return event.template is<florr::world::event::DropCapacity>(); }),
          "Saturated squad loot did not report capacity");

  Fixture entities{1, 2, 3, 4};
  entities.squad({1, 2, 3, 4});
  entities.world.set_base_drop_multiplier_handler([] { return 5u; });
  const auto target = entities.mob();
  entities.damage(1, target, 5);
  while (entities.world.bodies().size() < w::maximum_entities)
    entities.world.spawn_entity(w::EntityKind::drop, "Entity capacity", {6000, 6000}, 1, 1);
  entities.world.profile(target)->health = 0;
  entities.world.step(.05);
  require(entities.world.bodies().size() == w::maximum_entities &&
              entities.world.drops().size() == 1 && entities.defeats.size() == 4 &&
              std::any_of(entities.world.events().begin(), entities.world.events().end(),
                          [](const auto& event) { return event.template is<florr::world::event::DropCapacity>(); }),
          "Independent squad rolls exceeded entity capacity or lost member defeat credit");
}
}  // namespace

int main() {
  try {
    qualifying_damage_and_nonattacking_member();
    rarity_thresholds_and_rank_limits();
    current_active_world_members();
    independent_private_rolls_and_solo_compatibility();
    retry_keys_and_overlapping_pickups();
    death_pickup();
    simultaneous_death_pickup();
    distant_private_drops_survive_death();
    offline_contributor_can_return_for_loot();
    reward_capacities();
  } catch (const std::exception& error) {
    std::cerr << "FAIL " << error.what() << '\n';
    return 1;
  }
  std::cout << "Squad reward checks passed\n";
}
