#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/interactions.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

namespace {
constexpr double default_attack_interval = 2.0;
}  // namespace

// Sample the target once for all abilities in a tick, including bursts whose
// first shot changes the attacker's position or spawns another entity.
struct WorldInstance::MobAttack {
  WorldInstance& world;
  core::EntityId entity;
  EntityProfile& mob;
  MobBrain& brain;
  MobPlacementIndex& placement;
  double dt;
  core::Vec2 origin;
  core::LifeId life;
  core::EntityId target_id;
  core::Vec2 target_position;
  core::Vec2 target_velocity;
  double distance;
  bool has_target;
  const MobBehavior& behavior{*brain.behavior};
  std::vector<std::size_t> nearby{};

  void use_abilities();
  bool shooter_special();
  const sim::Body* active_body(const sim::PlayerRecord& player) const;
  void damage_per_second(core::EntityId victim, double rate, DamageKind kind, DamageCause cause);
  void hit_player(core::EntityId victim, double damage, DamageKind kind, DamageCause cause);
  void fire_missiles(const MobAbility& ability, double range);
  void recoil(core::Vec2 aim, double impulse = -1);
  void lightning(const MobAbility& ability, double range);
  void laser(const MobAbility& ability, double range);
  void ground_petal(const MobAbility& ability);
  void web_trail(const MobAbility& ability);
  void aura(const MobAbility& ability);
  void summon(const MobAbility& ability, double range);
  void psionic(const MobAbility& ability);
  void swallow(const MobAbility& ability);
  void sandstorm_pull();
};

void WorldInstance::update_mob_attack(core::EntityId entity, EntityProfile& mob, MobBrain& brain,
                                      MobPlacementIndex& placement, double dt) {
  const auto& value = *brain.behavior;
  const auto* body = store_.find(entity);
  if (!body) {
    return;
  }
  const auto origin = body->position;
  const auto life = body->life;
  const auto* target = brain.target.valid() ? store_.find(brain.target) : nullptr;
  const bool has_target = target != nullptr;
  const auto target_id = has_target ? target->id : core::EntityId{};
  const auto target_position = has_target ? target->position : core::Vec2{};
  const double distance = has_target ? (target_position - origin).length() : 0;
  core::Vec2 target_velocity;
  if (has_target && brain.sampled_target == target_id && elapsed_ > brain.target_sample_time) {
    target_velocity = (target_position - brain.sampled_target_position) *
                      (1.0 / (elapsed_ - brain.target_sample_time));
  }
  brain.sampled_target = target_id;
  brain.sampled_target_position = target_position;
  brain.target_sample_time = elapsed_;
  if (mob.mob == Mob::ant_hole || mob.mob == Mob::fire_ant_burrow || mob.mob == Mob::garbage) {
    mob_summon(entity, mob, brain, &placement);
    return;
  }
  if (mob.mob == Mob::dandelion) {
    // Damage starts one autonomous, finite spiral. Losing the provoking flower
    // or moving outside an arbitrary shot range must not interrupt it.
    const auto* seed = value.ability(MobAbilityKind::dandelion_missile);
    if (seed && brain.dandelion_firing && elapsed_ + 1e-9 >= brain.attack_timer &&
        brain.fired_projectiles < static_cast<int>(brain.dandelion_seeds.size())) {
      release_dandelion_missiles(entity, mob, brain, false);
      brain.attack_timer = elapsed_ + (seed->interval_seconds > 0 ? seed->interval_seconds : 0.2);
    }
    return;
  }

  MobAttack attack{*this,     entity, mob,       brain,           placement,       dt,
                   origin,    life,   target_id, target_position, target_velocity, distance,
                   has_target};
  if (attack.shooter_special()) return;
  const bool spider_special = mob.mob == Mob::spider || mob.mob == Mob::spider_mecha ||
                              mob.mob == Mob::spider_hel;
  if (mob.rarity >= Rarity::super && spider_special) {
    if (has_target && brain.special_until <= 0 && elapsed_ >= brain.special_cooldown) {
      brain.special_started = elapsed_ + value.mechanic("specialWindupSeconds", 0.3);
      brain.special_until =
          brain.special_started + value.mechanic("specialSpinSeconds", 1.5);
      brain.special_cooldown = brain.special_until + value.mechanic("specialIntervalSeconds", 8.0);
      brain.shot_release_at = 0;
      brain.movement_velocity = {};
      record(event::MobSpecialStart{mob.mob}, entity, mob.owner_life, origin);
    }
    if (brain.special_until > 0) {
      if (elapsed_ < brain.special_until) {
        return;
      }
      if (spider_special) {
        const auto kind = mob.mob == Mob::spider_mecha ? Petal::electric_web : Petal::web;
        const auto* rules = definition_for_rarity(kind, mob.rarity);
        const double damage = rarity_attribute(rules, "damage_per_second_lightning", 0);
        const auto patch =
            spawn_ground_petal(kind, mob.rarity, origin, value.mechanic("giantWebRadius", 500),
                               value.mechanic("giantWebLifetime", 10), damage);
        if (auto* web = profile(patch)) {
          web->hostile = !mob.owner.valid();
          web->owner = mob.owner;
          web->owner_life = mob.owner_life;
          web->native_web = true;
          web->projectile_source = entity;
        }
        record(event::MobGiantWeb{value.mechanic("giantWebRadius", 500)},
               entity, mob.owner_life, origin);
      }
      brain.special_until = 0;
      brain.attack_timer = elapsed_ + 0.5;
    }
  }

  if (mob.mob == Mob::sandstorm && mob.rarity >= Rarity::super && !mob.owner.valid()) {
    attack.sandstorm_pull();
  }
  attack.use_abilities();
}

