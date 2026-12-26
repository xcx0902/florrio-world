#pragma once

#include "core/id.hpp"
#include "world/catalog_types.hpp"

#include <variant>

namespace florr::world {

struct AnnouncedMob {
  Mob mob;
  Rarity rarity;
};
struct MobSpawnAnnouncement { AnnouncedMob mob; };
struct MobSacrificeAnnouncement { AnnouncedMob mob; };
struct MobDefeatAnnouncement {
  AnnouncedMob mob;
  core::AccountId top_contributor;
};
struct MobDamageAnnouncement {
  AnnouncedMob mob;
  core::AccountId contributor;
  double damage;
};
struct PlayerRevivedAnnouncement {
  core::AccountId player;
  core::AccountId rescuer;
  Mob rescuer_mob;
};
struct PlayerMarkedAnnouncement {
  core::AccountId player;
  core::AccountId marker;
};
struct PetalFoundAnnouncement {
  Petal petal;
  Rarity rarity;
  core::AccountId finder;
};
using ChatEvent = std::variant<MobSpawnAnnouncement, MobSacrificeAnnouncement,
                               MobDefeatAnnouncement, MobDamageAnnouncement,
                               PlayerRevivedAnnouncement, PlayerMarkedAnnouncement,
                               PetalFoundAnnouncement>;

}  // namespace florr::world
