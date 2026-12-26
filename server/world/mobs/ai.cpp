#include "world/world_instance.hpp"

#include "world/mobs/targets.hpp"
#include "world/combat_math.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

void WorldInstance::update_mecha_cogwheels(core::EntityId entity, EntityProfile& mob,
                                           MobBrain& brain, double dt) {
  const auto& behavior = *brain.behavior;
  const auto* rules = definition_for_rarity(Petal::cog, mob.rarity);
  const auto* body = store_.find(entity);
  if (!rules || !body) {
    return;
  }
  const auto count = static_cast<std::size_t>(
      std::clamp(static_cast<int>(behavior.mechanic("petalCountCommon", 5)) +
                     static_cast<int>(client_rarity(mob.rarity)) *
                         static_cast<int>(behavior.mechanic("petalCountPerRarity", 1)),
                 1, static_cast<int>(behavior.mechanic("petalCountMax", 10))));
  if (brain.cogwheels.empty()) {
    brain.cogwheels.resize(count);
    brain.cogwheel_reload_at.resize(count);
  }
  const auto origin = body->position;
  const double before = std::floor(brain.cogwheel_step_progress);
  brain.cogwheel_step_progress += dt / std::max(.01, behavior.mechanic("cogwheelStepSeconds", .8));
  brain.cogwheel_phase =
      std::fmod(brain.cogwheel_phase + (std::floor(brain.cogwheel_step_progress) - before) *
                                           behavior.mechanic("cogwheelStepRadians", 1),
                tau);
  const double radius = behavior.mechanic("cogwheelPetalRadius", 13);
  // The forcing point is distinct from each Cog's spring-driven position.
  const double orbit_radius = mob.radius * behavior.mechanic("cogwheelOrbitRadiusPerRadius", 1) +
                              behavior.mechanic("cogwheelOrbitOffset", 100);
  for (std::size_t index = 0; index < brain.cogwheels.size(); ++index) {
    auto cog = brain.cogwheels[index];
    if (!store_.find(cog)) {
      if (elapsed_ + 1e-9 < brain.cogwheel_reload_at[index] || store_.size() >= maximum_entities) {
        continue;
      }
      cog = spawn_entity(EntityKind::petal, petal_definition(Petal::cog).name, origin, radius,
                         rules->health.value_or(1), mob.owner, mob.owner_life);
      brain.cogwheels[index] = cog;
      auto& petal = profiles_.at(cog);
      petal.petal = Petal::cog;
      petal.rarity = mob.rarity;
      petal.damage = rules->damage.value_or(0);
      petal.hostile = !mob.owner.valid();
      petal.orbit = true;
      petal.projectile_source = entity;
      record(event::MobCogwheel{radius}, cog, mob.owner_life, origin);
    }
    auto& petal = profiles_.at(cog);
    petal.orbit_radius = orbit_radius;
    petal.orbit_phase = brain.cogwheel_phase + tau * static_cast<double>(index) /
                                                   static_cast<double>(brain.cogwheels.size());
    const auto target =
        origin +
        core::Vec2{std::cos(petal.orbit_phase), std::sin(petal.orbit_phase)} * orbit_radius;
    auto* petal_body = store_.find(cog);
    petal_body->position =
        advance_orbit_spring(petal_body->position, target, petal.orbit_velocity, dt);
    refresh_entity_query(cog);
  }
}

bool WorldInstance::MobTargets::lod_due(core::Vec2 position, std::uint32_t slot,
                                       std::uint64_t tick) const {
  // Matching low three bits runs every tier. Otherwise matching parity
  // needs only the outer view, and opposite parity needs the inner view.
  const auto phase = tick ^ slot;
  if ((phase & 7) == 0) return true;
  const bool half_rate_due = (phase & 1) == 0;
  const auto point = core::aabb_around(position, 0);
  if (!lod_grid) {
    return std::ranges::any_of(lod_views, [&](const LodView& view) {
      return (half_rate_due ? view.half_rate : view.full_rate).contains(point);
    });
  }
  return lod_grid->any(point, [&](std::uint32_t index) {
    return half_rate_due || lod_views[index].full_rate.contains(point);
  });
}