bool WorldInstance::MobAttack::shooter_special() {
  if (mob.rarity < Rarity::super || !has_shooter_specials(mob.mob)) return false;
  if (brain.shooter_special == ShooterSpecial::none && has_target &&
      brain.shot_release_at <= 0 && world.elapsed_ + 1e-9 >= brain.shot_recovery_until) {
    if (world.elapsed_ + 1e-9 >= brain.special_cooldown &&
        world.profile(brain.mounted_projectile)) {
      brain.shooter_special = ShooterSpecial::spin;
      brain.special_started = world.elapsed_ + behavior.mechanic("specialWindupSeconds", 2);
      brain.special_until = brain.special_started + behavior.mechanic("specialSpinSeconds", 5);
      const double minimum = behavior.mechanic("specialIntervalSeconds", 10);
      const double maximum = behavior.mechanic("specialIntervalMaxSeconds", 15);
      brain.special_cooldown = brain.special_until + minimum +
          world.rng_.unit(core::RngStream::ecology) * std::max(0.0, maximum - minimum);
      world.record(event::MobSpecialStart{mob.mob}, entity, mob.owner_life, origin);
    } else if (world.elapsed_ + 1e-9 >= brain.summon_timer) {
      const auto* summon = behavior.ability(MobAbilityKind::summon);
      if (summon && summon->active_for(mob.rarity)) {
        brain.summon_timer = world.elapsed_ + std::max(1.0, summon->interval_seconds);
        // Bound bookkeeping by living children, rather than retaining every
        // handle ever spawned by a mother that can survive indefinitely.
        std::erase_if(brain.summons, [&](core::EntityId child) {
          const auto* value = world.profile(child);
          return !value || value->health <= 0;
        });
        if (brain.summons.size() <
            static_cast<std::size_t>(behavior.mechanic("maxSummons", 2))) {
          brain.shooter_special = ShooterSpecial::summon;
          brain.special_started = world.elapsed_ + behavior.mechanic("summonWindupSeconds", .8);
          brain.special_until = brain.special_started;
          world.record(event::MobSummonWindup{behavior.mechanic("summonWindupSeconds", .8)},
                       entity, mob.owner_life, origin);
        }
      }
    }
    if (brain.shooter_special != ShooterSpecial::none) {
      brain.shot_release_at = brain.shot_recovery_until = 0;
      brain.movement_velocity = {};
    }
  }
  if (brain.shooter_special == ShooterSpecial::none) return false;
  if (world.elapsed_ + 1e-9 < brain.special_started) return true;
  if (brain.shooter_special == ShooterSpecial::summon) {
    world.mob_summon(entity, mob, brain, &placement);
  } else {
    // Both recordings create one extra, short-mounted lower-rarity missile
    // per simulation tick. The next tick releases that handle from the rear.
    // The mother's ordinary mounted missile remains independently attached.
    const auto* missile = behavior.ability(mob.mob == Mob::wasp_mecha
                                              ? MobAbilityKind::homing_missile
                                          : mob.mob == Mob::wasp ? MobAbilityKind::curved_missile
                                                                 : MobAbilityKind::missile);
    if (missile) {
      const auto rarity = *rarity_from_client(client_rarity(mob.rarity) - 1);
      if (world.profile(brain.special_projectile)) {
        const auto aim = world.store_.find(entity)->facing * -1;
        world.spawn_mob_projectile(entity, mob, *missile, aim, brain.special_projectile, true);
        // The measured impulses span 400--480. A uniform distribution is a
        // reconstruction choice; the recordings do not recover the RNG law.
        recoil(aim, behavior.mechanic("specialRecoil", 400) *
                        (1 + behavior.mechanic("specialRecoilVariation", .2) *
                                 world.rng_.unit(core::RngStream::ecology)));
      }
      brain.special_projectile = {};
      if (world.elapsed_ + 1e-9 < brain.special_until) {
        brain.special_projectile = world.spawn_mounted_missile(entity, mob, rarity, true);
        return true;
      }
    }
  }
  brain.shooter_special = ShooterSpecial::none;
  brain.special_until = 0;
  brain.attack_timer = world.elapsed_ + .5;
  return true;
}

