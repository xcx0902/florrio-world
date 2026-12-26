#include "world/world_instance.hpp"

#include "world/mobs/targets.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::world {

double WorldInstance::mob_speed_for(const MobBrain& brain, const EntityProfile& mob) const {
  const auto& value = *brain.behavior;
  double speed =
      value.mechanic("chaseSpeed", combat_rules_.mob_speed * speed_class_multiplier(value.speed));
  if (mob.owner.valid()) {
    speed = value.mechanic("summonChaseSpeed", speed);
  }
  if ((mob.mob == Mob::spider || mob.mob == Mob::spider_mecha || mob.mob == Mob::spider_hel) &&
      mob.rarity >= Rarity::legendary) {
    speed = value.mechanic("highRarityChaseSpeed", speed);
  }
  if (value.carry_mob != Mob::none && brain.carrying.valid()) {
    speed = value.mechanic("carryChaseSpeed", speed);
  }
  speed *= value.mechanic("speedScale", 1.0);
  if (value.pursuit == MobPursuit::speed_from_health ||
      value.defends(MobDefenseKind::speed_from_health)) {
    const double fraction = mob.max_health > 0 ? mob.health / mob.max_health : 0;
    // Sewers: the stable Roach cohorts fit 250 + 500*sqrt(HP fraction).
    // These are recording fits, rather than a recovered server formula.
    const double minimum = value.mechanic("minimumChaseSpeed", speed * 0.25);
    speed = minimum + (speed - minimum) * std::pow(std::clamp(fraction, 0.0, 1.0),
                                                   value.mechanic("healthSpeedExponent", 1));
  }
  speed *= mob.status.movement_scale(elapsed_);
  return speed;
}

void WorldInstance::position_mob(MobTargets& candidates, sim::Body& body, double radius,
                                 core::Vec2 position) {
  if (position == body.position) {
    return;
  }
  if (candidates.placement.ready) {
    entity_index_.update(body.id.slot, core::aabb_around(position, radius));
  }
  body.position = position;
  candidates.targets.refresh(body.id);
}

namespace {
core::Vec2 turn_towards(core::Vec2 facing, core::Vec2 direction, double limit) {
  const double difference =
      std::remainder(std::atan2(direction.y, direction.x) - std::atan2(facing.y, facing.x), tau);
  return core::rotate(facing, std::clamp(difference, -limit, limit));
}
}  // namespace

// One movement decision. Specialized motions take priority over idle or pursuit.
struct WorldInstance::MobMotion {
  WorldInstance& world;
  MobTargets& candidates;
  core::EntityId entity;
  EntityProfile& mob;
  MobBrain& brain;
  sim::Body* body;
  const sim::Body* target_body;
  double mob_dt;
  double speed;
  const MobBehavior& behavior{*brain.behavior};

  bool step(bool fleeing);
  void advance_motion(core::Vec2 desired, double response_override = -1,
                      double distance_limit = std::numeric_limits<double>::infinity());
  void approach(core::Vec2 direction, double turn_rate, double speed_limit);
  bool attack_motion();
  bool follow_summoner();
  bool follow_leader();
  bool burrow();
  void idle();
  void wander_summoned_storm();
  bool seek_cargo();
  void pursue(bool fleeing);
};

void WorldInstance::move_mob(MobTargets& candidates, core::EntityId entity, EntityProfile& mob,
                             MobBrain& brain, sim::Body* body, const sim::Body* target_body,
                             double mob_dt) {
  const auto& value = *brain.behavior;
  if (value.carry_mob != Mob::none && brain.carrying.valid()) {
    const auto* carried = store_.find(brain.carrying);
    if (carried == nullptr || !carried->alive) {
      brain.carrying = {};
      brain.flee_until = elapsed_ + value.carry_flee_seconds;
      record(event::CarryLost{value.carry_flee_seconds}, entity, body->life, body->position);
    }
  }
  const bool fleeing =
      value.carry_mob != Mob::none && !brain.carrying.valid() && elapsed_ < brain.flee_until;
  const double speed = mob_speed_for(brain, mob);
  MobMotion motion{*this, candidates, entity, mob, brain, body, target_body, mob_dt, speed};
  const auto facing = body->facing;
  const bool attack = motion.step(fleeing);
  if (mob.mob == Mob::starfish || mob.mob == Mob::jellyfish) {
    double spin = brain.defensive ? 0
                                  : target_body
                                        ? value.mechanic("spinSpeed") * brain.strafe_direction
                                        : value.mechanic("idleSpinSpeed");
    if (mob.mob == Mob::starfish) {
      // The Ocean client f6371 added eased +5*aggro -2*defensive rad/s.
      // Current client f7408 no longer does this; publish the combined angle.
      const double blend = 1 - std::pow(.7, mob_dt * 60);
      brain.starfish_attack_spin +=
          ((brain.aggro ? 1.0 : 0.0) - brain.starfish_attack_spin) * blend;
      brain.starfish_defensive_spin +=
          ((brain.defensive ? 1.0 : 0.0) - brain.starfish_defensive_spin) * blend;
      spin += 5 * brain.starfish_attack_spin - 2 * brain.starfish_defensive_spin;
    }
    body->facing = core::rotate(facing, spin * mob_dt);
  }
  if (attack) {
    update_mob_attack(entity, mob, brain, candidates.placement, mob_dt);
  }
}

