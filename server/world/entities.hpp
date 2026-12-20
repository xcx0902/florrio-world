#pragma once

#include "core/id.hpp"
#include "core/math.hpp"
#include "world/behavior_types.hpp"
#include "world/map_objects.hpp"
#include "world/status_effects.hpp"

#include <array>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace florr::world {

enum class EntityKind : std::uint8_t {
  player,
  petal,
  mob,
  projectile,
  drop,
  npc
};

[[nodiscard]] inline const char* entity_kind_name(EntityKind kind) {
  switch (kind) {
    case EntityKind::player:
      return "player";
    case EntityKind::petal:
      return "petal";
    case EntityKind::mob:
      return "mob";
    case EntityKind::projectile:
      return "projectile";
    case EntityKind::drop:
      return "drop";
    case EntityKind::npc:
      return "npc";
  }
  return "unknown";
}

[[nodiscard]] inline std::uint32_t client_entity_type(EntityKind kind, Petal petal, Mob mob,
                                                      MapObjectKind object = MapObjectKind::none) {
  if (object != MapObjectKind::none) {
    return client_map_object(object);
  }
  return kind == EntityKind::mob ? client_mob(mob) : client_petal(petal);
}

// Orbit speed and stance radii are measured from Sewers and Desert trajectories.
// Other defaults remain local until separately calibrated.
struct CombatRules {
  double orbit_speed{2.5};
  double neutral_radius{65};
  double attack_radius{130};
  double defend_radius{40};
  double pickup_radius{65};
  double mob_speed{65};
  double mob_aggro_radius{550};
  double projectile_speed{500};
  double projectile_lifetime{1.8};
  double missile_activation{0.5};
  double rose_activation{1.5};
  double rose_heal{7.5};
  double respawn_protection{3};
};

struct SpongeDamage {
  double remaining{};
  double per_second{};
  bool lightning{};
};

struct NpcEquipmentPetal {
  Petal kind{Petal::none};
  Rarity rarity{Rarity::common};
  bool operator==(const NpcEquipmentPetal&) const = default;
};
using NpcEquipment = std::array<NpcEquipmentPetal, 10>;