void WorldInstance::MobAttack::use_abilities() {
  for (const auto& ability : behavior.abilities) {
    if (!ability.active_for(mob.rarity)) {
      continue;
    }
    double range = ability.range > 0 ? ability.range : 620;
    switch (ability.kind) {
      case MobAbilityKind::missile:
      case MobAbilityKind::curved_missile:
      case MobAbilityKind::homing_missile:
      case MobAbilityKind::shotgun_missile:
      case MobAbilityKind::poison_missile:
      case MobAbilityKind::pea:
      case MobAbilityKind::dandelion_missile:
        if (behavior.mechanic("missileRangeIncludesRadii", 0) != 0) {
          const auto* target_profile = world.profile(target_id);
          range += mob.radius + (target_profile ? target_profile->radius : 0);
        }
        fire_missiles(ability, range);
        break;
      case MobAbilityKind::lightning_chain:
        lightning(ability, range);
        break;
      case MobAbilityKind::laser:
        laser(ability, range);
        break;
      case MobAbilityKind::pollen:
      case MobAbilityKind::pearl:
        ground_petal(ability);
        break;
      case MobAbilityKind::web_trail:
      case MobAbilityKind::electric_web_trail:
        web_trail(ability);
        break;
      case MobAbilityKind::poison_aura:
      case MobAbilityKind::radiation_aura:
        aura(ability);
        break;
      case MobAbilityKind::summon:
        summon(ability, range);
        break;
      case MobAbilityKind::psionic:
        psionic(ability);
        break;
      case MobAbilityKind::swallow:
        swallow(ability);
        break;
      case MobAbilityKind::undead_revive:
      case MobAbilityKind::explode_on_death:
      case MobAbilityKind::lifesteal:
      case MobAbilityKind::contact:
      case MobAbilityKind::poison_contact:
      case MobAbilityKind::dash:
      case MobAbilityKind::lightning_contact:
        break;
    }
  }
}

const sim::Body* WorldInstance::MobAttack::active_body(const sim::PlayerRecord& player) const {
  return player.phase == sim::PlayerPhase::alive ? world.store_.find(player.body) : nullptr;
}

void WorldInstance::MobAttack::damage_per_second(core::EntityId victim, double rate,
                                                 DamageKind kind, DamageCause cause) {
  DamageEvent event;
  event.target = victim;
  event.attacker = entity;
  event.owner = mob.owner;
  event.attacker_life = mob.owner_life.valid() ? mob.owner_life : life;
  event.amount = -rate * dt;
  event.interval_seconds = dt;
  event.kind = kind;
  event.cause = cause;
  world.apply_damage(event);
}

void WorldInstance::MobAttack::hit_player(core::EntityId victim, double damage, DamageKind kind,
                                          DamageCause cause) {
  DamageEvent event;
  event.target = victim;
  event.attacker = entity;
  event.attacker_life = life;
  event.amount = -damage;
  event.kind = kind;
  event.cause = cause;
  world.apply_damage(event);
}

