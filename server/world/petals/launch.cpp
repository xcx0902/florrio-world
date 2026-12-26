#include "world/world_instance.hpp"

#include "world/petals/action.hpp"
#include "world/combat_math.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

namespace {
core::Vec2 advance_pearl_leash(core::Vec2 position, core::Vec2 owner, core::Vec2 follow_target,
                               core::Vec2& velocity, double dt, double radius_padding = 0) {
  // Jungle-2 fits a 1.4 units/ms outward impulse inside 200. Outside 1000
  // it instead uses the shared spring's saturated .035 units/ms^2 toward
  // the rotating orbit target, followed by the same .992/ms drag.
  // Keep the original 15--45 ms samples exact; normalize other caller step
  // sizes around 30 ms so a host's tick rate cannot multiply the leash force.
  const bool normalized = dt < .015 || dt > .045;
  const auto count = normalized ? std::max(1, static_cast<int>(std::ceil(dt / .03))) : 1;
  const double seconds = dt / count;
  const double impulse = 1.4 * (normalized ? seconds / .03 : 1.0);
  const double damping = std::pow(limits::spring_damping_per_ms, seconds * 1000);
  const double inner_radius = 200 + radius_padding;
  const double outer_radius = 1000 + radius_padding;
  for (int index = 0; index < count; ++index) {
    const auto offset = position - owner;
    const double distance = offset.length();
    const auto outward = core::normalized_or(offset, {1, 0}, 1e-9);
    if (distance < inner_radius) {
      velocity += outward * impulse;
    } else if (distance > outer_radius) {
      velocity += core::normalized_or(follow_target - position, {-outward.x, -outward.y}, 1e-9) *
                  (35 * seconds);
    }
    position += velocity * (limits::spring_integral_ms * (1 - damping));
    velocity = velocity * damping;
  }
  return position;
}

}  // namespace