// Return whether to evaluate attacks after the chosen movement.
bool WorldInstance::MobMotion::step(bool fleeing) {
  if (brain.teleport_at > 0 && world.elapsed_ + 1e-9 >= brain.teleport_at) {
    const auto destination = brain.teleport_destination;
    bool teleported{};
    if (!world.map_->mob_blocked(destination, mob.radius)) {
      world.position_mob(candidates, *body, mob.radius, destination);
      // The teleport itself has no swept contact trail between both points.
      mob.previous_position = destination;
      // Knockback was integrated before the AI pass. None of that old travel
      // or steering velocity belongs to the new position's contact response.
      mob.knockback = {};
      mob.knockback_displacement = {};
      brain.movement_velocity = {};
      ++mob.teleport_revision;
      teleported = true;
      world.record(event::MobTeleport{}, entity, body->life, destination);
    }
    if (const auto* warning = world.store_.find(brain.teleport_warning)) {
      world.record(event::Death{event::Death::OtherCause::teleport_warning, {}},
                   warning->id, warning->life, warning->position);
    }
    world.erase_entity(brain.teleport_warning);
    brain.teleport_warning = {};
    brain.teleport_at = 0;
    if (teleported) return true;
  }
  if (attack_motion() || follow_summoner() || follow_leader() || burrow()) {
    return true;
  }
  if (!target_body) {
    if (mob.mob == Mob::digger && brain.defensive) {
      brain.movement_velocity = {};
      return false;
    }
    idle();
  } else if (!seek_cargo()) {
    pursue(fleeing);
  }
  return true;
}

void WorldInstance::MobMotion::advance_motion(core::Vec2 desired, double response_override,
                                             double distance_limit) {
  const double turn_rate = behavior.mechanic("carryTurnRate", 0);
  if (brain.carrying.valid() && turn_rate > 0 && desired.squared_length() > 1e-9) {
    const auto facing = core::normalized_or(body->facing, {1, 0}, 1e-9);
    desired = turn_towards(facing, desired, turn_rate * mob_dt) * desired.length();
  }
  const double response =
      response_override >= 0 ? response_override : behavior.mechanic("movementResponse", 0);
  core::Vec2 displacement = desired * mob_dt;
  if (mob.mob == Mob::starfish || mob.mob == Mob::beetle ||
      (mob.mob == Mob::sandstorm && mob.owner.valid())) {
    // Ocean-2 and Desert-2 resolve the current heading's drive before the
    // same 125 ms drag integral used by contact impulses.
    const double retention = std::pow(.992, mob_dt * 1000);
    brain.movement_velocity += desired * (response * mob_dt);
    displacement = brain.movement_velocity * (.125 * (1 - retention));
    brain.movement_velocity = brain.movement_velocity * retention;
  } else if (response > 0) {
    const double decay = std::exp(-response * mob_dt);
    displacement += (brain.movement_velocity - desired) * ((1.0 - decay) / response);
    brain.movement_velocity = desired + (brain.movement_velocity - desired) * decay;
  } else {
    brain.movement_velocity = desired;
  }
  // Finite arrival distances apply to the integrated motion, including its
  // inertia. Capping only the desired speed still lets the old velocity carry
  // a pursuer across its destination and reverse its heading every tick.
  if (displacement.squared_length() > distance_limit * distance_limit) {
    displacement = core::normalized_or(displacement, {}, 1e-9) * distance_limit;
    brain.movement_velocity = {};
  }
  const auto before = body->position;
  world.position_mob(candidates, *body, mob.radius,
                     world.map_->resolve_mob_move(body->position, displacement, mob.radius));
  const auto blocked_motion = displacement - (body->position - before);
  if ((behavior.mechanic("reverseAtWall", 0) != 0 ||
       (mob.mob == Mob::sandstorm && !mob.owner.valid())) &&
      blocked_motion.squared_length() > 1e-9 &&
      blocked_motion.dot(desired) > 0) {
    // A diagonal wall hit can still slide sideways. Reverse once when the
    // wall clips the current drive, then let its old inward inertia decay.
    brain.wander_direction = brain.wander_direction * -1;
  }
  if (target_body &&
      (mob.mob == Mob::hornet || mob.mob == Mob::wasp || mob.mob == Mob::wasp_hel || mob.mob == Mob::mantis ||
       mob.mob == Mob::wasp_mecha || mob.mob == Mob::mecha_flower || mob.mob == Mob::scorpion ||
       mob.mob == Mob::crab || mob.mob == Mob::crab_mecha)) {
    // Garden-2 954582: the head already faces the flower while recoil is
    // still carrying the body backward. Only the firing windup below
    // overrides this tracking with the locked, rear-facing shot direction.
    body->facing = core::normalized_or(target_body->position - body->position, body->facing, 1e-9);
  } else if (behavior.mechanic("faceMovementDrive", 0) != 0) {
    // The recorded Bee turns into the oscillating drive before its
    // velocity catches up. Zero drive must not undo a Beetle's slow turn.
    body->facing = core::normalized_or(desired, body->facing, 1e-9);
  } else if (brain.movement_velocity.squared_length() > 1e-9) {
    body->facing = core::normalized_or(brain.movement_velocity, body->facing, 1e-9);
  }
}

void WorldInstance::MobMotion::approach(core::Vec2 direction, double turn_rate,
                                        double speed_limit) {
  auto heading = direction;
  if (turn_rate > 0) {
    const auto facing = core::normalized_or(body->facing, direction, 1e-9);
    heading = turn_towards(facing, direction, turn_rate * mob_dt);
    body->facing = heading;
  }
  // Beetle slows during its slow turn. The cosine envelope is a local
  // fit to inferred drive; the 1.4 rad/s limit and 350 speed are measured.
  const double scale =
      behavior.mechanic("turnCosineSpeed", 0) != 0 ? std::abs(heading.dot(direction)) : 1;
  advance_motion(heading * std::min(speed * scale, speed_limit), -1, speed_limit * mob_dt);
}

