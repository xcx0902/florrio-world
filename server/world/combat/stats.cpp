#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/combat/damage.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

namespace {
constexpr double poison_tick_floor = 1e-6;
constexpr double local_soil_speed_multiplier = 0.9;
}  // namespace

const MobBehavior& WorldInstance::behavior(Mob kind) const {
  return catalog_->mob_behavior(kind);
}

const PetalBehavior& WorldInstance::petal_behavior(Petal kind) const {
  return catalog_->petal_behavior(kind);
}

PlayerStats& WorldInstance::stats(core::LifeId life) {
  return stats_[life];
}

double WorldInstance::mana_cost(const PetalSlot& slot) const {
  const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
  if (!rules) {
    return 0;
  }
  return rules->spawn_mana_cost.value_or(0);
}

bool WorldInstance::spend_mana(const PetalSlot& slot, double cost, ManaUse cause) {
  if (cost <= 0) {
    return true;
  }
  const auto* player = players_.find_life(slot.owner_life);
  const auto* body = player ? store_.find(player->body) : nullptr;
  auto& mana = mana_[slot.owner_life];
  if (mana + 1e-9 < cost) {
    record(event::ManaBlocked{cause, cost},
           slot.entity, slot.owner_life, body ? body->position : core::Vec2{});
    return false;
  }
  mana = std::max(0.0, mana - cost);
  record(event::ManaSpent{cause, cost},
         slot.entity, slot.owner_life, body ? body->position : core::Vec2{});
  return true;
}

void WorldInstance::update_mana(double dt) {
  for (const auto& [account, player] : players_.records()) {
    (void)account;
    if (player.phase != sim::PlayerPhase::alive) {
      continue;
    }
    recompute_player_stats(player.life);
    const auto found = stats_.find(player.life);
    const double maximum = found == stats_.end() ? 0.0 : found->second.max_mana;
    auto& mana = mana_[player.life];
    if (maximum <= 0) {
      mana = 0;
      continue;
    }
    mana = std::clamp(mana + found->second.mana_regen * dt, 0.0, maximum);
  }
}

int WorldInstance::absorb_charges(core::LifeId life) const {
  if (petals_disabled(life)) {
    return 0;
  }
  int total = 0;
  for (const auto i : petal_indices(life)) {
    const auto& slot = petal_slots_[i];
    if (slot.kind == Petal::nazar && petal_enabled(slot)) {
      total += slot.charges;
    }
  }
  return total;
}

PlayerStats WorldInstance::player_stats(core::LifeId life) const {
  const auto found = stats_.find(life);
  return found == stats_.end() ? PlayerStats{} : found->second;
}

WorldInstance::PetalSlot* WorldInstance::active_root(core::LifeId life) {
  return const_cast<PetalSlot*>(static_cast<const WorldInstance&>(*this).active_root(life));
}

const WorldInstance::PetalSlot* WorldInstance::active_root(core::LifeId life) const {
  if (petals_disabled(life)) {
    return nullptr;
  }
  const PetalSlot* result = nullptr;
  for (const auto i : petal_indices(life)) {
    const auto& slot = petal_slots_[i];
    if (slot.kind != Petal::root || slot.copy_index != 0 ||
        !petal_enabled(slot)) {
      continue;
    }
    if (!result || client_rarity(slot.rarity) > client_rarity(result->rarity) ||
        (slot.rarity == result->rarity && slot.loadout_slot < result->loadout_slot)) {
      result = &slot;
    }
  }
  return result;
}