struct EntityProfile {
  EntityKind kind{EntityKind::mob};
  std::string name;
  double radius{25};
  double display_radius{25};
  double health{1};
  double max_health{1};
  core::AccountId owner;
  core::LifeId owner_life;
  bool orbit{};
  double orbit_radius{};
  double orbit_phase{};
  Rarity rarity{Rarity::common};
  Petal petal{Petal::none};
  Mob mob{Mob::none};
  MapObjectKind map_object{MapObjectKind::none};
  std::uint8_t card_suit{};
  std::optional<std::uint8_t> domino_tile;
  double damage{};
  double speed{};
  double aggro_radius{};
  core::Vec2 velocity;
  // Orbit spring velocity uses units/millisecond in the recorded motion fit.
  core::Vec2 orbit_velocity;
  core::EntityId attraction_target;
  double attraction_until{};
  core::Vec2 knockback;
  // Recoil travel and placement/attachment corrections applied this tick,
  // excluded when recovering control velocity for the next contact impulse.
  core::Vec2 knockback_displacement;
  core::Vec2 previous_position;
  // Retained across ticks so a slower publication still snaps native interpolation.
  std::uint64_t teleport_revision{};
  core::Vec2 reachable_position;
  double reachable_radius{-1};
  double lifetime{};
  double next_action_time{};
  std::optional<std::pair<Mob, Rarity>> killer_mob;
  bool poison_death{};
  std::optional<std::size_t> spawn_area;  // Set for mobs counted in a spawn area's population.
  // Combat and status state shared by every body kind. Armor is catalogue
  // Armor for mobs, and equipped-petal armor for flowers. Evasion is 0..1.
  double armor{};
  double evasion{};
  bool invisible{};
  StatusEffects status;
  // Projectile / aura payload. A projectile or ground petal carries exactly the
  // effects its source petal or mob attack describes.
  double effect_radius{};
  double poison_on_hit{};
  double poison_seconds{};
  double armor_debuff_on_hit{};
  double armor_debuff_seconds{};
  bool armor_debuff_stacks{};
  double heal_reduction_on_hit{};
  double heal_reduction_seconds{};
  double slow_on_hit{1};
  double slow_seconds{};
  bool slow_electric{};
  int bounces{};
  int chain_bounces{};
  double chain_damage{};
  bool homing{};
  bool piercing{};
  bool hostile{};
  core::EntityId ignore;
  double knockback_amount{};
  bool segment{};
  std::map<core::EntityId, double> contact_cooldowns;
  std::uint8_t native_projectile_type{};
  core::EntityId projectile_source;
  bool native_web{};
  // Web keeps its orbiting petal handle and HP throughout its damped flight.
  bool web_flight{};
  bool projectile_attached{};
  core::Vec2 projectile_offset;
  // Leech segments keep their own collision bodies while sharing head health/status.
  core::EntityId health_owner;
  core::Vec2 projectile_heading;
  double projectile_age{};
  double projectile_curve_amplitude{};
  double projectile_curve_frequency{};
  // Wasp's curve clock starts when the mounted missile is created.
  double projectile_curve_phase{};
  // Recorded mob shots approach a cruising velocity after launch. Zero keeps
  // the existing constant-velocity path for other projectile families.
  double projectile_cruise_speed{};
  double projectile_speed_response{};
  // Factory petal shots retain launch inertia independently of their facing.
  core::Vec2 petal_projectile_inertia;
  double petal_projectile_acceleration{};
  std::vector<SpongeDamage> sponge_damage;
  std::vector<double> healing_stack_expiry;
  double petal_counter{};
  std::uint8_t coral_depth{};
  std::uint8_t coral_branch{};
  std::uint32_t death_appearance_flags{};
  // Source portal charge keeps this flower authoritative and movable until
  // the cancelable one-second entrance completes. The native renderer owns spin.
  bool portal_charging{};
  // Set by the router only for an armed source entrance. Arrival portals must
  // not pull a new life back into another transfer.
  std::optional<core::Vec2> portal_center;
  std::uint32_t drop_count{1};
  bool map_pickup{};
  std::uint32_t assembler_recipe{};
  core::Vec2 npc_origin;
  double npc_next_chat{};
  std::shared_ptr<const NpcEquipment> npc_equipment;
  // Current Hel life: mob XP awarded by the ordinary loot qualification.
  std::uint64_t hel_score{};
};

// Per-mob decision state. Kept outside EntityProfile so projection code never
// depends on AI internals and so a body can be re-used without stale timers.
enum class ShooterSpecial : std::uint8_t { none, summon, spin };

