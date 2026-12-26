#include "world/world_instance.hpp"

#include "world/interactions.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace florr::world {

core::EntityId WorldInstance::materialize_petal(PetalSlot& slot) {
  const auto* player = players_.find_life(slot.owner_life);
  const auto* owner = player ? store_.find(player->body) : nullptr;
  if (!owner || player->phase != sim::PlayerPhase::alive) {
    return {};
  }
  if (slot.kind == Petal::mimic || !petal_enabled(slot) ||
      !spend_mana(slot, mana_cost(slot), ManaUse::petal_spawn)) {
    return {};
  }
  auto position = owner->position;
  if (slot.kind != Petal::moon && slot.kind != Petal::wax &&
      !petal_definition(slot.kind).passive) {
    // Orbiting petals materialize at the active Moon anchor rather than the flower;
    // spawning on a distant flower puts freshly reloaded Bubbles on the wrong side
    // of Moon and reverses their propulsion when they pop before crossing Moon.
    for (const auto index : petal_indices(slot.owner_life)) {
      const auto& candidate = petal_slots_[index];
      if (candidate.kind != Petal::moon || !candidate.entity.valid()) {
        continue;
      }
      const auto* anchor_body = store_.find(candidate.entity);
      const auto* anchor_profile = profile(candidate.entity);
      if (anchor_body && anchor_body->alive && anchor_profile && anchor_profile->health > 0) {
        position = anchor_body->position;
        break;
      }
    }
  }
  const auto* credited = slot.crown_life.valid() ? players_.find_life(slot.crown_life) : player;
  if (!credited || credited->phase != sim::PlayerPhase::alive) return {};
  const double health = slot.health * talent_stats(credited->account).petal_health;
  const auto entity = spawn_entity(EntityKind::petal, slot.name, position, slot.radius, health,
                                   credited->account, credited->life);
  auto& value = profiles_.at(entity);
  value.orbit = !petal_definition(slot.kind).passive;
  value.orbit_radius = value.orbit ? combat_rules_.neutral_radius : 0;
  value.orbit_phase = slot.phase;
  value.petal = slot.kind;
  value.card_suit = slot.card_suit;
  value.rarity = slot.rarity;
  value.damage = slot.damage;
  value.previous_position = position;
  if (slot.behavior == nullptr) {
    slot.behavior = &petal_behavior(slot.kind);
  }
  const auto& behavior_value = *slot.behavior;
  const auto& rules = definition_for_rarity(slot.kind, slot.rarity);
  if (slot.kind == Petal::clay && rules && rules->damage_range) {
    // Every materialized Clay begins at its rarity's exported low end, including
    // the first entity after a depleted Clay finishes recharging.
    slot.damage = rules->damage_range->front();
    value.damage = slot.damage;
  }
  if (slot.kind == Petal::tomato && rules && rules->damage_range) {
    // Tomato begins at its rarity's exported low damage and grows after its
    // activation delay; orbit.cpp keeps the slot and entity values synchronized.
    slot.damage = rules->damage_range->front();
    value.damage = slot.damage;
  }
  if (rules && !rules->health && slot.kind != Petal::privet) {
    value.orbit = false;
    value.orbit_radius = 0;
  }
  if (slot.kind == Petal::domino && rules && rules->damage_range) {
    // The displayed native face is derived from this tile, so roll it once and
    // use the same pips for both the entity and the orbit slot's damage.
    const auto tile = static_cast<std::uint8_t>(rng_.unit(core::RngStream::effects) * 28);
    value.domino_tile = tile;
    unsigned remainder = tile, first{}, second{};
    for (; first <= 6; ++first) {
      if (remainder <= first) {
        second = remainder;
        break;
      }
      remainder -= first + 1;
    }
    slot.damage = rules->damage_range->at(1) * static_cast<double>(first * second) / 36;
    value.damage = slot.damage;
  }
  if (slot.kind == Petal::chip) {
    value.evasion = rarity_attribute(rules, "evasion", 0);
  }
  if (slot.kind == Petal::nazar || slot.kind == Petal::battery) {
    slot.charges = static_cast<int>(rarity_attribute(rules, "charges", 3));
  }
  if (slot.kind == Petal::blood_stinger) {
    const double damage = rarity_attribute(rules, "self_damage", 0);
    if (damage > 0) {
      apply_damage({player->body, entity, player->account, slot.owner_life, -damage,
                    DamageKind::true_damage, DamageCause::blood_stinger_spawn});
    }
  }
  switch (behavior_value.ability) {
    case PetalAbility::poison:
      value.poison_on_hit =
          rarity_attribute(rules, "poison_per_second", rarity_attribute(rules, "poison", 0)) *
          behavior_value.param("hitShare", 1.0);
      value.poison_seconds = rarity_attribute(rules, "poison_duration_seconds",
                                              behavior_value.param("poisonSeconds", 3.0));
      value.slow_on_hit = behavior_value.param("slowFactor", 1.0);
      value.slow_seconds = behavior_value.param("slowSeconds", 0);
      break;
    case PetalAbility::lightning:
      value.chain_bounces = static_cast<int>(rarity_attribute(rules, "bounces", 0));
      value.chain_damage = rarity_attribute(rules, "lightning", 0);
      break;
    case PetalAbility::knockback:
      // Bubble propulsion and Rubber's received knockback bonus act on the flower.
      if (slot.kind == Petal::heavy || slot.kind == Petal::jelly) {
        value.knockback_amount =
            rarity_attribute(rules, "knockback", behavior_value.param("knockback", 300));
      }
      break;
    case PetalAbility::web:
      value.slow_on_hit = behavior_value.param("slowFactor", 1.0);
      value.slow_seconds = 0;
      break;
    case PetalAbility::armor:
      value.armor = rarity_attribute(rules, "armor", behavior_value.param("armor", 0));
      break;
    default:
      break;
  }
  if (slot.kind == Petal::grapes) {
    value.poison_on_hit = rarity_attribute(rules, "poison_per_second", 0);
    value.poison_seconds = rarity_attribute(rules, "poison_duration_seconds", 0.7);
  }
  if (slot.kind == Petal::bur) {
    value.armor_debuff_on_hit = std::abs(rarity_attribute(rules, "armor_debuff", 0));
    value.armor_debuff_seconds = rarity_attribute(rules, "duration", 3);
  }
  if (slot.kind == Petal::dandelion) {
    value.heal_reduction_on_hit = 0.20;
    value.heal_reduction_seconds =
        rarity_attribute(rules, "duration", behavior_value.param("durationSeconds", 30));
  }
  if (behavior_value.param("slowFactor", 1.0) < 1.0 &&
      behavior_value.ability == PetalAbility::contact) {
    value.slow_on_hit = behavior_value.param("slowFactor", 1.0);
    value.slow_seconds = behavior_value.param("slowSeconds", 1.0);
  }
  slot.entity = entity;
  if (slot.kind == Petal::wax) {
    // Wax materializes under its flower and keeps this slot until destroyed.
    value.orbit = false;
    value.orbit_radius = 0;
    value.orbit_velocity = {};
    slot.placed = entity;
    slot.entity = {};
    record(event::GroundPetal{Petal::wax, value.radius}, entity, slot.owner_life, position);
  }
  if (slot.kind == Petal::beetle_egg || slot.kind == Petal::ant_egg) {
    slot.entering_orbit = true;
  }
  slot.reload_remaining = 0;
  slot.healing_ready = true;
  slot.active_seconds = 0;
  slot.travel_distance = 0;
  slot.travel_origin_known = false;
  return entity;
}

