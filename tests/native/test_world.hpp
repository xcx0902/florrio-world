#pragma once

#include "world/world_instance.hpp"

namespace florr::test {

inline std::shared_ptr<const world::WorldCatalog> current_catalog() {
  static const auto catalog = std::make_shared<const world::WorldCatalog>(
      world::WorldCatalog::load(std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json"));
  return catalog;
}

inline world::WorldInstance empty_world() {
  return {core::WorldInstanceId(1), world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":"garden","source":{"sha256":"test"},
      "grid":{"width":16,"height":16,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "spawn":[4096,4096],"collision":[],"spawnAreas":[],"checkpoints":[],
      "warps":[],"respawnAreas":[]})"), 1, current_catalog()};
}

inline world::Loadout basic_loadout() {
  world::Loadout loadout{};
  for (std::size_t i = 0; i < 5; ++i) loadout[i] = {world::Petal::basic, world::Rarity::common};
  return loadout;
}

}  // namespace florr::test