void WorldInstance::MobAttack::fire_missiles(const MobAbility& ability, double range) {
  if (mob.mob == Mob::scorpion && mob.rarity < Rarity::legendary && brain.fired_projectiles > 0) {
    return;
  }
  const bool rear_shooter =
      mob.mob == Mob::hornet || mob.mob == Mob::wasp || mob.mob == Mob::wasp_mecha;
  const bool winding_up = brain.shot_release_at > 0;
  const bool mantis_burst = mob.mob == Mob::mantis && ability.kind == MobAbilityKind::pea;
  // Published type-6 launches continue through the retained-lock band,
  // including a third pea near 971 centre units. No separate 620-unit
  // firing boundary is supported; target validity/retention gates it.
  if (!winding_up && (!has_target || (!mantis_burst && distance > range))) {
    if (ability.kind == MobAbilityKind::pea) {
      brain.burst_shots = 0;
    }
    return;
  }
  if (winding_up && world.elapsed_ + 1e-9 < brain.shot_release_at) {
    return;
  }
  if (mantis_burst) {
    if (!winding_up) {
      const double ready = brain.burst_shots == 0 ? brain.attack_timer : brain.burst_timer;
      if (world.elapsed_ + 1e-9 < ready) {
        return;
      }
      if (brain.burst_shots == 0) {
        brain.attack_timer = world.elapsed_ + ability.interval_seconds;
      }
      const double lead = distance / (ability.speed > 0 ? ability.speed : 600);
      const double sign = brain.burst_shots == 1 ? 1 : brain.burst_shots == 2 ? -1 : 0;
      brain.shot_direction = core::normalized_or(
          target_position + target_velocity * (sign * lead) - origin, {1, 0}, 1e-9);
      world.store_.find(entity)->facing = brain.shot_direction;
      const double windup = behavior.mechanic("missileWindupSeconds");
      brain.shot_release_at = world.elapsed_ + windup;
      brain.burst_timer = world.elapsed_ + behavior.mechanic("peaBurstSpacingSeconds");
      brain.shot_recovery_until = brain.burst_timer;
      world.record(event::MobShotWindup{Mob::mantis, windup}, entity, mob.owner_life, origin);
      return;
    }
    auto shot = ability;
    shot.count = 1;
    if (world.spawn_mob_projectile(entity, mob, shot, brain.shot_direction).valid()) {
      recoil(brain.shot_direction);
    }
    brain.shot_release_at = 0;
    if (++brain.burst_shots >= ability.count) {
      brain.burst_shots = 0;
    }
    return;
  }
  if (!winding_up && world.elapsed_ < brain.attack_timer) {
    return;
  }
  auto aim_position = target_position;
  if (!winding_up && (mob.mob == Mob::hornet || mob.mob == Mob::wasp || mob.mob == Mob::scorpion) &&
      mob.rarity >= Rarity::epic) {
    const double shot_speed = behavior.mechanic(
        "missilePredictionSpeed", ability.speed > 0 ? ability.speed : default_missile_speed);
    // The recorded Hornet locks this intercept when it turns, before the
    // 0.3s windup. Its fitted prediction speed differs from cruise speed.
    const auto offset = target_position - origin;
    const double a = target_velocity.squared_length() - shot_speed * shot_speed;
    const double b = 2 * offset.dot(target_velocity);
    const double c = offset.squared_length();
    double intercept = 0;
    if (std::abs(a) < 1e-9) {
      if (b < -1e-9) {
        intercept = -c / b;
      }
    } else if (const double discriminant = b * b - 4 * a * c; discriminant >= 0) {
      const double first = (-b - std::sqrt(discriminant)) / (2 * a);
      const double second = (-b + std::sqrt(discriminant)) / (2 * a);
      if (first > 0) {
        intercept = first;
      }
      if (second > 0 && (intercept == 0 || second < intercept)) {
        intercept = second;
      }
    }
    aim_position += target_velocity * std::min(intercept, default_missile_lifetime);
  }
  auto aim =
      winding_up ? brain.shot_direction : core::normalized_or(aim_position - origin, {1, 0}, 1e-9);
  if (!winding_up && mob.mob == Mob::wasp_mecha) {
    // Factory type 11 departs at either side of the line of sight.
    aim = core::rotate(aim, world.rng_.unit(core::RngStream::ecology) < .5 ? -tau / 6 : tau / 6);
  }
  auto ability_value = ability;
  if (ability_value.count <= 1 && ability.kind == MobAbilityKind::shotgun_missile) {
    ability_value.count = 5;
  }
  const bool hel_wasp = mob.mob == Mob::wasp_hel;
  const bool mounted = rear_shooter || hel_wasp || mob.mob == Mob::scorpion;
  if (mounted && (hel_wasp ? std::ranges::none_of(brain.shotgun_projectiles,
                                  [&](auto shot) { return world.profile(shot) != nullptr; })
                          : !world.profile(brain.mounted_projectile))) {
    brain.shot_release_at = 0;
    return;
  }
  if (mounted) {
    world.store_.find(entity)->facing = rear_shooter ? aim * -1 : aim;
  }
  const double windup = mounted ? behavior.mechanic("missileWindupSeconds", hel_wasp ? 0 : .3) : 0;
  if (!winding_up && windup > 0) {
    brain.shot_direction = aim;
    brain.shot_release_at = world.elapsed_ + windup;
    brain.shot_recovery_until = world.elapsed_ + behavior.mechanic("missileHoldSeconds", 0.5);
    world.record(event::MobShotWindup{mob.mob, windup}, entity, mob.owner_life, origin);
    return;
  }
  world.spawn_mob_projectile(entity, mob, ability_value, aim,
                             mounted ? brain.mounted_projectile : core::EntityId{});
  brain.shot_release_at = 0;
  if (mounted) {
    if (hel_wasp) {
      brain.shotgun_projectiles.fill({});
      brain.shotgun_ready.fill(world.elapsed_ + behavior.mechanic("missileReloadDelay", .55));
    }
    brain.mounted_projectile = {};
    brain.mounted_projectile_ready = world.elapsed_ + behavior.mechanic("missileReloadDelay", 0.55);
    ++brain.fired_projectiles;
  }
  double interval =
      ability.interval_seconds > 0 ? ability.interval_seconds : default_attack_interval;
  if (mounted) {
    recoil(aim);
    if (mob.mob != Mob::scorpion && mob.rarity >= Rarity::legendary) {
      interval *= behavior.mechanic("fastFireIntervalScale", 0.65);
    }
    static constexpr std::array<MobParameters::Key, rarity_count> interval_keys{
        "missileIntervalRarity0", "missileIntervalRarity1", "missileIntervalRarity2",
        "missileIntervalRarity3", "missileIntervalRarity4", "missileIntervalRarity5",
        "missileIntervalRarity6", "missileIntervalRarity7", "missileIntervalRarity8",
        "missileIntervalRarity9"};
    interval = behavior.mechanic(interval_keys.at(client_rarity(mob.rarity)), interval);
  }
  // Per-rarity recording fits describe release-to-release periods.
  brain.attack_timer = world.elapsed_ + std::max(0.0, interval - windup);
}