void WorldInstance::recompute_player_stats(core::LifeId life) {
  PlayerStats result;
  const auto* owner = players_.find_life(life);
  const auto* owner_body = owner ? store_.find(owner->body) : nullptr;
  // Shovel removes contact bodies, not the equipped health/size modifiers.
  const bool equipment_enabled = owner && owner->phase == sim::PlayerPhase::alive &&
                                 owner_body && !map_->petals_disabled(owner_body->position);
  const auto talent = owner ? talent_stats(owner->account) : TalentEffects{};
  result.luck = talent.luck;
  result.vision_delta = 0;
  double petal_vision = 0;
  double powder_speed = 0;
  double clover_luck = 0;
  double poo_reduction = 0;
  double health_multiplier = 1;
  result.heal_multiplier = talent.medic;
  result.reload_multiplier = talent.reload;
  const auto* root = active_root(life);
  for (const auto i : petal_indices(life)) {
    auto& slot = petal_slots_[i];
    if (slot.kind == Petal::none ||
        !equipment_enabled || !petal_enabled(slot)) {
      continue;
    }
    const auto& behavior_value = petal_behavior(slot.kind);
    if (behavior_value.defined) {
      const auto& buff = behavior_value.buff;
      if (slot.kind != Petal::powder) {
        result.speed_multiplier *= buff.speed_multiplier;
      }
      if (slot.kind != Petal::soil && slot.kind != Petal::air) {
        result.size_delta += buff.size_delta;
      }
      if (slot.kind != Petal::antennae && slot.kind != Petal::mecha_antennae) {
        result.vision_delta += buff.vision_delta;
      }
      result.pickup_multiplier *= buff.pickup_multiplier;
      if (slot.kind != Petal::clover) {
        result.luck += buff.luck;
      }
      result.heal_multiplier *= buff.heal_multiplier;
      result.aggro_multiplier *= buff.aggro_multiplier;
      result.body_damage += buff.body_damage;
      result.damage_multiplier *= buff.damage_multiplier;
      if (slot.kind != Petal::golden_leaf) {
        result.reload_multiplier *= buff.reload_multiplier;
      }
      result.armor += buff.armor;
      result.shield_conversion += buff.shield_conversion;
      result.poison_resistance += buff.poison_resistance;
      result.extra_drop_chance += buff.extra_drop_chance;
      result.mana += buff.mana;
    }
    // Numbers that the catalogue states as tooltip attributes drive the
    // remaining derived stats so the data stays in one place.
    const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
    switch (slot.kind) {
      case Petal::air:
        result.size_delta += rarity_attribute(rules, "flower_radius", 0);
        break;
      case Petal::soil:
        result.size_delta += rarity_attribute(rules, "flower_radius", 0);
        result.max_health_bonus += rarity_attribute(rules, "flower_health", 0);
        // LOCAL: the current wiki confirms a stacking movement penalty, but
        // neither the exported tooltip nor these recordings recover its value.
        result.speed_multiplier *= local_soil_speed_multiplier;
        break;
      case Petal::cactus:
        result.max_health_bonus += rarity_attribute(rules, "flower_health", 0);
        break;
      case Petal::relic:
        health_multiplier *= 1.0 + rarity_attribute(rules, "flower_health_perc", 0);
        break;
      case Petal::faster:
        result.orbit_speed_multiplier += rarity_attribute(rules, "rotation_speed", 0);
        break;
      case Petal::third_eye:
        // Client AttackRange is an additive distance, shared with Reach only
        // by extending offensive petals. petal_enabled selects the best tier.
        result.attack_range_bonus =
            std::max(result.attack_range_bonus, rarity_attribute(rules, "attack_range", 0));
        break;
      case Petal::powder:
        if (const auto* active = profile(slot.entity); active && active->health > 0) {
          powder_speed = std::max(powder_speed, rarity_attribute(rules, "movement_speed", 0));
        }
        break;
      case Petal::antennae:
      case Petal::mecha_antennae:
        petal_vision = std::max(petal_vision, rarity_attribute(rules, "extra_vision", 0));
        break;
      case Petal::goggles:
        result.vision_delta -= rarity_attribute(rules, "vision_reduction", 0);
        break;
      case Petal::clover:
        clover_luck = std::max(clover_luck, rarity_attribute(rules, "luck", 0));
        result.extra_drop_chance += rarity_attribute(rules, "extra_drop_chance", 0);
        break;
      case Petal::basil:
        if (const auto* active = profile(slot.entity);
            active && active->health > 0 &&
            (!owner || !profile(owner->body) ||
             profile(owner->body)->status.burrow_until <= elapsed_)) {
          result.heal_multiplier += rarity_attribute(rules, "heal_bonus", 0);
        }
        break;
      case Petal::amulet:
        if (const auto* active = profile(slot.entity); active && active->health > 0) {
          result.shield_conversion += rarity_attribute(rules, "overheal_conversion", 0);
        }
        break;
      case Petal::talisman:
        result.evasion =
            1 - (1 - result.evasion) * (1 - rarity_attribute(rules, "flower_evasion", 0));
        break;
      case Petal::sponge:
        health_multiplier *= 1 - rarity_attribute(rules, "flower_health_perc_neg", 0.5);
        break;
      case Petal::lotus:
        result.poison_negation_per_second += rarity_attribute(rules, "poison_resistance", 0);
        break;
      case Petal::root:
        // Root is unstackable; only the highest rarity equipped Root applies.
        if (&slot == root) {
          result.armor += rarity_attribute(rules, "flower_armor", 0) * slot.charges;
        }
        break;
      case Petal::golden_leaf:
        result.reload_multiplier *= std::max(0.0, 1.0 - rarity_attribute(rules, "reload_perc", 0));
        break;
      case Petal::dead_leaf:
        result.reload_multiplier *= 1.0 + rarity_attribute(rules, "reload_perc_inc", 0);
        break;
      case Petal::cutter:
        result.body_damage += rarity_attribute(rules, "body_damage", 0);
        break;
      case Petal::orb:
        result.mana += rarity_attribute(rules, "mana", 0);
        result.max_mana += rarity_attribute(rules, "base_max_mana", 0);
        break;
      case Petal::magic_leaf:
        result.max_mana += rarity_attribute(rules, "base_max_mana", 0);
        if (const auto* active = profile(slot.entity); active && active->health > 0) {
          result.mana_regen += rarity_attribute(rules, "mana_per_second", 0);
        }
        break;
      case Petal::magic_cactus:
        result.max_mana += rarity_attribute(rules, "max_mana", 0);
        break;
      case Petal::magnet:
        if (const auto* active = profile(slot.entity);
            active && active->health > 0 &&
            (!owner || !profile(owner->body) ||
             profile(owner->body)->status.burrow_until <= elapsed_)) {
          result.pickup_bonus =
              std::max(result.pickup_bonus, rarity_attribute(rules, "pick_up_range", 0));
        }
        break;
      case Petal::poo:
        if (const auto* active = profile(slot.entity); active && active->health > 0) {
          poo_reduction = std::max(poo_reduction, rarity_attribute(rules, "mob_aggro_range", 0));
        }
        break;
      case Petal::disc:
        result.collision_resistance += rarity_attribute(rules, "collision_damage_resistance", 0);
        break;
      case Petal::lentil:
        result.petal_attraction += rarity_attribute(rules, "petal_attraction_range", 0);
        break;
      default:
        break;
    }
  }
  result.speed_multiplier *= 1 + powder_speed;
  result.luck += clover_luck;
  result.aggro_multiplier *= std::max(0.0, 1.0 - poo_reduction);
  result.vision_delta = std::max(-0.9, result.vision_delta + std::max(talent.vision, petal_vision));
  result.evasion = std::clamp(result.evasion, 0.0, std::nextafter(1.0, 0.0));
  result.collision_resistance = std::clamp(result.collision_resistance, 0.0, 0.95);
  result.poison_resistance = std::clamp(result.poison_resistance, 0.0, 1.0);
  stats_[life] = result;
  if (const auto* player = players_.find_life(life)) {
    if (auto* value = profile(player->body)) {
      value->armor = result.armor;
      const auto base = level_base_stats(player_level(player->account));
      value->damage = base.body_damage * talent.body_damage + result.body_damage;
      const double radius = player_radius + result.size_delta;
      const auto* body = store_.find(player->body);
      // Air/Soil growth waits until the larger disc fits, as described by the
      // original petal rules. Never strand an enlarged flower inside a wall.
      if (radius <= value->radius ||
          (body && position_available(body->position, radius, body->id))) {
        value->radius = radius;
        refresh_entity_query(player->body);
      }
      value->display_radius = value->radius;
      value->evasion = result.evasion;
      const double maximum =
          (level_health(player_level(player->account), talent.health) + result.max_health_bonus) *
          health_multiplier;
      const double previous_maximum = value->max_health;
      value->max_health = maximum;
      // Health-affecting loadout changes preserve the flower's health percentage.
      if (previous_maximum > 0 && maximum != previous_maximum && value->health > 0) {
        value->health *= maximum / previous_maximum;
      }
      value->health = std::clamp(value->health, 0.0, maximum);
      if (result.shield > 0 && !value->status.undead(elapsed_)) {
        value->status.shield = std::max(value->status.shield, result.shield);
        value->status.shield_max = std::max(value->status.shield_max, result.shield);
      }
    }
  }
}

