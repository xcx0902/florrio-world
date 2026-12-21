#include "app/world_router.hpp"
#include "wire/projection.hpp"
#include "world/world_catalog.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace app = florr::app;
namespace core = florr::core;
namespace sim = florr::sim;
namespace w = florr::world;

namespace {
const std::filesystem::path root = WORLD_SOURCE_ROOT;
void check(bool condition, const std::string& message) {
  if (!condition) throw std::runtime_error(message);
}
std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto result = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(root / "data/catalog/catalog.json"));
  return result;
}
w::GardenMap exterior() {
  return w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"jungle","source":{"sha256":"test"},
    "grid":{"width":100,"height":100,"tileWidth":64},
    "bounds":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "playableRegion":{"minX":0,"minY":0,"maxX":6400,"maxY":6400},
    "spawn":[1000,1000],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
    "respawnAreas":[{"x":900,"y":900,"width":200,"height":200,"center":[1000,1000],
                    "shape":{"kind":"rectangle","points":[[900,900],[1100,900],[1100,1100],[900,1100]]}}]
  })");
}
void freeze(w::WorldInstance& instance) {
  for (const auto& entity : instance.visible_entities()) {
    auto* value = instance.profile(entity.id);
    if (entity.kind == w::EntityKind::mob) {
      value->damage = 0;
      value->status.shock_until = 100000;
    }
    if (entity.kind == w::EntityKind::player) value->status.invulnerable_until = 100000;
  }
}
std::map<w::Mob, unsigned> population(const w::WorldInstance& instance) {
  std::map<w::Mob, unsigned> result;
  for (const auto& entity : instance.visible_entities()) {
    if (entity.kind == w::EntityKind::mob) ++result[entity.mob];
  }
  return result;
}
struct Fixture {
  w::WorldInstance outside{core::WorldInstanceId(1), exterior(), 19, catalog()};
  app::WorldRouter router;
  std::vector<w::MobDefeat> defeats;

  explicit Fixture(std::size_t threads = 1) : router(outside, catalog(), threads) {
    router.load_maps(root / "data/maps/index.json");
    const auto initialize = [this](w::WorldInstance& instance) {
      instance.set_mob_defeat_handler([this](const w::MobDefeat& defeat) {
        defeats.push_back(defeat);
        return true;
      });
    };
    router.set_initializer(initialize);
    initialize(outside);
  }
  const sim::PlayerRecord& player(std::uint64_t account, const w::WorldInstance& instance) const {
    const auto* record = instance.players().find_account(core::AccountId(account));
    check(record != nullptr, "missing fixture player");
    return *record;
  }
  void join(std::uint64_t account) {
    outside.enqueue_loadout(core::AccountId(account), {});
    outside.enqueue_join(core::AccountId(account), core::ConnectionId(account));
    outside.step(.001);
    router.remember(core::AccountId(account), outside);
    freeze(outside);
  }
  core::EntityId mound(w::Rarity rarity = w::Rarity::legendary,
                       core::Vec2 position = {2500, 2500}) {
    return outside.spawn_mob_from_catalog(w::Mob::termite_mound, rarity, position);
  }
  w::WorldInstance& enter(std::uint64_t account, core::EntityId entrance) {
    const auto point = outside.bodies().find(entrance)->position;
    outside.bodies().find(player(account, outside).body)->position = point;
    router.step(.001);
    auto* inside = router.world_for(core::AccountId(account));
    check(inside != &outside, "crossing a mound must enter its native interior");
    check(outside.players().live_count() + inside->players().live_count() >= 1,
          "entry must preserve a live player");
    router.confirm_projection(core::AccountId(account), *inside);
    freeze(*inside);
    return *inside;
  }
  void advance(double seconds) {
    while (seconds > 1e-9) {
      const double dt = std::min(1.0, seconds);
      router.step(dt);
      seconds -= dt;
    }
  }
};

void entrance_and_private_population() {
  Fixture fixture;
  fixture.join(1);
  const auto mound = fixture.mound();
  fixture.advance(20);
  check(population(fixture.outside)[w::Mob::termite_overmind] == 0,
        "an untouched mound must never periodically summon exterior Overminds");
  auto& inside = fixture.enter(1, mound);
  check(inside.map().map_id() == "ant_hole3" &&
            florr::wire::map_resource_kind(inside.map().map_id()) == 10,
        "Legendary mound must project the original ant_hole3 resource");
  check(!fixture.router.maps().contains("ant_hole3") &&
            !fixture.router.select_start_map(core::AccountId(9), "ant_hole3"),
        "private mound maps must not become selectable public destinations");
  check(fixture.router.persistent_map(core::AccountId(1)) == "jungle",
        "restart persistence must retain the mound's exterior map");
  auto counts = population(inside);
  check(counts[w::Mob::termite_overmind] == 1 && counts[w::Mob::termite_soldier] == 26 &&
            counts[w::Mob::termite_worker] == 8 && counts[w::Mob::termite_baby] == 5 &&
            (!counts.contains(w::Mob::digger) || counts.at(w::Mob::digger) == 1),
        "interior must contain one finite 40-termite population");
  for (const auto& entity : inside.visible_entities()) {
    if (entity.kind != w::EntityKind::mob) continue;
    check(!inside.map().mob_blocked(entity.position, entity.radius),
          "each interior mob must fit the original map");
    if (entity.mob == w::Mob::termite_overmind) {
      check(entity.rarity == w::Rarity::legendary, "Overmind must match the entrance rarity");
    }
  }
  fixture.join(2);
  auto& shared = fixture.enter(2, mound);
  check(&shared == &inside && population(inside) == counts,
        "a second entrant must share the encounter without adding more mobs");
  fixture.join(3);
  const auto other_mound = fixture.mound(w::Rarity::legendary, {4500, 4500});
  auto& isolated = fixture.enter(3, other_mound);
  check(&isolated != &inside && isolated.map().map_id() == inside.map().map_id(),
        "distinct mounds of one rarity must own distinct interior worlds");
  fixture.advance(10);
  check(population(inside) == counts &&
            population(fixture.outside)[w::Mob::termite_overmind] == 0,
        "waiting inside must not grow the finite population or spawn Overminds outside");
}