bool WorldInstance::MobMotion::attack_motion() {
  if (has_shooter_specials(mob.mob) && brain.shooter_special != ShooterSpecial::none) {
    brain.movement_velocity = {};
    if (brain.shooter_special == ShooterSpecial::spin &&
        world.elapsed_ + 1e-9 >= brain.special_started &&
        world.elapsed_ < brain.special_until) {
      body->facing = core::rotate(body->facing,
                                 behavior.mechanic("specialSpinRadiansPerSecond", 3) * mob_dt);
    }
    // The normal impulse pass supplies the circle's motion. Each rearward
    // missile adds forward recoil; neither a fixed centre nor a drive is used.
    return true;
  }
  if (brain.egg_pending && world.elapsed_ + 1e-9 >= brain.lay_pause_until) {
    world.mob_summon(entity, mob, brain, &candidates.placement);
    body = world.store_.find(entity);
    target_body = brain.target.valid() ? world.store_.find(brain.target) : nullptr;
  }
  if (world.elapsed_ < brain.lay_pause_until) {
    brain.movement_velocity = {};
    return true;
  }

  if ((mob.mob == Mob::hornet || mob.mob == Mob::wasp || mob.mob == Mob::wasp_mecha ||
       mob.mob == Mob::mantis || mob.mob == Mob::scorpion) &&
      (brain.shot_release_at > 0 || world.elapsed_ + 1e-9 < brain.shot_recovery_until)) {
    advance_motion({}, behavior.mechanic("missileWindupBrakeResponse", 8));
    const bool forward = mob.mob == Mob::mantis || mob.mob == Mob::scorpion;
    body->facing = brain.shot_direction * (forward ? 1 : -1);
    return true;
  }

  if (mob.rarity >= Rarity::super && world.elapsed_ < brain.special_until &&
      (mob.mob == Mob::spider || mob.mob == Mob::spider_mecha || mob.mob == Mob::spider_hel)) {
    brain.movement_velocity = {};
    if (world.elapsed_ >= brain.special_started) {
      const double progress = std::clamp((world.elapsed_ - brain.special_started) /
                                             (brain.special_until - brain.special_started),
                                         0.0, 1.0);
      const double angle = progress * tau * behavior.mechanic("specialSpinTurns", 3);
      body->facing = {std::cos(angle), std::sin(angle)};
    }
    return true;
  }
  return false;
}

bool WorldInstance::MobMotion::follow_summoner() {
  if (mob.mob == Mob::fly && brain.summoner_kind == Mob::garbage) {
    const auto* home = world.store_.find(brain.summoner);
    const auto* home_profile = world.profile(brain.summoner);
    if (!home || !home->alive || !home_profile || home_profile->health <= 0) {
      // A dead Garbage releases the tether permanently, including its final
      // death-spawned Fly. The Fly can retain its current combat target.
      brain.returning_home = false;
    } else {
      brain.home = home->position;
      const auto offset = brain.home - body->position;
      const double distance = offset.length();
      if (distance > behavior.mechanic("homeLeashDistance", 1200)) {
        brain.returning_home = true;
      }
      if (brain.returning_home) {
        brain.target = {};
        brain.aggro = false;
        brain.provoked = false;
        if (distance <= behavior.mechanic("homeStopDistance", 600)) {
          brain.returning_home = false;
          advance_motion({});
        } else {
          advance_motion(core::normalized_or(offset, body->facing, 1e-9) *
                         (behavior.mechanic("homeReturnSpeed", 550) *
                          mob.status.movement_scale(world.elapsed_)));
        }
        return true;
      }
    }
  }

  if (brain.summoner_kind == Mob::ant_hole &&
      (mob.mob == Mob::ant_baby || mob.mob == Mob::ant_worker)) {
    const auto* hole = world.store_.find(brain.summoner);
    if (!hole || !hole->alive || target_body) {
      brain.returning_home = false;
    } else {
      brain.home = hole->position;
      const auto offset = brain.home - body->position;
      const double distance = offset.length();
      const double leash =
          behavior.mechanic("holeHomeSurfaceDistance", 500) + brain.home_radius + mob.radius;
      if (distance > leash) {
        brain.returning_home = true;
      }
      if (brain.returning_home) {
        const double stop = behavior.mechanic("holeHomeStopDistance", 25);
        if (distance <= stop) {
          brain.returning_home = false;
          advance_motion({});
        } else {
          const auto heading = core::normalized_or(offset, body->facing, 1e-9);
          advance_motion(heading * (behavior.mechanic("homeReturnSpeed", 300) *
                                    mob.status.movement_scale(world.elapsed_)));
        }
        return true;
      }
    }
  }

  if (has_shooter_specials(brain.summoner_kind) ||
      (brain.summoner_kind == Mob::ant_hole && mob.mob == Mob::ant_queen)) {
    const auto* parent = world.store_.find(brain.summoner);
    if (parent && parent->alive) {
      brain.home = parent->position;
    }
    const auto offset = brain.home - body->position;
    const double tether = brain.summoner_kind == Mob::ant_hole
                              ? behavior.mechanic("holeLeashDistance", 1100) + mob.radius
                              : behavior.mechanic("summonerFollowDistance", 220) + mob.radius;
    const bool returning =
        offset.length() > tether && (brain.summoner_kind == Mob::ant_hole || !target_body);
    if (returning) {
      brain.target = {};
      auto heading = core::normalized_or(offset, body->facing, 1e-9);
      if (has_shooter_specials(brain.summoner_kind)) {
        brain.phase += 3.2 * mob_dt;
        heading = core::rotate(heading, 0.4 * std::sin(brain.phase));
      }
      advance_motion(heading * std::min(speed, (offset.length() - tether) / mob_dt));
      return true;
    }
  }
  return false;
}

bool WorldInstance::MobMotion::follow_leader() {
  // A segment follows its real leader even while the head has no combat target.
  if (behavior.pursuit == MobPursuit::segment && brain.leader.valid()) {
    const auto* leader = world.store_.find(brain.leader);
    if (leader && leader->alive) {
      const auto offset = leader->position - body->position;
      const double gap = offset.length() - brain.follow_distance;
      const auto heading = core::normalized_or(offset, body->facing, 1e-9);
      double follow_speed = speed;
      if (auto* head = world.mob_brains_.find(brain.leader)) {
        if (mob.mob == Mob::centipede_desert_body && brain.underground != head->underground &&
            world.elapsed_ + 1e-9 >= head->burrow_state_changed_at +
                                         behavior.mechanic("segmentBurrowDelaySeconds", 0.05)) {
          brain.underground = head->underground;
          brain.burrow_state_changed_at = world.elapsed_;
        }
        if (brain.segment_index) {
          // A link constrains compression as well as stretch. Project the
          // trailing body along the link, still respecting terrain.
          advance_motion(heading * (gap / mob_dt), 0);
          body->facing = heading;
          return true;
        }
        follow_speed = std::max(follow_speed, head->movement_velocity.length() +
                                                  behavior.mechanic("segmentCatchupMargin", 10) *
                                                      mob.status.movement_scale(world.elapsed_));
      }
      advance_motion(heading * std::clamp(gap / mob_dt, 0.0, follow_speed));
      return true;
    }
  }
  return false;
}

