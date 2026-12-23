#include "world/world_instance.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace core = florr::core;
namespace w = florr::world;

namespace {
void check(bool condition, const std::string& message) {
  if (!condition) throw std::runtime_error(message);
}

std::shared_ptr<const w::WorldCatalog> catalog() {
  static const auto value = std::make_shared<const w::WorldCatalog>(
      w::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/catalog.json"));
  return value;
}

void summon(w::GardenMap map, core::Vec2 death_position, std::string_view expected_area) {
  w::WorldInstance world(core::WorldInstanceId(42), std::move(map), 23, catalog());
  w::Loadout loadout{};
  loadout[0] = {w::Petal::sacrifice, w::Rarity::common};
  world.enqueue_loadout(core::AccountId(1), loadout);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.enqueue_fixture("empty");
  world.step(.05);

  const auto player = *world.players().find_account(core::AccountId(1));
  check(world.map().reachable(death_position, 25) &&
            !world.map().petals_disabled(death_position),
        "Sacrifice test must use a reachable, enabled death point");
  world.bodies().find(player.body)->position = death_position;
  world.profile(player.body)->previous_position = death_position;
  unsigned transactions{};
  world.set_sacrifice_handler([&](auto account, const auto&, auto index, auto rarity) {
    ++transactions;
    return account == player.account && index == 0 && rarity == w::Rarity::common;
  });
  world.enqueue_kill(player.life);
  world.step(.05);

  const auto summoned = std::ranges::find_if(world.events(), [](const auto& event) {
    return event.template is<w::event::Sacrifice>();
  });
  check(transactions == 1 && summoned != world.events().end(),
        "Sacrifice must plan a local mob and commit exactly one inventory transaction");
  const auto* mob = world.profile(summoned->entity);
  const auto* body = world.bodies().find(summoned->entity);
  check(mob && body && body->alive && mob->health > 0 && mob->rarity == w::Rarity::common,
        "Sacrifice must create a living mob at the equipped rarity");
  const auto area = std::ranges::find_if(world.map().spawn_areas(), [&](const auto& value) {
    return value.id == expected_area;
  });
  check(area != world.map().spawn_areas().end() &&
            std::ranges::any_of(area->mobs, [&](const auto& entry) {
              return entry.kind == mob->mob && entry.map_object == w::MapObjectKind::none;
            }),
        "Sacrifice must use the ordinary mob pool instead of the overlapping NPC pool");
  check(world.loadout(player.account)->at(0).kind == w::Petal::none,
        "successful Sacrifice must remove its equipped item");
}

void desert_local_pools() {
  const auto path = std::string(WORLD_SOURCE_ROOT) + "/data/maps/world/desert.compiled.json";
  for (const auto position : {core::Vec2{32492, 46492}, core::Vec2{50908, 15972}}) {
    auto map = w::GardenMap::load(path);
    const auto& npc_area = map.spawn_areas().front();
    check(npc_area.contains(position) && npc_area.mobs.front().map_object == w::MapObjectKind::trader,
          "shipped Desert must reproduce the map-wide Trader overlap");
    const auto expected = position.x < 40000 ? "desert/5/390" : "desert/5/397";
    summon(std::move(map), position, expected);
  }
}

void fallback_pool() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[2048,2048],"collision":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "spawnAreas":[
      {"id":"npc","points":[[100,100],[4000,100],[4000,4000],[100,4000]],
       "shape":{"kind":"rectangle","points":[[100,100],[4000,100],[4000,4000],[100,4000]]},
       "mobs":"trader","density":1,"difficulty":40,"team":0,"extraSpawnDelay":0},
      {"id":"ordinary","points":[[100,100],[1000,100],[1000,1000],[100,1000]],
       "shape":{"kind":"rectangle","points":[[100,100],[1000,100],[1000,1000],[100,1000]]},
       "mobs":"scorpion","density":1,"difficulty":0,"team":0,"extraSpawnDelay":0}]
  })");
  summon(std::move(map), {2048, 2048}, "ordinary");
}

void npc_only_map() {
  auto map = w::GardenMap::load_from_text(R"({
    "schema":"world.compiled-map/1","mapId":"fixture","source":{"sha256":"test"},
    "grid":{"width":8,"height":8,"tileWidth":512},
    "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
    "spawn":[2048,2048],"collision":[],"checkpoints":[],"warps":[],"respawnAreas":[],
    "spawnAreas":[{"id":"npc","points":[[100,100],[4000,100],[4000,4000],[100,4000]],
      "shape":{"kind":"rectangle","points":[[100,100],[4000,100],[4000,4000],[100,4000]]},
      "mobs":"trader","density":1,"difficulty":40,"team":0,"extraSpawnDelay":0}]
  })");
  w::WorldInstance world(core::WorldInstanceId(43), std::move(map), 23, catalog());
  w::Loadout loadout{};
  loadout[0] = {w::Petal::sacrifice, w::Rarity::common};
  world.enqueue_loadout(core::AccountId(1), loadout);
  world.enqueue_join(core::AccountId(1), core::ConnectionId(1));
  world.enqueue_fixture("empty");
  world.step(.05);
  unsigned transactions{};
  world.set_sacrifice_handler([&](auto, const auto&, auto, auto) {
    ++transactions;
    return true;
  });
  world.enqueue_kill(world.players().find_account(core::AccountId(1))->life);
  world.step(.05);
  check(transactions == 0 && world.loadout(core::AccountId(1))->at(0) == loadout[0],
        "a map with no ordinary mob pool must retain Sacrifice without consuming inventory");
}
}  // namespace

int main() {
  try {
    desert_local_pools();
    fallback_pool();
    npc_only_map();
    std::cout << "Sacrifice contracts passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