void private_performance_groups(std::size_t threads) {
  Fixture fixture(threads);
  fixture.join(1);
  fixture.enter(1, fixture.mound());
  fixture.join(2);
  fixture.enter(2, fixture.mound(w::Rarity::rare, {4500, 4500}));
  for (const auto id : {3, 4}) {
    check(fixture.router.restore_map(core::AccountId(id), "crystal_room"),
          "performance fixture must create distinct Crystal Rooms");
  }
  const auto samples = [&](const std::string& group) {
    const auto& timings = fixture.router.map_timings();
    const auto found = timings.find(group);
    return found == timings.end()
               ? std::size_t{}
               : found->second.summarize(std::chrono::milliseconds(40)).samples;
  };
  const auto mounds_before = samples("mound");
  const auto exterior_before = samples("jungle");
  fixture.router.step(.001);
  check(samples("mound") == mounds_before + 2 && samples("crystal_room") == 2 &&
            samples("jungle") == exterior_before + 1 && fixture.router.map_timings().size() == 3,
        "each private instance contributes one sample to its type's pooled timing window");
  for (const auto id : {3, 4}) fixture.router.reset_document(core::AccountId(id), "jungle");
  fixture.router.step(.001);
  check(!fixture.router.find_world("crystal_room:3") && !fixture.router.find_world("crystal_room:4") &&
            samples("crystal_room") == 4,
        "retiring private worlds preserves the pooled rolling samples");
  fixture.router.step(.001);
  check(samples("crystal_room") == 4,
        "closed private worlds stop contributing samples to the pooled window");
}

void clearing_returns_players_and_private_drops() {
  Fixture fixture;
  fixture.join(1);
  const auto mound = fixture.mound();
  const auto entrance = fixture.outside.bodies().find(mound)->position;
  auto& inside = fixture.enter(1, mound);
  const auto previous_life = fixture.player(1, inside).life;
  const auto drop = inside.spawn_drop(w::Petal::soil, w::Rarity::rare,
                                     inside.spawn_point(), core::AccountId(1), 7);
  const auto key = inside.drops().back().key;
  for (const auto& entity : inside.visible_entities()) {
    if (entity.kind == w::EntityKind::mob) inside.erase_entity(entity.id);
  }
  fixture.router.step(.001);
  check(fixture.router.world_for(core::AccountId(1)) == &fixture.outside,
        "clearing the interior must return the entrant to the exterior");
  const auto& returned = fixture.player(1, fixture.outside);
  check(returned.life != previous_life &&
            (fixture.outside.bodies().find(returned.body)->position - entrance).length() < 500,
        "return must preserve ownership with a new life at the entrance");
  check(!fixture.outside.profile(mound), "a cleared entrance must disappear");
  const auto returned_drop = std::ranges::find_if(fixture.outside.drops(),
      [&](const auto& item) { return item.key == key; });
  check(!inside.profile(drop) && returned_drop != fixture.outside.drops().end() &&
            returned_drop->owner == returned.account && returned_drop->count == 7,
        "uncollected drops must keep their quantity/key and retain account ownership");
  fixture.router.confirm_projection(core::AccountId(1), fixture.outside);
  fixture.advance(.1);
  check(std::ranges::count_if(fixture.defeats, [](const auto& defeat) {
          return defeat.kind == w::Mob::termite_mound &&
                 defeat.account == core::AccountId(1);
        }) == 1, "clearing must settle the mound reward exactly once");
}

