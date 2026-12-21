#include "world/combat/health_pass.hpp"

#include "world/combat/damage.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

void WorldInstance::apply_damage(const DamageEvent& event) {
  if (!event.target.valid()) {
    return;
  }
  pending_health_.push_back(event);
}

void WorldInstance::apply_health_changes() {
  std::optional<EntityQuery> targets;
  if (!entity_query_) {
    targets.emplace(*this);
  }
  std::vector<DamageEvent> changes;
  changes.swap(pending_health_);
  for (auto& change : changes) {
    if (const auto* segment = profile(change.target); segment && segment->health_owner.valid()) {
      change.target = segment->health_owner;
    }
  }
  // Ordinary effects keep their established deterministic order. Contact
  // exchanges follow in discovery order, with each retaliation preceding the
  // next outgoing hit. Sorting them by victim would apply all ten hits at
  // full durability and let dead participants keep attacking.
  const auto contact_begin =
      std::stable_partition(changes.begin(), changes.end(),
                            [](const auto& change) { return !change.contact_petal.valid(); });
  std::stable_sort(changes.begin(), contact_begin, [](const auto& left, const auto& right) {
    if (left.target != right.target) {
      return left.target < right.target;
    }
    if (left.attacker != right.attacker) {
      return left.attacker < right.attacker;
    }
    return left.amount < right.amount;
  });
  HealthPass(*this).resolve(changes);
  if (!pending_health_.empty()) {
    apply_health_changes();
  }
  for (auto& [id, segment] : profiles_) {
    (void)id;
    if (const auto* head = profile(segment.health_owner); head) {
      segment.health = head->health;
      segment.max_health = head->max_health;
      segment.status = head->status;
    }
  }
}

void WorldInstance::HealthPass::resolve(std::span<DamageEvent> changes) {
  collect_connections(changes);
  for (auto& change : changes) {
    if (change.contact_petal.valid() && !begin_contact(change)) {
      continue;
    }
    auto* body = world.store_.find(change.target);
    auto* victim = world.profile(change.target);
    if (body && body->alive && victim && std::isfinite(change.amount)) {
      resolve_hit({change, *body, *victim});
    }
  }
  for (const auto& followup : followups) {
    world.apply_damage(followup);
  }
}

bool WorldInstance::HealthPass::begin_contact(DamageEvent& change) {
  const auto* petal = world.profile(change.contact_petal);
  const auto* mob = world.profile(change.contact_mob);
  if (mob && mob->health_owner.valid()) {
    mob = world.profile(mob->health_owner);
  }
  if (change.attacker == change.contact_petal) {
    contact_exchange_active = petal && petal->health > 0 && mob && mob->health > 0;
    if (!contact_exchange_active) {
      return false;
    }
    // Both sides exchange their pre-hit damage, even in the round that kills
    // the target. A persistent Pearl's next round uses its remaining HP.
    contact_retaliation_scale = contact_damage(*mob, 1);
    change.amount = -contact_damage(*petal, -change.amount);
    if (petal->petal == Petal::dice && petal->owner_life.valid()) {
      const double chance =
          std::clamp(0.05 + 0.04 * world.player_stats(petal->owner_life).luck, 0.0, 1.0);
      if (world.rng_.unit(core::RngStream::effects) < chance) {
        change.amount *= 35;
        world.record(event::DiceCritical{-change.amount},
                     change.attacker, petal->owner_life, world.store_.find(change.attacker)->position);
      }
    }
  } else if (!contact_exchange_active || !petal || petal->health <= 0 || !mob) {
    return false;
  } else {
    change.amount *= contact_retaliation_scale;
  }
  return true;
}

