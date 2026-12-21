#pragma once

#include "core/id.hpp"
#include "core/math.hpp"
#include "sim/player_session.hpp"
#include "world/behavior_types.hpp"
#include "world/event_causes.hpp"
#include "world/fixture_names.hpp"
#include "world/map_objects.hpp"
#include "world/status_effects.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <variant>

namespace florr::world {
namespace event {

struct Source {
  core::EntityId entity;
  core::AccountId account;
  core::LifeId life;
};
struct Hit {
  Source source;
  DamageCause cause;
  DamageKind kind{DamageKind::physical};
  // The native damage number precedes HP clamping, shields and Undead.
  double damage{};
};

struct HealthChange {
  static constexpr std::string_view name = "health-change";
  double delta;
  Hit hit;
};
struct DamageHit {
  static constexpr std::string_view name = "damage-hit";
  Hit hit;
};
struct SpongeHit {
  static constexpr std::string_view name = "sponge-hit";
  Hit hit;
};
struct ShieldAbsorb {
  static constexpr std::string_view name = "shield-absorb";
  double absorbed;
  Hit hit;
};
struct DamageBlocked {
  static constexpr std::string_view name = "damage-blocked";
  enum class Reason : std::uint8_t {
    glass, respawn_protection, friendly_digger, fire_ant_swarm, invulnerable,
    immune_poison, immune_lightning, invisible, mob_undead,
  };
  Reason reason;
  double blocked{};
  Source source;
  DamageKind kind{DamageKind::physical};
  double hit_damage{};
};
struct DamageDodged {
  static constexpr std::string_view name = "damage-dodged";
  Source source;
};
struct DamageMitigated {
  static constexpr std::string_view name = "damage-mitigated";
  enum class Method : std::uint8_t { charges, disc, armor };
  Method method;
  double prevented;
  Source source;
};
struct DamageAbsorbed {
  static constexpr std::string_view name = "damage-absorbed";
  enum class Method : std::uint8_t { sponge, nazar, magic_cotton, rubber, cotton };
  Method method;
  double absorbed;
  Source source;
};
struct DamageReflected {
  static constexpr std::string_view name = "damage-reflected";
  double reflected;
  Source source;
};
struct ShieldGrant {
  static constexpr std::string_view name = "shield-grant";
  double granted;
  Source source;
};
struct PsionicSplit {
  static constexpr std::string_view name = "psionic-split";
  double retained_damage;
  Source source;
};
struct Collision {
  static constexpr std::string_view name = "collision";
  DamageCause contact;
  Source source;
};
struct Knockback {
  static constexpr std::string_view name = "knockback";
  double distance;
  DamageCause contact;
  Source source;
};
struct DiceCritical {
  static constexpr std::string_view name = "dice-critical";
  double damage;
};
struct LightningArc {
  static constexpr std::string_view name = "lightning-arc";
  enum class Origin : std::uint8_t { chain, blueberries };
  core::Vec2 from;
  double damage;
  Origin origin;
  Source source;
};
struct Death {
  static constexpr std::string_view name = "death";
  enum class OtherCause : std::uint8_t { development_kill, summon_expired, teleport_warning };
  std::variant<DamageCause, OtherCause> cause;
  Source source;
};

struct Join { static constexpr std::string_view name = "join"; };
struct Reattach { static constexpr std::string_view name = "reattach"; };
enum class SpawnRejection : std::uint8_t { no_safe_spawn, player_state };
struct JoinRejected {
  static constexpr std::string_view name = "join-rejected";
  SpawnRejection reason;
};
struct RespawnRejected {
  static constexpr std::string_view name = "respawn-rejected";
  SpawnRejection reason;
};
struct Respawn {
  static constexpr std::string_view name = "respawn";
  enum class Method : std::uint8_t { normal, dark_mark };
  Method method{Method::normal};
};
struct Leave {
  static constexpr std::string_view name = "leave";
  sim::LeaveKind kind;
};
struct Move {
  static constexpr std::string_view name = "move";
  double aim_distance;
};
struct Stop {
  static constexpr std::string_view name = "stop";
  double aim_distance;
};
struct InputRejected {
  static constexpr std::string_view name = "input-rejected";
  std::uint32_t input_sequence;
};
struct Rescue {
  static constexpr std::string_view name = "rescue";
  double protection_seconds;
  Source rescuer;
};
struct Sacrifice {
  static constexpr std::string_view name = "sacrifice";
  Mob summoned;
};
struct CheckpointPending {
  static constexpr std::string_view name = "checkpoint-pending";
  int level;
  std::string checkpoint_id;
};
struct Checkpoint {
  static constexpr std::string_view name = "checkpoint";
  int level;
  std::string checkpoint_id;
};
struct TransferDetached { static constexpr std::string_view name = "transfer-detached"; };
struct TransferAccepted {
  static constexpr std::string_view name = "transfer-accepted";
  std::string map_id;
};
struct PyramidChanging { static constexpr std::string_view name = "pyramid-changing"; };
struct PyramidReturn { static constexpr std::string_view name = "pyramid-return"; };
struct PyramidReset {
  static constexpr std::string_view name = "pyramid-reset";
  std::uint32_t seed;
};
struct TermiteMoundCleared { static constexpr std::string_view name = "termite-mound-cleared"; };
struct Fixture {
  static constexpr std::string_view name = "fixture";
  fixtures::Kind fixture;
};

struct DropMerged {
  static constexpr std::string_view name = "drop-merged";
  std::uint64_t count;
  core::EntityId destination;
  core::AccountId owner;
  std::string destination_key;
};
struct Pickup {
  static constexpr std::string_view name = "pickup";
  struct Item {
    std::uint64_t count;
    std::string drop_key;
  };
  struct PyramidMap {};
  Source collector;
  std::variant<Item, PyramidMap> collected;
  [[nodiscard]] std::uint64_t count() const {
    if (const auto* item = std::get_if<Item>(&collected)) return item->count;
    return 1;
  }
};
struct PickupPending {
  static constexpr std::string_view name = "pickup-pending";
  Source collector;
};
struct DropCreated {
  static constexpr std::string_view name = "drop-created";
  std::uint64_t count;
  core::EntityId defeated_mob;
  core::AccountId owner;
};
struct DropCapacity { static constexpr std::string_view name = "drop-capacity"; };
struct RewardContribution {
  static constexpr std::string_view name = "reward-contribution";
  core::AccountId contributor;
  double damage;
};

struct NpcChat {
  static constexpr std::string_view name = "npc-chat";
  enum class Topic : std::uint8_t { trader_idle, oracle_idle, oracle_prediction, titan_idle,
                                    gambler_idle, dummy_damaged };
  Topic topic;
  std::uint32_t line;
  [[nodiscard]] std::string_view key() const;
  [[nodiscard]] std::uint32_t argument() const { return topic == Topic::dummy_damaged ? 0 : line; }
};
struct NpcReposition {
  static constexpr std::string_view name = "npc-reposition";
  double speed;
};
struct NpcSpawn {
  static constexpr std::string_view name = "npc-spawn";
  Rarity rarity;
  std::string area_id;
};
struct MobSpawn {
  static constexpr std::string_view name = "mob-spawn";
  Rarity rarity;
  std::string area_id;
};
struct RareSpawn {
  static constexpr std::string_view name = "rare-spawn";
  Rarity rarity;
  std::string area_id;
};
struct SpawnUnsupported {
  static constexpr std::string_view name = "spawn-unsupported";
  std::string area_id, mob_sid;
};
struct MapObjectDestroyed {
  static constexpr std::string_view name = "map-object-destroyed";
  MapObjectKind object;
};
struct MobAttack {
  static constexpr std::string_view name = "mob-attack";
  MobAbilityKind ability;
  double damage;
};
struct MobSpecialStart {
  static constexpr std::string_view name = "mob-special-start";
  Mob spinner;
};
struct MobSummon {
  static constexpr std::string_view name = "mob-summon";
  Mob mob;
  core::EntityId summoner;
};
struct MobSummonWindup {
  static constexpr std::string_view name = "mob-summon-windup";
  double seconds;
};
struct MobShotWindup {
  static constexpr std::string_view name = "mob-shot-windup";
  Mob shooter;
  double seconds;
};
struct MobLaser {
  static constexpr std::string_view name = "mob-laser";
  double damage;
};
struct MobGiantWeb {
  static constexpr std::string_view name = "mob-giant-web";
  double radius;
};
struct MobSegment {
  static constexpr std::string_view name = "mob-segment";
  std::size_t index;
};
struct MobPromoted { static constexpr std::string_view name = "mob-promoted"; };
struct MobCogwheel {
  static constexpr std::string_view name = "mob-cogwheel";
  double radius;
};
struct MobHatch { static constexpr std::string_view name = "mob-hatch"; };
struct MobAttach { static constexpr std::string_view name = "mob-attach"; };
enum class BurrowMechanism : std::uint8_t { burrow, desert_cycle, pharaoh_summon };
struct MobBurrow {
  static constexpr std::string_view name = "mob-burrow";
  BurrowMechanism mechanism;
};
struct MobSurface {
  static constexpr std::string_view name = "mob-surface";
  BurrowMechanism mechanism;
};
struct MobBurrowWait {
  static constexpr std::string_view name = "mob-burrow-wait";
  double seconds;
};
struct MobBurrowTrigger {
  static constexpr std::string_view name = "mob-burrow-trigger";
  double radius;
  core::EntityId trigger;
};
struct MobBurrowCleared {
  static constexpr std::string_view name = "mob-burrow-cleared";
  int released;
};
struct MobDash {
  static constexpr std::string_view name = "mob-dash";
  struct Windup { double seconds; };
  struct ShellImpulse { double speed; };
  std::variant<Windup, ShellImpulse> motion;
};
struct MobTeleport { static constexpr std::string_view name = "mob-teleport"; };
struct MobTeleportWarning {
  static constexpr std::string_view name = "mob-teleport-warning";
  double windup_seconds;
};
struct MobDisengage {
  static constexpr std::string_view name = "mob-disengage";
  double distance_beyond_range;
};
struct MobHoneyImmune {
  static constexpr std::string_view name = "mob-honey-immune";
  double exposure_seconds;
};
struct MobUndead {
  static constexpr std::string_view name = "mob-undead";
  enum class Trigger : std::uint8_t { pharaoh_summon, fatal_damage };
  Trigger trigger;
  double seconds;
  Source source;
};
struct MobUndeadExpired { static constexpr std::string_view name = "mob-undead-expired"; };
struct MobTombOpen {
  static constexpr std::string_view name = "mob-tomb-open";
  double seconds;
};
struct MobKnockbackBurst {
  static constexpr std::string_view name = "mob-knockback-burst";
  double reach;
};
struct MobExplode {
  static constexpr std::string_view name = "mob-explode";
  double radius;
};
struct CarryAcquired { static constexpr std::string_view name = "carry-acquired"; };
struct CarryLost {
  static constexpr std::string_view name = "carry-lost";
  double flee_seconds;
};
struct Swallowed { static constexpr std::string_view name = "swallowed"; };
struct Provoked {
  static constexpr std::string_view name = "provoked";
  double radius;
  bool forced;
  Source source;
};

struct GroundPetal {
  static constexpr std::string_view name = "ground-petal";
  Petal petal;
  double radius;
};
struct GroundPetalExpired { static constexpr std::string_view name = "ground-petal-expired"; };
struct ProjectileLaunched {
  static constexpr std::string_view name = "projectile-launched";
  double damage;
  Source source;
};
struct ProjectileHit { static constexpr std::string_view name = "projectile-hit"; };
struct ProjectileExpired { static constexpr std::string_view name = "projectile-expired"; };
struct WebLaunched {
  static constexpr std::string_view name = "web-launched";
  double speed;
};
struct PearlDeployed { static constexpr std::string_view name = "pearl-deployed"; };
struct PearlReturn { static constexpr std::string_view name = "pearl-return"; };
struct PetalAnchor { static constexpr std::string_view name = "petal-anchor"; };
struct PetalBurrow {
  static constexpr std::string_view name = "petal-burrow";
  double seconds;
};
struct PetalPropel {
  static constexpr std::string_view name = "petal-propel";
  double speed;
};
struct PetalHeal {
  static constexpr std::string_view name = "petal-heal";
  double healing;
};
struct PetalShield {
  static constexpr std::string_view name = "petal-shield";
  double shield;
  core::EntityId recipient;
};
struct PetalSummon {
  static constexpr std::string_view name = "petal-summon";
  Mob mob;
};
struct PetalSplit {
  static constexpr std::string_view name = "petal-split";
  int depth;
};
struct PetalExplode {
  static constexpr std::string_view name = "petal-explode";
  enum class Method : std::uint8_t { broccoli, explode };
  Method method;
  int projectiles;
};
struct PetalOnDeath {
  static constexpr std::string_view name = "petal-on-death";
  Petal petal;
};
struct PetalBroken {
  static constexpr std::string_view name = "petal-broken";
  PetalBreakCause cause;
};
struct PetalRecharged { static constexpr std::string_view name = "petal-recharged"; };
struct PetalDisabled {
  static constexpr std::string_view name = "petal-disabled";
  std::size_t slot;
};
struct ChampionGrant {
  static constexpr std::string_view name = "champion-grant";
  std::uint32_t count;
};
struct SecondChance {
  static constexpr std::string_view name = "second-chance";
  double seconds;
  Source source;
};
struct BandageUndead {
  static constexpr std::string_view name = "bandage-undead";
  double seconds;
  Source source;
};
struct ManaGrant {
  static constexpr std::string_view name = "mana-grant";
  double gained;
};
struct ManaBlocked {
  static constexpr std::string_view name = "mana-blocked";
  ManaUse use;
  double cost;
};
struct ManaSpent {
  static constexpr std::string_view name = "mana-spent";
  ManaUse use;
  double cost;
};
struct TotemStack {
  static constexpr std::string_view name = "totem-stack";
  double stacks;
  core::EntityId defeated_mob;
  core::AccountId owner;
};
struct Mimic {
  static constexpr std::string_view name = "mimic";
  Petal copied;
  core::AccountId owner;
};

}  // namespace event

using WorldEventPayload = std::variant<
    event::HealthChange, event::DamageHit, event::SpongeHit, event::ShieldAbsorb,
    event::DamageBlocked, event::DamageDodged, event::DamageMitigated, event::DamageAbsorbed,
    event::DamageReflected, event::ShieldGrant, event::PsionicSplit, event::Collision,
    event::Knockback, event::DiceCritical, event::LightningArc, event::Death,
    event::Join, event::Reattach, event::JoinRejected, event::RespawnRejected, event::Respawn,
    event::Leave, event::Move, event::Stop, event::InputRejected, event::Rescue, event::Sacrifice,
    event::CheckpointPending, event::Checkpoint, event::TransferDetached, event::TransferAccepted,
    event::PyramidChanging, event::PyramidReturn, event::PyramidReset, event::TermiteMoundCleared,
    event::Fixture, event::DropMerged, event::Pickup, event::PickupPending, event::DropCreated,
    event::DropCapacity, event::RewardContribution, event::NpcChat, event::NpcReposition,
    event::NpcSpawn, event::MobSpawn, event::RareSpawn, event::SpawnUnsupported,
    event::MapObjectDestroyed, event::MobAttack, event::MobSpecialStart, event::MobSummon,
    event::MobSummonWindup, event::MobShotWindup, event::MobLaser, event::MobGiantWeb,
    event::MobSegment, event::MobPromoted, event::MobCogwheel, event::MobHatch, event::MobAttach,
    event::MobBurrow, event::MobSurface, event::MobBurrowWait, event::MobBurrowTrigger,
    event::MobBurrowCleared, event::MobDash, event::MobTeleport, event::MobTeleportWarning,
    event::MobDisengage, event::MobHoneyImmune, event::MobUndead, event::MobUndeadExpired,
    event::MobTombOpen, event::MobKnockbackBurst, event::MobExplode, event::CarryAcquired,
    event::CarryLost, event::Swallowed, event::Provoked, event::GroundPetal,
    event::GroundPetalExpired, event::ProjectileLaunched, event::ProjectileHit,
    event::ProjectileExpired, event::WebLaunched, event::PearlDeployed, event::PearlReturn,
    event::PetalAnchor, event::PetalBurrow, event::PetalPropel, event::PetalHeal,
    event::PetalShield, event::PetalSummon, event::PetalSplit, event::PetalExplode,
    event::PetalOnDeath, event::PetalBroken, event::PetalRecharged, event::PetalDisabled,
    event::ChampionGrant, event::SecondChance, event::BandageUndead, event::ManaGrant,
    event::ManaBlocked, event::ManaSpent, event::TotemStack, event::Mimic>;

struct WorldEvent {
  std::uint64_t tick, sequence;
  core::EntityId entity;
  core::LifeId life;
  core::Vec2 position;
  double health_after;
  WorldEventPayload payload;

  template <typename T>
  [[nodiscard]] const T* get() const { return std::get_if<T>(&payload); }
  template <typename T>
  [[nodiscard]] bool is() const { return std::holds_alternative<T>(payload); }
};

[[nodiscard]] std::size_t world_event_owned_bytes(const WorldEvent& event);

}  // namespace florr::world