void WorldInstance::provoke_mobs(core::EntityId source, core::AccountId owner, core::LifeId life,
                                 core::Vec2 position, double radius, bool force) {
  const auto* player = players_.find_life(life);
  if (!player || player->phase != sim::PlayerPhase::alive) return;
  for (auto& [entity, brain] : mob_brains_) {
    const auto* body = store_.find(entity);
    auto* mob = profile(entity);
    if (!body || !mob || mob->kind != EntityKind::mob || !body->alive) {
      continue;
    }
    if ((body->position - position).length() > radius) {
      continue;
    }
    if (!brain.behavior) {
      continue;
    }
    const bool gated =
        brain.behavior->aggro_min_rarity &&
        client_rarity(mob->rarity) < client_rarity(*brain.behavior->aggro_min_rarity);
    const auto kind = brain.behavior->aggro;
    if (brain.behavior->mechanic("neverLeavesPassive", 0) != 0) {
      continue;
    }
    if (kind == MobAggro::ally || kind == MobAggro::npc || kind == MobAggro::object) {
      continue;
    }
    if (kind == MobAggro::passive && !force) {
      continue;
    }
    if (gated && !force) {
      continue;
    }
    if (!brain.target.valid() && !pyramid_illuminated(body->position, mob->radius)) {
      continue;
    }
    if (!provoke_target(brain, entity, player->body)) continue;
    record(event::Provoked{radius, force, {source, owner, life}},
           entity, body->life, body->position);
  }
}

