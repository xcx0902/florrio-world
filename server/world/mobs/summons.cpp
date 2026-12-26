#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/rarity_radius.hpp"
#include "world/combat/damage.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {
namespace {
Rarity lower_summon_rarity(Rarity rarity, int levels = 1) {
  // Eternal and Unique share the tier immediately above Super for mob summons.
  const int tier = static_cast<int>(client_rarity(std::min(rarity, Rarity::eternal)));
  return *rarity_from_client(std::max(0, tier - levels));
}
}  // namespace

void WorldInstance::mob_summon(core::EntityId entity, EntityProfile& mob, MobBrain& brain,
                               MobPlacementIndex* placement) {
  const auto* body = store_.find(entity);
  if (!body) {
    return;
  }
  // A mound's finite population belongs to its interior, never the Jungle rim.
  if (mob.mob == Mob::termite_mound) {
    return;
  }
  const auto origin = body->position;
  const auto facing = core::normalized_or(body->facing, {1, 0}, 1e-9);
  const bool ant_egg = mob.mob == Mob::ant_egg || mob.mob == Mob::fire_ant_egg ||
                       mob.mob == Mob::termite_egg;
  if (mob.mob == Mob::ant_queen && !brain.target.valid()) {
    return;
  }
  const auto spawn_child = [&](Mob kind, Rarity rarity, int ordinal, int count) {
    if (store_.size() >= maximum_entities) {
      return core::EntityId{};
    }
    const double angle = mob.mob == Mob::beetle_pharaoh || mob.mob == Mob::bush
                             ? rng_.unit(core::RngStream::ecology) * tau
                             : tau * static_cast<double>(ordinal) /
                                   static_cast<double>(std::max(1, count));
    const auto position =
        mob.mob == Mob::fire_ant_burrow
            ? origin + core::Vec2{std::cos(angle), std::sin(angle)} *
                           (std::sqrt(rng_.unit(core::RngStream::ecology)) * brain.home_radius)
        : ant_egg || mob.mob == Mob::ant_hole || mob.mob == Mob::tomb ? origin
        : mob.mob == Mob::beetle_pharaoh
            ? origin + core::Vec2{std::cos(angle), std::sin(angle)} *
                           (std::sqrt(rng_.unit(core::RngStream::ecology)) *
                            brain.behavior->mechanic("summonRadius", 1800))
        : mob.mob == Mob::ant_queen && kind == Mob::ant_egg
            ? origin - facing * mob.radius
            : origin + core::Vec2{std::cos(angle), std::sin(angle)} * (mob.radius + 18);
    auto* index = prepare_mob_placement(placement);
    // Recorded hole births share the hole's exact centre, even for a full
    // damage wave. Body overlap is intentional; normal collision resolves it.
    const bool laid_egg = mob.mob == Mob::ant_queen && kind == Mob::ant_egg;
    const bool exact_position =
        ant_egg || laid_egg || mob.mob == Mob::ant_hole || mob.mob == Mob::fire_ant_burrow ||
        mob.mob == Mob::tomb || mob.mob == Mob::beetle_pharaoh;
    const auto radius = exact_position ? sample_mob_radius(kind, rarity) : 0.0;
    if (exact_position && map_->mob_blocked(position, radius)) {
      return core::EntityId{};
    }
    const auto spawned = exact_position
                             ? spawn_mob_with_radius(kind, rarity, position, radius, index)
                             : spawn_mob_near(kind, rarity, position, 1, index);
    if (!spawned.valid()) {
      return spawned;
    }
    auto& child = profiles_.at(spawned);
    child.owner = mob.owner;
    child.owner_life = mob.owner_life;
    if (!child.owner.valid()) announce_spawn(kind, rarity);
    auto& child_brain = mob_brains_[spawned];
    child_brain.behavior = &catalog_->mob_behavior(kind);
    child_brain.home = origin;
    child_brain.home_radius = mob.radius;
    if (ant_egg || mob.mob == Mob::ant_hole || mob.mob == Mob::fire_ant_burrow) {
      // Like a hatchling, the released ant keeps its exact birth transform for
      // the first snapshot. Mutual ant separation begins on the next tick.
      child_brain.hatch_time = elapsed_;
    }
    child_brain.summoner = entity;
    child_brain.summoner_kind = mob.mob;
    brain.summons.push_back(spawned);
    child_brain.attack_timer = elapsed_ + 0.6;
    child_brain.trail_timer = elapsed_ + 0.5;
    child_brain.summon_timer = elapsed_ + 1.0;
    if (rarity >= Rarity::super && has_shooter_specials(kind)) {
      child_brain.summon_timer = elapsed_ + 5;
      const auto& behavior = *child_brain.behavior;
      const double minimum = behavior.mechanic("specialIntervalSeconds", 10);
      const double maximum = behavior.mechanic("specialIntervalMaxSeconds", 15);
      child_brain.special_cooldown = elapsed_ + minimum +
          rng_.unit(core::RngStream::ecology) * std::max(0.0, maximum - minimum);
    }
    if (mob.mob == Mob::ant_queen && kind == Mob::ant_egg) {
      child_brain.hatch_at = elapsed_ + brain.behavior->mechanic("eggHatchSeconds", 1.0);
    }
    if (mob.mob == Mob::beetle_pharaoh && kind == Mob::beetle_mummy) {
      const auto& rules = mob_definition(kind).rarities[rarity];
      const double duration = rarity_attribute(rules, "undead_duration", client_rarity(rarity) + 1);
      child.health = 1;
      child.status.undead_until = child_brain.undead_until = elapsed_ + duration;
      child.status.undead_duration = duration;
      child_brain.underground = true;
      child_brain.surface_at = elapsed_ + brain.behavior->mechanic("summonBurrowSeconds", .5);
      child_brain.hatch_time = elapsed_;
      record(event::MobUndead{event::MobUndead::Trigger::pharaoh_summon, duration, {}},
             spawned, child.owner_life, position);
    }
    if (mob.mob == Mob::rock) {
      child.knockback = core::Vec2{std::cos(angle), std::sin(angle)} *
                        brain.behavior->mechanic("rockEjectSpeed", 400);
    }
    record(event::MobSummon{kind, entity}, spawned, mob.owner_life, store_.find(spawned)->position);
    return spawned;
  };

  if (ant_egg) {
    if (mob.health > 0 || brain.summons_released.contains(mob.mob)) return;
    brain.summons_released[mob.mob] = 1;
    if (rng_.unit(core::RngStream::ecology) >= .1) return;
    const auto baby = mob.mob == Mob::fire_ant_egg ? Mob::fire_ant_baby
                      : mob.mob == Mob::termite_egg ? Mob::termite_baby : Mob::ant_baby;
    const auto spawned = spawn_child(baby, mob.rarity, 0, 1);
    auto* child = mob_brains_.find(spawned);
    if (!child) return;
    const auto last_hit = last_damage_.find(entity);
    if (last_hit == last_damage_.end()) return;
    const auto& damage = last_hit->second;
    const auto* attacker = damage.owner.valid() ? players_.find_account(damage.owner)
                                               : players_.find_life(damage.attacker_life);
    const auto* attacker_body = attacker ? store_.find(attacker->body) : nullptr;
    const auto* attacker_profile = attacker ? profile(attacker->body) : nullptr;
    if (attacker && attacker->phase == sim::PlayerPhase::alive && attacker_body &&
        attacker_body->alive && attacker_profile && attacker_profile->health > 0 &&
        !aggro_protected(*attacker_profile) &&
        (!damage.attacker_life.valid() || damage.attacker_life == attacker->life)) {
      child->target = attacker->body;
      child->aggro = child->provoked = true;
      child->memory_until = elapsed_ + aggro_memory_seconds;
    }
    return;
  }

  if (mob.mob == Mob::tomb) {
    // The recording resolves the English wiki's same-rarity release. One
    // roll belongs to the opening, independent of how long its shell remains.
    if (mob.health <= 0 && !brain.summons_released.contains(Mob::tomb)) {
      brain.summons_released[Mob::tomb] = 1;
      if (rng_.unit(core::RngStream::ecology) <
          brain.behavior->mechanic("tombMummyChance", .25)) {
        spawn_child(Mob::beetle_mummy, mob.rarity, 0, 1);
      }
    }
    return;
  }
  if (mob.mob == Mob::beetle_pharaoh) {
    const auto* summon = brain.behavior->ability(MobAbilityKind::summon);
    if (!summon || !summon->active_for(mob.rarity) || elapsed_ + 1e-9 < brain.summon_timer) {
      return;
    }
    brain.summon_timer = elapsed_ + std::max(.05, summon->interval_seconds);
    const auto rarity = lower_summon_rarity(mob.rarity, 2);
    // Underground births can overlap living bodies. Terrain still must fit
    // the real radius; bounded retries keep a wall-adjacent boss inexpensive.
    for (int attempt = 0; attempt < 4; ++attempt) {
      if (spawn_child(Mob::beetle_mummy, rarity, 0, 1).valid()) {
        break;
      }
    }
    return;
  }

  if (mob.mob == Mob::fire_ant_burrow) {
    const int total = static_cast<int>(brain.behavior->mechanic("maxSpawnedSoldiers", 30));
    auto& triggered = brain.summons_released[Mob::fire_ant_burrow];
    auto& released = brain.summons_released[Mob::fire_ant_soldier];
    if (!triggered) {
      const double reach = brain.behavior->mechanic("triggerRadius", 300);
      std::vector<std::size_t> nearby;
      entity_query_->query(core::aabb_around(origin, reach), nearby);
      for (const auto slot : nearby) {
        const auto* candidate_body = store_.find_slot(slot);
        if (!candidate_body || !candidate_body->alive) {
          continue;
        }
        const auto* candidate = profile(candidate_body->id);
        if (!candidate ||
            (candidate->kind != EntityKind::player &&
             !(candidate->kind == EntityKind::mob && candidate->owner.valid())) ||
            candidate->health <= 0 || aggro_protected(*candidate) ||
            (candidate_body->position - origin).length() > reach + candidate->radius) {
          continue;
        }
        triggered = 1;
        brain.home_radius = mob.radius;
        mob.radius *= brain.behavior->mechanic("triggeredRadiusScale", 0.5);
        mob.display_radius = mob.radius;
        brain.summon_timer = elapsed_ + brain.behavior->mechanic("soldierReleaseInterval", 0.05);
        record(event::MobBurrowTrigger{mob.radius, candidate_body->id},
               entity, mob.owner_life, origin);
        // The current English wiki gives 5%; a single recording cannot infer it.
        if (rng_.unit(core::RngStream::ecology) <
            brain.behavior->mechanic("diggerSpawnChance", 0.05)) {
          spawn_child(Mob::digger, mob.rarity, 0, 1);
        }
        break;
      }
    }
    if (!triggered) {
      return;
    }
    while (released < total && elapsed_ + 1e-9 >= brain.summon_timer) {
      auto rarity = mob.rarity;
      if (mob.rarity >= Rarity::ultra && released == 0) {
        // Current wiki: exactly one top-tier ant at Ultra/Super.
      } else if (rarity != Rarity::common) {
        const double roll = rng_.unit(core::RngStream::ecology);
        if (mob.rarity >= Rarity::ultra) {
          rarity = lower_summon_rarity(mob.rarity, roll < 0.5 ? 1 : 2);
        } else if (rarity == Rarity::unusual) {
          if (roll < 0.5) rarity = lower_summon_rarity(mob.rarity);
        } else {
          if (roll < 0.75) {
            rarity = lower_summon_rarity(mob.rarity, roll < 0.05 ? 2 : 1);
          }
        }
      }
      if (!spawn_child(Mob::fire_ant_soldier, rarity, released, total).valid()) {
        break;
      }
      ++released;
      brain.summon_timer += brain.behavior->mechanic("soldierReleaseInterval", 0.05);
    }
    if (released < total) {
      return;
    }
    bool alive = false;
    for (const auto child_id : brain.summons) {
      const auto* child = profile(child_id);
      if (child && child->mob == Mob::fire_ant_soldier && child->health > 0) {
        alive = true;
        break;
      }
    }
    if (!alive && mob.health > 0) {
      mob.health = 0;
      record(event::MobBurrowCleared{released}, entity, mob.owner_life, origin);
    }
    return;
  }

  if (mob.mob == Mob::garbage) {
    auto& released = brain.summons_released[Mob::fly];
    const bool dead = mob.health <= 0;
    const bool super = mob.rarity >= Rarity::super;
    if (super) {
      // Fly#Spawning: one Ultra for every newly crossed percent of lost HP;
      // this lifetime budget is independent of how many offspring remain alive.
      const double fraction = mob.max_health > 0 ? mob.health / mob.max_health : 1;
      brain.lowest_health_fraction =
          std::min(brain.lowest_health_fraction, std::clamp(fraction, 0.0, 1.0));
      const int due = static_cast<int>(std::floor((1 - brain.lowest_health_fraction) * 100 + 1e-9));
      while (released < due) {
        if (!spawn_child(Mob::fly, Rarity::ultra, released, 100).valid()) {
          break;
        }
        ++released;
      }
    } else if (!dead && elapsed_ + 1e-9 >= brain.summon_timer) {
      brain.summon_timer = elapsed_ + brain.behavior->mechanic("flySpawnIntervalSeconds", 10);
      int alive = 0;
      for (const auto child_id : brain.summons) {
        const auto* child = profile(child_id);
        if (child && child->health > 0 && child->mob == Mob::fly) {
          ++alive;
        }
      }
      if (alive < brain.behavior->mechanic("maxConcurrentFlies", 3) &&
          released < brain.behavior->mechanic("maxTotalFlies", 6) &&
          spawn_child(Mob::fly, mob.rarity, released, 6).valid()) {
        ++released;
      }
    }
    // A separate marker prevents a repeated death hook from rerolling. The
    // ordinary-rarity probability is a documented local choice; only the
    // Super guarantee is specified by the current wiki.
    if (dead && !brain.summons_released.contains(Mob::garbage)) {
      brain.summons_released[Mob::garbage] = 1;
      if (super ||
          rng_.unit(core::RngStream::ecology) < brain.behavior->mechanic("deathFlyChance", 0.5)) {
        spawn_child(Mob::fly, mob.rarity, 0, 1);
      }
    }
    return;
  }

  if (mob.mob == Mob::ant_hole) {
    // Wiki totals are lifetime totals for each individual hole. Regeneration or
    // killing an ant must not replenish a hole, and another hole's ants do not
    // consume this one's budget. The intermediate HP thresholds are local fits.
    const double fraction = mob.max_health > 0 ? mob.health / mob.max_health : 1;
    brain.lowest_health_fraction = std::min(brain.lowest_health_fraction, fraction);
    struct Wave {
      Mob kind;
      MobParameters::Key initial_key;
      int initial;
      MobParameters::Key total_key;
      int total;
      MobParameters::Key start_key;
      double start;
      MobParameters::Key end_key;
      double end;
    };
    static constexpr std::array waves{
        Wave{Mob::ant_baby, "initialBabyAnts", 3, "totalBabyAnts", 5, "babyReleaseStart", 1.0,
             "babyReleaseEnd", 0.93},
        Wave{Mob::ant_worker, "initialWorkerAnts", 2, "totalWorkerAnts", 8, "workerReleaseStart",
             0.95, "workerReleaseEnd", 0.6},
        Wave{Mob::ant_soldier, "initialSoldierAnts", 1, "totalSoldierAnts", 26,
             "soldierReleaseStart", 0.65, "soldierReleaseEnd", 0.0}};
    for (const auto& wave : waves) {
      const int initial =
          static_cast<int>(brain.behavior->mechanic(wave.initial_key, wave.initial));
      const int total = static_cast<int>(brain.behavior->mechanic(wave.total_key, wave.total));
      const double start = brain.behavior->mechanic(wave.start_key, wave.start);
      const double end = brain.behavior->mechanic(wave.end_key, wave.end);
      const double progress = std::clamp(
          (start - brain.lowest_health_fraction) / std::max(1e-9, start - end), 0.0, 1.0);
      const int due = initial + static_cast<int>(std::floor(progress * (total - initial) + 1e-9));
      auto& released = brain.summons_released[wave.kind];
      while (released < due) {
        auto rarity = mob.rarity;
        if (client_rarity(rarity) > 0 &&
            rng_.unit(core::RngStream::ecology) <
                brain.behavior->mechanic("lowerRarityAntChance", 0.5)) {
          rarity = lower_summon_rarity(rarity);
        }
        if (!spawn_child(wave.kind, rarity, released, total).valid()) {
          break;
        }
        ++released;
      }
    }
    const double queen_threshold = brain.behavior->mechanic("queenSpawnHealthPercent", 40) / 100;
    if (brain.lowest_health_fraction < queen_threshold &&
        brain.summons_released[Mob::ant_queen] == 0 &&
        spawn_child(Mob::ant_queen, mob.rarity, 0, 1).valid()) {
      ++brain.summons_released[Mob::ant_queen];
    }
    // Current English Digger#Spawning gives 10% for Ant Holes and takes
    // precedence over the conflicting Chinese 2%; a recording cannot measure it.
    if (fraction <= 0 && !brain.summons_released.contains(Mob::digger)) {
      auto& diggers = brain.summons_released[Mob::digger];
      if (rng_.unit(core::RngStream::ecology) <
              brain.behavior->mechanic("diggerSpawnChancePercent", 10) / 100 &&
          spawn_child(Mob::digger, mob.rarity, 0, 1).valid()) {
        ++diggers;
      }
    }
    // Only workers from this hole answer damage to it; unrelated wild workers
    // and the population belonging to another hole stay neutral.
    if (brain.target.valid() && elapsed_ - brain.last_damage_time < 0.25) {
      for (const auto child_id : brain.summons) {
        const auto* child = profile(child_id);
        auto* child_brain = mob_brains_.find(child_id);
        if (child && child->mob == Mob::ant_worker && child_brain) {
          child_brain->target = brain.target;
          child_brain->aggro = true;
          child_brain->memory_until = elapsed_ + aggro_memory_seconds;
        }
      }
    }
    return;
  }

  std::vector<const MobAbility*> summon_options;
  for (const auto& candidate : brain.behavior->abilities) {
    if (candidate.kind == MobAbilityKind::summon && candidate.active_for(mob.rarity) &&
        candidate.summon_kind != Mob::none) {
      summon_options.push_back(&candidate);
    }
  }
  if (summon_options.empty()) {
    return;
  }
  const auto pick_summon = [&]() -> const MobAbility* {
    if (summon_options.size() == 1) {
      return summon_options.front();
    }
    return summon_options[rng_.uniform_u64(core::RngStream::ecology) % summon_options.size()];
  };
  const auto* summon = pick_summon();
  if (has_shooter_specials(mob.mob) &&
      (brain.shooter_special != ShooterSpecial::summon || elapsed_ + 1e-9 < brain.special_started)) {
    return;
  }
  // A capped mother still waits for the next laying attempt.
  if (!brain.egg_pending) {
    brain.summon_timer =
        elapsed_ + std::max(1.0, summon->interval_seconds > 0
                                     ? summon->interval_seconds
                                     : brain.behavior->mechanic("summonIntervalSeconds", 2.5));
  }
  Rarity child_rarity = mob.rarity;
  if (has_shooter_specials(mob.mob) || mob.mob == Mob::bush) {
    // Ultra offspring cannot recursively use the Super+ summoning special.
    child_rarity = Rarity::ultra;
  } else if (mob.mob == Mob::ant_queen) {
    child_rarity = lower_summon_rarity(mob.rarity);
  } else if (mob.mob == Mob::rock || mob.mob == Mob::bubble) {
    child_rarity = mob.rarity == Rarity::super && rng_.unit(core::RngStream::ecology) < 0.5
                       ? Rarity::mythic
                       : Rarity::ultra;
  }
  const auto& summon_definition = mob_definition(summon->summon_kind);
  if (!summon_definition.rarities[child_rarity]) {
    // Name-only catalogue entries (status: missing) cannot be instantiated.
    return;
  }
  const int maximum =
      mob.mob == Mob::ant_queen ? static_cast<int>(brain.behavior->mechanic("soldierSummonCap", 20))
      : has_shooter_specials(mob.mob) ? static_cast<int>(brain.behavior->mechanic("maxSummons", 2))
      : mob.mob == Mob::rock ? static_cast<int>(maximum_entities)
      : summon->maximum > 0
          ? summon->maximum
          : std::max(1, static_cast<int>(brain.behavior->mechanic("maxSummons", 4)));
  const auto matches_summon_option = [&](Mob kind) {
    return std::ranges::any_of(summon_options, [kind](const MobAbility* option) {
      return option->summon_kind == kind;
    });
  };
  int alive = 0;
  for (const auto child_id : brain.summons) {
    const auto* child = profile(child_id);
    if (child && child->health > 0 &&
        (matches_summon_option(child->mob) ||
         (mob.mob == Mob::ant_queen && child->mob == Mob::ant_soldier))) {
      ++alive;
    }
  }
  if (alive >= maximum) {
    brain.egg_pending = false;
    return;
  }
  if (mob.mob == Mob::ant_queen) {
    if (!brain.egg_pending) {
      // Native state bit 2 starts before the egg exists. The egg appears at
      // the rear on the first tick after the roughly 0.3s laying pause.
      brain.egg_pending = true;
      brain.lay_pause_until = elapsed_ + brain.behavior->mechanic("eggLayPauseSeconds", 0.3);
      brain.movement_velocity = {};
      return;
    }
    if (elapsed_ + 1e-9 < brain.lay_pause_until) {
      return;
    }
    brain.egg_pending = false;
  }
  const int count = has_shooter_specials(mob.mob) ? 1 : std::max(1, summon->count);
  for (int index = 0; index < count && alive < maximum; ++index, ++alive) {
    const auto* chosen = index == 0 ? summon : pick_summon();
    if (!mob_definition(chosen->summon_kind).rarities[child_rarity]) {
      continue;
    }
    const auto spawned = spawn_child(chosen->summon_kind, child_rarity, index, count);
    if (!spawned.valid()) {
      continue;
    }
  }
}