void WorldInstance::MobAttack::recoil(core::Vec2 aim, double impulse) {
  if (impulse < 0) impulse = behavior.mechanic("missileRecoil", 140);
  if (impulse <= 0) {
    return;
  }
  // The general knockback pass has already run. The release frame includes
  // the new impulse's travel, with only the residual velocity carried over.
  const auto kick = aim * -impulse;
  const double retention = std::pow(.992, dt * 1000);
  auto* source = world.store_.find(entity);
  const auto before = source->position;
  source->position =
      world.map_->resolve_mob_move(before, kick * (.125 * (1 - retention)), mob.radius);
  world.refresh_entity_query(entity);
  mob.knockback_displacement += source->position - before;
  mob.knockback += kick * retention;
}

void WorldInstance::MobAttack::lightning(const MobAbility& ability, double range) {
  if (mob.mob == Mob::firefly || mob.mob == Mob::firefly_magic) {
    return;
  }
  if (mob.mob == Mob::jellyfish && !has_target) {
    return;
  }
  if (world.elapsed_ + 1e-9 < brain.lightning_timer) {
    return;
  }
  const auto& rules = world.mob_definition(mob.mob).rarities[mob.rarity];
  const double damage =
      ability.damage > 0 ? ability.damage : rarity_attribute(rules, "lightning", mob.damage);
  const int bounces = ability.bounces > 0 ? ability.bounces
                                          : static_cast<int>(rarity_attribute(rules, "bounces", 3));
  world.spawn_lightning(entity, mob.owner, life, origin, damage, std::max(1, bounces),
                        range > 0 ? range : 360, 0.35);
  brain.lightning_timer = world.elapsed_ + std::max(0.6, ability.interval_seconds);
}

void WorldInstance::MobAttack::laser(const MobAbility& ability, double range) {
  if (mob.mob == Mob::crab_mecha) {
    if (!has_target) {
      return;
    }
    const auto& rules = world.mob_definition(mob.mob).rarities[mob.rarity];
    const double per_second =
        ability.damage > 0 ? ability.damage
                           : rarity_attribute(rules, "damage_per_second_lightning", mob.damage);
    const double beam_range = behavior.mechanic("laserBaseRange", 350) +
                              mob.radius * behavior.mechanic("laserRangePerRadius", 12.0 / 7.0);
    const auto heading = core::normalized_or(target_position - origin, {1, 0}, 1e-9);
    world.store_.find(entity)->facing = heading;
    const auto end = origin + heading * beam_range;
    const InteractionRules interactions(world);
    const auto source = AttackSource::owned_or_wild(mob.owner);
    const double half_width = behavior.mechanic("laserHalfWidth", 42);
    world.entity_query_->query(
        {std::min(origin.x, end.x) - half_width, std::min(origin.y, end.y) - half_width,
         std::max(origin.x, end.x) + half_width, std::max(origin.y, end.y) + half_width},
        nearby);
    for (const auto slot : nearby) {
      const auto* other = world.store_.find_slot(slot);
      if (!other) {
        continue;
      }
      const auto* victim = world.profile(other->id);
      if (!victim || !other->alive || victim->health <= 0 ||
          !interactions.can_target(source, *victim, InteractionRules::Attack::mob_laser)) {
        continue;
      }
      const auto offset = other->position - origin;
      const double along = std::clamp(offset.dot(heading), 0.0, beam_range);
      const double radius = victim->radius + half_width;
      if ((offset - heading * along).squared_length() > radius * radius) {
        continue;
      }
      damage_per_second(other->id, per_second, DamageKind::lightning, DamageCause::laser);
    }
    world.record(event::MobLaser{0}, entity, life, end);
    return;
  }
  if (!has_target || distance > range || world.elapsed_ < brain.lightning_timer) {
    return;
  }
  const auto& rules = world.mob_definition(mob.mob).rarities[mob.rarity];
  const double damage =
      ability.damage > 0 ? ability.damage : rarity_attribute(rules, "damage_lightning", mob.damage);
  const auto heading = core::normalized_or(target_position - origin, {1, 0}, 1e-9);
  const auto end = origin + heading * range;
  for (const auto& [account, player] : world.players_.records()) {
    (void)account;
    const auto* player_body = active_body(player);
    if (!player_body) {
      continue;
    }
    const auto to_player = player_body->position - origin;
    const double along = to_player.dot(heading);
    if (along < 0 || along > range) {
      continue;
    }
    const double off = std::abs(to_player.x * heading.y - to_player.y * heading.x);
    if (off > 42 + player_radius) {
      continue;
    }
    hit_player(player.body, damage, DamageKind::lightning, DamageCause::laser);
  }
  world.record(event::MobLaser{damage}, entity, life, end);
  brain.lightning_timer = world.elapsed_ + std::max(0.8, ability.interval_seconds);
}