void WorldInstance::configure_petal(PetalSlot& slot, Petal kind, Rarity rarity) {
  const auto& definition = petal_definition(kind);
  const auto& rules = *definition.rarities[rarity];
  slot.kind = kind;
  slot.rarity = rarity;
  slot.name = definition.name;
  slot.behavior = &petal_behavior(kind);
  slot.radius = kind == Petal::wax && rules.attributes.contains("radius")
                    ? rules.attributes.at("radius")
                    : definition.simulation_radius;
  if (kind == Petal::moon) {
    // Native client.wasm (f4081 / f2597) draws Moon's outer rim at
    // (min(rarity, 8) + 1) * 28.5714286 (200/7; Ultra = 200, Eternal = 257.14).
    slot.radius = 28.5714286 * (std::min(client_rarity(rarity), 8u) + 1);
  }
  if (kind == Petal::coral || kind == Petal::broccoli) {
    slot.radius = 15;
  }
  if (kind == Petal::grapes || kind == Petal::blueberries) {
    // Match recorded single-piece Peas radius (7) for multi-part burst petals.
    slot.radius = 7;
  }
  slot.health = rules.health.value_or(1.0);
  slot.damage = rules.damage.value_or(kind == Petal::blueberries ||
                                              (kind == Petal::mjolnir && rarity == Rarity::unique)
                                          ? rules.attributes.at("damage_lightning")
                                          : 0.0);
  if (kind == Petal::clay && rules.damage_range) {
    slot.damage = rules.damage_range->front();
  }
  if (kind == Petal::tomato && rules.damage_range) {
    slot.damage = rules.damage_range->front();
  }
  if (kind == Petal::card) {
    if (rules.health4) slot.health = rules.health4->at(slot.card_suit);
    if (rules.damage4) slot.damage = rules.damage4->at(slot.card_suit);
  }
  slot.heal = rules.heal.value_or(0);
  slot.activation_seconds = rules.activation_seconds.value_or(0);
  slot.reload_seconds = rules.reload_seconds.value_or(0);
}

