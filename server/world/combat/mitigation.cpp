#include "world/combat/health_pass.hpp"


#include <algorithm>
#include <cmath>

namespace florr::world {

void WorldInstance::apply_petal_on_hit(core::LifeId life) {
  if (petals_disabled(life)) {
    return;
  }
  for (const auto i : petal_indices(life)) {
    auto& slot = petal_slots_[i];
    if (slot.kind != Petal::battery || !petal_enabled(slot) ||
        slot.charges <= 0 || !profile(slot.entity)) {
      continue;
    }
    const auto& behavior_value = petal_behavior(slot.kind);
    if (!behavior_value.defined) {
      continue;
    }
    if (behavior_value.ability == PetalAbility::lightning &&
        behavior_value.activation == PetalActivation::on_hit) {
      const auto* player = players_.find_life(life);
      const auto* owner = player ? store_.find(player->body) : nullptr;
      if (!player || !owner) {
        continue;
      }
      const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
      const double damage = rarity_attribute(rules, "lightning", slot.damage);
      const int bounces = static_cast<int>(rarity_attribute(rules, "bounces", 3));
      if (spawn_lightning(slot.entity, player->account, life, owner->position, damage,
                          std::max(1, bounces), behavior_value.param("range", 600),
                          // Captured survivors keep moving on the next tick.
                          // A fixed AI stun and erased inertia contradict those
                          // traces; any instantaneous input change is unresolved.
                          0)) {
        --slot.charges;
        // Resolve this discharge before the next Battery chooses a target.
        // The recording preserves the charges of later slots once the earlier
        // chain has killed every enemy in the initial search radius.
        apply_health_changes();
        if (slot.charges == 0) {
          break_petal(slot.entity, PetalBreakCause::battery_charges);
        }
      }
    }
  }
}

std::optional<double> WorldInstance::HealthPass::hit_multiplier(Hit hit) {
  auto [change, body, victim] = hit;
  if (change.amount < 0 && victim.kind == EntityKind::petal) {
    const auto* rules = world.definition_for_rarity(victim.petal, victim.rarity);
    if (rules && !rules->health && victim.petal != Petal::privet) {
      return std::nullopt;
    }
  }

  // Respawn protection blocks all damage from anyone.
  if (victim.kind == EntityKind::player && change.amount < 0 &&
      world.elapsed_ + 1e-9 < victim.status.invulnerable_until) {
    world.record(event::DamageBlocked{event::DamageBlocked::Reason::respawn_protection, 0,
                   {change.attacker, change.owner, change.attacker_life}},
                 body.id, body.life, body.position);
    return std::nullopt;
  }
  if (victim.kind == EntityKind::player && change.amount < 0 &&
      victim.status.burrow_until > world.elapsed_ &&
      change.cause != DamageCause::sponge_destroyed &&
      change.cause != DamageCause::sponge_repayment) {
    return std::nullopt;
  }
  double damage_multiplier = 1;
  if (victim.kind == EntityKind::mob) {
    const auto* attacker = world.profile(change.attacker);
    if (victim.mob == Mob::digger && change.amount < 0 &&
        (change.owner.valid() || (attacker && is_friendly_body(*attacker)))) {
      world.record(event::DamageBlocked{event::DamageBlocked::Reason::friendly_digger, 0,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      return std::nullopt;
    }
    if (victim.mob == Mob::fire_ant_burrow && change.amount <= 0) {
      world.record(event::DamageBlocked{event::DamageBlocked::Reason::fire_ant_swarm, 0,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      return std::nullopt;
    }
    // Read the catalog directly: effects can arrive before the first AI tick.
    if (change.amount <= 0 &&
        world.behavior(victim.mob).mechanic("invulnerable", 0) != 0) {
      world.record(event::DamageBlocked{event::DamageBlocked::Reason::invulnerable, 0,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      return std::nullopt;
    }
    auto* brain = world.mob_brains_.find(body.id);
    if (brain && brain->underground && change.amount < 0 && change.kind != DamageKind::poison &&
        change.kind != DamageKind::radiation) {
      return std::nullopt;
    }
    if (brain && brain->behavior) {
      const auto& defense = *brain->behavior;
      if (defense.defends(MobDefenseKind::immune_poison) && change.kind == DamageKind::poison) {
        world.record(event::DamageBlocked{event::DamageBlocked::Reason::immune_poison, 0,
                       {change.attacker, change.owner, change.attacker_life}},
                     body.id, body.life, body.position);
        return std::nullopt;
      }
      if (defense.defends(MobDefenseKind::immune_lightning) &&
          change.kind == DamageKind::lightning) {
        world.record(event::DamageBlocked{event::DamageBlocked::Reason::immune_lightning, 0,
                       {change.attacker, change.owner, change.attacker_life}},
                     body.id, body.life, body.position);
        return std::nullopt;
      }
      if (defense.defends(MobDefenseKind::damage_mitigation)) {
        auto& state = *brain;
        const auto& rarity_rules = world.mob_definition(victim.mob).rarities[victim.rarity];
        const int maximum =
            std::max(0, static_cast<int>(rarity_attribute(rarity_rules, "charges",
                                                          defense.mechanic("charges", 3.0))));
        const double interval =
            std::max(0.001, rarity_attribute(rarity_rules, "interval",
                                             defense.mechanic("chargeReloadSeconds", 1.0)));
        if (!state.mitigation_initialized) {
          state.mitigation_initialized = true;
          state.mitigation_charges = maximum;
        } else if (state.mitigation_charges < maximum &&
                   world.elapsed_ + 1e-9 >= state.mitigation_timer) {
          const int due = 1 + static_cast<int>(std::floor(
                                  (world.elapsed_ - state.mitigation_timer + 1e-9) / interval));
          state.mitigation_charges = std::min(maximum, state.mitigation_charges + due);
          state.mitigation_timer += due * interval;
        }
        if (state.mitigation_charges > 0 && change.amount < 0) {
          const double keep =
              std::clamp(1.0 + defense.mechanic("mitigationPercent", -98.0) / 100.0, 0.0, 1.0);
          world.record(event::DamageMitigated{event::DamageMitigated::Method::charges, -change.amount * (1 - keep),
                         {change.attacker, change.owner, change.attacker_life}},
                       body.id, body.life, body.position);
          if (state.mitigation_charges == maximum) {
            state.mitigation_timer = world.elapsed_ + interval;
          }
          --state.mitigation_charges;
          damage_multiplier = keep;
        }
      }
    }
  }
  // Ghosts are only damageable by flowers that carry ghost vision.
  if (victim.kind == EntityKind::mob && victim.invisible && change.amount < 0) {
    bool sees = false;
    if (change.owner.valid()) {
      if (const auto* owner = world.players_.find_account(change.owner)) {
        for (const auto i : world.petal_indices(owner->life)) {
          const auto& slot = world.petal_slots_[i];
          if (!world.petal_enabled(slot) ||
              world.petals_disabled(owner->life, slot.kind)) {
            continue;
          }
          if (slot.kind == Petal::goggles) {
            sees = true;
          }
        }
      }
    }
    if (!sees) {
      world.record(event::DamageBlocked{event::DamageBlocked::Reason::invisible, 0,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      return std::nullopt;
    }
  }
  const bool evadable = victim.kind == EntityKind::petal && victim.petal == Petal::chip
                            ? change.kind != DamageKind::lightning
                            : change.kind == DamageKind::physical;
  if (change.amount < 0 && victim.evasion > 0 && evadable) {
    const double roll = world.rng_.unit(core::RngStream::effects);
    if (roll < victim.evasion) {
      world.record(event::DamageDodged{{change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      return victim.kind == EntityKind::mob && victim.mob == Mob::fly
                 ? std::optional<double>{0}
                 : std::nullopt;
    }
  }
  if (change.pvp_body_petal && !world.catalog_->rift_mode()) {
    damage_multiplier *= 0.2;
  }
  return damage_multiplier;
}

double WorldInstance::HealthPass::mitigate_player_hit(Hit hit, double amount) {
  auto [change, body, victim] = hit;
  const bool contact = change.cause == DamageCause::body_contact || change.cause == DamageCause::mob_contact;
  if (contact && change.amount < 0) {
    const auto& life_stats = world.stats_.find(body.life);
    if (life_stats != world.stats_.end() && life_stats->second.collision_resistance > 0) {
      const double reduced = amount * (1.0 - life_stats->second.collision_resistance);
      world.record(event::DamageMitigated{event::DamageMitigated::Method::disc, amount - reduced,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      amount = reduced;
    }
  }
  if (contact && change.kind == DamageKind::physical && amount > 0) {
    // Body impacts trigger Battery immediately, including damage subsequently
    // deferred by Sponge. Poison, projectiles and Sponge repayments do not.
    world.apply_petal_on_hit(body.life);
  }
  // Salt reflects a share of incoming enemy damage before mitigation.
  const auto equipped = world.petal_indices(body.life);
  for (const auto i : equipped) {
    const auto& slot = world.petal_slots_[i];
    if (slot.kind != Petal::salt || !world.petal_enabled(slot)) {
      continue;
    }
    if (!slot.entity.valid() || !world.store_.find(slot.entity)) {
      continue;
    }
    const auto& behavior_value = world.petal_behavior(slot.kind);
    if (behavior_value.ability != PetalAbility::reflect) {
      continue;
    }
    auto attacker_id = change.attacker;
    bool enemy_flower = false;
    if (change.cause != DamageCause::salt_reflect &&
        interactions.relation(change.owner, victim.owner) == InteractionRules::Relation::enemy) {
      const auto* source = world.players_.find_life(change.attacker_life);
      if (source && source->account == change.owner && source->phase == sim::PlayerPhase::alive) {
        attacker_id = source->body;
        enemy_flower = true;
      }
    }
    const auto* attacker = world.store_.find(attacker_id);
    const auto* attacker_profile = world.profile(attacker_id);
    if (!attacker || !attacker_profile ||
        (attacker_profile->kind != EntityKind::mob && !enemy_flower)) {
      continue;
    }
    const double fraction = enemy_flower ? 0.2 : behavior_value.param("reflectFraction", 1.0);
    DamageEvent reflect;
    reflect.target = attacker_id;
    reflect.attacker = body.id;
    reflect.owner = enemy_flower ? victim.owner : change.owner;
    reflect.attacker_life = body.life;
    reflect.amount = -amount * fraction;
    reflect.armor_pierce = 1.0;
    reflect.cause = DamageCause::salt_reflect;
    followups.push_back(reflect);
    world.record(event::DamageReflected{amount * fraction,
                   {change.attacker, change.owner, change.attacker_life}},
                 body.id, body.life, body.position);
  }
  const bool sponge_repayment =
      change.cause == DamageCause::sponge_repayment || change.cause == DamageCause::sponge_destroyed;
  // Sponge defers all eligible damage. It has no health pool of its own;
  // Cotton/Rubber receive the periodic repayments later in the pipeline.
  for (const auto i : equipped) {
    const auto& slot = world.petal_slots_[i];
    if (!world.petal_enabled(slot)) {
      continue;
    }
    if (slot.kind != Petal::sponge) {
      continue;
    }
    auto* petal_body = world.store_.find(slot.entity);
    auto* petal_profile_value = world.profile(slot.entity);
    if (!petal_body || !petal_profile_value || petal_profile_value->health <= 0) {
      continue;
    }
    if (sponge_repayment || change.kind == DamageKind::poison || change.cause == DamageCause::salt_reflect) {
      continue;
    }
    const auto* rules = world.definition_for_rarity(slot.kind, slot.rarity);
    const double period = rarity_attribute(rules, "period", 3.0);
    const double absorbed = amount;
    if (absorbed <= 0) {
      continue;
    }
    petal_profile_value->sponge_damage.push_back(
        {absorbed, absorbed / std::max(0.001, period), change.kind == DamageKind::lightning});
    petal_profile_value->petal_counter += absorbed;
    amount = 0;
    world.record(event::DamageAbsorbed{event::DamageAbsorbed::Method::sponge, absorbed,
                   {change.attacker, change.owner, change.attacker_life}},
                 slot.entity, body.life, petal_body->position);
    // Keep absorbed damage for accounting, but distinguish its minimum native flash.
    world.record(event::SpongeHit{{{change.attacker, change.owner, change.attacker_life}, change.cause, change.kind, absorbed}},
                 body.id, body.life, body.position);

    break;
  }
  // Nazar absorbs 98% of any incoming damage instance (physical, lightning,
  // poison, radiation, sponge repayment, etc.) while it has charges.
  // Continuous poison/radiation ticks evaluate Nazar once per tick per flower
  // even when multiple sources or mid-tick expiry boundaries emit sub-events.
  const bool poison_tick =
      change.kind == DamageKind::poison || change.kind == DamageKind::radiation;
  if (amount > 0 && change.cause != DamageCause::blood_stinger_spawn) {
    if (poison_tick && nazar_poison_tick.contains(body.life)) {
      const double kept = amount * 0.02;
      world.record(event::DamageAbsorbed{event::DamageAbsorbed::Method::nazar, amount - kept,
                     {change.attacker, change.owner, change.attacker_life}},
                   nazar_poison_tick.at(body.life), body.life, body.position);
      amount = kept;
    } else {
      for (const auto i : equipped) {
        auto& slot = world.petal_slots_[i];
        if (slot.kind != Petal::nazar ||
            !world.petal_enabled(slot)) {
          continue;
        }
        if (!slot.entity.valid() || !world.store_.find(slot.entity) || slot.charges <= 0) {
          continue;
        }
        const double kept = amount * 0.02;
        const auto nazar_entity = slot.entity;
        world.record(event::DamageAbsorbed{event::DamageAbsorbed::Method::nazar, amount - kept,
                       {change.attacker, change.owner, change.attacker_life}},
                     nazar_entity, body.life, body.position);
        amount = kept;
        --slot.charges;
        if (poison_tick) {
          nazar_poison_tick.emplace(body.life, nazar_entity);
        }
        if (slot.charges == 0) {
          world.break_petal(slot.entity, PetalBreakCause::nazar_charges);
        }
        break;
      }
    }
  }
  return amount;
}

double WorldInstance::HealthPass::apply_resistance(Hit hit, double amount) {
  auto [change, body, victim] = hit;
  if (change.kind == DamageKind::physical) {
    const double armor = victim.armor - victim.status.armor_debuff;
    if (armor != 0 && amount > 0) {
      const double reduced = std::max(0.0, amount - armor * (1 - change.armor_pierce));
      world.record(event::DamageMitigated{event::DamageMitigated::Method::armor, amount - reduced,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
      amount = reduced;
    }
    if (victim.kind == EntityKind::petal && victim.petal == Petal::bone) {
      victim.armor *= 0.5;
    }
    if (victim.kind == EntityKind::player) {
      if (auto* root = world.active_root(body.life); root && root->charges > 0) {
        --root->charges;
        if (const auto* rules = world.definition_for_rarity(root->kind, root->rarity)) {
          if (const auto row = rules->attributes.find("flower_armor");
              row != rules->attributes.end()) {
            victim.armor = std::max(0.0, victim.armor - row->second);
          }
        }
      }
    }
  } else if (change.kind == DamageKind::poison) {
    const auto& life_stats = world.stats_.find(body.life);
    const double resistance =
        life_stats == world.stats_.end() ? 0.0 : life_stats->second.poison_resistance;
    amount *= std::clamp(1.0 - resistance, 0.0, 1.0);
  }
  return amount;
}

double WorldInstance::HealthPass::absorb_with_petals(Hit hit, double amount) {
  auto [change, body, victim] = hit;
  // The current Petals wiki explicitly orders Cotton/Lotus left to right:
  // an earlier Cotton can spend health before a later Lotus negates poison.
  absorbers.clear();
  for (const auto i : world.petal_indices(body.life)) {
    const auto& slot = world.petal_slots_[i];
    if (world.petal_enabled(slot) &&
        (slot.kind == Petal::cotton || slot.kind == Petal::magic_cotton ||
         (slot.kind == Petal::rubber && change.kind == DamageKind::lightning) ||
         slot.kind == Petal::lotus)) {
      absorbers.push_back(&slot);
    }
  }
  std::stable_sort(absorbers.begin(), absorbers.end(), [](const auto* left, const auto* right) {
    return left->loadout_slot < right->loadout_slot;
  });
  for (const auto* slot : absorbers) {
    if (slot->kind == Petal::lotus) {
      if (change.kind != DamageKind::poison || change.interval_seconds <= 0) {
        continue;
      }
      const auto* rules = world.definition_for_rarity(slot->kind, slot->rarity);
      if (!rules) {
        continue;
      }
      const auto attr = rules->attributes.find("poison_resistance");
      if (attr == rules->attributes.end()) {
        continue;
      }
      const double start = change.interval_start > 0 ? change.interval_start
                                                     : world.elapsed_ - change.interval_seconds;
      auto [budget, inserted] = lotus_budgets.try_emplace(
          std::tuple{body.id, slot->loadout_slot, slot->copy_index, start},
          attr->second * change.interval_seconds);
      (void)inserted;
      const double negated = std::min(amount, budget->second);
      amount -= negated;
      budget->second -= negated;
      continue;
    }
    auto* absorber = world.profile(slot->entity);
    if (!absorber || absorber->health <= 0 || amount <= 0) {
      continue;
    }
    if (slot->kind == Petal::magic_cotton) {
      const auto* rules = world.definition_for_rarity(slot->kind, slot->rarity);
      const double ratio = rarity_attribute(rules, "damage_absorption_per_mana", 0);
      if (ratio <= 0) {
        continue;
      }
      auto& mana = world.mana_[body.life];
      const double absorbed = std::min(amount, mana * ratio);
      mana = std::max(0.0, mana - absorbed / ratio);
      amount -= absorbed;
      if (absorbed > 0) {
        world.record(event::DamageAbsorbed{event::DamageAbsorbed::Method::magic_cotton, absorbed,
                       {change.attacker, change.owner, change.attacker_life}},
                     slot->entity, body.life, body.position);
        world.record(event::ManaSpent{ManaUse::magic_cotton, absorbed / ratio},
                     slot->entity, body.life, body.position);
      }
      continue;
    }
    const double absorbed = std::min(amount, absorber->health);
    absorber->health -= absorbed;
    amount -= absorbed;
    world.record(event::DamageAbsorbed{slot->kind == Petal::rubber
                   ? event::DamageAbsorbed::Method::rubber : event::DamageAbsorbed::Method::cotton, absorbed, {change.attacker, change.owner, change.attacker_life}},
                 slot->entity, body.life, body.position);
  }
  return amount;
}

}  // namespace florr::world