bool WorldInstance::MobMotion::burrow() {
  if (mob.mob == Mob::beetle_mummy && brain.underground && brain.surface_at > 0) {
    brain.movement_velocity = {};
    if (world.elapsed_ + 1e-9 < brain.surface_at) {
      return true;
    }
    brain.underground = false;
    brain.surface_at = 0;
    world.record(event::MobSurface{event::BurrowMechanism::pharaoh_summon},
                 entity, body->life, body->position);
  }
  if (mob.mob == Mob::centipede_desert ||
      (mob.mob == Mob::centipede_desert_body && !brain.leader.valid())) {
    if (!brain.underground && (brain.aggro || brain.provoked || brain.target.valid())) {
      brain.burrow_until = 0;
      return false;
    }
    if (brain.burrow_until <= 0) {
      brain.burrow_until = world.elapsed_ + behavior.mechanic("surfaceMinSeconds", 7.2);
    }
    if (world.elapsed_ + 1e-9 >= brain.burrow_until) {
      brain.underground = !brain.underground;
      brain.burrow_state_changed_at = world.elapsed_;
      // Desert records resolve a three-second buried phase. Surface gaps
      // vary; the 7.2..9s distribution is an explicit local reconstruction.
      brain.burrow_until =
          world.elapsed_ + (brain.underground
                                ? behavior.mechanic("burrowSeconds", 3)
                                : std::lerp(behavior.mechanic("surfaceMinSeconds", 7.2),
                                            behavior.mechanic("surfaceMaxSeconds", 9),
                                            world.rng_.unit(core::RngStream::ecology)));
      world.record(brain.underground
             ? WorldEventPayload{event::MobBurrow{event::BurrowMechanism::desert_cycle}}
             : WorldEventPayload{event::MobSurface{event::BurrowMechanism::desert_cycle}},
             entity, body->life, body->position);
    }
  }

  // Ant-Hell-2 45680406..45680423: successive steps shrink by ~0.643
  // per 55 ms. The native buried stroke samples this coast every 100 ms.
  if (mob.mob == Mob::worm && brain.underground && brain.surface_at > 0) {
    advance_motion({});
    if (world.elapsed_ >= brain.surface_at) {
      brain.movement_velocity = {};
      brain.underground = false;
      brain.surface_at = 0;
      brain.burrow_until = world.elapsed_ + behavior.mechanic("surfaceSeconds", 1.5);
      world.record(event::MobSurface{event::BurrowMechanism::burrow},
                   entity, body->life, body->position);
    }
    return true;
  }
  // A surfaced Worm stays fixed even if its target leaves or hides.
  if (mob.mob == Mob::worm && !brain.underground) {
    brain.movement_velocity = {};
    if (world.elapsed_ < brain.burrow_until) {
      return true;
    }
    brain.underground = true;
    brain.burrow_until = world.elapsed_ + behavior.mechanic("burrowSeconds", 2.0);
    world.record(event::MobBurrow{event::BurrowMechanism::burrow},
                 entity, body->life, body->position);
  }
  return false;
}

void WorldInstance::MobMotion::wander_summoned_storm() {
  // Desert 3737957..3738222: heading changes at a per-summon interval
  // while the angular oscillation and speed pulse run continuously.
  if (!brain.idle_heading_initialized) {
    brain.idle_heading_initialized = true;
    brain.idle_pulse_period = std::lerp(behavior.mechanic("wanderMinSeconds"),
                                       behavior.mechanic("wanderMaxSeconds"),
                                       world.rng_.unit(core::RngStream::ecology));
    brain.phase = world.rng_.unit(core::RngStream::ecology) * tau;
    brain.idle_pulse_time = world.rng_.unit(core::RngStream::ecology) * tau;
    brain.wander_until = world.elapsed_;
  }
  if (world.elapsed_ >= brain.wander_until) {
    const double angle = world.rng_.unit(core::RngStream::ecology) * tau;
    brain.wander_direction = {std::cos(angle), std::sin(angle)};
    brain.wander_until += brain.idle_pulse_period;
  }
  brain.phase += behavior.mechanic("idleSineFrequency") * mob_dt;
  brain.idle_pulse_time += behavior.mechanic("idleSpeedFrequency") * mob_dt;
  const auto heading = core::rotate(brain.wander_direction,
                                    behavior.mechanic("idleSineAmplitude") * std::sin(brain.phase));
  const double wander = behavior.mechanic("summonWanderSpeed") *
                        std::abs(std::sin(brain.idle_pulse_time)) *
                        mob.status.movement_scale(world.elapsed_);
  auto drive = heading * wander;
  // Stick adds the owner's movement command to each independent drift.
  const auto* owner = world.players_.find_life(mob.owner_life);
  if (owner && owner->phase == sim::PlayerPhase::alive && owner->controller.valid() &&
      owner->aimDistance > 1e-3) {
    const double strength = std::min(owner->aimDistance / 100.0, 1.0);
    drive += core::Vec2{std::cos(owner->aimAngle), std::sin(owner->aimAngle)} * (speed * strength);
  }
  advance_motion(drive);
  body->facing = heading;
}

