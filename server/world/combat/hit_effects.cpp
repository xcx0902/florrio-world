#include "world/combat/health_pass.hpp"

#include "world/combat/damage.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

void WorldInstance::HealthPass::provoke_mob(Hit hit, bool digger_attack) {
  auto [change, body, victim] = hit;
  if (victim.mob == Mob::barrel) {
    if (auto* found = world.mob_brains_.find(body.id)) {
      found->aura_open = true;
    }
  }
  core::EntityId wild_provoker;
  if (!change.owner.valid()) {
    if (digger_attack) {
      wild_provoker = change.attacker;
    } else if (const auto* attacker = world.profile(change.attacker)) {
      core::EntityId source_id = change.attacker;
      if (attacker->kind == EntityKind::petal && attacker->projectile_source.valid()) {
        source_id = attacker->projectile_source;
        attacker = world.profile(source_id);
      }
      const auto* source_body = attacker ? world.store_.find(source_id) : nullptr;
      if (attacker && attacker->kind == EntityKind::mob && attacker->mob == Mob::gambler &&
          attacker->health > 0 && source_body && source_body->alive) {
        wild_provoker = source_id;
      }
    }
  }
  if (!change.owner.valid() && !wild_provoker.valid()) {
    return;
  }
  auto* found = world.mob_brains_.find(body.id);
  if (!found || !found->behavior) {
    return;
  }
  if (!found->target.valid() && !world.pyramid_illuminated(body.position, victim.radius)) {
    return;
  }
  auto& brain = *found;
  const bool firefly_radiation =
      (victim.mob == Mob::firefly || victim.mob == Mob::firefly_magic) &&
      (change.kind == DamageKind::radiation ||
       (change.kind == DamageKind::poison && change.cause == DamageCause::radiation));
  const bool gated =
      !firefly_radiation && brain.behavior->aggro_min_rarity &&
      client_rarity(victim.rarity) < client_rarity(*brain.behavior->aggro_min_rarity);
  // Passive mobs never retaliate from plain damage; only a forced
  // provocation (Uranium, Light Bulb) wakes them.
  // Petals and already-consumed projectiles provoke their living owner.
  // A live friendly mob instead provokes retaliation against its own body.
  // Require the damage's owner life so old sources cannot provoke after
  // their flower dies, respawns or leaves this world.
  const auto* owner = world.players_.find_account(change.owner);
  const auto* owner_body = owner ? world.store_.find(owner->body) : nullptr;
  const auto* owner_profile = owner ? world.profile(owner->body) : nullptr;
  const bool current_owner = owner && owner->phase == sim::PlayerPhase::alive &&
                             owner->life == change.attacker_life && owner_body &&
                             owner_body->alive && owner_body->life == owner->life &&
                             owner_profile && owner_profile->kind == EntityKind::player &&
                             owner_profile->owner == change.owner && owner_profile->health > 0;
  core::EntityId provoker = current_owner ? owner->body : wild_provoker;
  if (current_owner) {
    const auto* attacker = world.store_.find(change.attacker);
    const auto* attacker_profile = world.profile(change.attacker);
    if (attacker && attacker->alive && attacker_profile &&
        attacker_profile->kind == EntityKind::mob && attacker_profile->owner == change.owner &&
        attacker_profile->owner_life == change.attacker_life && attacker_profile->health > 0) {
      provoker = attacker->id;
    }
    // A colony reacts to damage to its own nest/queen, rather than
    // waking every ant of the same species elsewhere in the world.
    const Mob defender = victim.mob == Mob::ant_hole    ? Mob::ant_worker
                         : victim.mob == Mob::ant_queen ? Mob::ant_soldier
                                                        : Mob::none;
    if (defender != Mob::none) {
      for (const auto child_id : brain.summons) {
        const auto* child = world.profile(child_id);
        auto* child_brain = world.mob_brains_.find(child_id);
        if (!child || child->mob != defender || child->health <= 0 || !child_brain) {
          continue;
        }
        world.provoke_target(*child_brain, child_id, provoker);
      }
    }
  }
  if (provoker.valid() && victim.mob == Mob::termite_egg) {
    world.entity_query_->query(core::aabb_around(body.position, 2000), psionic_candidates);
    for (const auto slot : psionic_candidates) {
      const auto* other = world.store_.find_slot(slot);
      const auto* candidate = other ? world.profile(other->id) : nullptr;
      if (!other || !candidate || !other->alive || candidate->health <= 0 ||
          candidate->owner.valid() || !is_psionic_mob(candidate->mob) ||
          (other->position - body.position).squared_length() > 2000 * 2000) {
        continue;
      }
      if (auto* child = world.mob_brains_.find(other->id)) {
        world.provoke_target(*child, other->id, provoker);
      }
    }
  }
  if (!gated && provoker.valid() && brain.behavior->aggro != MobAggro::object &&
      brain.behavior->aggro != MobAggro::ally &&
      (brain.behavior->aggro != MobAggro::passive || victim.mob == Mob::moth)) {
    if (world.provoke_target(brain, body.id, provoker) && victim.mob == Mob::moth) {
      brain.fled = true;
    }
  }
  brain.last_damage_time = world.elapsed_;
}

