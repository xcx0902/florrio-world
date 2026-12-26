#pragma once

#include "world/interactions.hpp"
#include "world/world_instance.hpp"

#include <cmath>

namespace florr::world {

struct PetalPriority {
  Rarity rarity;
  bool mimic;
  std::size_t index;

  bool beats(PetalPriority other, bool earlier_copy = false) const {
    if (rarity != other.rarity) return rarity > other.rarity;
    if (mimic != other.mimic) return !mimic;
    return index != other.index ? index < other.index : earlier_copy;
  }
};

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

struct OrbitLayout {
  explicit OrbitLayout(std::size_t positions, std::size_t layers = 1)
      : columns(std::max<std::size_t>(1, positions / layers)),
        step(limits::tau / static_cast<double>(columns)) {}

  double offset(std::size_t ordinal) const {
    return step * static_cast<double>(ordinal % columns);
  }

  std::size_t columns;
  double step;
};

inline core::Vec2 orbit_point(core::Vec2 center, double phase, double radius,
                              const PetalBehavior& behavior) {
  return center + core::Vec2{std::cos(phase), std::sin(phase)} * radius *
                      behavior.param("orbitScale", 1);
}

inline core::Vec2 cluster_offset(std::size_t copy, std::size_t copies, double radius,
                                 double base_angle = 0) {
  const double angle =
      base_angle + limits::tau * static_cast<double>(copy) / static_cast<double>(copies);
  return core::Vec2{std::cos(angle), std::sin(angle)} * (radius * (copies == 2 ? 1 : 1.35));
}

inline core::Vec2 advance_scaled_orbit(core::Vec2 position, core::Vec2 target,
                                       core::Vec2& velocity, double dt, double scale) {
  if (scale == 1) return advance_orbit_spring(position, target, velocity, dt);
  // Integrate in unscaled units so Titan's ring can keep up with its angular speed.
  auto local_velocity = velocity * (1 / scale);
  const auto offset = advance_orbit_spring({}, (target - position) * (1 / scale), local_velocity, dt);
  velocity = local_velocity * scale;
  return position + offset * scale;
}

inline bool support_petal(Petal kind, const PetalBehavior& behavior) {
  // Fang's healing is credited on contact, never by seeking a recipient.
  return kind == Petal::shell || behavior.ability == PetalAbility::revive ||
         (behavior.ability == PetalAbility::heal_burst &&
          behavior.activation != PetalActivation::on_hit);
}

inline double petal_health(const PetalRarityRules& rules, std::uint8_t suit) {
  return rules.health4 ? rules.health4->at(suit) : rules.health.value_or(1);
}

inline double petal_damage(const PetalRarityRules& rules, std::uint8_t suit) {
  return rules.damage4 ? rules.damage4->at(suit) : rules.damage.value_or(0);
}

struct WorldInstance::PetalSpawn {
  core::Vec2 position;
  double radius, health, damage;
  core::LifeId life;
  core::AccountId account{};
  core::EntityId parent{};
  bool hostile{};
};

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
  std::vector<core::EntityId> monstera_sources;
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
  bool ready() const { return activate && slot.active_seconds + 1e-9 >= slot.activation_seconds; }
};

struct PetalOwnerContext {
  const sim::Body& body;
  const InteractionRules& interactions;
  double scale{1};
  const sim::PlayerRecord* player{};
  double self_healing{1}, ally_healing{1};
};

struct WorldInstance::SupportAction {
  PetalOwnerContext owner;
  PetalInstance& slot;
  sim::Body& body;
  EntityProfile& value;
  const PetalBehavior& behavior;
  const PetalRarityRules* rules;
  core::Vec2 orbit_target;
  double dt;

  double activation_seconds() const { return rules ? rules->activation_seconds.value_or(0) : 0; }
  double search_radius() const { return behavior.param("searchRadius", 220) * owner.scale; }
  void advance(core::Vec2 target) const {
    body.position = advance_scaled_orbit(body.position, target, value.orbit_velocity, dt, owner.scale);
  }
  void advance_orbit() const {
    advance(orbit_target);
    if (!owner.player) {
      body.facing = core::normalized_or(body.position - owner.body.position, {1, 0}, 1e-9);
    }
  }
  bool approach_recipient(core::Vec2 target, double contact_radius) const {
    const auto before = body.position;
    advance(target);
    const auto travel = body.position - before;
    const double fraction = travel.squared_length() > 1e-9
                                ? std::clamp((target - before).dot(travel) /
                                                 travel.squared_length(), 0.0, 1.0)
                                : 0;
    const bool reached = (target - (before + travel * fraction)).length() <= contact_radius;
    if (!reached && owner.player) {
      body.facing = core::normalized_or(target - body.position, body.facing, 1e-9);
    }
    return reached;
  }
};

struct WorldInstance::MonsteraAura {
  core::EntityId source;
  core::AccountId account;
  core::LifeId life;
  core::Vec2 center;
  double radius, heal;
  const InteractionRules& interactions;
  double self_multiplier{1}, ally_multiplier{1};
  bool falloff{true};
};

}  // namespace florr::world