bool WorldInstance::hatch_ant_egg(core::EntityId egg, MobPlacementIndex* placement) {
  if (store_.size() >= maximum_entities) {
    return false;
  }
  auto* found = mob_brains_.find(egg);
  const auto* egg_profile = profile(egg);
  const auto* egg_body = store_.find(egg);
  if (!found || !egg_profile || !egg_body || egg_profile->mob != Mob::ant_egg ||
      found->summoner_kind != Mob::ant_queen) {
    return false;
  }
  const auto parent = found->summoner;
  const auto home = found->home;
  const auto position = egg_body->position;
  const auto rarity = egg_profile->rarity;
  const auto owner = egg_profile->owner;
  const auto life = egg_profile->owner_life;
  const double radius = sample_mob_radius(Mob::ant_soldier, rarity);
  if (map_->mob_blocked(position, radius)) {
    return false;
  }
  auto* index = prepare_mob_placement(placement);
  // The shell and hatchling share a position in Ant-Hell-2. A free-space
  // search sees the still-present shell as a blocker and incorrectly ejects
  // the Soldier to another position.
  const auto soldier = spawn_mob_with_radius(Mob::ant_soldier, rarity, position, radius, index);
  if (!soldier.valid()) {
    return false;
  }
  profiles_.at(soldier).owner = owner;
  profiles_.at(soldier).owner_life = life;
  if (!owner.valid()) announce_spawn(Mob::ant_soldier, rarity);
  auto& brain = mob_brains_[soldier];
  brain.behavior = &catalog_->mob_behavior(Mob::ant_soldier);
  brain.summoner = parent;
  brain.summoner_kind = Mob::ant_queen;
  if (auto* mother = mob_brains_.find(parent)) {
    mother->summons.push_back(soldier);
  }
  brain.home = home;
  brain.hatch_time = elapsed_;
  erase_entity(egg);
  if (index) {
    index->remove(egg.slot);
  }
  record(event::MobHatch{}, soldier, life, position);
  return true;
}

}  // namespace florr::world