void WorldInstance::MobAttack::ground_petal(const MobAbility& ability) {
  if (world.store_.size() >= maximum_entities) {
    return;
  }
  if (ability.kind == MobAbilityKind::pearl && !has_target) {
    return;
  }
  if (world.elapsed_ < brain.trail_timer) {
    return;
  }
  const Petal kind = ability.kind == MobAbilityKind::pollen ? Petal::pollen : Petal::pearl;
  const auto& rules = world.mob_definition(mob.mob).rarities[mob.rarity];
  const char* damage_key =
      ability.kind == MobAbilityKind::pollen ? "pollen_damage" : "pearl_damage";
  const double damage = rarity_attribute(rules, damage_key, mob.damage);
  const double radius =
      ability.kind == MobAbilityKind::pollen
          ? radius_for_rarity(ability.radius > 0 ? ability.radius : 7, mob.rarity)
          : radius_for_rarity(ability.radius > 0 ? ability.radius : 11, mob.rarity);
  const double lifetime = ability.duration_seconds > 0 ? ability.duration_seconds
                          : ability.kind == MobAbilityKind::pollen ? 5 : 12;
  const auto ground = ability.kind == MobAbilityKind::pearl
      ? world.spawn_effect_petal(kind, mob.rarity, "Pearl", origin, radius, {}, lifetime,
                                mob.owner_life, mob.owner)
      : world.spawn_ground_petal(kind, mob.rarity, origin, radius, lifetime, damage);
  if (auto* ground_profile = world.profile(ground)) {
    ground_profile->damage = damage;
    ground_profile->hostile = !mob.owner.valid();
    ground_profile->owner = mob.owner;
    ground_profile->owner_life = mob.owner_life;
    if (ability.kind == MobAbilityKind::pollen && mob.mob == Mob::bumble_bee) {
      ground_profile->native_projectile_type = 5;
      ground_profile->projectile_source = entity;
    }
    if (ability.kind == MobAbilityKind::pearl && mob.mob == Mob::shell) {
      ground_profile->native_projectile_type = 8;
      ground_profile->projectile_source = entity;
    }
    const char* health_key =
        ability.kind == MobAbilityKind::pollen ? "pollen_health" : "pearl_health";
    if (rules && rules->attributes.count(health_key) > 0) {
      ground_profile->health = ground_profile->max_health = rules->attributes.at(health_key);
    }
  }
  const double interval = mob.mob == Mob::bumble_bee
                              ? behavior.mechanic("pollenIntervalSeconds", 0.32)
                              : ability.interval_seconds;
  brain.trail_timer = world.elapsed_ + std::max(mob.mob == Mob::bumble_bee ? 0.05 : 1.0, interval);
}

void WorldInstance::MobAttack::web_trail(const MobAbility& ability) {
  if (mob.mob == Mob::spider_mecha && !brain.aggro) {
    return;
  }
  if (mob.mob == Mob::spider || mob.mob == Mob::spider_hel) {
    if (!brain.aggro) {
      brain.spider_weaving = false;
      return;
    }
    if (!brain.spider_weaving) {
      brain.spider_weaving = true;
      brain.trail_timer = world.elapsed_;
    }
  }
  if (world.elapsed_ < brain.trail_timer) {
    return;
  }
  if (mob.mob != Mob::spider && mob.mob != Mob::spider_hel &&
      brain.movement_velocity.squared_length() < 1) {
    return;
  }
  const Petal kind = ability.kind == MobAbilityKind::web_trail ? Petal::web : Petal::electric_web;
  const bool spider = mob.mob == Mob::spider || mob.mob == Mob::spider_mecha ||
                      mob.mob == Mob::spider_hel;
  const double radius = ability.radius > 0 ? ability.radius
                        : spider           ? mob.radius * behavior.mechanic("webRadiusScale", 0.7)
                                           : 60;
  double damage = ability.damage;
  if (kind == Petal::electric_web && damage <= 0) {
    const auto* rules = world.definition_for_rarity(kind, mob.rarity);
    if (rules) {
      const auto damage_row = rules->attributes.find("damage_per_second_lightning");
      if (damage_row != rules->attributes.end()) {
        damage = damage_row->second;
      }
    }
  }
  const auto ground = world.spawn_ground_petal(
      kind, mob.rarity, origin, radius,
      ability.duration_seconds > 0 ? ability.duration_seconds : 10, damage);
  if (auto* patch = world.profile(ground)) {
    patch->hostile = !mob.owner.valid();
    patch->owner = mob.owner;
    patch->owner_life = mob.owner_life;
    if (spider) {
      patch->native_web = true;
      patch->projectile_source = entity;
    }
  }
  const double interval =
      spider ? behavior.mechanic("webTrailIntervalSeconds", 0.6) : ability.interval_seconds;
  brain.trail_timer = world.elapsed_ + std::max(0.2, interval);
}

