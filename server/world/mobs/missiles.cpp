#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

core::EntityId WorldInstance::spawn_mob_projectile(core::EntityId source, const EntityProfile& mob,
                                                   const MobAbility& ability, core::Vec2 direction,
                                                   core::EntityId reuse, bool barrage) {
  const auto* source_body = store_.find(source);
  const bool mantis_pea = mob.mob == Mob::mantis && ability.kind == MobAbilityKind::pea;
  const bool hel_wasp = mob.mob == Mob::wasp_hel;
  // Desert, Factory and Jungle-2 resolve the muzzle from the previous transform.
  const bool previous_origin =
      barrage || mantis_pea || hel_wasp || mob.mob == Mob::scorpion || mob.mob == Mob::wasp_mecha;
  const auto origin =
      previous_origin || !source_body ? mob.previous_position : source_body->position;
  if (store_.size() >= maximum_entities && !profile(reuse)) {
    return {};
  }
  const auto& definition = mob_definition(mob.mob);
  const auto rarity = barrage ? *rarity_from_client(client_rarity(mob.rarity) - 1) : mob.rarity;
  const auto& rules = definition.rarities[rarity];
  const char* damage_key = ability.kind == MobAbilityKind::dandelion_missile ? "dandelion_damage"
                           : ability.kind == MobAbilityKind::pea             ? "mantis_pea_damage"
                           : ability.kind == MobAbilityKind::pearl           ? "pearl_damage"
                                                                             : "missile_damage";
  const char* health_key = ability.kind == MobAbilityKind::dandelion_missile ? "dandelion_health"
                           : ability.kind == MobAbilityKind::pea             ? "mantis_pea_health"
                           : ability.kind == MobAbilityKind::pearl           ? "pearl_health"
                                                                             : "missile_health";
  const double attribute_damage = rarity_attribute(rules, damage_key, mob.damage);
  const double damage = ability.damage > 0 ? ability.damage : attribute_damage;
  const double speed = ability.speed > 0 ? ability.speed : default_missile_speed;
  const int count = barrage ? 1 : std::max(1, ability.count);
  const double spread = count > 1 ? tau / static_cast<double>(count) : 0;
  const double base_angle = std::atan2(direction.y, direction.x);
  core::EntityId first;
  Petal visual = Petal::missile;
  switch (ability.kind) {
    case MobAbilityKind::pea:
      visual = Petal::peas;
      break;
    case MobAbilityKind::pollen:
      visual = Petal::pollen;
      break;
    case MobAbilityKind::pearl:
      visual = Petal::pearl;
      break;
    case MobAbilityKind::dandelion_missile:
      visual = Petal::dandelion;
      break;
    case MobAbilityKind::poison_missile:
      visual = Petal::iris;
      break;
    default:
      visual = Petal::missile;
      break;
  }
  for (int index = 0; index < count; ++index) {
    auto existing = index == 0 ? reuse : core::EntityId{};
    if (hel_wasp) {
      const auto* brain = mob_brains_.find(source);
      if (!brain || static_cast<std::size_t>(index) >= brain->shotgun_projectiles.size()) break;
      existing = brain->shotgun_projectiles[static_cast<std::size_t>(index)];
      // Destroying a tooth's mounted missile removes it from this volley.
      if (!profile(existing)) continue;
    }
    if (store_.size() >= maximum_entities && !profile(existing)) {
      break;
    }
    const auto* mounted = profile(existing);
    const double angle = hel_wasp && mounted
                             ? base_angle + std::atan2(mounted->projectile_heading.y,
                                                       mounted->projectile_heading.x)
                             : base_angle + spread * static_cast<double>(index);
    const core::Vec2 aim{std::cos(angle), std::sin(angle)};
    const auto position = mantis_pea ? origin : origin + aim * (mob.radius + 6);
    const double radius =
        mob.mob == Mob::wasp_mecha
            ? radius_for_rarity(definition.simulation_radius * 11 / 30, rarity)
            : radius_for_rarity(ability.radius > 0 ? ability.radius : 9, rarity);
    const auto entity =
        profile(existing)
            ? existing
            : spawn_effect_petal(visual, rarity, definition.name, position, radius, aim * speed,
                                 default_missile_lifetime, mob.owner_life, mob.owner);
    if (!entity.valid()) {
      break;
    }
    if (!first.valid()) {
      first = entity;
    }
    auto& projectile = profiles_.at(entity);
    if (entity == existing) {
      const double offset = mob.mob == Mob::scorpion
                                ? -mob.radius * 0.2875
                                : mob.radius * 1.2 + projectile.radius;
      store_.find(entity)->position = hel_wasp
          ? origin + core::rotate(projectile.projectile_offset, base_angle) : origin + aim * offset;
      refresh_entity_query(entity);
      projectile.previous_position = store_.find(entity)->position;
      projectile.projectile_attached = false;
      projectile.velocity = aim * speed;
      projectile.lifetime = default_missile_lifetime;
    }
    projectile.projectile_source = source;
    if (mob.mob == Mob::hornet) {
      projectile.native_projectile_type = 2;
    }
    if (mob.mob == Mob::scorpion) {
      projectile.native_projectile_type = 3;
    }
    if (mob.mob == Mob::dandelion) {
      projectile.native_projectile_type = 1;
    }
    if (mob.mob == Mob::mantis) {
      projectile.native_projectile_type = 6;
    }
    if (mob.mob == Mob::wasp) {
      projectile.native_projectile_type = 7;
    }
    if (hel_wasp) projectile.native_projectile_type = 9;
    if (mob.mob == Mob::wasp_mecha) {
      projectile.native_projectile_type = 11;
      const auto& behavior = catalog_->mob_behavior(mob.mob);
      projectile.velocity = aim * behavior.mechanic("missileLaunchSpeed");
      projectile.petal_projectile_acceleration = behavior.mechanic("missileAcceleration");
      if (const auto* brain = mob_brains_.find(source)) {
        projectile.attraction_target = brain->target;
      }
    }
    if (mob.mob == Mob::shell) {
      projectile.native_projectile_type = 8;
    }
    projectile.projectile_heading = aim;
    if (ability.kind == MobAbilityKind::curved_missile) {
      const auto& behavior = catalog_->mob_behavior(mob.mob);
      // Jungle/Jungle-2 resolve a one-radian curve whose clock starts while
      // the missile is mounted. Larger Wasps have proportionally slower waves.
      projectile.projectile_curve_amplitude = behavior.mechanic("missileCurveAmplitude", 1);
      const double source_radius = barrage
                                       ? radius_for_rarity(definition.simulation_radius, rarity)
                                       : mob.radius;
      projectile.projectile_curve_frequency = behavior.mechanic("missileCurveFrequency", 10) *
                                              definition.simulation_radius / source_radius;
      projectile.projectile_curve_phase =
          projectile.projectile_age * projectile.projectile_curve_frequency;
    }
    projectile.projectile_age = 0;
    if (mob.mob == Mob::hornet || mob.mob == Mob::scorpion || mob.mob == Mob::wasp) {
      const auto& behavior = catalog_->mob_behavior(mob.mob);
      const double launch_speed = behavior.mechanic("missileLaunchSpeed", speed);
      projectile.velocity = aim * launch_speed;
      projectile.projectile_cruise_speed = speed;
      projectile.projectile_speed_response = behavior.mechanic("missileSpeedResponse", 0);
      if (mob.mob == Mob::wasp) {
        projectile.petal_projectile_inertia = aim * (launch_speed - speed);
      }
    }
    if (mantis_pea) {
      const auto& behavior = catalog_->mob_behavior(mob.mob);
      projectile.velocity = aim * behavior.mechanic("peaLaunchSpeed", speed);
      projectile.projectile_cruise_speed = speed;
      projectile.projectile_speed_response = behavior.mechanic("peaSpeedResponse", 0);
    }
    projectile.damage = damage;
    projectile.hostile = !mob.owner.valid();
    if (entity != existing) {
      projectile.health = projectile.max_health = rarity_attribute(rules, health_key, 1);
    }
    projectile.homing = ability.homing;
    projectile.chain_bounces = ability.bounces;
    projectile.chain_damage = damage;
    if (ability.poison) {
      projectile.poison_on_hit = rarity_attribute(rules, "missile_poison_per_second", damage * 0.5);
      projectile.poison_seconds = rarity_attribute(rules, "missile_poison_duration_seconds", 3.0);
      // Poison groups are keyed by the attacking species as well as its owner.
      projectile.mob = mob.mob;
    }
    if (ability.kind == MobAbilityKind::pea) {
      projectile.armor_debuff_on_hit = std::abs(rarity_attribute(rules, "armor_debuff", 4.0));
      projectile.armor_debuff_seconds = 10.0;
      projectile.armor_debuff_stacks = true;
    }
    if (ability.kind == MobAbilityKind::dandelion_missile) {
      projectile.heal_reduction_on_hit = 0.20;
      projectile.heal_reduction_seconds = 30.0;
    }
    // Hel Wasp's exported missile attributes already contain the half-stat
    // multiplier relative to ordinary Wasp; do not apply it twice.
    if (store_.find(entity)) {
      store_.find(entity)->facing = aim;
    }
  }
  record(event::MobAttack{ability.kind, damage}, source, mob.owner_life, origin);
  return first;
}