struct MobBrain {
  const MobBehavior* behavior{};
  bool aggro{};
  bool provoked{};
  core::EntityId target;
  double memory_until{};
  core::Vec2 home;
  double home_radius{};
  bool returning_home{};
  core::Vec2 wander_direction{1, 0};
  bool idle_heading_initialized{};
  double idle_curve_turn{};
  core::Vec2 movement_velocity;
  double wander_until{};
  double idle_pulse_period{};
  double idle_pulse_time{};
  double phase{};
  double attack_timer{};
  double dash_until{};
  double dash_cooldown{};
  core::Vec2 dash_direction{1, 0};
  bool underground{};
  double burrow_until{};
  double burrow_state_changed_at{};
  double surface_at{};
  double trail_timer{};
  double summon_timer{};
  double lightning_timer{};
  double teleport_timer{};
  double teleport_at{};
  core::Vec2 teleport_destination;
  core::EntityId teleport_warning;
  double aura_timer{};
  core::EntityId leader;
  std::uint8_t segment_index{};
  core::EntityId carrying;
  bool carry_spawned{};
  core::EntityId carrier;
  double flee_until{};
  core::EntityId attached;
  std::uint64_t attachment_tick{};
  double attach_angle{};
  double follow_distance{};
  double undead_until{};
  bool tomb_open{};
  bool fled{};
  bool mitigation_initialized{};
  int mitigation_charges{};
  double mitigation_timer{};
  double last_damage_time{};
  // Wild summons belong to one spawning mob, independently of petal owners.
  core::EntityId summoner;
  Mob summoner_kind{Mob::none};
  std::vector<core::EntityId> summons;
  double hatch_at{};
  double hatch_time{};
  double lay_pause_until{};
  bool egg_pending{};
  double lowest_health_fraction{1};
  std::map<Mob, int> summons_released;
  core::EntityId sampled_target;
  // Level-of-detail scheduling: skipped interval accumulates here and is
  // integrated on the next AI pass so movement stays equivalent.
  double lod_pending_dt{};
  core::Vec2 sampled_target_position;
  double target_sample_time{};
  double special_started{};
  double special_until{};
  double special_cooldown{};
  ShooterSpecial shooter_special{};
  core::EntityId special_projectile;
  int fired_projectiles{};
  bool dandelion_seeded{};
  bool dandelion_firing{};
  bool spider_weaving{};
  bool aura_open{};
  std::vector<core::EntityId> cogwheels;
  std::vector<double> cogwheel_reload_at;
  double cogwheel_step_progress{};
  double cogwheel_phase{};
  std::vector<core::EntityId> dandelion_seeds;
  double honey_exposure_seconds{};
  int burst_shots{};
  double burst_timer{};
  double drain_timer{};
  bool defensive{};
  double starfish_attack_spin{};
  double starfish_defensive_spin{};
  core::EntityId mounted_projectile;
  double mounted_projectile_ready{};
  std::array<core::EntityId, 5> shotgun_projectiles{};
  std::array<double, 5> shotgun_ready{};
  double shot_release_at{};
  double shot_recovery_until{};
  core::Vec2 shot_direction;
  double strafe_direction{1};
  double strafe_until{};
};

[[nodiscard]] inline bool is_friendly_body(const EntityProfile& profile) {
  return profile.kind == EntityKind::player || profile.owner.valid() ||
         (profile.kind == EntityKind::mob && profile.mob == Mob::digger);
}
[[nodiscard]] inline bool is_hostile_mob_body(const EntityProfile& profile) {
  return profile.kind == EntityKind::mob && !is_friendly_body(profile);
}
[[nodiscard]] inline bool is_psionic_mob(Mob mob) {
  return mob == Mob::termite_baby || mob == Mob::termite_worker || mob == Mob::termite_soldier ||
         mob == Mob::termite_overmind;
}
[[nodiscard]] inline bool is_mecha_mob(Mob kind) {
  return kind == Mob::mecha_flower || kind == Mob::wasp_mecha || kind == Mob::spider_mecha ||
         kind == Mob::crab_mecha;
}
[[nodiscard]] inline bool has_shooter_specials(Mob kind) {
  return kind == Mob::hornet || kind == Mob::wasp || kind == Mob::wasp_mecha;
}
[[nodiscard]] inline bool is_friendly_target_body(const EntityProfile& profile) {
  return profile.kind == EntityKind::player ||
         (profile.kind == EntityKind::petal && profile.petal == Petal::wax &&
          profile.health > 0 && !profile.hostile) ||
         (profile.kind == EntityKind::petal && (profile.orbit || profile.web_flight) &&
          profile.health > 0 && !profile.hostile) ||
         ((profile.kind == EntityKind::mob || profile.kind == EntityKind::projectile) &&
          is_friendly_body(profile));
}

