#pragma once

#include "world/interactions.hpp"
#include "world/world_instance.hpp"

namespace florr::world {

inline unsigned natural_petal_copies(Petal kind, Rarity rarity, const PetalRarityRules* rules) {
  if (kind == Petal::mjolnir && rarity == Rarity::unique) {
    return 1;
  }
  return rules ? static_cast<unsigned>(std::max(1.0, rules->num_copies.value_or(1))) : 1;
}

inline bool separate_orbit_copies(Petal kind, Rarity rarity, const PetalRarityRules* rules,
                                  bool attacking = false) {
  return kind == Petal::light || kind == Petal::dandelion || kind == Petal::ant_egg ||
         kind == Petal::pollen || (kind == Petal::dust && attacking) ||
         natural_petal_copies(kind, rarity, rules) == 1;
}

inline double petal_healing_capacity(const EntityProfile& profile, const PlayerStats& stats,
                                     double now) {
  if (profile.health <= 0 || profile.status.undead(now)) {
    return 0;
  }
  const double health = std::max(0.0, profile.max_health - profile.health);
  const double shield = stats.shield_conversion > 0
                            ? std::max(0.0, profile.max_health - profile.status.shield) /
                                  stats.shield_conversion
                            : 0;
  return health + shield;
}

// Shared for one tick. Delayed effects run after the last active petal moves.
struct WorldInstance::PetalPass {
  explicit PetalPass(WorldInstance& world) : targets(world), interactions(world) {}
  EntityQuery targets;
  InteractionRules interactions;
  std::vector<std::size_t> nearby_targets;
  std::map<core::LifeId, core::EntityId> orbit_anchors;
  std::map<core::LifeId, double> pending_burrows;
  std::map<core::LifeId, core::Vec2> bubble_impulses;
  std::vector<core::EntityId> radiation_sources;
  std::vector<core::EntityId> laser_sources;
  std::map<core::EntityId, DamageEvent> monstera_heals;
  std::vector<PetalSlot> coral_pieces;
  std::vector<std::pair<PetalSlot*, const PetalBehavior*>> active_petals;
};

struct WorldInstance::PetalAction {
  PetalSlot& slot;
  const PetalBehavior& behavior;
  const PetalRarityRules* rules;
  const sim::PlayerRecord* player;
  sim::Body* owner;
  const EntityProfile* owner_profile;
  const sim::Body* anchor_body;
  const EntityProfile* anchor_profile;
  sim::Body* body;
  EntityProfile* value;
  const PlayerStats& life_stats;
  const TalentEffects& talents;
  core::Vec2 orbit_target;
  double dt;
  bool activate;
  PetalPass& pass;

  void detach() const {
    slot.entity = {};
    slot.start_reload(slot.reload_seconds * life_stats.reload_multiplier);
  }
  void advance_orbit() const {
    body->position = advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
  }
  bool approach_recipient(core::Vec2 target, double contact_radius) const {
    const auto before = body->position;
    body->position = advance_orbit_spring(before, target, value->orbit_velocity, dt);
    const auto travel = body->position - before;
    const double fraction = travel.squared_length() > 1e-9
                                ? std::clamp((target - before).dot(travel) /
                                                 travel.squared_length(), 0.0, 1.0)
                                : 0;
    const bool reached = (target - (before + travel * fraction)).length() <= contact_radius;
    if (!reached) {
      body->facing = core::normalized_or(target - body->position, body->facing, 1e-9);
    }
    return reached;
  }
  bool ready() const { return activate && slot.active_seconds + 1e-9 >= slot.activation_seconds; }
};

}  // namespace florr::world