void WorldInstance::initialize_mounted_missile(core::EntityId entity, EntityProfile& mob,
                                               MobBrain& brain) {
  if (mob.mob == Mob::wasp_hel) {
    static constexpr std::array<core::Vec2, 5> mounts{
        core::Vec2{24, 18}, {20, 12}, {16, 2}, {18, -9}, {24, -16}};
    static constexpr std::array<double, 5> angles{.1, -.4, .2, -.1, .3};
    const auto* body = store_.find(entity);
    if (!body) return;
    const auto origin = body->position;
    const double angle = std::atan2(body->facing.y, body->facing.x);
    const double scale = mob.radius / 30;
    const auto& rules = mob_definition(mob.mob).rarities[mob.rarity];
    for (std::size_t tooth = 0; tooth < mounts.size(); ++tooth) {
      auto& handle = brain.shotgun_projectiles[tooth];
      if (handle.valid() && !profile(handle)) {
        handle = {};
        brain.shotgun_ready[tooth] = elapsed_ + brain.behavior->mechanic("missileReloadDelay", .55);
      }
      if (profile(handle) || elapsed_ < brain.shotgun_ready[tooth] ||
          store_.size() >= maximum_entities) continue;
      const auto offset = mounts[tooth] * scale;
      const auto position = origin + core::rotate(offset, angle);
      handle = spawn_effect_petal(Petal::missile, mob.rarity, mob.name, position, 4 * scale, {},
                                  default_missile_lifetime, mob.owner_life, mob.owner);
      if (!handle.valid()) continue;
      auto& missile = profiles_.at(handle);
      missile.projectile_source = entity;
      missile.native_projectile_type = 9;
      missile.projectile_attached = true;
      missile.projectile_offset = offset;
      const double local_angle = angles[tooth] +
          (rng_.unit(core::RngStream::ecology) * 2 - 1) *
              brain.behavior->mechanic("missileFanJitterRadians", .1);
      missile.projectile_heading = {std::cos(local_angle), std::sin(local_angle)};
      missile.hostile = !mob.owner.valid();
      missile.health = missile.max_health = rarity_attribute(rules, "missile_health", 1);
      missile.damage = rarity_attribute(rules, "missile_damage", 0);
      store_.find(handle)->facing = core::rotate(missile.projectile_heading, angle);
    }
    return;
  }
  const bool scorpion = mob.mob == Mob::scorpion;
  if (brain.mounted_projectile.valid() && !profile(brain.mounted_projectile)) {
    brain.mounted_projectile = {};
    brain.shot_release_at = 0;
    brain.mounted_projectile_ready =
        elapsed_ + brain.behavior->mechanic("missileReloadDelay", 0.55);
    // Common--Epic Scorpions get one physical tail missile, including when
    // the flower destroys it while it is still attached.
    if (scorpion && mob.rarity < Rarity::legendary) {
      brain.fired_projectiles = 1;
    }
  }
  if (scorpion && mob.rarity < Rarity::legendary && brain.fired_projectiles > 0) {
    return;
  }
  if (profile(brain.mounted_projectile) || elapsed_ < brain.mounted_projectile_ready ||
      store_.size() >= maximum_entities) {
    return;
  }
  brain.mounted_projectile = spawn_mounted_missile(entity, mob, mob.rarity);
}