struct WorldEntityView {
  core::EntityId id;
  core::LifeId life;
  EntityKind kind{EntityKind::mob};
  std::string name;
  core::Vec2 position;
  core::Vec2 facing;
  double radius{25};
  double health{1};
  double max_health{1};
  bool alive{true};
  core::AccountId owner;
  Petal petal{Petal::none};
  Mob mob{Mob::none};
  Rarity rarity{Rarity::common};
  core::LifeId owner_life;
  double collision_radius{25};
  bool attack{};
  bool defend{};
  MapObjectKind map_object{MapObjectKind::none};
  bool invulnerable{};
  std::uint32_t appearance_flags{};
  std::uint8_t native_projectile_type{};
  core::EntityId projectile_source;
  double shield{};
  bool native_web{};
  std::uint16_t effect_flags{};
  bool projectile_attached{};
  core::Vec2 projectile_offset;
  std::uint8_t mob_state{};
  core::EntityId segment_leader;
  bool segmented{};
  double second_chance_active_remaining{};
  double second_chance_active_duration{};
  double second_chance_cooldown_remaining{};
  double second_chance_cooldown_duration{};
  std::uint32_t drop_count{1};
  std::uint32_t level{1};
  double mana{};
  double max_mana{};
  std::uint8_t petal_flags{};
  double orbit_speed{};
  std::uint8_t mob_flags{};
  double undead_remaining{};
  double undead_duration{};
  double unrevivable_remaining{};
  double unrevivable_duration{};
  bool map_pickup{};
  std::uint32_t assembler_recipe{};
  std::shared_ptr<const NpcEquipment> npc_equipment;
  float petal_reload_multiplier{1};
  std::uint8_t card_suit{};
  std::optional<std::uint8_t> domino_tile;
  std::uint64_t teleport_revision{};
  std::uint64_t hel_score{};
};

struct PetalStateView {
  core::LifeId owner_life;
  core::EntityId entity;
  std::string name;
  Petal kind{Petal::none};
  double phase{};
  double reload_remaining{};
  double reload_seconds{};
  std::size_t loadout_slot{};
};

struct WorldEvent {
  std::uint64_t tick{};
  std::string type;
  core::EntityId entity;
  core::LifeId life;
  core::Vec2 position;
  double value{};
  std::uint64_t sequence{};
  std::string cause;
  core::EntityId attacker;
  core::AccountId owner;
  core::LifeId attacker_life;
  double health_after{};
  core::Vec2 source_position;
  // Native feedback retains armor-adjusted damage before shields, Undead and
  // remaining health reduce HP loss. Health-change value is the actual delta.
  double hit_damage{};
  DamageKind damage_kind{DamageKind::physical};
};

struct DroppedItem {
  core::EntityId entity;
  Rarity rarity{Rarity::common};
  core::Vec2 position;
  core::AccountId owner;
  std::string key;
  Petal kind{Petal::none};
  std::uint64_t count{1};
  core::Vec2 destination;
  double next_merge_time{};
  bool pickup_attempted{};
  // Keep the original collector for retries after the corpse has left the map.
  core::LifeId death_pickup_life{};
  core::EntityId death_pickup_body{};
};

// One queued damage application. Mitigation (armor, evasion, shield, status)
// happens in apply_health_changes after every contact of the tick is known.
struct DamageEvent {
  core::EntityId target;
  core::EntityId attacker;
  core::AccountId owner;
  core::LifeId attacker_life;
  double amount{};
  DamageKind kind{DamageKind::physical};
  std::string cause;
  double armor_pierce{};
  double lifesteal{};
  double slow_factor{1};
  double slow_seconds{};
  Rarity slow_rarity{Rarity::common};
  bool slow_electric{};
  double armor_debuff{};
  double armor_debuff_seconds{};
  double heal_reduction{};
  double heal_reduction_seconds{};
  double poison_dps{};
  double poison_seconds{};
  double knockback{};
  int chain{};
  double chain_damage{};
  // The time represented by a continuous damage application (for flat DPS negation).
  double interval_seconds{};
  double interval_start{};
  Mob poison_mob{Mob::none};
  bool armor_debuff_stacks{};
  // A petal/mob pair queues alternating hits, up to ten per tick. Keep
  // their order and read both participants' remaining health at application
  // time; outgoing contact damage is stored before petal-health scaling.
  core::EntityId contact_petal{};
  core::EntityId contact_mob{};
  // Shared damage enters each recipient's mitigation once, without splitting again.
  bool psionic_shared{};
};

}  // namespace florr::world