void WorldInstance::HealthPass::apply_statuses(Hit hit, const TalentEffects& source_talents) {
  auto [change, body, victim] = hit;
  // Payload statuses apply even when the raw damage is fully mitigated.
  if (change.poison_dps > 0 && victim.kind != EntityKind::petal) {
    const double duration = change.poison_seconds * source_talents.poison_duration;
    PoisonEffect effect{change.poison_dps * source_talents.poison,
                        world.elapsed_ + duration,
                        change.attacker,
                        change.attacker_life,
                        change.owner,
                        change.poison_mob};
    auto& effects = victim.status.poison_effects;
    const auto same = std::find_if(effects.begin(), effects.end(), [&](const auto& previous) {
      return previous.source == effect.source && previous.dps == effect.dps;
    });
    if (same == effects.end()) {
      effects.push_back(effect);
    } else {
      same->until = std::max(same->until, effect.until);
    }
    if (duration > 0) {
      victim.status.poison_duration = std::max(victim.status.poison_duration, duration);
    }
    victim.status.refresh_poison(world.elapsed_);
  }
  if (change.armor_debuff > 0) {
    victim.status.armor_debuffs.push_back({change.armor_debuff,
                                           world.elapsed_ + change.armor_debuff_seconds,
                                           change.armor_debuff_stacks});
    if (change.armor_debuff_seconds > 0) {
      victim.status.armor_debuff_duration =
          std::max(victim.status.armor_debuff_duration, change.armor_debuff_seconds);
    }
    victim.status.refresh_armor_debuffs(world.elapsed_);
  }
  if (change.heal_reduction > 0) {
    // Frozen English tooltip: 20%, "Stacks with itself", duration 30s.
    // Per-hit expiry is a local model; the client exports no timer algorithm.
    victim.status.healing_debuffs.emplace_back(change.heal_reduction,
                                               world.elapsed_ + change.heal_reduction_seconds);
    if (change.heal_reduction_seconds > 0) {
      victim.status.heal_reduction_duration =
          std::max(victim.status.heal_reduction_duration, change.heal_reduction_seconds);
    }
    victim.status.refresh_healing_debuffs(world.elapsed_);
  }
  if (change.slow_factor < 1 && change.slow_seconds > 0) {
    victim.status.slow_factor = std::min(victim.status.slow_factor, change.slow_factor);
    victim.status.slow_until =
        std::max(victim.status.slow_until, world.elapsed_ + change.slow_seconds);
    victim.status.slow_duration = std::max(victim.status.slow_duration, change.slow_seconds);
    victim.status.slow_rarity = change.slow_rarity;
    victim.status.slow_electric = change.slow_electric;
  }
  if (change.knockback > 0) {
    auto* pushed = &victim;
    auto* pushed_body = &body;
    // Leech damage/status belongs to the head; the struck segment keeps its
    // own physical response and radius, including a Jelly hitting its tail.
    if (change.attacker == change.contact_petal) {
      auto* part = world.profile(change.contact_mob);
      auto* part_body = world.store_.find(change.contact_mob);
      if (part && part_body && part->health_owner == body.id) {
        pushed = part;
        pushed_body = part_body;
      }
    }
    if (pushed->map_object == MapObjectKind::none &&
        (pushed->kind == EntityKind::mob || pushed->kind == EntityKind::player ||
         pushed->kind == EntityKind::projectile)) {
      const auto* source = world.profile(change.attacker);
      const auto* origin = source ? world.store_.find(change.attacker) : nullptr;
      double impulse = change.knockback;
      if (source && source->petal == Petal::jelly) {
        // Ocean-3 isolates two exchanges: 7500 * 500 / 150^2 each.
        // The added impulse points away from the flower, not the petal.
        if (const auto* owner = world.players_.find_life(source->owner_life)) {
          origin = world.store_.find(owner->body);
        }
        impulse *= 500 / (pushed->radius * pushed->radius);
      }
      const auto direction = core::normalized_or(
          pushed_body->position - (origin ? origin->position : pushed_body->position),
          {1, 0}, 1e-9);
      if (pushed->kind == EntityKind::projectile) pushed->velocity += direction * impulse;
      else pushed->knockback += direction * impulse;
    }
  }
}