core::EntityId WorldInstance::spawn_mounted_missile(core::EntityId entity,
                                                   const EntityProfile& mob, Rarity rarity,
                                                   bool barrage) {
  const bool scorpion = mob.mob == Mob::scorpion;
  const auto* body = store_.find(entity);
  if (!body || store_.size() >= maximum_entities) {
    return {};
  }
  const auto facing = core::normalized_or(body->facing, {1, 0}, 1e-9);
  // A new Hornet/Wasp missile starts near its abdomen. The next native transform
  // update extends the same handle to the tail; the client interpolates it.
  const double offset =
      mob.radius * (scorpion                                         ? 0.2875
                    : barrage || mob.mob == Mob::hornet || mob.mob == Mob::wasp ? 2.0 / 3.0
                                                                     : 47.0 / 30.0);
  const auto position = body->position - facing * offset;
  const double radius = barrage
                            ? radius_for_rarity(mob_definition(mob.mob).simulation_radius * 11 / 30,
                                                rarity)
                            : mob.radius * (scorpion ? 0.1 : 11.0 / 30.0);
  const auto missile = spawn_effect_petal(Petal::missile, rarity, mob.name, position, radius, {},
                                          default_missile_lifetime, mob.owner_life, mob.owner);
  if (!missile.valid()) {
    return {};
  }
  auto& value = profiles_.at(missile);
  value.projectile_source = entity;
  value.native_projectile_type = scorpion                     ? 3
                                 : mob.mob == Mob::hornet     ? 2
                                 : mob.mob == Mob::wasp_mecha ? 11
                                                              : 7;
  value.projectile_attached = true;
  value.projectile_offset = {-offset, 0};
  value.hostile = !mob.owner.valid();
  const auto& rules = mob_definition(mob.mob).rarities[rarity];
  if (rules) {
    if (const auto health = rules->attributes.find("missile_health");
        health != rules->attributes.end()) {
      value.health = value.max_health = health->second;
    }
  }
  store_.find(missile)->facing = facing * -1;
  return missile;
}