void WorldInstance::MobAttack::aura(const MobAbility& ability) {
  if (mob.mob == Mob::barrel) {
    if (!brain.aura_open || ability.kind != MobAbilityKind::poison_aura) {
      return;
    }
    const auto& rules = world.mob_definition(mob.mob).rarities[mob.rarity];
    const double per_second = ability.damage > 0
                                  ? ability.damage
                                  : rarity_attribute(rules, "poison_per_second", mob.damage * 0.5);
    const double radius =
        behavior.mechanic("auraRadius", behavior.mechanics.contains("auraRadiusPerRadius")
                                            ? mob.radius * behavior.mechanic("auraRadiusPerRadius")
                                        : ability.radius > 0 ? ability.radius
                                                             : 120);
    const InteractionRules interactions(world);
    const auto source = AttackSource::owned_or_wild(mob.owner);
    world.entity_query_->query(core::aabb_around(origin, radius), nearby);
    for (const auto slot : nearby) {
      const auto* other = world.store_.find_slot(slot);
      if (!other) {
        continue;
      }
      auto* victim = world.profile(other->id);
      if (!victim || !other->alive || victim->health <= 0 ||
          !interactions.can_target(source, *victim, InteractionRules::Attack::mob_aura) ||
          (other->position - origin).length() > radius + victim->radius) {
        continue;
      }
      damage_per_second(other->id, per_second, DamageKind::poison, DamageCause::poison_aura);
      if (victim->kind == EntityKind::player) {
        victim->status.barrel_radiation_until =
            std::max(victim->status.barrel_radiation_until,
                     world.elapsed_ + std::max(dt * 3.0, 0.25));
      }
    }
    return;
  }
  if (world.elapsed_ < brain.aura_timer) {
    return;
  }
  const double radius = ability.radius > 0 ? ability.radius : 120;
  const double damage = ability.damage > 0 ? ability.damage : mob.damage * 0.5;
  for (const auto& [account, player] : world.players_.records()) {
    (void)account;
    const auto* player_body = active_body(player);
    if (!player_body) {
      continue;
    }
    if ((player_body->position - origin).length() > radius + player_radius) {
      continue;
    }
    const bool poison = ability.kind == MobAbilityKind::poison_aura;
    hit_player(player.body, damage, poison ? DamageKind::poison : DamageKind::radiation,
               poison ? DamageCause::poison_aura : DamageCause::radiation_aura);
  }
  brain.aura_timer = world.elapsed_ + std::max(0.3, ability.interval_seconds);
}

void WorldInstance::MobAttack::summon(const MobAbility& ability, double range) {
  if (has_shooter_specials(mob.mob)) return;
  if (world.elapsed_ < brain.summon_timer) {
    return;
  }
  bool triggered =
      ability.trigger == MobTrigger::periodic ||
      (ability.trigger == MobTrigger::on_damage && world.elapsed_ - brain.last_damage_time < 0.2);
  if (ability.trigger == MobTrigger::player_nearby) {
    // Structures can wake on proximity without a combat target.
    for (const auto& [account, player] : world.players_.records()) {
      (void)account;
      const auto* player_body = active_body(player);
      if (player_body && (player_body->position - origin).length() < range) {
        triggered = true;
        break;
      }
    }
  }
  if (triggered) {
    world.mob_summon(entity, mob, brain, &placement);
  }
}