void WorldInstance::HealthPass::resolve_hit(Hit hit) {
  auto [change, body, victim] = hit;
  if (victim.kind == EntityKind::npc) return;
  // Death is settled after all hits, including queued healing and lifesteal.
  // Only a rescue or respawn may restore a flower after a lethal hit.
  if (victim.kind == EntityKind::player &&
      (victim.health <= 0 || victim.status.undead(world.elapsed_))) {
    return;
  }
  if (victim.kind == EntityKind::mob &&
      ((victim.mob == Mob::tomb && victim.health <= 0) ||
       (change.amount > 0 && (victim.status.undead(world.elapsed_) ||
                              (victim.health <= 0 && victim.status.undead_duration > 0))))) {
    return;
  }
  // Entry and transfer discard the provisional shells before the first reload.
  if (change.cause == DamageCause::blood_stinger_spawn && !world.profile(change.attacker)) {
    return;
  }
  if (change.amount <= 0 && change.kind == DamageKind::physical && !change.psionic_shared) {
    const auto* source = world.profile(change.attacker);
    if (source && source->kind == EntityKind::petal && source->petal == Petal::privet) {
      // Resolve at contact time, after segment redirection and preceding poison hits.
      const double dps = victim.status.poisoned(world.elapsed_) ? victim.status.poison_dps : 0;
      change.amount = -dps * rarity_attribute(
          world.definition_for_rarity(Petal::privet, source->rarity), "extra_poison", 0.2);
      change.kind = DamageKind::poison;
      change.cause = DamageCause::privet;
    }
  }
  if (change.amount <= 0 && change.kind == DamageKind::physical && !change.psionic_shared) {
    const auto* source = world.profile(change.attacker);
    if (source && source->kind == EntityKind::petal && source->petal == Petal::claw) {
      // Evaluate each exchange against the victim's current HP, after the
      // preceding exchange. Only ordinary damage scales with petal durability.
      const bool flower = victim.kind == EntityKind::player || victim.mob == Mob::mecha_flower ||
                          victim.mob == Mob::gambler;
      const double scale = flower ? 0.5 : 1;
      change.amount *= scale;
      if (victim.health > victim.max_health * 0.8) {
        change.amount -=
            rarity_attribute(world.definition_for_rarity(Petal::claw, source->rarity),
                             "extra_damage", 0) * scale;
      }
    }
  }
  const auto multiplier = hit_multiplier(hit);
  if (!multiplier) {
    return;
  }
  if (change.amount > 0) {
    heal(hit);
    return;
  }
  split_damage(hit);
  double amount = -change.amount * multiplier.value();
  if (change.cause == DamageCause::body_contact) {
    if (const auto* source = world.profile(change.attacker);
        source && source->kind == EntityKind::player && source->status.undead(world.elapsed_)) {
      amount *= 0.25;
    }
  }
  TalentEffects source_talents;
  if (const auto* owner = world.players_.find_life(change.attacker_life)) {
    source_talents = world.talent_stats(owner->account);
  }
  if (change.kind == DamageKind::poison && change.cause != DamageCause::poison &&
      change.cause != DamageCause::privet) {
    amount *= source_talents.poison;
  }
  if (victim.kind == EntityKind::player) {
    amount = mitigate_player_hit(hit, amount);
  }
  if (victim.kind == EntityKind::petal && victim.petal == Petal::glass) {
    // Glass never loses health while it is out; it only expires on reload.
    world.record(event::DamageBlocked{event::DamageBlocked::Reason::glass, 0,
                   {change.attacker, change.owner, change.attacker_life}},
                 body.id, body.life, body.position);
    return;
  }
  amount = apply_resistance(hit, amount);
  if (victim.kind == EntityKind::player) {
    amount = absorb_with_petals(hit, amount);
  }
  const double hit_damage = amount;
  bool digger_attack = false;
  if (victim.kind == EntityKind::mob && amount > 0) {
    const auto* attacker = world.profile(change.attacker);
    if (attacker && attacker->mob == Mob::digger && attacker->kind == EntityKind::mob &&
        attacker->health > 0) {
      const auto* source = world.store_.find(change.attacker);
      digger_attack = source && source->alive;
    }
    provoke_mob(hit, digger_attack);
  }
  if (victim.status.shield > 0 && amount > 0) {
    const double absorbed = std::min(victim.status.shield, amount);
    victim.status.shield -= absorbed;
    victim.status.shield = std::max(0.0, victim.status.shield);
    const auto shown_damage =
        absorbed == amount && change.cause != DamageCause::sponge_repayment ? hit_damage : 0;
    world.record(event::ShieldAbsorb{absorbed,
                     {{change.attacker, change.owner, change.attacker_life},
                      change.cause, change.kind, shown_damage}},
                 body.id, body.life, body.position);
    amount -= absorbed;
  }
  if (change.cause == DamageCause::blood_stinger_spawn) {
    // Shields and damage absorbers pay first. The remaining cost cannot kill
    // the flower or consume Second Chance, even when several copies spawn.
    amount = std::min(amount, std::max(0.0, victim.health - 1.0));
  }
  if (amount <= 0 && change.poison_dps <= 0 && change.armor_debuff == 0 &&
      change.heal_reduction == 0 && std::abs(change.slow_factor - 1) < 1e-9 &&
      change.knockback <= 0 && (change.chain <= 0 || change.chain_damage <= 0)) {
    return;
  }
  apply_statuses(hit, source_talents);
  if (amount > 0) {
    commit_damage(hit, amount, digger_attack, hit_damage);
  }
  // Electricity is a separate payload, even when Fly evades physical contact.
  if (change.chain > 0 && change.chain_damage > 0) {
    world.spawn_lightning(change.attacker, change.owner, change.attacker_life, body.position,
                          change.chain_damage, change.chain, 260, 0.3);
  }
}

