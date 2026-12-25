#include "world/world_instance.hpp"

#include "world/petals/action.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>

namespace florr::world {

bool WorldInstance::petal_enabled(const PetalSlot& slot) const {
  if (slot.kind == Petal::none || slot.kind == Petal::mimic) {
    return false;
  }
  if (!psionic_slots_.empty()) {
    const auto blocked = psionic_slots_.find(slot.owner_life);
    if (blocked != psionic_slots_.end() && blocked->second.index == slot.loadout_slot) {
      return false;
    }
  }
  if (petal_definition(slot.kind).stackable) {
    return true;
  }
  for (const auto i : petal_indices(slot.owner_life)) {
    const auto& other = petal_slots_[i];
    if (other.kind != slot.kind || &other == &slot) {
      continue;
    }
    if (other.rarity > slot.rarity ||
        (other.rarity == slot.rarity &&
         ((!other.mimic && slot.mimic) ||
          (other.mimic == slot.mimic &&
           (other.loadout_slot < slot.loadout_slot ||
            (other.loadout_slot == slot.loadout_slot && &other < &slot)))))) {
      return false;
    }
  }
  return true;
}

bool WorldInstance::petals_disabled(core::LifeId life, Petal kind) const {
  const auto* owner = players_.find_life(life);
  const auto* body = owner ? store_.find(owner->body) : nullptr;
  const auto* value = owner ? profile(owner->body) : nullptr;
  return !owner || owner->phase != sim::PlayerPhase::alive || !body || !value ||
         (value->status.burrow_until > elapsed_ &&
          (kind == Petal::none || !petal_definition(kind).passive)) ||
         map_->petals_disabled(body->position);
}

double WorldInstance::petal_rotation_speed(core::LifeId life) const {
  const auto* player = players_.find_life(life);
  if (!player || petals_disabled(life)) {
    return 0;
  }
  const auto yin_yangs = std::ranges::count_if(petal_indices(life), [&](std::size_t i) {
    const auto& slot = petal_slots_[i];
    return slot.kind == Petal::yin_yang && slot.copy_index == 0 && petal_enabled(slot);
  });
  const double direction = yin_yangs % 2 == 0 ? 1.0 : -1.0;
  return (combat_rules_.orbit_speed + talent_stats(player->account).rotation - 2.5 +
          player_stats(life).orbit_speed_multiplier - 1) *
         player->orbit_speed_control * direction;
}

void WorldInstance::disable_slot(PetalSlot& slot, bool retain_healing) {
  if (!retain_healing) {
    slot.healing_ready = false;
  }
  if (slot.disabled) {
    return;
  }
  slot.disabled = true;
  // Disabling is not a petal death: Egg summons and break explosions must
  // not trigger when entering a shortcut or suppressing a redundant copy.
  remove_petal_summons(slot);
  const auto removed_entity = slot.entity;
  erase_entity(removed_entity);
  slot.entity = {};
  if (slot.kind == Petal::monstera && slot.placed == removed_entity) {
    slot.placed = {};
  }
  if (slot.kind == Petal::wax || slot.kind == Petal::honey) {
    erase_entity(slot.placed);
    slot.placed = {};
  }
  slot.active_seconds = 0;
  slot.attack_timer = 0;
  slot.ability_timer = 0;
  if (slot.kind == Petal::root) {
    slot.charges = 0;
  }
  slot.start_reload(slot.reload_seconds * stats(slot.owner_life).reload_multiplier);
}

void WorldInstance::prepare_petals(PetalPass& pass, double dt, const TickTasks& tasks) {
  std::map<core::LifeId, double> orbit_speeds;
  std::map<core::LifeId, double> cog_advances;
  std::vector<core::LifeId> lives;
  lives.reserve(players_.records().size());
  for (const auto& [account, player] : players_.records()) {
    (void)account;
    if (player.phase == sim::PlayerPhase::alive) {
      lives.push_back(player.life);
      orbit_speeds.emplace(player.life, 0);
      if (pass.interactions.corrupted(player.life)) corrupt_summoned_beetles(player.life);
    }
  }
  tasks.for_each(lives.size(), 16, [&](std::size_t i) {
    orbit_speeds.at(lives[i]) = petal_rotation_speed(lives[i]);
  });
  std::vector<std::uint8_t> enabled(petal_slots_.size());
  tasks.for_each(petal_slots_.size(), 64, [&](std::size_t i) {
    enabled[i] = petal_enabled(petal_slots_[i]);
  });
  // Mob positions do not advance until after this ability pass. Index them
  // once so ordinary petal attraction never scans all world entities per petal.
  if (!petal_slots_.empty()) {
    snapshot_grid_.clear();
    for (const auto& [id, candidate] : profiles_) {
      if (!pass.interactions.can_target(AttackSource::any_player(), candidate,
                                        InteractionRules::Attack::attraction)) {
        continue;
      }
      if (mob_underground(id)) {
        continue;
      }
      if (const auto* body = store_.find(id); body && body->alive) {
        snapshot_grid_.insert(id.slot, core::aabb_around(body->position, candidate.radius));
      }
    }
  }
  for (std::size_t i = 0; i < petal_slots_.size(); ++i) {
    auto& slot = petal_slots_[i];
    if (!enabled[i] || petals_disabled(slot.owner_life, slot.kind)) {
      continue;
    }
    if (slot.kind == Petal::cog && cog_advances.count(slot.owner_life) == 0) {
      const auto* player = players_.find_life(slot.owner_life);
      if (player) {
        const double speed = std::abs(orbit_speeds.at(slot.owner_life));
        // Cog changes the shared orbit into one-radian steps. Keep the
        // fractional progress on one equipped Cog so every slot steps together.
        const double before = std::floor(slot.ability_timer);
        slot.ability_timer += dt * speed;
        cog_advances[slot.owner_life] = std::floor(slot.ability_timer) - before;
      }
    }
  }

  pass.active_petals.reserve(petal_slots_.size());
  // Finish shell breaks and reloads before deriving the shared orbit layout.
  for (std::size_t i = 0; i < petal_slots_.size(); ++i) {
    auto& slot = petal_slots_[i];
    if (slot.kind == Petal::none) {
      continue;
    }
    const auto* player = players_.find_life(slot.owner_life);
    auto* owner = player ? store_.find(player->body) : nullptr;
    if (!player || !owner || player->phase != sim::PlayerPhase::alive) {
      continue;
    }
    const auto* owner_profile = profile(player->body);
    if (!owner_profile) {
      continue;
    }
    const auto& life_stats = stats(player->life);
    const bool burrowed = owner_profile->status.burrow_until > elapsed_;
    const bool equipment_enabled = enabled[i] && !map_->petals_disabled(owner->position);
    // After first becoming ready, these petals heal even during ordinary
    // breakage, Shovel and its post-burrow recharge.
    const bool equipped_healing =
        slot.kind == Petal::leaf ||
        (slot.kind == Petal::yucca && player->defend && !player->attack) ||
        (slot.kind == Petal::starfish && owner_profile->health < owner_profile->max_health * 0.75);
    if (equipment_enabled && equipped_healing && slot.healing_ready && slot.copy_index == 0 &&
        petal_healing_capacity(*owner_profile, life_stats, elapsed_) > 0) {
      const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
      if (rules) {
        const auto healing = rules->attributes.find("heal_per_second");
        if (healing != rules->attributes.end()) {
          pending_health_.push_back({player->body, slot.entity, player->account, slot.owner_life,
                                     healing->second * dt * life_stats.heal_multiplier,
                                     DamageKind::true_damage, DamageCause::petal_heal_aura});
        }
      }
    }
    if (!enabled[i] || petals_disabled(slot.owner_life, slot.kind)) {
      disable_slot(slot, equipment_enabled && burrowed);
      continue;
    }
    if (slot.disabled) {
      // A re-enabled petal starts its complete recharge now. Time spent
      // disabled cannot finish either an existing reload or an ability delay.
      slot.disabled = false;
      slot.start_reload(slot.reload_seconds * life_stats.reload_multiplier);
      if (slot.reload_remaining > 0) {
        continue;
      }
    }
    const auto& behavior_value = petal_behavior(slot.kind);
    if (slot.behavior == nullptr && behavior_value.defined) {
      slot.behavior = &behavior_value;
    }

    const double orbit_speed = orbit_speeds.at(slot.owner_life);
    const bool wearable = petal_definition(slot.kind).passive;
    if (!wearable) {
      const double advance = cog_advances.count(slot.owner_life) > 0
                                 ? std::copysign(cog_advances[slot.owner_life], orbit_speed)
                                 : dt * orbit_speed;
      slot.phase = std::fmod(slot.phase + advance, tau);
    }
    slot.active_seconds += dt;

    auto* body = store_.find(slot.entity);
    if (const auto* current = profile(slot.entity); body && current && current->health <= 0) {
      // Depleted petals must reload before any activation can use them again.
      break_petal(slot.entity, PetalBreakCause::health_depleted);
      continue;
    }
    if (!body) {
      // Resolve the entire loadout first. Both the copied kind and reload
      // modifiers (e.g. Golden Leaf) can change in the same swap.
      if (slot.pending_swap_reload) {
        slot.start_reload(std::max(talent_stats(player->account).swap_reload_seconds,
                                   slot.reload_seconds * life_stats.reload_multiplier));
      }
      if (((behavior_value.ability == PetalAbility::summon &&
            behavior_value.activation == PetalActivation::on_break) ||
           slot.kind == Petal::coral) && !slot.summons.empty()) {
        continue;
      }
      // A placed (ground) petal keeps the slot occupied without recharging.
      if (slot.placed.valid() && store_.find(slot.placed)) {
        continue;
      }
      slot.placed = {};
      slot.reload_remaining = std::max(0.0, slot.reload_remaining - dt);
      if (slot.reload_remaining > 1e-9) {
        continue;
      }
      const auto entity = materialize_petal(slot);
      if (entity.valid()) {
        const auto* spawned = store_.find(entity);
        record(event::PetalRecharged{}, entity, slot.owner_life,
               spawned ? spawned->position : owner->position);
      }
      body = store_.find(slot.entity);
      if (!body) {
        continue;
      }
    }
    auto* value = profile(slot.entity);
    if (!value) {
      continue;
    }
    if (value->web_flight) {
      continue;  // The slot reloads only when this same petal lands or breaks.
    }
    pass.active_petals.emplace_back(&slot, &behavior_value);
  }

  // All reloads and spawns have finished. Each live owner writes only its own
  // slot phases and petal profiles. Abilities consume them in slot order.
  tasks.for_each(lives.size(), 8, [&](std::size_t i) {
    space_equipped_petals(lives[i], 0, true);
  });
}

}  // namespace florr::world