void WorldInstance::launch_petal(PetalAction& action) {
  auto& slot = action.slot;
  const auto& behavior_value = action.behavior;
  auto* body = action.body;
  auto* value = action.value;
  const auto* player = action.player;
  if (slot.kind == Petal::pearl) {
    if (player->attack && slot.active_seconds + 1e-9 >= slot.activation_seconds) {
      // This remains the equipped native type-32 petal, with the same
      // HP and handle. Dropping it never starts a projectile TTL/reload.
      if (slot.placed != slot.entity) {
        slot.placed = slot.entity;
        record(event::PearlDeployed{}, slot.entity, slot.owner_life, body->position);
      }
      // A deployed Pearl's far leash follows a rotating target.
      // Jungle-2 measures radius 215 for this owner. Interpreting
      // that as neutral + range bonuses is a numerical reconstruction;
      // the recording does not expose the owner's talent allocation.
      const auto follow_target =
          action.orbit_target + core::Vec2{std::cos(slot.phase), std::sin(slot.phase)} *
                                    (action.talents.reach + action.life_stats.attack_range_bonus);
      body->position = advance_pearl_leash(body->position, action.anchor_profile->previous_position,
                                           follow_target, value->orbit_velocity, action.dt,
                                           action.anchor_profile->radius - player_radius);
    } else {
      if (slot.placed == slot.entity) {
        slot.placed = {};
        record(event::PearlReturn{}, slot.entity, slot.owner_life, body->position);
      }
      action.advance_orbit();
    }
    return;
  }
  const bool missile = slot.kind == Petal::missile || slot.kind == Petal::magic_missile ||
                       slot.kind == Petal::mecha_missile;
  const bool carrot = slot.kind == Petal::carrot;
  const bool radial_projectile = missile || carrot;
  if (radial_projectile) {
    const auto facing_center = slot.kind == Petal::magic_missile
                                   ? action.anchor_body->position
                                   : action.anchor_profile->previous_position;
    body->facing = core::normalized_or(body->position - facing_center,
                                       {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
  }
  if (!action.ready()) {
    action.advance_orbit();
    return;
  }
  auto aim = radial_projectile
                 ? body->facing
                 : core::Vec2{std::cos(player->aimAngle), std::sin(player->aimAngle)};
  const double speed = behavior_value.param("speed", combat_rules_.projectile_speed);
  const double lifetime = behavior_value.param("lifetime", combat_rules_.projectile_lifetime);
  const double launch_impulse = behavior_value.param(
      "launchImpulse", slot.kind == Petal::mecha_missile ? 1000 : 2000);
  // Missile auto-aim: prefer the closest hostile target inside the forward cone
  // and lead moving targets with Hornet-style quadratic intercept prediction.
  const double aim_range = behavior_value.param("aimRange", 1000);
  if (missile && slot.kind != Petal::mecha_missile) {
    double best = std::numeric_limits<double>::max();
    core::Vec2 best_aim = aim;
    bool found{};
    const double cone = behavior_value.param("aimCone", 0.9);
    const double prediction_speed =
        slot.kind == Petal::missile
            ? std::max(speed, speed + std::max(0.0, launch_impulse - speed) / 7.0)
            : speed;
    const auto anchor = action.owner && action.owner->alive ? action.owner->position : body->position;
    action.pass.targets.query(
        core::aabb_around(body->position, aim_range + action.pass.targets.maximum_radius()),
        action.pass.nearby_targets);
    for (const auto candidate : action.pass.nearby_targets) {
      const auto* other = store_.find_slot(candidate);
      if (!other || !other->alive) {
        continue;
      }
      const auto* target_profile = profile(other->id);
      if (!target_profile || other->id == player->body || other->id == slot.entity ||
          target_profile->health <= 0 || target_profile->invisible ||
          target_profile->status.burrow_until > elapsed_ || mob_underground(other->id) ||
          (target_profile->kind != EntityKind::mob &&
           target_profile->kind != EntityKind::player)) {
        continue;
      }
      const bool hostile_target =
          is_hostile_mob_body(*target_profile) ||
          action.pass.interactions.pvp_target(player->account, *target_profile);
      if (!hostile_target) {
        continue;
      }
      const auto offset = other->position - body->position;
      const double edge_distance = std::max(0.0, offset.length() - target_profile->radius);
      if (edge_distance >= aim_range) {
        continue;
      }
      const double owner_distance =
          std::max(0.0, (other->position - anchor).length() - target_profile->radius);
      if (owner_distance >= best) {
        continue;
      }
      const auto direct = core::normalized_or(offset, aim, 1e-9);
      if (std::acos(std::clamp(direct.dot(aim), -1.0, 1.0)) > cone) {
        continue;
      }
      core::Vec2 target_velocity{};
      if (target_profile->kind == EntityKind::mob) {
        if (const auto* brain = mob_brains_.find(other->id)) {
          target_velocity = brain->movement_velocity + target_profile->knockback;
        } else {
          target_velocity = target_profile->velocity + target_profile->knockback;
        }
      } else if (action.dt > 1e-9) {
        target_velocity =
            (other->position - target_profile->previous_position) * (1.0 / action.dt);
      }
      auto aim_position = other->position;
      if (prediction_speed > 1e-9 && target_velocity.squared_length() > 1e-9) {
        const double a = target_velocity.squared_length() - prediction_speed * prediction_speed;
        const double b = 2.0 * offset.dot(target_velocity);
        const double c = offset.squared_length();
        double intercept = 0;
        if (std::abs(a) < 1e-9) {
          if (b < -1e-9) {
            intercept = -c / b;
          }
        } else if (const double discriminant = b * b - 4.0 * a * c; discriminant >= 0) {
          const double first = (-b - std::sqrt(discriminant)) / (2.0 * a);
          const double second = (-b + std::sqrt(discriminant)) / (2.0 * a);
          if (first > 0) {
            intercept = first;
          }
          if (second > 0 && (intercept == 0 || second < intercept)) {
            intercept = second;
          }
        }
        aim_position += target_velocity * std::min(intercept, lifetime);
      }
      const auto desired = core::normalized_or(aim_position - body->position, direct, 1e-9);
      best = owner_distance;
      best_aim = desired.dot(aim) > 0 ? desired : direct;
      found = true;
    }
    if (found) {
      aim = best_aim;
    }
  }
  const double poison_dps = rarity_attribute(
      action.rules, "poison_per_second", rarity_attribute(action.rules, "poison", 0));
  const double poison_seconds =
      poison_dps > 0 ? rarity_attribute(action.rules, "poison_duration_seconds", 3.0) : 0;
  if (radial_projectile) {
    const auto launched = slot.entity;
    const bool recorded_flight =
        slot.kind == Petal::missile || slot.kind == Petal::mecha_missile || carrot;
    auto launch_velocity = value->orbit_velocity;
    if (recorded_flight) {
      // The launch interval still applies the orbit spring's force,
      // then the projectile integrator advances this same body once.
      (void)advance_orbit_spring(body->position, action.orbit_target, launch_velocity, action.dt);
      launch_velocity = launch_velocity * (1000 / std::pow(.992, action.dt * 1000));
    }
    value->kind = EntityKind::projectile;
    value->orbit = false;
    value->orbit_velocity = {};
    value->velocity = aim * speed;
    value->projectile_heading = aim;
    value->projectile_age = 0;
    if (recorded_flight) {
      value->velocity = launch_velocity + aim * launch_impulse;
      if (slot.kind == Petal::missile || carrot) {
        value->projectile_cruise_speed = speed;
        value->petal_projectile_inertia = value->velocity - aim * speed;
      } else {
        value->petal_projectile_acceleration = behavior_value.param("acceleration", 4000);
      }
    }
    value->lifetime = lifetime;
    value->damage = slot.damage * action.life_stats.damage_multiplier;
    value->bounces = static_cast<int>(behavior_value.param("bounces", 0));
    value->effect_radius = behavior_value.param("homingRange", 500);
    value->projectile_source = player->body;
    body->facing = aim;
    record(event::ProjectileLaunched{value->damage, {launched, player->account, slot.owner_life}},
           launched, slot.owner_life, body->position);
    action.detach();
    slot.active_seconds = 0;
    return;
  }
  if (behavior_value.ability == PetalAbility::multi_projectile && slot.copies > 1) {
    // Each orbiting copy launches outward along its own cluster direction.
    const auto launched = slot.entity;
    const double angle =
        slot.phase + tau * static_cast<double>(slot.copy_index) / static_cast<double>(slot.copies);
    const core::Vec2 direction{std::cos(angle), std::sin(angle)};
    value->kind = EntityKind::projectile;
    value->orbit = false;
    value->orbit_velocity = {};
    value->velocity = direction * speed;
    value->projectile_heading = direction;
    value->projectile_age = 0;
    value->lifetime = behavior_value.param("lifetime", combat_rules_.projectile_lifetime);
    value->damage = slot.damage * action.life_stats.damage_multiplier;
    value->bounces = static_cast<int>(behavior_value.param("bounces", 0));
    value->piercing = behavior_value.param("pierce", 0) > 0;
    value->chain_bounces = static_cast<int>(behavior_value.param("chain", 0));
    value->chain_damage = value->damage;
    value->poison_on_hit = poison_dps;
    value->poison_seconds = poison_seconds;
    value->homing = behavior_value.param("homing", 0) > 0;
    value->effect_radius = behavior_value.param("homingRange", 500);
    value->projectile_source = player->body;
    body->facing = direction;
    record(event::ProjectileLaunched{value->damage, {launched, player->account, slot.owner_life}},
           launched, slot.owner_life, body->position);
    action.detach();
    slot.active_seconds = 0;
    return;
  }
  const int count = behavior_value.ability == PetalAbility::multi_projectile
                        ? static_cast<int>(petal_copies(slot.owner_life, slot.kind, slot.rarity,
                                                        slot.loadout_slot))
                        : 1;
  const double spread = count > 1 ? tau / static_cast<double>(count) : 0;
  const double base_angle = std::atan2(aim.y, aim.x);
  for (int index = 0; index < count; ++index) {
    const double angle = base_angle + spread * static_cast<double>(index);
    const core::Vec2 direction{std::cos(angle), std::sin(angle)};
    const auto projectile = spawn_effect_petal(
        slot.kind, slot.rarity, slot.name, body->position, slot.radius, direction * speed,
        behavior_value.param("lifetime", combat_rules_.projectile_lifetime), slot.owner_life,
        player->account);
    auto& projectile_profile = profiles_.at(projectile);
    projectile_profile.health = value->health;
    projectile_profile.max_health = value->max_health;
    projectile_profile.damage = slot.damage * action.life_stats.damage_multiplier;
    projectile_profile.bounces = static_cast<int>(behavior_value.param("bounces", 0));
    projectile_profile.piercing = behavior_value.param("pierce", 0) > 0;
    projectile_profile.chain_bounces = static_cast<int>(behavior_value.param("chain", 0));
    projectile_profile.chain_damage = projectile_profile.damage;
    projectile_profile.poison_on_hit = poison_dps;
    projectile_profile.poison_seconds = poison_seconds;
    projectile_profile.homing = behavior_value.param("homing", 0) > 0;
    projectile_profile.effect_radius = behavior_value.param("homingRange", 500);
    if (store_.find(projectile)) {
      store_.find(projectile)->facing = direction;
    }
    record(event::ProjectileLaunched{projectile_profile.damage,
             {slot.entity, player->account, slot.owner_life}},
           projectile, slot.owner_life, body->position);
  }
  consume_petal(action, PetalBreakCause::petal_launch);
}

void WorldInstance::corrupt_summoned_beetles(core::LifeId life) {
  // Follow only this flower's bounded Egg summon lists. The mutation keeps the
  // existing body, lifetime and exported Egg combat stats intact.
  for (const auto index : petal_indices(life)) {
    const auto& slot = petal_slots_[index];
    if (slot.kind != Petal::beetle_egg) continue;
    for (const auto entity : slot.summons) {
      auto* value = profile(entity);
      if (!value || value->mob != Mob::beetle || value->owner_life != life || value->health <= 0) {
        continue;
      }
      value->mob = Mob::beetle_hel;
      auto& brain = mob_brains_[entity];
      brain.behavior = &behavior(Mob::beetle_hel);
      brain.teleport_timer = elapsed_ + 2;
    }
  }
}

void WorldInstance::summon_from_petal(PetalAction& action) {
  auto& slot = action.slot;
  const auto& behavior_value = action.behavior;
  const auto* player = action.player;
  auto* owner = action.owner;
  if (!action.ready()) {
    action.advance_orbit();
    return;
  }
  if (slot.kind == Petal::champion_crown) {
    return;
  }
  if (behavior_value.summon_kind != Mob::none) {
    const auto summon_kind = behavior_value.summon_kind == Mob::beetle &&
                                     action.pass.interactions.corrupted(slot.owner_life)
                                 ? Mob::beetle_hel
                                 : behavior_value.summon_kind;
    const bool continuous = slot.kind == Petal::stick || slot.kind == Petal::magic_stick;
    const bool magic = slot.kind == Petal::magic_stick;
    // The native crown spawn payload explicitly names Mythic Mummy Beetles,
    // including the Unique crown; its own tier does not select the summon tier.
    const auto summon_rarity = slot.kind == Petal::pharaoh_crown ? Rarity::mythic : slot.rarity;
    if (continuous) {
      action.advance_orbit();
    }
    if (magic) {
      const auto alive = std::ranges::count_if(slot.summons, [&](core::EntityId entity) {
        const auto* mob = profile(entity);
        return mob && mob->health > 0;
      });
      if (alive >= static_cast<long>(behavior_value.param("maxSummons", 20)) ||
          mana_[slot.owner_life] + 1e-9 < rarity_attribute(action.rules, "spawn_mana_cost", 0)) {
        return;
      }
    }
    // Desert: one allied Sandstorm every 5 s, each alive for 20 s. The
    // exported count of four is the steady-state population of one Stick,
    // not a four-mob volley followed by a reload.
    const int count =
        continuous ? 1 : std::max(1, static_cast<int>(behavior_value.param("count", 1)));
    for (int index = 0; index < count; ++index) {
      auto radius_scale = summoned_mob_radius_scale(behavior_value.summon_kind, summon_rarity);
      if (slot.kind == Petal::pharaoh_crown && summon_kind == Mob::beetle_mummy) {
        radius_scale *= 1.5;
      }
      core::EntityId summoned;
      core::Vec2 spawn_position{};
      if (continuous) {
        const auto& definition = mob_definition(summon_kind);
        if (!definition.rarities[summon_rarity] || store_.size() >= maximum_entities) {
          continue;
        }
        const double radius = sample_mob_radius(summon_kind, summon_rarity, radius_scale);
        const double clearance = GardenMap::mob_wall_radius(radius);
        const auto terrain_clear = [&](core::Vec2 candidate) {
          return candidate.finite() && !map_->mob_blocked(candidate, radius) &&
                 map_->reachable(candidate, clearance);
        };
        const auto desired = action.body ? action.body->position : owner->position;
        std::optional<core::Vec2> placed;
        if (terrain_clear(desired)) {
          placed = desired;
        } else {
          // Sandstorms phase through flowers, mobs, Moon, Wax and each other.
          // Only clamp against map walls/safe zones when the orbiting Stick
          // pokes outside mob-reachable terrain.
          const auto anchor = action.pass.orbit_anchors.find(slot.owner_life);
          const auto* moon =
              anchor != action.pass.orbit_anchors.end() ? store_.find(anchor->second) : nullptr;
          for (const auto origin : {moon ? std::optional(moon->position) : std::nullopt,
                                    std::optional(owner->position)}) {
            if (!origin || !terrain_clear(*origin)) {
              continue;
            }
            const auto resolved = map_->resolve_mob_move(*origin, desired - *origin, radius);
            if (terrain_clear(resolved)) {
              placed = resolved;
              break;
            }
          }
          if (!placed) {
            const auto& bounds = map_->bounds();
            if (bounds.max_x - bounds.min_x >= clearance * 2 &&
                bounds.max_y - bounds.min_y >= clearance * 2) {
              const core::Vec2 clamped{
                  std::clamp(desired.x, bounds.min_x + clearance, bounds.max_x - clearance),
                  std::clamp(desired.y, bounds.min_y + clearance, bounds.max_y - clearance)};
              const double stride = std::max(1.0, clearance);
              for (unsigned ring = 0; ring <= 8 && !placed; ++ring) {
                const unsigned samples = ring == 0 ? 1 : 16 * ring;
                for (unsigned sample = 0; sample < samples; ++sample) {
                  const double probe_angle = tau * sample / samples;
                  const auto candidate =
                      clamped +
                      core::Vec2{std::cos(probe_angle), std::sin(probe_angle)} * (stride * ring);
                  if (terrain_clear(candidate)) {
                    placed = candidate;
                    break;
                  }
                }
              }
            }
            if (!placed) {
              const core::QuadTree terrain_only(map_->bounds());
              placed = free_near(desired, radius, {}, &terrain_only, false);
            }
          }
        }
        if (!placed) {
          continue;
        }
        spawn_position = *placed;
        summoned = spawn_mob_with_radius(summon_kind, summon_rarity, spawn_position, radius);
      } else {
        const double angle = tau * static_cast<double>(index) / static_cast<double>(count);
        spawn_position = owner->position + core::Vec2{std::cos(angle), std::sin(angle)} * 60;
        summoned = spawn_mob_near(summon_kind, summon_rarity, spawn_position, radius_scale);
        if (summoned.valid()) {
          if (const auto* summoned_body = store_.find(summoned)) {
            spawn_position = summoned_body->position;
          }
        }
      }
      if (!summoned.valid()) {
        continue;
      }
      if (magic && !spend_mana(slot, rarity_attribute(action.rules, "spawn_mana_cost", 0),
                               ManaUse::sandstorm_spawn)) {
        erase_entity(summoned);
        continue;
      }
      if (continuous) {
        mob_brains_[summoned].hatch_time = elapsed_;
      }
      auto& summoned_profile = profiles_.at(summoned);
      summoned_profile.petal = slot.kind;
      summoned_profile.owner = player->account;
      summoned_profile.owner_life = slot.owner_life;
      summoned_profile.max_health =
          rarity_attribute(action.rules, "mob_health", summoned_profile.max_health);
      summoned_profile.damage =
          rarity_attribute(action.rules, "mob_damage", summoned_profile.damage);
      summoned_profile.max_health *= action.talents.summoner;
      summoned_profile.health = summoned_profile.max_health;
      if (const double duration = rarity_attribute(action.rules, "duration", 0); duration > 0) {
        summoned_profile.lifetime = elapsed_ + duration;
        if (slot.kind == Petal::pharaoh_crown) {
          // The English Crown wiki specifies born-Undead Mummy Beetles. Reuse
          // the native Mummy state without waiting for a first lethal hit.
          summoned_profile.health = 1;
          summoned_profile.status.undead_duration = duration;
          summoned_profile.status.undead_until = summoned_profile.lifetime;
          mob_brains_[summoned].undead_until = summoned_profile.lifetime;
        }
      }
      slot.summons.push_back(summoned);
      record(event::PetalSummon{summon_kind}, summoned, slot.owner_life, spawn_position);
    }
    if (continuous) {
      slot.active_seconds = std::max(0.0, slot.active_seconds - slot.activation_seconds);
      return;
    }
  }
  consume_petal(action, PetalBreakCause::petal_summon);
}

}  // namespace florr::world