void WorldInstance::update_mobs(double dt, const TickTasks& tasks) {
  MobTargets candidates(*this);
  auto& targets = candidates.targets;
  auto& placement = candidates.placement;
  std::vector<core::EntityId> expired_summons;
  for (const auto& [entity, value] : profiles_) {
    if (value.kind == EntityKind::mob &&
        (value.owner.valid() || (value.mob == Mob::tomb && value.health <= 0)) &&
        value.lifetime > 0 &&
        elapsed_ + 1e-9 >= value.lifetime) {
      expired_summons.push_back(entity);
    }
  }
  for (const auto entity : expired_summons) {
    const auto* value = profile(entity);
    const auto* body = store_.find(entity);
    if (value && body) {
      // Keep the native death/retirement projection, without rolling wild-mob
      // drops or granting a kill for a summon whose duration simply elapsed.
      if (value->mob != Mob::tomb) {
        record(event::Death{event::Death::OtherCause::summon_expired, {}},
               entity, value->owner_life, body->position);
      }
    }
    erase_entity(entity);
  }
  std::vector<core::EntityId> hatchlings;
  for (const auto& [entity, brain] : mob_brains_) {
    if (!(brain.hatch_at > 0 && elapsed_ >= brain.hatch_at)) {
      continue;
    }
    const auto* value = profile(entity);
    if (value && value->health > 0) {
      hatchlings.push_back(entity);
    }
  }
  for (const auto egg : hatchlings) {
    hatch_ant_egg(egg, &placement);
  }
  collect_mob_targets(candidates);
  // Only the geometric visibility test is independent. A preceding mob can
  // move a follower or spawn a replacement, so validate its position on use.
  struct LodSample {
    core::Vec2 position;
    std::uint32_t generation{};
    bool due{};
  };
  std::vector<LodSample> lod;
  if (tasks.dispatch && candidates.lod_grid && mob_brains_.slot_count() >= 1024) {
    lod.resize(mob_brains_.slot_count());
    tasks.for_each(lod.size(), 256, [&](std::size_t slot) {
      const auto* body = store_.find_slot(slot);
      if (!body || !mob_brains_.find(body->id)) return;
      lod[slot] = {body->position, body->id.generation,
                   candidates.lod_due(body->position, body->id.slot, tick_)};
    });
  }
  const auto due = [&](const sim::Body& body) {
    if (body.id.slot < lod.size()) {
      const auto& sample = lod[body.id.slot];
      if (sample.generation == body.id.generation && sample.position.x == body.position.x &&
          sample.position.y == body.position.y) {
        return sample.due;
      }
    }
    return candidates.lod_due(body.position, body.id.slot, tick_);
  };
  std::vector<std::vector<core::EntityId>> segments;
  for (auto& [entity, mob] : profiles_) {
    if (mob.kind != EntityKind::mob || mob.map_object != MapObjectKind::none || mob.health <= 0) {
      continue;
    }
    auto* body = store_.find(entity);
    if (!body || !body->alive) {
      continue;
    }

    if (mob.mob == Mob::gambler && elapsed_ >= mob.npc_next_chat) update_npc_chat(entity);
    auto& brain = mob_brains_[entity];
    if (brain.segment_index && brain.leader.valid()) {
      // Recycled slots can put the tail before its head. Resolve links in
      // chain order after the heads (including newly promoted heads) move.
      if (segments.size() <= brain.segment_index) {
        segments.resize(brain.segment_index + 1);
      }
      segments[brain.segment_index].push_back(entity);
      continue;
    }
    if (!brain.behavior) {
      brain.behavior = &catalog_->mob_behavior(mob.mob);
      brain.underground = mob.mob == Mob::worm;
      if (brain.underground) {
        brain.burrow_until = elapsed_ + brain.behavior->mechanic("burrowSeconds", 2.0);
      }
      brain.home = body->position;
      brain.wander_direction = {1, 0};
      if (mob.mob == Mob::starfish) {
        // Ocean-2 keeps the same spin direction across successive attacks.
        brain.strafe_direction = rng_.unit(core::RngStream::ecology) < .5 ? -1 : 1;
      }
      brain.wander_until = elapsed_ + brain.behavior->mechanic("wanderMinSeconds", 1.0);
      brain.attack_timer = elapsed_ + brain.behavior->mechanic("firstAttackDelay", 0.6);
      brain.lightning_timer = elapsed_ + 1.0;
      brain.summon_timer =
          elapsed_ +
          (mob.mob == Mob::garbage ? brain.behavior->mechanic("flySpawnIntervalSeconds", 10) : 1.0);
      brain.trail_timer = elapsed_ + 0.5;
      brain.aura_timer = elapsed_ + 1.0;
      brain.teleport_timer = elapsed_ + 2.0;
      brain.dash_cooldown = elapsed_ + 2.0;
      brain.special_cooldown = elapsed_ + brain.behavior->mechanic("specialIntervalSeconds", 8.0);
      if (mob.rarity >= Rarity::super && has_shooter_specials(mob.mob)) {
        brain.summon_timer = elapsed_ + 5;
        const double minimum = brain.behavior->mechanic("specialIntervalSeconds", 10);
        const double maximum = brain.behavior->mechanic("specialIntervalMaxSeconds", 15);
        brain.special_cooldown = elapsed_ + minimum +
            rng_.unit(core::RngStream::ecology) * std::max(0.0, maximum - minimum);
      }
      brain.follow_distance = mob.radius * 2.2;
    }
    if (brain.hatch_time == elapsed_) {
      continue;
    }

    // Combat timers and follower chains (including the Centipede burial
    // wave) need every tick. Other mobs integrate skipped time on their slot.
    const bool full_rate = brain.target.valid() || brain.provoked || brain.teleport_at > 0 ||
                           brain.shooter_special != ShooterSpecial::none ||
                           brain.flee_until > elapsed_ || brain.leader.valid() ||
                           (mob.mob == Mob::centipede_desert && brain.underground) ||
                           (mob.mob == Mob::worm && (brain.surface_at > 0 || !brain.underground)) ||
                           (mob.mob == Mob::sandstorm && mob.rarity >= Rarity::super &&
                            !mob.owner.valid()) ||
                           mob.status.undead(elapsed_) || mob.mob == Mob::beetle_pharaoh;
    if (!full_rate && !due(*body)) {
      brain.lod_pending_dt += dt;
      continue;
    }
    const double mob_dt = brain.lod_pending_dt + dt;
    brain.lod_pending_dt = 0;
    const auto& value = *brain.behavior;
    if (mob.mob == Mob::digger) {
      brain.defensive =
          mob.health < mob.max_health * value.mechanic("defensiveHealthFraction", .05);
      DamageEvent decay;
      decay.target = entity;
      decay.amount = -mob.max_health * mob_dt / value.mechanic("lifespanSeconds", 180);
      decay.kind = DamageKind::true_damage;
      decay.cause = DamageCause::digger_decay;
      apply_damage(decay);
    }
    if (mob.mob == Mob::moth && brain.last_damage_time > 0 &&
        elapsed_ - brain.last_damage_time <= mob_dt + 1e-9) {
      brain.fled = true;
    }
    const bool was_defensive = brain.defensive;
    if (mob.mob == Mob::starfish) {
      const double fraction = mob.max_health > 0 ? mob.health / mob.max_health : 1;
      if (mob.status.heal_reduction >= 1 || fraction >= 1) {
        brain.defensive = false;
      } else if (fraction < value.mechanic("defensiveHealthFraction", 0.5)) {
        brain.defensive = true;
      }
      if (brain.defensive) {
        DamageEvent heal;
        heal.target = entity;
        heal.amount = mob.max_health *
                      value.mechanic("regenPercentMaxHealthPerSecond", 100.0 / 3) / 100 * mob_dt;
        heal.cause = DamageCause::starfish_regeneration;
        apply_damage(heal);
      }
    }
    if (mob.mob == Mob::shell &&
        elapsed_ - brain.last_damage_time >= value.mechanic("shieldRegenDelay", 5)) {
      // Ocean-2 526145..526165: body stays 82/255 while shield recharges.
      // A full-health requirement in the wiki conflicts with this current capture.
      mob.status.shield =
          std::min(mob.status.shield_max,
                   mob.status.shield +
                       mob.max_health * value.mechanic("shieldRegenPerSecond", 0.05) * mob_dt);
    }
    if (mob.mob == Mob::dandelion && !brain.dandelion_seeded) {
      initialize_dandelion_missiles(entity, mob, brain);
      body = store_.find(entity);
    }
    if (mob.mob == Mob::hornet || mob.mob == Mob::wasp || mob.mob == Mob::wasp_hel || mob.mob == Mob::wasp_mecha ||
        mob.mob == Mob::scorpion) {
      initialize_mounted_missile(entity, mob, brain);
      body = store_.find(entity);
    }

    // Silverfish spawn holding a Garbage of their own rarity.
    if (value.carry_mob != Mob::none && !brain.carry_spawned) {
      brain.carry_spawned = true;
      const auto origin = body->position;
      const auto life = body->life;
      const auto carried =
          spawn_mob_near(value.carry_mob, mob.rarity, origin + core::Vec2{0, mob.radius + 14}, 1,
                         prepare_mob_placement(&placement));
      body = store_.find(entity);
      if (carried.valid()) {
        announce_spawn(value.carry_mob, mob.rarity);
        auto& carried_brain = mob_brains_[carried];
        carried_brain.behavior = &catalog_->mob_behavior(value.carry_mob);
        carried_brain.carrier = entity;
        carried_brain.attach_angle = 0;
        carried_brain.summon_timer =
            elapsed_ + carried_brain.behavior->mechanic("flySpawnIntervalSeconds", 10);
        brain.carrying = carried;
        auto& carried_profile = profiles_.at(carried);
        carried_profile.projectile_attached = true;
        carried_profile.projectile_source = entity;
        carried_profile.projectile_offset = {mob.radius + carried_profile.radius, 0};
        const auto attached_position =
            body->position +
            core::normalized_or(body->facing, {1, 0}, 1e-9) * carried_profile.projectile_offset.x;
        auto* carried_body = store_.find(carried);
        carried_profile.knockback_displacement += attached_position - carried_body->position;
        carried_body->position = attached_position;
        targets.refresh(carried);
        record(event::CarryAcquired{}, carried, life, origin);
      }
    }

    // Carried mobs ride on their carrier (Silverfish + Garbage).
    if (brain.carrier.valid()) {
      const auto* carrier = store_.find(brain.carrier);
      if (carrier == nullptr || !carrier->alive) {
        brain.carrier = {};
        mob.projectile_attached = false;
        mob.projectile_source = {};
        mob.projectile_offset = {};
      } else {
        // field44 makes x/y local to the carrier: Sewers 64143 records
        // [210,0] = Legendary Garbage radius120 + Silverfish radius90.
        // It is allowed to clip into walls; resolving this as an independent
        // body breaks both the native attachment and its rotating hitbox.
        const double offset = mob.radius + profile(carrier->id)->radius;
        mob.projectile_attached = true;
        mob.projectile_source = brain.carrier;
        mob.projectile_offset = {offset, 0};
        mob.knockback = {};
        position_mob(candidates, *body, mob.radius,
                     carrier->position +
                         core::normalized_or(carrier->facing, {1, 0}, 1e-9) * offset);
        update_mob_attack(entity, mob, brain, placement, mob_dt);
        continue;
      }
    }
    if (mob.mob == Mob::gambler) update_npc_equipment(entity, mob_dt);
    if (mob.status.shocked(elapsed_)) {
      brain.movement_velocity = {};
      continue;
    }

    const auto previous_target = brain.target;
    const auto* target = select_mob_target(candidates, entity, mob, brain, body, mob_dt);
    if (mob.mob == Mob::starfish && target && brain.defensive && !was_defensive) {
      // Ocean-2 521960, 522115: the retreat starts with a single impulse
      // against the pursuit velocity, then continues under the flee drive.
      const auto away = core::normalized_or(body->position - target->position, body->facing, 1e-9);
      brain.movement_velocity += away * (value.mechanic("dashImpulseSpeed") *
                                         mob.status.movement_scale(elapsed_));
    }
    if (previous_target != brain.target) {
      brain.strafe_until = 0;
      if (target && mob.mob == Mob::jellyfish) {
        brain.strafe_direction = rng_.unit(core::RngStream::ecology) < .5 ? -1 : 1;
      }
      if (mob.mob == Mob::crab) {
        brain.dash_until = 0;
        brain.dash_cooldown = elapsed_ + 2;
      }
      if (mob.mob == Mob::mantis || mob.mob == Mob::wasp_mecha || mob.mob == Mob::scorpion) {
        brain.shot_release_at = brain.shot_recovery_until = 0;
        brain.burst_shots = 0;
      }
    }
    move_mob(candidates, entity, mob, brain, body, target, mob_dt);
  }
  for (const auto& layer : segments) {
    for (const auto entity : layer) {
      auto& brain = mob_brains_[entity];
      auto& mob = profiles_.at(entity);
      move_mob(candidates, entity, mob, brain, store_.find(entity), nullptr, dt);
    }
  }
  // Iteration order must not leave the attached hitbox one movement tick
  // behind its carrier. Its network transform remains the native local offset.
  for (const auto& [entity, brain] : mob_brains_) {
    if (!brain.carrier.valid()) {
      continue;
    }
    auto* body = store_.find(entity);
    const auto* carrier = store_.find(brain.carrier);
    const auto* value = profile(entity);
    const auto* carrier_value = profile(brain.carrier);
    if (body && carrier && value && carrier_value && body->alive && carrier->alive) {
      body->position = carrier->position + core::normalized_or(carrier->facing, {1, 0}, 1e-9) *
                                               (value->radius + carrier_value->radius);
      targets.refresh(entity);
    }
  }
  for (auto& [entity, brain] : mob_brains_) {
    auto* mob = profile(entity);
    if (mob && mob->mob == Mob::mecha_flower && mob->health > 0) {
      update_mecha_cogwheels(entity, *mob, brain, dt);
    }
  }
}

}  // namespace florr::world