void WorldInstance::HealthPass::commit_damage(Hit hit, double amount, bool digger_attack,
                                             double hit_damage) {
  auto [change, body, victim] = hit;
  const auto before = victim.health;
  if (victim.kind == EntityKind::mob) {
    auto* brain = world.mob_brains_.find(body.id);
    if (brain && victim.status.undead(world.elapsed_)) {
      // Undead still accepts slows and knockback, and resisted hits count
      // toward loot contribution without creating damage-based healing.
      credit_damage(hit, -amount, digger_attack, false);
      world.last_damage_[change.target] = change;
      world.record(event::DamageBlocked{event::DamageBlocked::Reason::mob_undead, amount,
                     {change.attacker, change.owner, change.attacker_life}, change.kind, hit_damage},
                   body.id, body.life, body.position);
      return;
    }
    if (brain && brain->behavior && brain->undead_until == 0 && amount >= before &&
        before > 0 && brain->behavior->ability(MobAbilityKind::undead_revive)) {
      const auto& rules = world.mob_definition(victim.mob).rarities[victim.rarity];
      const double duration =
          rarity_attribute(rules, "undead_duration", client_rarity(victim.rarity) + 1);
      brain->undead_until = world.elapsed_ + duration;
      victim.status.undead_until = brain->undead_until;
      victim.status.undead_duration = duration;
      victim.status.shield = 0;
      amount = std::max(0.0, before - 1);
      world.last_damage_[change.target] = change;
      world.record(event::MobUndead{event::MobUndead::Trigger::fatal_damage, duration,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
    }
  }
  if (victim.kind == EntityKind::player && amount >= before) {
    const auto talent = world.talent_stats(victim.owner);
    if (talent.second_chance_seconds > 0 &&
        world.second_chance_ready_[victim.owner] <= world.elapsed_ + 1e-9) {
      world.second_chance_ready_[victim.owner] = world.elapsed_ + talent.second_chance_cooldown;
      victim.status.invulnerable_until = world.elapsed_ + talent.second_chance_seconds;
      victim.status.second_chance_until = victim.status.invulnerable_until;
      amount = std::max(0.0, before - 1.0);
      world.record(event::SecondChance{talent.second_chance_seconds,
                     {change.attacker, victim.owner, body.life}},
                   body.id, body.life, body.position);
    }
    if (amount >= before && !interactions.corrupted(body.life) &&
        !world.petals_disabled(body.life, Petal::bandage)) {
      const PetalRarityRules* bandage = nullptr;
      std::optional<std::size_t> bandage_slot;
      double duration = 0;
      for (const auto i : world.petal_indices(body.life)) {
        const auto& slot = world.petal_slots_[i];
        if (slot.kind != Petal::bandage || !world.petal_enabled(slot)) {
          continue;
        }
        const auto* rules = world.definition_for_rarity(slot.kind, slot.rarity);
        const double candidate = rarity_attribute(rules, "undead_duration", 0);
        if (candidate > duration) {
          duration = candidate;
          bandage = rules;
          bandage_slot = slot.loadout_slot;
        }
      }
      if (duration > 0) {
        victim.status.undead_until = world.elapsed_ + duration;
        victim.status.undead_duration = duration;
        victim.status.undead_unrevivable =
            rarity_attribute(bandage, "unrevivable_duration", 30);
        victim.status.undead_slot = bandage_slot;
        victim.status.shield = 0;
        amount = std::max(0.0, before - 1.0);
        world.record(event::BandageUndead{duration, {change.attacker, victim.owner, body.life}},
                     body.id, body.life, body.position);
      }
    }
  }
  victim.health = std::clamp(before - amount, 0.0, victim.max_health);
  const auto applied = victim.health - before;
  const event::Hit recorded_hit{{change.attacker, change.owner, change.attacker_life},
                                change.cause, change.kind, hit_damage};
  if (applied == 0) {
    world.record(event::DamageHit{recorded_hit}, body.id, body.life, body.position);
    return;
  }
  if (applied < 0 && victim.kind == EntityKind::mob && victim.mob == Mob::dandelion) {
    if (auto* brain = world.mob_brains_.find(body.id); brain && !brain->dandelion_firing) {
      brain->dandelion_firing = true;
      brain->attack_timer = world.elapsed_;
    }
  }
  world.record(event::HealthChange{applied, recorded_hit}, body.id, body.life, body.position);

  world.last_damage_[change.target] = change;
  if (victim.health == 0 && victim.kind == EntityKind::player) {
    victim.killer_mob.reset();
    victim.poison_death = change.kind == DamageKind::poison;
    if (const auto* attacker = world.profile(change.attacker); !victim.poison_death && attacker &&
                                                               attacker->kind == EntityKind::mob &&
                                                               attacker->mob != Mob::none) {
      victim.killer_mob.emplace(attacker->mob, attacker->rarity);
    }
  }
  if (victim.kind == EntityKind::player && change.amount < 0) {
    std::vector<core::EntityId> powders;
    for (const auto i : world.petal_indices(body.life)) {
      const auto& slot = world.petal_slots_[i];
      if (slot.kind == Petal::powder && world.petal_enabled(slot) &&
          slot.entity.valid()) {
        powders.push_back(slot.entity);
      }
    }
    for (const auto powder : powders) {
      world.break_petal(powder, PetalBreakCause::powder_flower_damaged);
    }
  }
  if (victim.kind == EntityKind::mob) {
    if (victim.rarity >= Rarity::super && applied < 0 && change.owner.valid() &&
        !victim.owner.valid() && !victim.segment && victim.map_object == MapObjectKind::none) {
      world.super_damage_[change.target][change.owner] += -applied;
    }
    credit_damage(hit, applied, digger_attack);
  } else if (victim.kind == EntityKind::player &&
             interactions.pvp_target(change.owner, victim)) {
    credit_damage(hit, applied, false);
  }
  if (change.lifesteal > 0 && change.attacker.valid()) {
    const double healed = -applied * change.lifesteal;
    if (healed > 0) {
      DamageEvent followup;
      followup.target = change.attacker;
      followup.amount = healed;
      followup.kind = DamageKind::true_damage;
      followup.cause = DamageCause::lifesteal;
      followups.push_back(followup);
    }
  }
}

void WorldInstance::HealthPass::credit_damage(Hit hit, double applied, bool digger_attack,
                                              bool healing) {
  const auto& change = hit.change;
  if (change.owner.valid()) {
    const auto* source = world.players_.find_life(change.attacker_life);
    const auto* flower_profile = source ? world.profile(source->body) : nullptr;
    if (flower_profile && flower_profile->status.undead(world.elapsed_)) {
      return;
    }
    if (hit.victim.kind == EntityKind::mob) {
      world.contributions_[change.target][change.owner] += -applied;
      if (auto* ant = world.mob_brains_.find(change.target);
          ant && ant->summoner_kind == Mob::fire_ant_burrow && world.profile(ant->summoner)) {
        // The burrow has no damageable body. Hits on its own swarm carry the
        // contribution and killer attribution through to its eventual reward.
        world.contributions_[ant->summoner][change.owner] += -applied;
        world.last_damage_[ant->summoner] = change;
      }
    }
    const auto* attacking_petal = world.profile(change.attacker);
    const auto* flower = world.players_.find_life(change.attacker_life);
    if (healing && attacking_petal && attacking_petal->petal == Petal::fang && flower &&
        flower->phase == sim::PlayerPhase::alive &&
        (change.cause == DamageCause::petal_contact || change.cause == DamageCause::projectile_contact)) {
      const auto* rules = world.definition_for_rarity(Petal::fang, attacking_petal->rarity);
      const double raw = rarity_attribute(rules, "damage_healed", 0.35);
      const double share = raw > 1 ? raw / 100.0 : raw;
      DamageEvent heal;
      heal.target = flower->body;
      heal.attacker = change.attacker;
      heal.owner = change.owner;
      heal.attacker_life = change.attacker_life;
      heal.amount =
          -applied * std::clamp(share, 0.0, 1.0) * world.player_stats(flower->life).heal_multiplier;
      heal.cause = DamageCause::fang_heal;
      world.apply_damage(heal);
    }
  } else if (digger_attack) {
    auto credit = world.contributions_[change.attacker];
    if (auto* source = world.mob_brains_.find(change.attacker)) {
      if (const auto parent = world.contributions_.find(source->summoner);
          parent != world.contributions_.end()) {
        for (const auto& [account, contribution] : parent->second) {
          credit[account] = std::max(credit[account], contribution);
        }
      }
    }
    double total = 0;
    for (const auto& [account, contribution] : credit) {
      (void)account;
      total += contribution;
    }
    if (total > 0) {
      for (const auto& [account, contribution] : credit) {
        world.contributions_[change.target][account] += -applied * contribution / total;
      }
    }
  }
}

}  // namespace florr::world
