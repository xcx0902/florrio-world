#pragma once

#include "world/interactions.hpp"
#include "world/world_instance.hpp"

namespace florr::world {

// Per-step query and scratch buffers shared by targeting, movement and spawning.
struct WorldInstance::MobTargets {
  explicit MobTargets(WorldInstance& world) : targets(world), interactions(world) {}
  EntityQuery targets;
  InteractionRules interactions;
  MobPlacementIndex placement;
  std::vector<std::size_t> nearby_targets;
  // Player bodies and profiles survive the AI pass. Keep account order for
  // equal-distance targets and read live health/status when testing a lock.
  struct PlayerTarget {
    const sim::Body* body;
    const EntityProfile* profile;
    double visibility;
  };
  std::vector<PlayerTarget> player_targets;
  struct LodView {
    core::Aabb full_rate;
    core::Aabb half_rate;
  };
  std::vector<LodView> lod_views;
  std::optional<core::SnapshotGrid> lod_grid;
  [[nodiscard]] bool lod_due(core::Vec2 position, std::uint32_t slot, std::uint64_t tick) const;
  std::vector<core::EntityId> summoned_targets;
  std::vector<core::EntityId> non_mecha_targets;
  std::vector<core::EntityId> honey_targets;
};

}  // namespace florr::world