void WorldInstance::HealthPass::heal(Hit hit) {
  auto [change, body, victim] = hit;
  const double heal = change.amount * std::clamp(1.0 - victim.status.heal_reduction, 0.0, 1.0);
  const double before = victim.health;
  victim.health = std::clamp(before + heal, 0.0, victim.max_health);
  const double applied_heal = victim.health - before;
  if (victim.mob == Mob::starfish && victim.health >= victim.max_health) {
    if (auto* brain = world.mob_brains_.find(body.id)) {
      brain->defensive = false;
    }
  }
  if (applied_heal > 0) {
    world.record(event::HealthChange{applied_heal,
                   {{change.attacker, change.owner, change.attacker_life}, change.cause}},
                 body.id, body.life, body.position);
  }
  const auto life_stats = world.stats_.find(body.life);
  if (life_stats != world.stats_.end() && life_stats->second.shield_conversion > 0) {
    const double overheal = heal - applied_heal;
    if (overheal > 0) {
      const double granted = overheal * life_stats->second.shield_conversion;
      victim.status.shield = std::min(victim.max_health, victim.status.shield + granted);
      victim.status.shield_max = std::max(victim.status.shield_max, victim.status.shield);
      world.record(event::ShieldGrant{granted, {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
    }
  }
}

void WorldInstance::HealthPass::collect_connections(std::span<const DamageEvent> changes) {
  std::vector<core::LifeId> relic_auras;
  if (std::ranges::any_of(changes, [](const auto& change) {
        return change.amount < 0 && !change.psionic_shared;
      })) {
    for (const auto& slot : world.petal_slots_) {
      if (slot.kind != Petal::relic || !world.petal_enabled(slot) ||
          world.petals_disabled(slot.owner_life, slot.kind)) {
        continue;
      }
      psionic_players.insert(slot.owner_life);
      if (slot.rarity >= Rarity::eternal) {
        relic_auras.push_back(slot.owner_life);
      }
    }
  }
  for (const auto aura_life : relic_auras) {
    const auto* source = world.players_.find_life(aura_life);
    const auto* source_body = source ? world.store_.find(source->body) : nullptr;
    const auto* source_profile = source ? world.profile(source->body) : nullptr;
    if (!source_body || !source_profile || source_profile->health <= 0) {
      continue;
    }
    for (const auto& [account, player] : world.players_.records()) {
      (void)account;
      const auto* body = world.store_.find(player.body);
      const auto* candidate = world.profile(player.body);
      if (player.phase == sim::PlayerPhase::alive && body && candidate && candidate->health > 0 &&
          allied(*source_profile, *candidate) &&
          (body->position - source_body->position).squared_length() <= 2000 * 2000) {
        psionic_players.insert(player.life);
      }
    }
  }
}

bool WorldInstance::HealthPass::allied(const EntityProfile& first, const EntityProfile& second) {
  if (!first.owner.valid() || !second.owner.valid()) {
    return !first.owner.valid() && !second.owner.valid();
  }
  if (first.owner == second.owner) {
    return true;
  }
  if (world.map_->map_id() == "hel") {
    return false;
  }
  if (world.map_->map_id() != "rift" &&
      !(world.flower_appearance(first.owner_life) & 512u) &&
      !(world.flower_appearance(second.owner_life) & 512u)) {
    return true;
  }
  if (!world.squad_handler_) {
    return false;
  }
  auto [entry, inserted] = psionic_squads.try_emplace(first.owner);
  if (inserted) {
    entry->second = world.squad_for(first.owner);
  }
  return std::ranges::find(entry->second, second.owner) != entry->second.end();
}

bool WorldInstance::HealthPass::connected(const EntityProfile& candidate) const {
  return candidate.kind == EntityKind::mob ? is_psionic_mob(candidate.mob)
                                           : candidate.kind == EntityKind::player &&
                                                 psionic_players.contains(candidate.owner_life);
}

void WorldInstance::HealthPass::split_damage(Hit hit) {
  auto [change, body, victim] = hit;
  // Connection transfers damage, not the hit's debuffs or a second chain.
  // Split before each recipient's armor, Sponge and other absorption. The
  // explicit marker prevents cycles even when several wearers overlap.
  if (change.amount < 0 && !change.psionic_shared && connected(victim) &&
      change.cause != DamageCause::sponge_repayment && change.cause != DamageCause::sponge_destroyed &&
      change.cause != DamageCause::salt_reflect) {
    const double radius = victim.kind == EntityKind::mob
                              ? world.behavior(victim.mob).mechanic("psionicRadius", 2000)
                              : 2000;
    psionic_neighbors.clear();
    world.entity_query_->query(core::aabb_around(body.position, radius), psionic_candidates);
    for (const auto slot : psionic_candidates) {
      const auto* other = world.store_.find_slot(slot);
      const auto* candidate = other ? world.profile(other->id) : nullptr;
      if (!other || other->id == body.id || !other->alive || !candidate || candidate->health <= 0 ||
          !connected(*candidate) || !allied(victim, *candidate) ||
          (other->position - body.position).squared_length() > radius * radius) {
        continue;
      }
      psionic_neighbors.push_back(other->id);
    }
    if (!psionic_neighbors.empty()) {
      change.amount /= static_cast<double>(psionic_neighbors.size() + 1);
      for (const auto other : psionic_neighbors) {
        DamageEvent split;
        split.target = other;
        split.attacker = change.attacker;
        split.owner = change.owner;
        split.attacker_life = change.attacker_life;
        split.amount = change.amount;
        split.kind = change.kind;
        split.cause = change.cause;
        split.armor_pierce = change.armor_pierce;
        split.lifesteal = change.lifesteal;
        split.interval_seconds = change.interval_seconds;
        split.interval_start = change.interval_start;
        split.psionic_shared = true;
        followups.push_back(split);
      }
      world.record(event::PsionicSplit{-change.amount,
                     {change.attacker, change.owner, change.attacker_life}},
                   body.id, body.life, body.position);
    }
  }
}

}  // namespace florr::world