void timeout_releases_only_the_survivors_once() {
  Fixture fixture;
  fixture.join(1);
  const auto mound = fixture.mound(w::Rarity::common);
  fixture.advance(90);
  auto& inside = fixture.enter(1, mound);
  auto counts = population(inside);
  for (const auto& entity : inside.visible_entities()) {
    if (entity.mob == w::Mob::termite_overmind) {
      inside.profile(entity.id)->health = 123;
    }
  }
  fixture.advance(599);
  check(fixture.router.world_for(core::AccountId(1)) == &inside &&
            fixture.outside.profile(mound),
        "the 600-second timer must start on entry, not on mound spawn");
  fixture.advance(2);
  check(fixture.router.world_for(core::AccountId(1)) == &fixture.outside &&
            !fixture.outside.profile(mound),
        "timeout must return the player and destroy the entrance without killing it for loot");
  fixture.router.confirm_projection(core::AccountId(1), fixture.outside);
  check(population(fixture.outside) == counts,
        "timeout must move exactly the finite remaining population to the exterior");
  for (const auto& entity : fixture.outside.visible_entities()) {
    if (entity.kind != w::EntityKind::mob) continue;
    check(!fixture.outside.map().mob_blocked(entity.position, entity.radius),
          "timeout survivors must have valid exterior positions");
    if (entity.mob == w::Mob::termite_overmind) {
      check(std::abs(entity.health - 123) < 1e-6, "ejection must retain surviving Overmind health");
    }
  }
  fixture.advance(20);
  check(population(fixture.outside) == counts && fixture.defeats.empty(),
        "timeout must neither duplicate survivors nor grant mound rewards");
}

void every_rarity_has_room_for_its_population() {
  for (int tier = 0; tier <= 7; ++tier) {
    const int variant = 5 - std::clamp(tier - 2, 0, 4);
    auto map = w::GardenMap::load(root / ("data/maps/world/ant_hole" +
                                         std::to_string(variant) + ".compiled.json"));
    w::WorldInstance interior(core::WorldInstanceId(100 + tier), std::move(map), 31 + tier,
                              catalog());
    check(interior.populate_termite_mound(*w::rarity_from_client(tier)),
          "mound rarity " + std::to_string(tier) +
              " must support its full collision-safe population");
    const auto counts = population(interior);
    check(counts.at(w::Mob::termite_overmind) == 1,
          "every rarity must have exactly one Overmind");
  }
}

void blocked_evacuation_retains_survivors_until_space_is_available() {
  w::WorldInstance source(core::WorldInstanceId(301), exterior(), 11, catalog());
  w::WorldInstance destination(core::WorldInstanceId(302), exterior(), 12, catalog());
  const auto& projected_destination = destination;
  const core::Vec2 exit{3200, 3200};
  for (int index = 0; index < 1000; ++index) {
    destination.spawn_mob(w::Mob::rock,
        {100 + (index % 50) * 30.0, 100 + (index / 50) * 30.0}, 4, 100);
  }
  const auto blocker = destination.spawn_mob(w::Mob::rock, exit, 720, 1000);
  const auto display = destination.spawn_entity(
      w::EntityKind::projectile, "aoi-fixture", exit + core::Vec2{900, 0}, 1, 1);
  destination.step(.001);
  check(std::ranges::any_of(
            destination.entities_in_interest(exit + core::Vec2{900, 0}, 50),
            [&](const auto& entity) { return entity.id == display; }),
        "the exterior has a current projection index before evacuation");
  for (int index = 0; index < 3; ++index) {
    const auto survivor = source.spawn_mob_from_catalog(
        w::Mob::termite_baby, w::Rarity::common, {2000 + index * 100.0, 2000});
    source.profile(survivor)->health = 1;
  }
  source.spawn_drop(w::Petal::basic, w::Rarity::common, {2000, 2100});
  const auto drop_key = source.drops().front().key;
  for (int retry = 0; retry < 2; ++retry) {
    check(!source.evacuate_termite_mound(destination, exit, {}) &&
              population(source).at(w::Mob::termite_baby) == 3 &&
              source.drops().size() == 1 && projected_destination.bodies().size() == 1002,
          "a blocked exit retains every survivor and drop without creating duplicates");
    check(std::ranges::any_of(
              destination.entities_in_interest(exit + core::Vec2{900, 0}, 50),
              [&](const auto& entity) { return entity.id == display; }),
          "failed indexed evacuation preserves non-solid entities in the same-tick projection");
  }
  destination.erase_entity(blocker);
  check(source.evacuate_termite_mound(destination, exit, {}) &&
            population(source).empty() && source.drops().empty() &&
            population(destination).at(w::Mob::termite_baby) == 3 &&
            destination.drops().size() == 1 && destination.drops().front().key == drop_key,
        "clearing the exit transfers the original survivors and drop exactly once");
  const auto bodies = destination.visible_entities();
  for (const auto& entity : bodies) {
    if (entity.mob != w::Mob::termite_baby) continue;
    check(std::abs(entity.health - 1) < 1e-9, "indexed evacuation preserves survivor health");
    for (const auto& other : bodies) {
      if (other.id == entity.id || other.kind != w::EntityKind::mob) continue;
      check(!core::overlaps(entity.position, entity.radius, other.position, other.radius),
            "each indexed placement sees survivors already transferred in the same batch");
    }
  }
}
}  // namespace

int main() {
  try {
    entrance_and_private_population();
    private_performance_groups(1);
    private_performance_groups(2);
    clearing_returns_players_and_private_drops();
    timeout_releases_only_the_survivors_once();
    every_rarity_has_room_for_its_population();
    blocked_evacuation_retains_survivors_until_space_is_available();
    std::cout << "Termite Mound entry, finite population, clear and timeout passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