void WorldInstance::update_statuses(double dt, const TickTasks& tasks) {
  enum class Notice { undead_expired, dummy };
  struct Effects {
    std::vector<DamageEvent> damage;
    std::vector<std::pair<core::EntityId, Notice>> notifications;
    std::vector<core::LifeId> expired_undead;
  };
  auto blocks = tasks.collect<Effects>(profiles_.slot_count(), 1024, [&](std::size_t slot,
                                                                       Effects& effects) {
    auto* entry = profiles_.find_slot(slot);
    if (!entry) return;
    auto& [entity, value] = *entry;
    auto* body = store_.find(entity);
    if (!body || !body->alive) {
      return;
    }
    if (value.kind == EntityKind::player && value.status.undead_until > 0 &&
        value.status.undead_until <= elapsed_ + 1e-9) {
      value.health = 0;
      effects.expired_undead.push_back(body->life);
      return;
    }
    if (value.kind == EntityKind::mob && value.status.undead_until > 0 &&
        value.status.undead_until <= elapsed_ + 1e-9) {
      value.health = 0;
      value.status.undead_until = 0;
      effects.notifications.emplace_back(entity, Notice::undead_expired);
      return;
    }
    // The head alone integrates poison; segment status is a mirrored view.
    if (value.health_owner.valid()) {
      return;
    }
    if (value.kind == EntityKind::petal && value.petal == Petal::sponge) {
      // Each incoming hit has its own constant-rate repayment window. New
      // damage does not restart the timer of damage already stored in Sponge.
      const auto* owner = players_.find_life(value.owner_life);
      value.petal_counter = 0;
      for (auto& debt : value.sponge_damage) {
        const double repayment = std::min(debt.remaining, debt.per_second * dt);
        debt.remaining = std::max(0.0, debt.remaining - repayment);
        value.petal_counter += debt.remaining;
        if (owner && owner->phase == sim::PlayerPhase::alive && repayment > 0) {
          DamageEvent event;
          event.target = owner->body;
          event.attacker = entity;
          event.amount = -repayment;
          // Retain electricity so Rubber can absorb delayed lightning. Other
          // repayments bypass armor/evasion and cannot charge another Sponge.
          event.kind = debt.lightning ? DamageKind::lightning : DamageKind::true_damage;
          event.cause = DamageCause::sponge_repayment;
          effects.damage.push_back(event);
        }
      }
      std::erase_if(value.sponge_damage, [](const auto& debt) { return debt.remaining <= 1e-9; });
    }
    // Integrate the last partial poison interval before expiring it. Select
    // the strongest effect per source group on each expiry boundary, while
    // preserving independent players/species and their damage attribution.
    const double start = elapsed_ - dt;
    if (!value.status.poison_effects.empty()) {
      std::vector<double> boundaries{start, elapsed_};
      for (const auto& effect : value.status.poison_effects) {
        if (effect.until > start && effect.until < elapsed_) {
          boundaries.push_back(effect.until);
        }
      }
      std::sort(boundaries.begin(), boundaries.end());
      boundaries.erase(std::unique(boundaries.begin(), boundaries.end()), boundaries.end());
      for (std::size_t i = 1; i < boundaries.size(); ++i) {
        const double interval_start = boundaries[i - 1];
        const double width = boundaries[i] - interval_start;
        std::map<decltype(PoisonEffect{}.group()), const PoisonEffect*> groups;
        for (const auto& effect : value.status.poison_effects) {
          if (effect.until <= interval_start || effect.dps <= poison_tick_floor) {
            continue;
          }
          auto& best = groups[effect.group()];
          if (!best || effect.dps > best->dps) {
            best = &effect;
          }
        }
        for (const auto& [key, effect] : groups) {
          (void)key;
          DamageEvent event;
          event.target = entity;
          event.attacker = effect->source;
          event.attacker_life = effect->life;
          event.owner = effect->owner;
          event.amount = -effect->dps * width;
          event.kind = DamageKind::poison;
          event.interval_seconds = width;
          event.interval_start = interval_start;
          event.cause = DamageCause::poison;
          effects.damage.push_back(event);
        }
      }
    }
    // Scalar status values are also used by synthetic fixtures and transfers.
    if (value.status.poison_effects.empty() && value.status.poison_dps > poison_tick_floor &&
        value.status.poison_until > start) {
      const double width = std::min(elapsed_, value.status.poison_until) - start;
      DamageEvent event;
      event.target = entity;
      event.attacker = value.status.poison_source;
      event.attacker_life = value.status.poison_life;
      if (const auto* owner = players_.find_life(event.attacker_life)) {
        event.owner = owner->account;
      }
      event.amount = -value.status.poison_dps * width;
      event.kind = DamageKind::poison;
      event.interval_seconds = width;
      event.interval_start = start;
      event.cause = DamageCause::poison;
      effects.damage.push_back(event);
    }
    value.status.expire(elapsed_);
    if (value.kind == EntityKind::player && value.status.shield > 0) {
      // LOCAL-CHOICE: Shell establishes proportional shield decay, but the
      // recording/wiki do not identify its constant. Use a 0.1/s decay rate.
      value.status.shield *= std::exp(-0.1 * dt);
      if (value.status.shield < 1e-6) {
        value.status.shield = 0;
      }
    }
    if (value.map_object == MapObjectKind::target_dummy) {
      effects.notifications.emplace_back(entity, Notice::dummy);
    }
    if (value.kind == EntityKind::mob && value.invisible && value.status.poisoned(elapsed_)) {
      value.invisible = false;
    }
  });
  for (const auto& block : blocks) {
    for (const auto& damage : block.damage) apply_damage(damage);
    for (const auto& [entity, notice] : block.notifications) {
      auto& value = profiles_.at(entity);
      const auto* body = store_.find(entity);
      if (notice == Notice::undead_expired) {
        record(event::MobUndeadExpired{}, entity, body->life, body->position);
        continue;
      }
      // Dummies heal each tick. Accumulate the lost health before resetting it.
      if (value.health < value.max_health || value.npc_next_chat > 0) {
        auto& chat = dummy_chat_[entity];
        chat.damage += value.max_health - value.health;
        constexpr double threshold = 10'000'000'000;
        if (!chat.next_line && chat.damage >= threshold) {
          chat.damage -= threshold;
          chat.next_line = 1;
          value.npc_next_chat = elapsed_;
        }
        if (chat.next_line && elapsed_ + 1e-9 >= value.npc_next_chat) {
          record(event::NpcChat{event::NpcChat::Topic::dummy_damaged, chat.next_line},
                 entity, body->life, body->position);
          value.npc_next_chat += 1;
          if (++chat.next_line > 4) {
            chat.next_line = 0;
            value.npc_next_chat = 0;
          }
        }
      }
      value.health = value.max_health;
      value.knockback = {};
    }
  }
  for (const auto& block : blocks) {
    for (const auto life : block.expired_undead) apply_death(life);
  }
}

void WorldInstance::release_petal_effects(core::EntityId entity) {
  auto* petal = profile(entity);
  if (!petal || petal->petal != Petal::sponge || petal->sponge_damage.empty()) {
    return;
  }
  const auto* owner = players_.find_life(petal->owner_life);
  const auto* flower = owner ? profile(owner->body) : nullptr;
  for (const auto& debt : petal->sponge_damage) {
    if (!owner || owner->phase != sim::PlayerPhase::alive || !flower || flower->health <= 0 ||
        debt.remaining <= 0) {
      continue;
    }
    DamageEvent event;
    event.target = owner->body;
    event.attacker = entity;
    event.amount = -debt.remaining;
    event.kind = debt.lightning ? DamageKind::lightning : DamageKind::true_damage;
    event.cause = DamageCause::sponge_destroyed;
    apply_damage(event);
  }
  // Clearing before erasure also makes nested cleanup idempotent.
  petal->sponge_damage.clear();
  petal->petal_counter = 0;
}

}  // namespace florr::world