void WorldInstance::initialize_dandelion_missiles(core::EntityId entity, EntityProfile& mob,
                                                  MobBrain& brain) {
  if (brain.dandelion_seeded) {
    return;
  }
  brain.dandelion_seeded = true;
  const auto* source = brain.behavior->ability(MobAbilityKind::dandelion_missile);
  if (!source) {
    return;
  }
  const auto* body = store_.find(entity);
  if (!body) {
    return;
  }
  const auto origin = body->position;
  const double rotation = std::atan2(body->facing.y, body->facing.x);
  const auto& rules = mob_definition(mob.mob).rarities[mob.rarity];
  // Captured Garden plants carry ten native type-1 entities at 36-degree
  // intervals. Current field44 attaches their local transforms to the mob.
  // Factory enlarged the plant body while keeping the seed geometry unchanged.
  const double seed_scale = mob.radius / mob_definition(mob.mob).simulation_radius;
  const int budget =
      std::clamp(static_cast<int>(brain.behavior->mechanic("missileCount", 10)), 1, 128);
  for (int index = 0; index < budget && store_.size() < maximum_entities; ++index) {
    const double angle = tau * index / budget;
    const core::Vec2 offset = core::Vec2{std::cos(angle), std::sin(angle)} * (54 * seed_scale);
    const auto seed = spawn_effect_petal(Petal::dandelion, mob.rarity, mob.name,
                                         origin + core::rotate(offset, rotation), 10.8 * seed_scale,
                                         {}, default_missile_lifetime, mob.owner_life, mob.owner);
    auto& projectile = profiles_.at(seed);
    projectile.projectile_source = entity;
    projectile.native_projectile_type = 1;
    projectile.projectile_attached = true;
    projectile.projectile_offset = offset;
    projectile.damage = source->damage > 0
                            ? source->damage
                            : rarity_attribute(rules, "dandelion_damage", mob.damage);
    projectile.health = projectile.max_health = rarity_attribute(rules, "dandelion_health", 1);
    projectile.heal_reduction_on_hit = 0.20;
    projectile.heal_reduction_seconds = 30.0;
    store_.find(seed)->facing = core::rotate({std::cos(angle), std::sin(angle)}, rotation);
    brain.dandelion_seeds.push_back(seed);
  }
}

void WorldInstance::release_dandelion_missiles(core::EntityId entity, EntityProfile& mob,
                                               MobBrain& brain, bool all) {
  initialize_dandelion_missiles(entity, mob, brain);
  const auto* source = brain.behavior->ability(MobAbilityKind::dandelion_missile);
  const auto* body = store_.find(entity);
  if (!source || !body) {
    return;
  }
  const auto origin = body->position;
  const double rotation = std::atan2(body->facing.y, body->facing.x);
  const double speed = source->speed > 0 ? source->speed : default_missile_speed;
  const auto budget = static_cast<int>(brain.dandelion_seeds.size());
  // Garden-AntHole 971807..971862 starts at local slot zero and advances 36
  // degrees, independently of the target's direction. Destroyed slots are
  // skipped within the same firing interval.
  while (brain.fired_projectiles < budget) {
    const auto seed = brain.dandelion_seeds[static_cast<std::size_t>(brain.fired_projectiles++)];
    auto* projectile = profile(seed);
    auto* seed_body = store_.find(seed);
    if (!projectile || !seed_body || projectile->health <= 0 || !projectile->projectile_attached) {
      continue;  // Destroyed seeds never regrow or return in the death volley.
    }
    seed_body->position = origin + core::rotate(projectile->projectile_offset, rotation);
    refresh_entity_query(seed);
    const auto aim = core::normalized_or(seed_body->position - origin, {1, 0}, 1e-9);
    seed_body->facing = aim;
    projectile->previous_position = seed_body->position;
    projectile->projectile_attached = false;
    projectile->velocity = aim * brain.behavior->mechanic("missileLaunchSpeed", speed);
    projectile->projectile_cruise_speed = speed;
    projectile->projectile_speed_response = brain.behavior->mechanic("missileSpeedResponse", 0);
    projectile->lifetime = default_missile_lifetime;
    record(event::MobAttack{MobAbilityKind::dandelion_missile, projectile->damage},
           entity, mob.owner_life, origin);
    if (!all) {
      break;
    }
  }
}

}  // namespace florr::world