void WorldInstance::MobAttack::psionic(const MobAbility& ability) {
  if (world.elapsed_ < brain.aura_timer) {
    return;
  }
  const double radius = ability.radius > 0 ? ability.radius : 420;
  for (const auto& [account, player] : world.players_.records()) {
    (void)account;
    const auto* player_body = active_body(player);
    if (!player_body) {
      continue;
    }
    if ((player_body->position - origin).length() > radius || world.petals_disabled(player.life) ||
        world.psionic_slots_.contains(player.life)) {
      continue;
    }
    // Super+ Overmind targets one occupied slot. Copies share the same draw
    // and swapping petals moves the item out of the disabled slot.
    std::array<std::size_t, active_loadout_slots> candidates{};
    std::size_t count{};
    for (const auto& slot : world.petal_slots_) {
      if (slot.owner_life == player.life && slot.loadout_slot < active_loadout_slots &&
          slot.copy_index == 0 && world.petal_enabled(slot)) {
        candidates[count++] = slot.loadout_slot;
      }
    }
    if (!count) {
      continue;
    }
    const auto index = candidates[world.rng_.uniform_u64(core::RngStream::effects) % count];
    // LOCAL-CHOICE: retain the previous two-second minimum as the disable duration.
    world.psionic_slots_.emplace(player.life, DisabledSlot{index, world.elapsed_ + 2.0});
    for (auto& slot : world.petal_slots_) {
      if (slot.owner_life == player.life && slot.loadout_slot == index) {
        world.disable_slot(slot);
      }
    }
    world.recompute_player_stats(player.life);
    world.record(event::PetalDisabled{index}, {}, player.life, player_body->position);
  }
  brain.aura_timer = world.elapsed_ + std::max(3.0, ability.interval_seconds);
}

void WorldInstance::MobAttack::swallow(const MobAbility& ability) {
  if (mob.mob == Mob::worm && brain.underground) {
    return;
  }
  const auto* victim = world.profile(target_id);
  const double reach =
      ability.radius > 0 ? ability.radius : mob.radius + (victim ? victim->radius : 0);
  if (!has_target || distance > reach) {
    return;
  }
  if (world.elapsed_ < brain.attack_timer) {
    return;
  }
  DamageEvent event;
  event.target = brain.target;
  event.attacker = entity;
  event.attacker_life = life;
  event.amount = -(ability.damage > 0 ? ability.damage : mob.damage * 0.25);
  event.kind = DamageKind::poison;
  event.poison_dps = ability.poison_per_second > 0 ? ability.poison_per_second : mob.damage * 0.5;
  event.poison_seconds = 3.0;
  event.cause = DamageCause::swallowed;
  world.apply_damage(event);
  world.record(event::Swallowed{}, brain.target, life, target_position);
  brain.attack_timer = world.elapsed_ + 1.0;
}

void WorldInstance::MobAttack::sandstorm_pull() {
  const double pull_reach = mob.radius * 1.5 + 500.0;
  const double max_center_distance = mob.radius + pull_reach;
  world.entity_query_->query(core::aabb_around(origin, max_center_distance), nearby);
  for (const auto slot : nearby) {
    const auto* other = world.store_.find_slot(slot);
    if (!other || !other->alive || other->id == entity) {
      continue;
    }
    auto* victim = world.profile(other->id);
    if (!victim || victim->health <= 0 || victim->map_object != MapObjectKind::none) {
      continue;
    }
    if (victim->kind == EntityKind::player) {
      if (victim->status.burrow_until > world.elapsed_) {
        continue;
      }
    } else if (victim->kind == EntityKind::mob) {
      if (victim->mob == Mob::sandstorm || victim->mob == Mob::worm ||
          victim->mob == Mob::sponge) {
        continue;
      }
      const auto& victim_behavior = world.behavior(victim->mob);
      if (victim_behavior.idle == MobIdle::stationary ||
          victim_behavior.mechanic("immovable", 0) != 0) {
        continue;
      }
      if (const auto* victim_brain = world.mob_brains_.find(other->id);
          victim_brain && victim_brain->underground) {
        continue;
      }
    } else {
      // Petals, projectiles, drops and NPCs are unaffected by Sandstorm pull.
      continue;
    }
    const auto inward = origin - other->position;
    const double dist = inward.length();
    if (dist <= 1e-6) {
      continue;
    }
    const double gap = std::max(0.0, dist - mob.radius - victim->radius);
    if (gap >= pull_reach) {
      continue;
    }
    const double falloff = 1.0 - gap / pull_reach;
    const double base_pull_speed = 420.0 * (0.35 + 0.65 * falloff);
    const double mass_scale =
        victim->kind == EntityKind::player
            ? std::clamp((player_radius * player_radius) /
                             std::max(player_radius * player_radius,
                                      victim->radius * victim->radius),
                         0.2, 1.0)
            : std::clamp(player_radius / std::max(player_radius, victim->radius), 0.35, 1.0);
    // update_knockback damps velocity at ~8.0/s (0.992/ms, 125ms kernel).
    victim->knockback += inward * ((base_pull_speed * mass_scale * 8.0 * dt) / dist);
  }
}

}  // namespace florr::world