void WorldInstance::MobMotion::idle() {
  if (mob.mob == Mob::sandstorm && mob.owner.valid()) {
    wander_summoned_storm();
    return;
  }
  if (mob.mob == Mob::starfish) {
    advance_motion({});
    return;
  }
  if (mob.owner.valid() && behavior.mechanic("ownerFollowDistance", 0) > 0) {
    const auto* owner = world.players_.find_life(mob.owner_life);
    const auto* owner_body = owner ? world.store_.find(owner->body) : nullptr;
    if (owner_body && owner_body->alive) {
      const auto offset = owner_body->position - body->position;
      const double gap =
          std::max(0.0, offset.length() - behavior.mechanic("ownerFollowDistance", 220));
      if (gap > 0) {
        const auto direction = core::normalized_or(offset, body->facing, 1e-9);
        approach(direction, behavior.mechanic("pursuitTurnRate", 0), gap / mob_dt);
        return;
      }
    }
  }
  switch (behavior.idle) {
    case MobIdle::stationary:
      break;
    case MobIdle::wander:
    case MobIdle::curve_wander: {
      const double pulse_minimum = behavior.mechanic("idlePulseMinSeconds", 0);
      if (pulse_minimum > 0) {
        if (brain.idle_pulse_period == 0) {
          const double maximum =
              std::max(pulse_minimum, behavior.mechanic("idlePulseMaxSeconds", pulse_minimum));
          brain.idle_pulse_period =
              std::lerp(pulse_minimum, maximum, world.rng_.unit(core::RngStream::ecology));
          brain.idle_pulse_time =
              brain.idle_pulse_period * world.rng_.unit(core::RngStream::ecology);
          const double angle = world.rng_.unit(core::RngStream::ecology) * tau;
          brain.wander_direction = {std::cos(angle), std::sin(angle)};
        }
        brain.idle_pulse_time += mob_dt;
        if (brain.idle_pulse_time >= brain.idle_pulse_period) {
          brain.idle_pulse_time = std::fmod(brain.idle_pulse_time, brain.idle_pulse_period);
          const double angle = world.rng_.unit(core::RngStream::ecology) * tau;
          brain.wander_direction = {std::cos(angle), std::sin(angle)};
        }
        // Jungle-2/Ant-Hell-3: a squared-cosine drive with response 8/s
        // fits the measured ~125 peaks and entity-specific ~3s pulses.
        // The waveform and random phase/direction law are reconstruction
        // fits; the recording does not reveal the server's RNG formula.
        const double wave =
            .5 + .5 * std::cos(tau * brain.idle_pulse_time / brain.idle_pulse_period);
        const double drive = behavior.mechanic("idleSpeed", 125) *
                             std::pow(wave, behavior.mechanic("idlePulsePower", 2)) *
                             mob.status.movement_scale(world.elapsed_);
        const double turn_rate = behavior.mechanic("idleTurnRate", 0);
        const auto heading =
            turn_rate > 0 ? turn_towards(core::normalized_or(body->facing, {1, 0}, 1e-9),
                                        brain.wander_direction, turn_rate * mob_dt)
                          : brain.wander_direction;
        advance_motion(heading * drive);
        if (turn_rate > 0) {
          // Pyramid beetles keep turning at the same 1.4 rad/s cap even
          // during the nearly stationary portion of the wandering pulse.
          body->facing = heading;
        }
        break;
      }
      const double idle_amplitude = behavior.mechanic("idleSineAmplitude", 0);
      const double continuous_turn = behavior.mechanic("idleCurveTurn", 0);
      if (idle_amplitude > 0 && !brain.idle_heading_initialized) {
        brain.idle_heading_initialized = true;
        const double angle = world.rng_.unit(core::RngStream::ecology) * tau;
        brain.wander_direction = {std::cos(angle), std::sin(angle)};
        brain.phase = world.rng_.unit(core::RngStream::ecology) * tau;
        brain.idle_pulse_time = brain.phase;
        if (continuous_turn > 0) {
          // A passive promoted head keeps its existing direction instead
          // of reversing into its attached tail when the curve starts.
          brain.wander_direction =
              core::rotate(body->facing, -idle_amplitude * std::sin(brain.phase));
        }
      }
      if (continuous_turn > 0) {
        // Garden-SuperHornet: passive Garden heads, including cut-off
        // bodies, keep a slow drift plus a 0.6*sin(0.1*t) heading.
        if (brain.idle_curve_turn == 0) {
          brain.idle_curve_turn =
              continuous_turn * (world.rng_.unit(core::RngStream::ecology) < 0.5 ? -1 : 1);
        }
        brain.wander_direction =
            core::rotate(brain.wander_direction, brain.idle_curve_turn * mob_dt);
      } else if ((behavior.mechanic("idleContinuousSine", 0) == 0 ||
                  mob.mob == Mob::sandstorm) &&
                 world.elapsed_ >= brain.wander_until) {
        const double angle = world.rng_.unit(core::RngStream::ecology) * tau;
        const bool pause = mob.mob != Mob::sandstorm &&
                           world.rng_.unit(core::RngStream::ecology) <
                               behavior.mechanic("wanderPauseChance", 0.35);
        brain.wander_direction =
            pause ? core::Vec2{} : core::Vec2{std::cos(angle), std::sin(angle)};
        const double minimum = behavior.mechanic("wanderMinSeconds", 1.2);
        const double maximum = std::max(minimum, behavior.mechanic("wanderMaxSeconds", 3.4));
        brain.wander_until =
            world.elapsed_ +
            (behavior.idle == MobIdle::curve_wander && idle_amplitude == 0
                 ? 2.4
                 : std::lerp(minimum, maximum, world.rng_.unit(core::RngStream::ecology)));
      }
      if (behavior.idle == MobIdle::curve_wander && continuous_turn == 0 && idle_amplitude == 0) {
        const double turn = behavior.mechanic("curveTurn", 0.9) * mob_dt;
        brain.wander_direction = core::rotate(brain.wander_direction, turn);
      }
      auto heading = brain.wander_direction;
      if (idle_amplitude > 0) {
        brain.phase += behavior.mechanic("idleSineFrequency", 3) * mob_dt;
        heading = core::rotate(heading, idle_amplitude * std::sin(brain.phase));
      }
      const double idle_speed =
          behavior.mechanics.contains("idleSpeed")
              ? behavior.mechanic("idleSpeed") * mob.status.movement_scale(world.elapsed_)
              : speed * behavior.mechanic("idleSpeedScale", 0.45);
      const double modulation = behavior.mechanic("idleSpeedAmplitude");
      double drive = idle_speed;
      if (modulation > 0) {
        brain.idle_pulse_time += behavior.mechanic("idleSpeedFrequency") * mob_dt;
        drive *= 1 + modulation * std::sin(brain.idle_pulse_time);
      }
      advance_motion(heading * drive);
      break;
    }
    case MobIdle::drift: {
      if (world.elapsed_ >= brain.wander_until) {
        const double angle = world.rng_.unit(core::RngStream::ecology) * tau;
        brain.wander_direction = {std::cos(angle), std::sin(angle)};
        brain.wander_until = world.elapsed_ + 4.0;
      }
      advance_motion(brain.wander_direction * (behavior.mechanics.contains("idleSpeed")
                                                   ? behavior.mechanic("idleSpeed") *
                                                         mob.status.movement_scale(world.elapsed_)
                                                   : speed * 0.25));
      break;
    }
  }
}