void WorldInstance::remove_petal_summons(PetalSlot& slot) {
  const auto summons = std::exchange(slot.summons, {});
  for (const auto entity : summons) {
    erase_entity(entity);
  }
}

void WorldInstance::teleport_to_ankh(core::LifeId life, core::Vec2 destination) {
  const auto* player = players_.find_life(life);
  auto* owner = player ? store_.find(player->body) : nullptr;
  auto* owner_profile = player ? profile(player->body) : nullptr;
  if (!player || player->phase != sim::PlayerPhase::alive || !owner || !owner->alive ||
      !owner_profile || owner_profile->health <= 0 || !destination.finite()) {
    return;
  }
  const auto target = map_->blocked(destination, owner_profile->radius)
                          ? map_->resolve_move(destination, {}, owner_profile->radius)
                          : destination;
  const double distance = (target - owner->position).length();
  owner->position = target;
  refresh_entity_query(owner->id);
  owner_profile->previous_position = target;
  owner_profile->velocity = {};
  owner_profile->knockback = {};
  owner_profile->knockback_displacement = {};
  ++owner_profile->teleport_revision;

  // Sponge releases its stored damage immediately when teleported by Ankh.
  for (const auto i : petal_indices(life)) {
    const auto& slot = petal_slots_[i];
    if (slot.kind == Petal::sponge && slot.entity.valid()) {
      release_petal_effects(slot.entity);
    }
  }
  // Detach any Leeches latched onto the teleported flower.
  for (auto& [mob_id, brain] : mob_brains_) {
    (void)mob_id;
    if (brain.attached == player->body) {
      brain.attached = {};
    }
  }
  // Teleporting too far resets orbiting main-loadout petals into reload.
  constexpr double ankh_petal_reset_distance = 1200.0;
  if (distance > ankh_petal_reset_distance) {
    const double reload = player_stats(life).reload_multiplier;
    for (const auto i : petal_indices(life)) {
      auto& slot = petal_slots_[i];
      if (!slot.entity.valid() || petal_definition(slot.kind).passive ||
          slot.kind == Petal::moon || slot.kind == Petal::wax) {
        continue;
      }
      const auto* petal = profile(slot.entity);
      if (!petal || !petal->orbit) {
        continue;
      }
      const auto removed = slot.entity;
      slot.entity = {};
      erase_entity(removed);
      slot.start_reload(slot.reload_seconds * reload);
      slot.active_seconds = 0;
    }
  }
}

