#include "world/world_event_debug.hpp"

#include <array>
#include <type_traits>

namespace florr::world {

std::string_view event::NpcChat::key() const {
  switch (topic) {
    case Topic::trader_idle: return "Chat/Trader/Idle";
    case Topic::oracle_idle: return "Chat/Oracle/Idle";
    case Topic::oracle_prediction: return "Chat/Oracle/Prediction";
    case Topic::titan_idle: return "Chat/Titan/Idle";
    case Topic::gambler_idle: return "Chat/Gambler/Idle";
    case Topic::dummy_damaged: {
      constexpr std::array<std::string_view, 5> keys{
          "", "Chat/TargetDummy/Damaged/1", "Chat/TargetDummy/Damaged/2",
          "Chat/TargetDummy/Damaged/3", "Chat/TargetDummy/Damaged/4"};
      return keys.at(line);
    }
  }
  return {};
}

std::size_t world_event_owned_bytes(const WorldEvent& event) {
  const auto heap = [](const std::string& text) {
    return text.capacity() > std::string{}.capacity() ? text.capacity() + 1 : 0;
  };
  return std::visit([&](const auto& data) -> std::size_t {
    if constexpr (requires { data.mob_sid; }) return heap(data.area_id) + heap(data.mob_sid);
    else if constexpr (requires { data.area_id; }) return heap(data.area_id);
    else if constexpr (requires { data.checkpoint_id; }) return heap(data.checkpoint_id);
    else if constexpr (requires { data.map_id; }) return heap(data.map_id);
    else if constexpr (requires { data.destination_key; }) return heap(data.destination_key);
    else if constexpr (std::is_same_v<std::decay_t<decltype(data)>, event::Pickup>) {
      const auto* item = std::get_if<event::Pickup::Item>(&data.collected);
      return item ? heap(item->drop_key) : 0;
    } else return 0;
  }, event.payload);
}

namespace {
using namespace event;
using Description = WorldEventDescription;

std::string_view label(DamageCause cause) {
  switch (cause) {
    case DamageCause::unspecified: return "";
    case DamageCause::blood_stinger_spawn: return "blood-stinger-spawn";
    case DamageCause::body_contact: return "body-contact";
    case DamageCause::cogwheel_contact: return "cogwheel-contact";
    case DamageCause::digger_decay: return "digger-decay";
    case DamageCause::electric_web: return "electric-web";
    case DamageCause::explode: return "explode";
    case DamageCause::fang_heal: return "fang-heal";
    case DamageCause::laser: return "laser";
    case DamageCause::laser_beam: return "laser-beam";
    case DamageCause::lifesteal: return "lifesteal";
    case DamageCause::lightning: return "lightning";
    case DamageCause::mob_contact: return "mob-contact";
    case DamageCause::mob_pollen: return "mob-pollen";
    case DamageCause::petal_contact: return "petal-contact";
    case DamageCause::petal_heal: return "petal-heal";
    case DamageCause::petal_heal_aura: return "petal-heal-aura";
    case DamageCause::poison: return "poison";
    case DamageCause::poison_aura: return "poison-aura";
    case DamageCause::pollen_poison: return "pollen-poison";
    case DamageCause::privet: return "privet";
    case DamageCause::projectile_contact: return "projectile-contact";
    case DamageCause::radiation: return "radiation";
    case DamageCause::radiation_aura: return "radiation-aura";
    case DamageCause::salt_reflect: return "salt-reflect";
    case DamageCause::sponge_destroyed: return "sponge-destroyed";
    case DamageCause::sponge_repayment: return "sponge-repayment";
    case DamageCause::starfish_regeneration: return "starfish-regeneration";
    case DamageCause::swallowed: return "swallowed";
    case DamageCause::titan_contact: return "titan-contact";
  }
  return {};
}

std::string_view label(PetalBreakCause cause) {
  switch (cause) {
    case PetalBreakCause::battery_charges: return "battery-charges";
    case PetalBreakCause::contact_damage: return "contact-damage";
    case PetalBreakCause::dark_mark: return "dark-mark";
    case PetalBreakCause::health_depleted: return "health-depleted";
    case PetalBreakCause::lightning_contact: return "lightning-contact";
    case PetalBreakCause::nazar_charges: return "nazar-charges";
    case PetalBreakCause::orb: return "orb";
    case PetalBreakCause::petal_burrow: return "petal-burrow";
    case PetalBreakCause::petal_heal: return "petal-heal";
    case PetalBreakCause::petal_launch: return "petal-launch";
    case PetalBreakCause::petal_propel: return "petal-propel";
    case PetalBreakCause::petal_summon: return "petal-summon";
    case PetalBreakCause::powder_flower_damaged: return "powder-flower-damaged";
    case PetalBreakCause::powder_mob_rarity: return "powder-mob-rarity";
    case PetalBreakCause::sacrifice: return "sacrifice";
    case PetalBreakCause::shell_shield: return "shell-shield";
    case PetalBreakCause::web_landed: return "web-landed";
    case PetalBreakCause::web_unequipped: return "web-unequipped";
    case PetalBreakCause::yggdrasil_rescue: return "yggdrasil-rescue";
  }
  return {};
}

std::string_view label(ManaUse use) {
  switch (use) {
    case ManaUse::petal_spawn: return "petal-spawn";
    case ManaUse::magic_eye: return "magic-eye";
    case ManaUse::sandstorm_spawn: return "sandstorm-spawn";
    case ManaUse::magic_cotton: return "magic-cotton";
  }
  return {};
}

std::string_view label(DamageBlocked::Reason reason) {
  using Reason = DamageBlocked::Reason;
  switch (reason) {
    case Reason::glass: return "glass";
    case Reason::respawn_protection: return "respawn-protection";
    case Reason::friendly_digger: return "friendly-digger";
    case Reason::fire_ant_swarm: return "fire-ant-swarm";
    case Reason::invulnerable: return "invulnerable";
    case Reason::immune_poison: return "immune-poison";
    case Reason::immune_lightning: return "immune-lightning";
    case Reason::invisible: return "invisible";
    case Reason::mob_undead: return "mob-undead";
  }
  return {};
}

std::string_view label(DamageMitigated::Method method) {
  using Method = DamageMitigated::Method;
  switch (method) {
    case Method::charges: return "charges";
    case Method::disc: return "disc";
    case Method::armor: return "armor";
  }
  return {};
}

std::string_view label(DamageAbsorbed::Method method) {
  using Method = DamageAbsorbed::Method;
  switch (method) {
    case Method::sponge: return "absorb";
    case Method::nazar: return "nazar-charge";
    case Method::magic_cotton: return "magic-cotton";
    case Method::rubber: return "rubber";
    case Method::cotton: return "cotton";
  }
  return {};
}

std::string_view label(Death::OtherCause cause) {
  using Cause = Death::OtherCause;
  switch (cause) {
    case Cause::development_kill: return "development-kill";
    case Cause::summon_expired: return "summon-expired";
    case Cause::teleport_warning: return "teleport-warning";
  }
  return {};
}

std::string_view label(BurrowMechanism mechanism) {
  switch (mechanism) {
    case BurrowMechanism::burrow: return "burrow";
    case BurrowMechanism::desert_cycle: return "desert-cycle";
    case BurrowMechanism::pharaoh_summon: return "pharaoh-summon";
  }
  return {};
}

std::string_view label(SpawnRejection reason) {
  return reason == SpawnRejection::no_safe_spawn ? "no-safe-spawn" : "";
}

Description describe(std::string_view cause, double value = 0, Source source = {}) {
  return {std::string(cause), value, source};
}

Description describe_hit(const Hit& hit, double value = 0) {
  return describe(label(hit.cause), value, hit.source);
}

Description fields(const HealthChange& p) { return describe_hit(p.hit, p.delta); }
Description fields(const DamageHit& p) { return describe_hit(p.hit); }
Description fields(const SpongeHit& p) { return describe_hit(p.hit); }
Description fields(const ShieldAbsorb& p) {
  return describe("shield", p.absorbed, p.hit.source);
}
Description fields(const DamageBlocked& p) {
  return describe(label(p.reason), p.blocked, p.source);
}
Description fields(const DamageDodged& p) { return describe("evasion", 0, p.source); }
Description fields(const DamageMitigated& p) { return describe(label(p.method), p.prevented, p.source); }
Description fields(const DamageAbsorbed& p) { return describe(label(p.method), p.absorbed, p.source); }
Description fields(const DamageReflected& p) { return describe("salt", p.reflected, p.source); }
Description fields(const ShieldGrant& p) { return describe("overheal", p.granted, p.source); }
Description fields(const PsionicSplit& p) { return describe("connection", p.retained_damage, p.source); }
Description fields(const Collision& p) { return describe(label(p.contact), 0, p.source); }
Description fields(const Knockback& p) { return describe(label(p.contact), p.distance, p.source); }
Description fields(const DiceCritical& p) { return describe("luck", p.damage); }
Description fields(const LightningArc& p) {
  return describe(p.origin == LightningArc::Origin::chain ? "chain" : "blueberries",
                  p.damage, p.source);
}
Description fields(const Death& p) {
  return describe(std::visit([](auto cause) { return label(cause); }, p.cause), 0, p.source);
}
Description fields(const JoinRejected& p) { return describe(label(p.reason)); }
Description fields(const RespawnRejected& p) { return describe(label(p.reason)); }
Description fields(const Respawn& p) {
  return describe(p.method == Respawn::Method::dark_mark ? "dark-mark" : "");
}
Description fields(const Leave& p) { return describe("", static_cast<double>(p.kind)); }
Description fields(const Move& p) { return describe("", p.aim_distance); }
Description fields(const Stop& p) { return describe("", p.aim_distance); }
Description fields(const InputRejected& p) { return describe("", p.input_sequence); }
Description fields(const Rescue& p) { return describe("yggdrasil", p.protection_seconds, p.rescuer); }
Description fields(const Sacrifice& p) { return describe(mob_sid(p.summoned)); }
Description fields(const CheckpointPending& p) { return describe(p.checkpoint_id, p.level); }
Description fields(const Checkpoint& p) { return describe(p.checkpoint_id, p.level); }
Description fields(const TransferAccepted& p) { return describe(p.map_id); }
Description fields(const PyramidReset& p) { return describe("", p.seed); }
Description fields(const Fixture& p) { return describe(fixtures::name(p.fixture)); }
Description fields(const DropMerged& p) {
  return describe(p.destination_key, static_cast<double>(p.count), {p.destination, p.owner, {}});
}
Description fields(const Pickup& p) {
  const auto* item = std::get_if<Pickup::Item>(&p.collected);
  return describe(item ? std::string_view(item->drop_key) : "pyramid-map",
                  static_cast<double>(p.count()), p.collector);
}
Description fields(const PickupPending& p) { return describe("commit-not-successful", 0, p.collector); }
Description fields(const DropCreated& p) {
  return describe("mob-death", static_cast<double>(p.count), {p.defeated_mob, p.owner, {}});
}
Description fields(const DropCapacity&) { return describe("mob-death"); }
Description fields(const RewardContribution& p) {
  return describe("mob-damage", p.damage, {{}, p.contributor, {}});
}
Description fields(const NpcChat& p) { return describe(p.key(), p.argument()); }
Description fields(const NpcReposition& p) { return describe("oracle", p.speed); }
Description fields(const NpcSpawn& p) { return describe(p.area_id, client_rarity(p.rarity)); }
Description fields(const MobSpawn& p) { return describe(p.area_id, client_rarity(p.rarity)); }
Description fields(const RareSpawn& p) { return describe(p.area_id, client_rarity(p.rarity)); }
Description fields(const SpawnUnsupported& p) { return {p.area_id + ":" + p.mob_sid}; }
Description fields(const MapObjectDestroyed& p) { return describe(map_object_definition(p.object).sid); }
Description fields(const MobAttack& p) { return describe(mob_ability_name(p.ability), p.damage); }
Description fields(const MobSpecialStart& p) {
  switch (p.spinner) {
    case Mob::spider_mecha: return describe("mecha-spider-spin");
    case Mob::spider:
    case Mob::spider_hel: return describe("spider-spin");
    case Mob::hornet: return describe("hornet-spin");
    case Mob::wasp: return describe("wasp-spin");
    default: return describe("mecha-wasp-spin");
  }
}
Description fields(const MobSummon& p) { return describe(mob_sid(p.mob), 1, {p.summoner, {}, {}}); }
Description fields(const MobSummonWindup& p) { return describe("antennae", p.seconds); }
Description fields(const MobShotWindup& p) { return describe(mob_sid(p.shooter), p.seconds); }
Description fields(const MobLaser& p) { return describe("laser", p.damage); }
Description fields(const MobGiantWeb& p) { return describe("spider-spin", p.radius); }
Description fields(const MobSegment& p) { return describe("segment", static_cast<double>(p.index)); }
Description fields(const MobPromoted&) { return describe("segment-leader"); }
Description fields(const MobCogwheel& p) { return describe("cog", p.radius); }
Description fields(const MobHatch&) { return describe("ant_soldier", 1); }
Description fields(const MobAttach&) { return describe("attach"); }
Description fields(const MobBurrow& p) { return describe(label(p.mechanism)); }
Description fields(const MobSurface& p) { return describe(label(p.mechanism)); }
Description fields(const MobBurrowWait& p) { return describe("burrow", p.seconds); }
Description fields(const MobBurrowTrigger& p) {
  return describe("finite-fire-ant-swarm", p.radius, {p.trigger, {}, {}});
}
Description fields(const MobBurrowCleared& p) { return describe("swarm-cleared", p.released); }
Description fields(const MobDash& p) {
  if (const auto* windup = std::get_if<MobDash::Windup>(&p.motion)) {
    return describe("dash", windup->seconds);
  }
  return describe("shell-impulse", std::get<MobDash::ShellImpulse>(p.motion).speed);
}
Description fields(const MobTeleport&) { return describe("teleport"); }
Description fields(const MobTeleportWarning& p) {
  return describe("predicted-destination", p.windup_seconds);
}
Description fields(const MobDisengage& p) { return describe("out-of-sight", p.distance_beyond_range); }
Description fields(const MobHoneyImmune& p) { return describe("cumulative-exposure", p.exposure_seconds); }
Description fields(const MobUndead& p) {
  return describe(p.trigger == MobUndead::Trigger::fatal_damage ? "fatal-damage" : "pharaoh-summon",
                  p.seconds, p.source);
}
Description fields(const MobUndeadExpired&) { return describe("undead-expired"); }
Description fields(const MobTombOpen& p) { return describe("tomb-shell", p.seconds); }
Description fields(const MobKnockbackBurst& p) { return describe("bubble-death", p.reach); }
Description fields(const MobExplode& p) { return describe("death", p.radius); }
Description fields(const CarryAcquired&) { return describe("garbage"); }
Description fields(const CarryLost& p) { return describe("garbage", p.flee_seconds); }
Description fields(const Swallowed&) { return describe("swallow", 1); }
Description fields(const Provoked& p) { return describe(p.forced ? "forced" : "aura", p.radius, p.source); }
Description fields(const GroundPetal& p) { return describe(petal_sid(p.petal), p.radius); }
Description fields(const GroundPetalExpired&) { return describe("lifetime"); }
Description fields(const ProjectileLaunched& p) { return describe("petal-launch", p.damage, p.source); }
Description fields(const ProjectileHit&) { return describe("projectile-contact"); }
Description fields(const ProjectileExpired&) { return describe("lifetime"); }
Description fields(const WebLaunched& p) { return describe("petal-web", p.speed); }
Description fields(const PetalAnchor&) { return describe("ankh"); }
Description fields(const PetalBurrow& p) { return describe("shovel", p.seconds); }
Description fields(const PetalPropel& p) { return describe("bubble", p.speed); }
Description fields(const PetalHeal& p) { return describe("", p.healing); }
Description fields(const PetalShield& p) { return describe("shell", p.shield, {p.recipient, {}, {}}); }
Description fields(const PetalSummon& p) { return describe(mob_sid(p.mob), 1); }
Description fields(const PetalSplit& p) { return describe("coral", p.depth); }
Description fields(const PetalExplode& p) {
  return describe(p.method == PetalExplode::Method::broccoli ? "broccoli" : "explode", p.projectiles);
}
Description fields(const PetalOnDeath& p) { return describe(petal_sid(p.petal)); }
Description fields(const PetalBroken& p) { return describe(label(p.cause)); }
Description fields(const PetalRecharged&) { return describe("reload"); }
Description fields(const PetalDisabled& p) { return describe("psionic", static_cast<double>(p.slot)); }
Description fields(const ChampionGrant& p) { return describe("champion-crown", p.count); }
Description fields(const SecondChance& p) { return describe("fatal-damage", p.seconds, p.source); }
Description fields(const BandageUndead& p) { return describe("fatal-damage", p.seconds, p.source); }
Description fields(const ManaGrant& p) { return describe("orb", p.gained); }
Description fields(const ManaBlocked& p) { return describe(label(p.use), p.cost); }
Description fields(const ManaSpent& p) { return describe(label(p.use), p.cost); }

template <typename T>
  requires std::is_empty_v<T>
Description fields(const T&) { return {}; }
}  // namespace

std::string_view world_event_name(const WorldEvent& event) {
  return std::visit([](const auto& data) { return std::decay_t<decltype(data)>::name; }, event.payload);
}

WorldEventDescription describe_world_event(const WorldEvent& event) {
  return std::visit([&](const auto& data) {
    using Payload = std::decay_t<decltype(data)>;
    if constexpr (std::is_same_v<Payload, event::TotemStack>) {
      return describe("mob-last-hit", data.stacks, {data.defeated_mob, data.owner, event.life});
    } else if constexpr (std::is_same_v<Payload, event::Mimic>) {
      return describe(data.copied == Petal::mimic ? "inactive" : "copied", 0,
                      {{}, data.owner, event.life});
    } else return fields(data);
  }, event.payload);
}

}  // namespace florr::world