bool WorldInstance::MobMotion::seek_cargo() {
  if (behavior.carry_mob != Mob::none && !brain.carrying.valid()) {
    core::EntityId best{};
    double best_gap = behavior.carry_seek_radius;
    candidates.targets.query(core::aabb_around(body->position, best_gap + mob.radius),
                             candidates.nearby_targets);
    for (const auto slot : candidates.nearby_targets) {
      const auto* other_body = world.store_.find_slot(slot);
      if (!other_body || !other_body->alive) {
        continue;
      }
      const auto other = other_body->id;
      const auto* candidate = world.profile(other);
      if (!candidate || candidate->kind != EntityKind::mob ||
          candidate->mob != behavior.carry_mob || candidate->rarity != mob.rarity ||
          candidate->health <= 0) {
        continue;
      }
      auto* found_brain = world.mob_brains_.find(other);
      if (found_brain && found_brain->carrier.valid()) {
        continue;
      }
      const double gap =
          (other_body->position - body->position).length() - candidate->radius - mob.radius;
      if (gap < best_gap) {
        best_gap = gap;
        best = other;
      }
    }
    if (best.valid()) {
      const auto offset = world.store_.find(best)->position - body->position;
      const double radii = mob.radius + world.profiles_.at(best).radius;
      // Consecutive-tick pickup examples lie at 0.986..1.090 times the
      // radius sum. A 1.1 contact band is a recording fit, not sight range.
      const double pickup = radii * behavior.mechanic("garbagePickupRadiusScale", 1.1);
      const double distance_to_bag = offset.length();
      advance_motion(core::normalized_or(offset, body->facing, 1e-9) *
                     std::min(speed, std::max(0.0, distance_to_bag - pickup) / mob_dt));
      if ((world.store_.find(best)->position - body->position).length() <= pickup + 1e-9) {
        auto& picked_brain = world.mob_brains_[best];
        if (!picked_brain.behavior) {
          picked_brain.behavior = &world.catalog_->mob_behavior(behavior.carry_mob);
          picked_brain.summon_timer =
              world.elapsed_ + picked_brain.behavior->mechanic("flySpawnIntervalSeconds", 10);
        }
        picked_brain.carrier = entity;
        brain.carrying = best;
        auto& picked = world.profiles_.at(best);
        picked.projectile_attached = true;
        picked.projectile_source = entity;
        picked.projectile_offset = {radii, 0};
        picked.knockback = {};
        const auto attached_position =
            body->position + core::normalized_or(body->facing, {1, 0}, 1e-9) * radii;
        auto* picked_body = world.store_.find(best);
        // Acquiring a parent changes the transform immediately. The snap is
        // placement, not physical travel that can launch a touching body.
        picked.knockback_displacement += attached_position - picked_body->position;
        picked_body->position = attached_position;
        candidates.targets.refresh(best);
        world.record(event::CarryAcquired{}, best, body->life, body->position);
      }
      return true;
    }
  }
  return false;
}