void WorldInstance::break_petal(core::EntityId entity, PetalBreakCause cause) {
  auto* value = profile(entity);
  const auto* body = store_.find(entity);
  if (!value || !body) {
    return;
  }
  const bool ankh_teleport = value->petal == Petal::ankh && (!value->orbit || value->health <= 0);
  const auto ankh_life = value->owner_life;
  const auto ankh_position = body->position;
  record(event::PetalBroken{cause}, entity, body->life, body->position);
  const auto& ability = petal_behavior(value->petal);
  if (ability.ability == PetalAbility::web && !value->native_web) {
    // Both a completed flight and destruction of the unlaunched petal deploy
    // the native ground entity. Reload begins below, after deployment.
    const auto position = body->position;
    const auto kind = value->petal;
    const auto rarity = value->rarity;
    const auto life = value->owner_life;
    const auto owner = value->owner;
    const auto* rules = definition_for_rarity(kind, rarity);
    const auto attr = [&](const char* key, double fallback) {
      if (!rules) {
        return fallback;
      }
      const auto found = rules->attributes.find(key);
      return found == rules->attributes.end() ? fallback : found->second;
    };
    const auto ground =
        spawn_ground_petal(kind, rarity, position, attr("radius", 60), attr("duration", 10),
                           attr("damage_per_second_lightning", 0), life);
    if (auto* deployed = profile(ground)) {
      deployed->owner = owner;
    }
  }
  if (value->health <= 0 && ability.defined && ability.ability == PetalAbility::explode_on_break) {
    explode_petal(entity, *value, body->position);
  }
  core::EntityId summoned;
  if (ability.ability == PetalAbility::summon && ability.activation == PetalActivation::on_break &&
      ability.summon_kind != Mob::none && value->owner.valid()) {
    const auto position = body->position;
    const auto owner = value->owner;
    const auto life = value->owner_life;
    const auto rarity = value->rarity;
    auto summon_kind = ability.summon_kind;
    if (summon_kind == Mob::beetle && InteractionRules(*this).corrupted(life)) {
      summon_kind = Mob::beetle_hel;
    }
    if (value->petal == Petal::ant_egg && !petals_disabled(life) &&
        std::ranges::any_of(petal_indices(life), [&](std::size_t i) {
          const auto& slot = petal_slots_[i];
          return slot.kind == Petal::relic && petal_enabled(slot);
        })) {
      summon_kind = Mob::termite_soldier;
    }
    if (store_.size() < limits::maximum_entities &&
        mob_definition(summon_kind).rarities[rarity]) {
      const double radius = sample_mob_radius(
          summon_kind, rarity, summoned_mob_radius_scale(ability.summon_kind, rarity));
      // Hatchlings are born at the shell's exact position. Overlaps with other
      // bodies are resolved by the regular collision pass instead of probing
      // for a free nearby spawn point.
      if (!map_->mob_blocked(position, radius)) {
        summoned = spawn_mob_with_radius(summon_kind, rarity, position, radius);
      }
    }
    if (summoned.valid()) {
      // Match natural and Queen-laid eggs: keep the hatchling's exact birth
      // transform for the first snapshot, then let collisions separate it.
      mob_brains_[summoned].hatch_time = elapsed_;
      auto& minion = profiles_.at(summoned);
      minion.petal = value->petal;
      minion.owner = owner;
      minion.owner_life = life;
      if (const auto* rules = definition_for_rarity(value->petal, rarity)) {
        if (const auto health = rules->attributes.find("mob_health");
            health != rules->attributes.end()) {
          minion.max_health = health->second;
        }
        if (const auto damage = rules->attributes.find("mob_damage");
            damage != rules->attributes.end()) {
          minion.damage = damage->second;
        }
      }
      minion.max_health *= talent_stats(owner).summoner;
      minion.health = minion.max_health;
      record(event::PetalSummon{summon_kind}, summoned, life, position);
    }
  }
  const auto find_slot = [&]() -> PetalSlot* {
    for (const auto i : petal_indices(value->owner_life)) {
      auto& slot = petal_slots_[i];
      if (slot.entity == entity ||
          ((slot.kind == Petal::wax || slot.kind == Petal::honey || slot.kind == Petal::ankh) &&
           slot.placed == entity)) return &slot;
    }
    // Champion Crown credits its holder, but the granted Basic orbits a teammate.
    if (value->petal == Petal::basic && value->rarity == Rarity::super) {
      for (auto& slot : petal_slots_) {
        if (slot.crown_source.valid() && slot.entity == entity) return &slot;
      }
    }
    return nullptr;
  };
  if (auto* matched = find_slot()) {
    auto& slot = *matched;
    if (slot.entity == entity) slot.entity = {};
    if (slot.placed == entity) slot.placed = {};
    if (slot.kind == Petal::card && value->health <= 0) {
      slot.card_suit = static_cast<std::uint8_t>(rng_.unit(core::RngStream::effects) * 4);
      configure_petal(slot, slot.kind, slot.rarity);
    }
    if (summoned.valid()) slot.summons.push_back(summoned);
    const auto* player = players_.find_life(slot.owner_life);
    const double reload = player ? player_stats(player->life).reload_multiplier : 1;
    const bool coral_pieces = slot.kind == Petal::coral && !slot.summons.empty();
    slot.start_reload(summoned.valid() || coral_pieces ? 0 : slot.reload_seconds * reload);
    slot.active_seconds = 0;
  }
  erase_entity(entity);
  if (ankh_teleport) {
    teleport_to_ankh(ankh_life, ankh_position);
  }
}

std::optional<core::Vec2> WorldInstance::teleport_player(core::AccountId account,
                                                         core::Vec2 destination) {
  const auto* player = players_.find_account(account);
  auto* owner = player ? store_.find(player->body) : nullptr;
  auto* owner_profile = player ? profile(player->body) : nullptr;
  if (!player || player->phase != sim::PlayerPhase::alive || !owner || !owner->alive ||
      !owner_profile || owner_profile->health <= 0 || !destination.finite()) {
    return std::nullopt;
  }
  const auto target = map_->blocked(destination, owner_profile->radius)
                          ? map_->resolve_move(destination, {}, owner_profile->radius)
                          : destination;
  if (!target.finite() || map_->blocked(target, owner_profile->radius)) {
    return std::nullopt;
  }
  const core::Vec2 delta = target - owner->position;
  owner->position = target;
  refresh_entity_query(owner->id);
  owner_profile->previous_position = target;
  owner_profile->velocity = {};
  owner_profile->knockback = {};
  owner_profile->knockback_displacement = {};
  ++owner_profile->teleport_revision;

  for (auto& [mob_id, brain] : mob_brains_) {
    (void)mob_id;
    if (brain.attached == player->body) {
      brain.attached = {};
    }
  }
  for (const auto i : petal_indices(player->life)) {
    const auto& slot = petal_slots_[i];
    if (!slot.entity.valid()) continue;
    auto* petal_body = store_.find(slot.entity);
    auto* petal_profile = profile(slot.entity);
    if (!petal_body || !petal_body->alive || !petal_profile || !petal_profile->orbit) continue;
    const core::Vec2 moved = petal_body->position + delta;
    petal_body->position = map_->blocked(moved, petal_profile->radius) ? target : moved;
    refresh_entity_query(petal_body->id);
    petal_profile->previous_position = petal_body->position;
    petal_profile->velocity = {};
  }
  return target;
}

core::EntityId WorldInstance::spawn_petal(core::LifeId owner_life, Petal kind, core::Vec2 position,
                                          double radius, double health, double orbit_radius,
                                          double orbit_phase) {
  const auto& definition = petal_definition(kind);
  if (!owner_life.valid() || !(orbit_radius >= 0) || !std::isfinite(orbit_phase) || !(radius > 0) ||
      !(health > 0) || !position.finite()) {
    throw std::invalid_argument("Invalid petal spawn");
  }
  const auto& first = definition.rarities[Rarity::common];
  PetalSlot slot;
  slot.owner_life = owner_life;
  slot.name = definition.name;
  slot.kind = definition.kind;
  slot.radius = radius;
  slot.health = health;
  slot.damage = first && first->damage ? *first->damage : 0.0;
  slot.heal = first && first->heal ? *first->heal : 0.0;
  slot.activation_seconds = first && first->activation_seconds ? *first->activation_seconds : 0.0;
  slot.phase = orbit_phase;
  slot.reload_seconds = first && first->reload_seconds ? *first->reload_seconds : 0.0;
  slot.behavior = &petal_behavior(kind);
  const auto entity = materialize_petal(slot);
  if (!entity.valid()) {
    throw std::invalid_argument("Petal owner is not alive");
  }
  profiles_.at(entity).orbit_radius = orbit_radius;
  append_petal_slot(std::move(slot));
  return entity;
}

core::EntityId WorldInstance::spawn_petal_from_catalog(core::LifeId owner_life, Petal kind,
                                                       Rarity rarity, core::Vec2 position,
                                                       double orbit_radius, double orbit_phase) {
  const auto& definition = petal_definition(kind);
  if (!definition.rarities[rarity]) {
    throw std::invalid_argument("Petal rarity is not present in the catalog: " +
                                std::string(petal_sid(kind)));
  }
  const auto* player = players_.find_life(owner_life);
  if (!player || player->phase != sim::PlayerPhase::alive || !position.finite() ||
      orbit_radius < 0 || !std::isfinite(orbit_radius) || !std::isfinite(orbit_phase)) {
    throw std::invalid_argument("Invalid petal owner or position");
  }
  PetalSlot slot;
  slot.owner_life = owner_life;
  slot.phase = orbit_phase;
  configure_petal(slot, kind, rarity);
  slot.mimic = kind == Petal::mimic;
  const auto entity = materialize_petal(slot);
  if (auto* body = store_.find(entity)) {
    body->position = position;
  }
  if (auto* value = profile(entity)) {
    value->previous_position = position;
    if (value->orbit) {
      value->orbit_radius = orbit_radius;
    }
  }
  append_petal_slot(std::move(slot));
  return entity;
}

}  // namespace florr::world