void WorldInstance::MobMotion::pursue(bool fleeing) {
  const auto to_target = target_body->position - body->position;
  const double distance = to_target.length();
  const auto direction = core::normalized_or(to_target, {1, 0}, 1e-9);
  const auto tangent = core::Vec2{-direction.y, direction.x};
  auto move = [&](core::Vec2 heading, double scale) {
    if (heading.squared_length() <= 1e-9) {
      return;
    }
    advance_motion(core::normalized_or(heading, heading, 1e-9) * (speed * scale));
  };

  if (fleeing) {
    move(direction * -1, 1.0);
    return;
  }
  if (brain.defensive && (mob.mob == Mob::starfish || mob.mob == Mob::digger)) {
    advance_motion(direction * (-behavior.mechanic("fleeSpeed", 125) *
                                mob.status.movement_scale(world.elapsed_)));
    return;
  }
  const auto* target_profile = world.profile(brain.target);
  const bool targeting_honey =
      target_profile && target_profile->kind == EntityKind::petal &&
      target_profile->petal == Petal::honey && !target_profile->orbit;
  if (targeting_honey &&
      (behavior.pursuit == MobPursuit::none || behavior.pursuit == MobPursuit::strafe ||
       behavior.pursuit == MobPursuit::strafe_dash ||
       behavior.mechanic("standoffIncludesRadii", 0) != 0)) {
    approach(direction, behavior.mechanic("pursuitTurnRate", 0), distance / mob_dt);
    return;
  }
  if (mob.mob == Mob::crab) {
    const double duration = behavior.mechanic("dashSeconds");
    if (world.elapsed_ >= brain.dash_cooldown &&
        distance <= behavior.mechanic("dashRange") + mob.radius) {
      const double windup = behavior.mechanic("dashWindupSeconds");
      brain.dash_direction = direction;
      brain.dash_until = world.elapsed_ + windup + duration;
      brain.dash_cooldown = world.elapsed_ + behavior.mechanic("dashInterval");
      world.record(event::MobDash{event::MobDash::Windup{windup}},
                   entity, body->life, body->position);
    }
    // Ocean-2 holds one heading through a short backstep, rush and coast.
    const double remaining = brain.dash_until - world.elapsed_;
    if (brain.dash_until > 0 && remaining > -behavior.mechanic("dashRecoverySeconds") + 1e-9) {
      double drive = 0;
      if (remaining > duration + 1e-9) {
        drive = -behavior.mechanic("dashWindupSpeed");
      } else if (remaining > 1e-9) {
        drive = behavior.mechanic("dashSpeed");
      }
      advance_motion(brain.dash_direction * (drive * mob.status.movement_scale(world.elapsed_)));
      body->facing = brain.dash_direction;
      return;
    }
  }
  if (behavior.mechanic("standoffIncludesRadii", 0) != 0 &&
      !(mob.mob == Mob::scorpion && mob.rarity < Rarity::legendary && brain.fired_projectiles)) {
    if (world.elapsed_ >= brain.strafe_until &&
        behavior.mechanics.contains("strafeSwitchSeconds")) {
      brain.strafe_direction = world.rng_.unit(core::RngStream::ecology) < .5 ? -1 : 1;
      brain.strafe_until = world.elapsed_ + behavior.mechanic("strafeSwitchSeconds");
    }
    const auto* victim = world.profile(target_body->id);
    const double standoff = behavior.mechanic("standoff", 500) +
                            mob.radius * behavior.mechanic("standoffRadiusScale", 1) +
                            (victim ? victim->radius : player_radius);
    if (distance > standoff) {
      move(direction, 1.0);
    } else {
      advance_motion(tangent * (brain.strafe_direction * behavior.mechanic("strafeSpeed", 50) *
                                mob.status.movement_scale(world.elapsed_)));
    }
    return;
  }
  switch (behavior.pursuit) {
    case MobPursuit::none:
      if (mob.mob == Mob::ant_baby && brain.summoner_kind == Mob::ant_egg && brain.provoked) {
        approach(direction, behavior.mechanic("pursuitTurnRate", 0), distance / mob_dt);
      }
      break;
    case MobPursuit::direct:
    case MobPursuit::phase: {
      const double turn_rate = behavior.mechanic("pursuitTurnRate", 0);
      approach(direction, turn_rate, distance / mob_dt);
      break;
    }
    case MobPursuit::sine: {
      const double amplitude = behavior.mechanic("sineAmplitude", 0.85);
      const double frequency = behavior.mechanic("sineFrequency", 3.2);
      brain.phase += frequency * mob_dt;
      const auto heading = core::rotate(direction, std::sin(brain.phase) * amplitude);
      move(heading, 1.0);
      break;
    }
    case MobPursuit::strafe_dash:
    case MobPursuit::strafe: {
      double standoff = behavior.mechanic("standoff", 120) * (mob.radius / mob_radius);
      if (mob.mob == Mob::hornet) {
        const auto* missile = behavior.ability(MobAbilityKind::missile);
        const double shot_range = missile && missile->range > 0 ? missile->range : 620;
        standoff = std::min(standoff, shot_range / 1.15);
      }
      brain.phase += behavior.mechanic("strafeDirection", 1) * mob_dt;
      if (distance > standoff * 1.15) {
        move(direction, 1.0);
      } else if (distance < standoff * 0.85) {
        move(direction * -1, behavior.mechanic("retreatSpeedScale", 0.9));
      } else {
        move(tangent, behavior.mechanic("strafeSpeedScale", 0.8));
      }
      break;
    }
    case MobPursuit::dash: {
      if (mob.mob == Mob::shell) {
        if (world.elapsed_ >= brain.dash_cooldown) {
          brain.dash_direction = direction;
          brain.movement_velocity = direction * behavior.mechanic("dashImpulseSpeed", 3000);
          brain.dash_cooldown = world.elapsed_ + behavior.mechanic("dashInterval", 1.8);
          world.record(event::MobDash{event::MobDash::ShellImpulse{brain.movement_velocity.length()}},
                       entity, body->life, body->position);
        }
        const double drag = behavior.mechanic("dashDrag", -std::log(0.72) / 0.04);
        const double decay = std::exp(-drag * mob_dt);
        const auto displacement = brain.movement_velocity * ((1 - decay) / drag) *
                                  mob.status.movement_scale(world.elapsed_);
        world.position_mob(candidates, *body, mob.radius,
                           world.map_->resolve_mob_move(body->position, displacement, mob.radius));
        brain.movement_velocity = brain.movement_velocity * decay;
        if (brain.movement_velocity.squared_length() < 1) {
          brain.movement_velocity = {};
        }
        body->facing = brain.dash_direction;
        break;
      }
      if (world.elapsed_ < brain.dash_until) {
        move(brain.dash_direction, behavior.mechanic("dashSpeedScale", 2.4));
        break;
      }
      if (world.elapsed_ >= brain.dash_cooldown) {
        brain.dash_until = world.elapsed_ + behavior.mechanic("dashSeconds", 0.35);
        brain.dash_direction = direction;
        brain.dash_cooldown = world.elapsed_ + behavior.mechanic("dashInterval", 1.6);
        world.record(event::MobDash{event::MobDash::Windup{0}}, entity, body->life, body->position);
      } else {
        if (mob.mob == Mob::shell) {
          brain.movement_velocity = {};
        } else {
          move(direction, 0.35);
        }
      }
      break;
    }
    case MobPursuit::burrow: {
      if (mob.mob == Mob::centipede_desert) {
        move(direction, 1.0);
        break;
      }
      const double surface_range = behavior.mechanic("surfaceRange", 12);
      if (brain.underground) {
        // With exponential drag the stopping point is x + velocity / response.
        // Advance that point towards the flower, then let the Worm coast to
        // the committed spot even if the flower moves away during windup.
        const double response = std::max(1.0, behavior.mechanic("movementResponse", 8));
        const auto drive = to_target - brain.movement_velocity / response;
        const double step_distance = std::min(speed * mob_dt, drive.length());
        const auto before = body->position;
        advance_motion(core::normalized_or(drive, {}, 1e-9) * (step_distance / mob_dt), response);
        const auto stopping_point = body->position + brain.movement_velocity / response;
        const double remaining = (target_body->position - stopping_point).length();
        const auto* victim = world.profile(target_body->id);
        const double victim_clearance = victim ? GardenMap::mob_wall_radius(victim->radius) : 0;
        const double clearance_gap =
            std::max(0.0, GardenMap::mob_wall_radius(mob.radius) - victim_clearance);
        // A flower can fit closer to a wall/corner than this larger circle.
        // Once wall sliding reaches that constrained endpoint, commit there
        // instead of waiting forever for the inaccessible flower centre.
        const bool corner_arrival = step_distance > 0 &&
                                    (body->position - before).length() < step_distance * .25 &&
                                    (target_body->position - body->position).length() <=
                                        surface_range + std::sqrt(2.0) * clearance_gap;
        if (remaining <= surface_range || corner_arrival) {
          brain.surface_at = std::max(
              brain.burrow_until, world.elapsed_ + behavior.mechanic("surfaceWindupSeconds", 1.0));
          world.record(event::MobBurrowWait{brain.surface_at - world.elapsed_},
                       entity, body->life, stopping_point);
        }
      }
      break;
    }
    case MobPursuit::attach: {
      const auto* victim = world.profile(target_body->id);
      // Ocean-3 live heads sit 0.6 head radii outside their victim's edge.
      const double reach = .6 * mob.radius + (victim ? victim->radius : player_radius);
      if (!brain.attached.valid()) {
        // Test arrival after moving, and stop at this victim's actual surface.
        // A full chase step can otherwise cross small flowers or never reach
        // the hard-coded player-radius threshold on a larger friendly unit.
        approach(direction, 0, std::max(0.0, distance - reach) / mob_dt);
        const double contact_reach = mob.radius + (victim ? victim->radius : player_radius);
        if ((target_body->position - body->position).length() > contact_reach + 1e-6) break;
        brain.attached = target_body->id;
        brain.attachment_tick = world.tick_;
        brain.drain_timer = world.elapsed_ + behavior.mechanic("lifestealTickIntervalSeconds", 1);
        world.record(event::MobAttach{}, entity, body->life, body->position);
      }
      // Ocean-3: predecessor becomes the flower, with a changing bearing and
      // a 47.5/62.5-unit centre distance for Legendary/Mythic heads. This is
      // an absolute, radial body link, not field44 or a fixed angular offset.
      const auto heading =
          core::normalized_or(target_body->position - body->position, body->facing, 1e-9);
      const auto position = target_body->position - heading * reach;
      world.position_mob(candidates, *body, mob.radius,
                         world.map_->resolve_mob_move(body->position, position - body->position,
                                                      mob.radius));
      body->facing = heading;
      brain.movement_velocity = {};
      mob.knockback = {};
      if (behavior.has(MobAbilityKind::lifesteal)) {
        const double interval = behavior.mechanic("lifestealTickIntervalSeconds", 1);
        while (world.elapsed_ + 1e-9 >= brain.drain_timer) {
          const auto& rules = world.mob_definition(mob.mob).rarities[mob.rarity];
          DamageEvent event;
          event.target = brain.attached;
          event.attacker = entity;
          event.attacker_life = body->life;
          event.amount = -rarity_attribute(rules, "lifesteal", 0);
          event.cause = DamageCause::lifesteal;
          event.lifesteal = 1.0;
          world.apply_damage(event);
          brain.drain_timer += std::max(interval, .001);
        }
      }
      break;
    }
    case MobPursuit::segment: {
      const auto* leader = brain.leader.valid() ? world.store_.find(brain.leader) : nullptr;
      if (!leader) {
        move(direction, 1.0);
        break;
      }
      const auto to_leader = leader->position - body->position;
      if (to_leader.length() > brain.follow_distance) {
        move(to_leader, 1.0);
      } else {
        body->facing = core::normalized_or(to_leader, body->facing, 1e-9);
      }
      break;
    }
    case MobPursuit::teleport: {
      approach(direction, behavior.mechanic("pursuitTurnRate", 1.4), distance / mob_dt);
      if (brain.teleport_at <= 0 && world.elapsed_ >= brain.teleport_timer &&
          distance < behavior.mechanic("teleportRange", 1800)) {
        brain.teleport_timer = world.elapsed_ + behavior.mechanic("teleportInterval", 5.0);
        const double windup = behavior.mechanic("teleportWindupSeconds", 1.25);
        const auto* victim = world.profile(target_body->id);
        const auto velocity = victim && mob_dt > 0
                                  ? (target_body->position - victim->previous_position) / mob_dt
                                  : core::Vec2{};
        const auto destination = target_body->position +
            velocity * behavior.mechanic("teleportPredictionSeconds", windup);
        // This attack intentionally overlaps bodies. Only map geometry gates
        // the destination; ordinary spawn-clearance would prevent hitting a flower.
        if (!world.map_->mob_blocked(destination, mob.radius) &&
            world.store_.size() < maximum_entities) {
          brain.teleport_destination = destination;
          brain.teleport_at = world.elapsed_ + windup;
          brain.teleport_warning = world.spawn_effect_petal(
              Petal::missile, mob.rarity, "Hel Beetle pentagram", destination, mob.radius, {},
              windup + .1, mob.owner_life, mob.owner);
          auto& warning = world.profiles_.at(brain.teleport_warning);
          warning.native_projectile_type = 10;
          warning.projectile_source = entity;
          warning.hostile = !mob.owner.valid();
          warning.damage = 0;
          world.store_.find(brain.teleport_warning)->facing = {1, 0};
          world.record(event::MobTeleportWarning{windup}, entity, body->life, destination);
        }
      }
      break;
    }
    case MobPursuit::flee: {
      const double fraction = mob.max_health > 0 ? mob.health / mob.max_health : 1;
      const bool wounded =
          mob.mob == Mob::moth ? brain.fled : fraction < behavior.mechanic("fleeBelow", 0.5);
      if (wounded) {
        auto heading = direction * -1;
        if (mob.mob == Mob::moth) {
          brain.phase += behavior.mechanic("sineFrequency", 3.2) * mob_dt;
          heading = core::rotate(heading,
                                 behavior.mechanic("sineAmplitude", 0.85) * std::sin(brain.phase));
        }
        move(heading, 1.0);
        brain.fled = true;
      } else {
        move(direction, 1.0);
      }
      break;
    }
    case MobPursuit::speed_from_health:
      move(direction, 1.0);
      break;
  }
}

}  // namespace florr::world
