#include "world/world_instance.hpp"

#include "world/petals/action.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::world {

namespace {
// LOCAL-CHOICE: both wikis establish eventual despawn, but neither the export
// nor these recordings identifies how long a dropped Uranium remains alive.
constexpr double local_uranium_ground_seconds = 30.0;
}  // namespace

void WorldInstance::consume_petal(PetalAction& action, PetalBreakCause cause) {
  auto& slot = action.slot;
  break_petal(slot.entity, cause);
  slot.attack_timer = elapsed_ + slot.reload_seconds * action.life_stats.reload_multiplier;
}

void WorldInstance::apply_ability(PetalAction& action) {
  auto& slot = action.slot;
  const auto& behavior_value = action.behavior;
  auto* body = action.body;
  auto* value = action.value;
  const auto* player = action.player;
  auto* owner = action.owner;
  switch (behavior_value.ability) {
    case PetalAbility::heal_burst: {
      return heal_burst(action);
    }
    case PetalAbility::projectile:
    case PetalAbility::bouncing_projectile:
    case PetalAbility::multi_projectile: {
      return launch_petal(action);
    }
    case PetalAbility::web: {
      if (!action.ready()) {
        action.advance_orbit();
        break;
      }
      // Garden-3: the existing petal flies radially away from its flower,
      // retaining its orbit velocity. Mouse aim does not steer the launch.
      // LOCAL-FIT: 2200 is the radial impulse fit, not a decoded constant.
      const auto outward = core::normalized_or(body->position - owner->position,
                                               {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
      value->velocity =
          value->orbit_velocity * 1000 + outward * behavior_value.param("launchImpulse", 2200);
      value->web_flight = true;
      value->orbit = false;
      record(event::WebLaunched{value->velocity.length()},
             slot.entity, slot.owner_life, body->position);
      break;
    }
    case PetalAbility::summon: {
      return summon_from_petal(action);
    }
    case PetalAbility::teleport: {
      if (slot.kind == Petal::mark) return approach_corpse(action);
      if ((!player->attack && !player->defend) ||
          slot.active_seconds + 1e-9 < slot.activation_seconds) {
        action.advance_orbit();
        break;
      }
      // Place the anchor on the ground and free the orbit slot.
      record(event::PetalAnchor{}, slot.entity, slot.owner_life, owner->position);
      slot.placed = spawn_entity(EntityKind::petal, slot.name, owner->position, value->radius,
                                 value->health, player->account, slot.owner_life);
      {
        auto& anchor = profiles_.at(slot.placed);
        anchor.petal = slot.kind;
        anchor.rarity = slot.rarity;
        anchor.orbit = false;
        anchor.lifetime = 0;
        anchor.effect_radius = behavior_value.param("radius", 24);
      }
      erase_entity(slot.entity);
      action.detach();
      break;
    }
    case PetalAbility::radiation: {
      action.advance_orbit();
      if (slot.active_seconds + 1e-9 >= slot.activation_seconds) {
        // LOCAL-FIT: first-life Desert-2 health/distance samples bracket
        // roughly 740..777 units; see docs/recording/desert2-deployment.md.
        value->effect_radius = behavior_value.param("radius", 750);
        if (player->attack || player->defend) {
          // Attack or defend places the same native entity on the ground.
          // Unlike Honey, Uranium frees the slot immediately: it can reload
          // and deploy further copies, and survives removal from the loadout.
          value->orbit = false;
          value->knockback = value->orbit_velocity * 1000;
          value->orbit_velocity = {};
          value->lifetime =
              elapsed_ + behavior_value.param("groundLifetime", local_uranium_ground_seconds);
          record(event::GroundPetal{Petal::uranium, value->effect_radius},
                 slot.entity, slot.owner_life, body->position);
          slot.placed = {};
          action.detach();
          slot.active_seconds = 0;
        } else {
          action.pass.radiation_sources.push_back(slot.entity);
        }
      }
      break;
    }
    case PetalAbility::heal_aura: {
      const bool ground_monstera = slot.kind == Petal::monstera && slot.placed == slot.entity;
      if (!ground_monstera) action.advance_orbit();
      if (slot.kind == Petal::monstera && slot.placed != slot.entity &&
          (player->attack || player->defend)) {
        // Monstera keeps the same equipped entity alive so the aura can continue
        // healing from its ground position instead of entering reload.
        slot.placed = slot.entity;
        value->orbit = false;
        value->orbit_velocity = {};
        value->effect_radius = behavior_value.param("radius", 260);
        record(event::GroundPetal{Petal::monstera, value->effect_radius}, slot.entity,
               slot.owner_life, body->position);
      }
      if (slot.kind == Petal::leaf || slot.kind == Petal::yucca || slot.kind == Petal::starfish) {
        break;
      }
      double healing_seconds = action.dt;
      if (slot.kind == Petal::totem) {
        healing_seconds = 0;
        for (const double expiry : value->healing_stack_expiry) {
          healing_seconds += std::clamp(expiry - (elapsed_ - action.dt), 0.0, action.dt);
        }
        std::erase_if(value->healing_stack_expiry,
                      [&](double expiry) { return expiry <= elapsed_ + 1e-9; });
        value->petal_counter = static_cast<double>(value->healing_stack_expiry.size());
        if (healing_seconds <= 0) {
          break;
        }
      }
      // Tooltip healing is a per-second rate, including the non-linear
      // Ultra+ scaling exported by the frozen client. Integrate actual time;
      // the old quarter-strength pulse also ignored the petal's rarity.
      {
        const double radius = behavior_value.param("radius", 200);
        const double heal = rarity_attribute(action.rules, "heal_per_second",
                                             behavior_value.param("healPerSecond", slot.heal)) *
                            healing_seconds;
        const auto center = slot.kind == Petal::monstera && slot.placed == slot.entity
                                ? body->position
                                : owner->position;
        for (const auto& [account, other] : players_.records()) {
          if (other.phase != sim::PlayerPhase::alive) {
            continue;
          }
          // Only Monstera shares this passive healing with nearby flowers.
          if (other.life != slot.owner_life &&
              (slot.kind != Petal::monstera ||
               action.pass.interactions.relation(player->account, account) ==
                   InteractionRules::Relation::enemy)) {
            continue;
          }
          const auto* other_body = store_.find(other.body);
          auto* other_profile = profile(other.body);
          if (!other_body || !other_profile) {
            continue;
          }
          const double distance = (other_body->position - center).length();
          if (distance > radius) {
            continue;
          }
          if (slot.kind == Petal::monstera) {
            other_profile->status.monstera_heal_until =
                std::max(other_profile->status.monstera_heal_until,
                         elapsed_ + std::max(action.dt * 3.0, 0.25));
          }
          if (petal_healing_capacity(*other_profile, stats(other.life), elapsed_) <= 0) {
            continue;
          }
          // Basil boosts its owner's healing; Medic also applies to allies.
          const double heal_multiplier = other.life == slot.owner_life
                                             ? action.life_stats.heal_multiplier
                                             : action.talents.medic;
          const double falloff = slot.kind == Petal::monstera
                                     ? std::max(0.0, 1.0 - distance / radius)
                                     : 1.0;
          DamageEvent change{other.body, slot.entity, player->account, slot.owner_life,
                             heal * heal_multiplier * falloff, DamageKind::true_damage,
                             DamageCause::petal_heal_aura};
          if (slot.kind == Petal::monstera) {
            const auto found = action.pass.monstera_heals.find(other.body);
            if (found == action.pass.monstera_heals.end() ||
                change.amount > found->second.amount) {
              action.pass.monstera_heals.insert_or_assign(other.body, std::move(change));
            }
          } else {
            pending_health_.push_back(std::move(change));
          }
        }
      }
      break;
    }
    case PetalAbility::debuff_aura: {
      action.advance_orbit();
      if (slot.kind == Petal::honey) {
        if (action.ready()) {
          // Keep the original native petal entity at its drop position. Mob
          // targeting reads this ground Honey instead of taunting the flower.
          // The slot stays charged until this placed body is destroyed.
          value->orbit = false;
          value->orbit_velocity = {};
          value->previous_position = body->position;
          value->effect_radius = behavior_value.param("radius", 1000.0);
          value->lifetime = 0;
          slot.placed = slot.entity;
          slot.entity = {};
          record(event::GroundPetal{Petal::honey, value->effect_radius},
                 slot.placed, slot.owner_life, body->position);
        }
        break;
      }
      if (slot.kind == Petal::poo) {
        // Poo reduces its owner's detection range through derived stats.
        // Emitting a taunt here inverted its documented effect.
        break;
      }
      if (slot.active_seconds + 1e-9 >= slot.activation_seconds && elapsed_ >= slot.attack_timer) {
        provoke_mobs(slot.entity, player->account, slot.owner_life, body->position,
                     rarity_attribute(action.rules, "radius", behavior_value.param("radius", 300)),
                     true);
        slot.attack_timer = elapsed_ + 1.0;
      }
      break;
    }
    case PetalAbility::knockback: {
      action.advance_orbit();
      // Sewers' nine four-Bubble bursts fit 1400 units/s per petal, using
      // the preceding flower/petal endpoints. Sum before integration so
      // opposing Bubbles cancel and slot order cannot change the direction.
      const bool bubble = slot.kind == Petal::bubble || slot.kind == Petal::magic_bubble;
      if (bubble && player->defend && slot.active_seconds + 1e-9 >= slot.activation_seconds) {
        const auto anchor = action.pass.orbit_anchors.find(slot.owner_life);
        const auto* anchor_profile = anchor != action.pass.orbit_anchors.end()
                                         ? profile(anchor->second) : action.owner_profile;
        const auto* anchor_body = anchor != action.pass.orbit_anchors.end()
                                      ? store_.find(anchor->second) : owner;
        const auto orbit_outward = core::Vec2{std::cos(slot.phase), std::sin(slot.phase)};
        const auto outward =
            core::normalized_or(value->previous_position - anchor_profile->previous_position,
                                orbit_outward, 1e-9);
        const auto direction =
            slot.kind == Petal::magic_bubble
                ? core::normalized_or(
                      owner->position - action.owner_profile->previous_position,
                      player->aimDistance > 1e-3
                          ? core::Vec2{std::cos(player->aimAngle), std::sin(player->aimAngle)}
                          : core::Vec2{},
                      1e-9)
                : outward * -1;
        const double speed = behavior_value.param("propelSpeed", 1400);
        action.pass.bubble_impulses[slot.owner_life] += direction * speed;
        record(event::PetalPropel{speed}, slot.entity, slot.owner_life, anchor_body->position);
        consume_petal(action, PetalBreakCause::petal_propel);
      }
      break;
    }
    case PetalAbility::block: {
      action.advance_orbit();
      // Shovel's exported 2000 ms is its underground duration, not a windup.
      if (slot.kind == Petal::shovel && player->defend) {
        const double seconds = behavior_value.param("burrowSeconds", 2.0);
        // Ground petals deploy before the flower retracts its orbit. Commit
        // burrowing after this pass so equipped-slot order cannot suppress
        // a ready Uranium's simultaneous defensive deployment.
        action.pass.pending_burrows[slot.owner_life] =
            std::max(action.pass.pending_burrows[slot.owner_life], elapsed_ + seconds);
        record(event::PetalBurrow{seconds}, slot.entity, slot.owner_life, owner->position);
        consume_petal(action, PetalBreakCause::petal_burrow);
      }
      break;
    }
    case PetalAbility::revive:
      return approach_corpse(action);
    case PetalAbility::contact:
    case PetalAbility::lightning:
    case PetalAbility::poison:
    case PetalAbility::armor:
    case PetalAbility::absorb:
    case PetalAbility::reflect:
    case PetalAbility::undead:
    case PetalAbility::mana: {
      return update_contact_petal(action);
    }
    case PetalAbility::buff:
    case PetalAbility::transform:
    case PetalAbility::passive:
    case PetalAbility::explode_on_break:
      if (slot.kind == Petal::moon) {
        // The Moon is an orbit anchor: it stays where it was placed.
        break;
      }
      action.advance_orbit();
      if (slot.kind == Petal::compass) {
        // Compass is the observed petal whose native angle field carries a
        // needle heading. Broken rarities never acquire a tracking target.
        if (client_rarity(slot.rarity) < client_rarity(Rarity::ultra)) {
          break;
        }
        const sim::Body* magnet = nullptr;
        if (slot.rarity == Rarity::ultra) {
          // LOCAL-CHOICE: the magnetic interference radius is undocumented.
          double nearest = behavior_value.param("magnetRange", 400.0);
          action.pass.targets.query(core::aabb_around(owner->position, nearest),
                                    action.pass.nearby_targets);
          for (const auto other_slot : action.pass.nearby_targets) {
            const auto* other = store_.find_slot(other_slot);
            if (!other) {
              continue;
            }
            const auto* candidate = profile(other->id);
            if (!candidate || !other->alive || candidate->petal != Petal::magnet ||
                candidate->health <= 0) {
              continue;
            }
            const double distance = (other->position - owner->position).length();
            if (distance < nearest) {
              nearest = distance;
              magnet = other;
            }
          }
        }
        if (magnet) {
          body->facing = core::normalized_or(magnet->position - body->position, body->facing, 1e-9);
          break;
        }
        if (slot.active_seconds + 1e-9 < slot.activation_seconds ||
            elapsed_ + 1e-9 < slot.ability_timer) {
          break;
        }
        const sim::Body* target = nullptr;
        double nearest = std::numeric_limits<double>::max();
        for (const auto& other : store_.snapshot()) {
          const auto* candidate = profile(other.id);
          if (!candidate || !other.alive || !is_hostile_mob_body(*candidate) ||
              !(client_rarity(candidate->rarity) >= client_rarity(Rarity::super) ||
                (client_rarity(slot.rarity) >= client_rarity(Rarity::eternal) &&
                 candidate->mob == Mob::square))) {
            continue;
          }
          const double distance = (other.position - owner->position).length();
          if (distance < nearest) {
            nearest = distance;
            target = store_.find(other.id);
          }
        }
        if (target) {
          body->facing =
              core::normalized_or(target->position - owner->position, body->facing, 1e-9);
        } else {
          const double angle = tau * rng_.unit(core::RngStream::effects);
          body->facing = {std::cos(angle), std::sin(angle)};
        }
        slot.ability_timer = elapsed_ + std::max(0.001, slot.activation_seconds);
        break;
      }
      body->facing = {std::cos(slot.phase), std::sin(slot.phase)};
      break;
  }
}

void WorldInstance::approach_corpse(PetalAction& action) {
  auto& slot = action.slot;
  const bool mark = slot.kind == Petal::mark;
  // Pyramid: acquire immediately after recharge, then charge on the corpse.
  // An acquired leaf stays there when its flower moves out of search range.
  if (!mark && !action.pass.interactions.allows_revival()) {
    action.advance_orbit();
    return;
  }
  const auto eligible = [&](const sim::PlayerRecord* candidate) {
    if (!candidate || candidate->phase != sim::PlayerPhase::dead ||
        !candidate->controller.valid() || !store_.find(candidate->body)) {
      return false;
    }
    if (mark) {
      if (marked_lives_.contains(candidate->life)) return false;
      const auto summoned = sacrifice_mobs_.find(candidate->life);
      const auto* mob = summoned == sacrifice_mobs_.end() ? nullptr : profile(summoned->second);
      return !mob || mob->health <= 0;
    }
    if (action.pass.interactions.corrupted(candidate->life)) {
      return false;
    }
    const auto cooldown = unrevivable_until_.find(candidate->account);
    return cooldown == unrevivable_until_.end() || cooldown->second <= elapsed_;
  };
  const sim::PlayerRecord* fallen = players_.find_life(slot.revive_target);
  if (!eligible(fallen)) {
    fallen = nullptr;
    slot.revive_target = {};
    slot.revive_seconds = 0;
    double nearest = action.behavior.param("searchRadius", 220);
    for (const auto& [account, other] : players_.records()) {
      (void)account;
      if (!eligible(&other)) {
        continue;
      }
      const auto* corpse = store_.find(other.body);
      const double distance = (corpse->position - action.owner->position).length();
      if (distance < nearest) {
        nearest = distance;
        fallen = &other;
      }
    }
    if (fallen) {
      slot.revive_target = fallen->life;
    }
  }
  const auto* corpse = fallen ? store_.find(fallen->body) : nullptr;
  if (!corpse) {
    action.advance_orbit();
    return;
  }
  const bool reached = action.approach_recipient(corpse->position, 5);
  action.body->facing = {1, 0};
  if (!reached) {
    return;
  }
  action.body->position = corpse->position;
  action.value->orbit_velocity = {};
  slot.revive_seconds += action.dt;
  if (slot.revive_seconds + 1e-9 < slot.activation_seconds) {
    return;
  }
  if (mark) {
    if (catalog_->rift_mode() || map_->map_id() == "rift") return;
    marked_lives_.insert(fallen->life);
    mark_requests_.push_back({fallen->account, fallen->controller, fallen->life,
                              action.player->account, slot.rarity,
                              rarity_attribute(action.rules, "lock_in_hel",
                                               slot.rarity >= Rarity::eternal ? 3600 : 300)});
    queue_chat(PlayerMarkedAnnouncement{fallen->account, action.player->account});
    consume_petal(action, PetalBreakCause::dark_mark);
    return;
  }
  const double my_cooldown = rarity_attribute(action.rules, "unrevivable_duration", 600);
  // If another active Yggdrasil (player or Titan NPC) with strictly shorter
  // unrevivable lockout (higher rarity) is also reviving this corpse, hold
  // ready without triggering or consuming so the higher-rarity petal takes
  // precedence, while staying ready for immediate fallback if it breaks.
  bool better_reviver = false;
  for (const auto& other : petal_slots_) {
    if (other.entity == slot.entity || other.kind != Petal::yggdrasil ||
        other.revive_target != fallen->life || !other.entity.valid() ||
        !petal_enabled(other) || petals_disabled(other.owner_life, Petal::yggdrasil)) {
      continue;
    }
    const auto* other_body = store_.find(other.entity);
    const auto* other_profile = profile(other.entity);
    const auto* other_player = players_.find_life(other.owner_life);
    if (!other_body || !other_body->alive || !other_profile || other_profile->health <= 0 ||
        !other_player || other_player->phase != sim::PlayerPhase::alive) {
      continue;
    }
    const auto* other_rules = definition_for_rarity(other.kind, other.rarity);
    const double other_cooldown = rarity_attribute(other_rules, "unrevivable_duration", 600);
    if (other_cooldown + 1e-9 < my_cooldown) {
      better_reviver = true;
      break;
    }
  }
  if (!better_reviver) {
    for (const auto npc_id : npc_ids_) {
      const auto* npc_body = store_.find(npc_id);
      const auto* npc_profile = profile(npc_id);
      const auto* npc_state = npc_states_.find(npc_id);
      if (!npc_body || !npc_body->alive || !npc_profile ||
          npc_profile->map_object != MapObjectKind::titan || !npc_state) {
        continue;
      }
      for (std::size_t i = 0; i < npc_state->effective_equipment.size(); ++i) {
        const auto& item = npc_state->effective_equipment[i];
        if (item.kind != Petal::yggdrasil) continue;
        const auto* other_rules = definition_for_rarity(item.kind, item.rarity);
        const double other_cooldown = rarity_attribute(other_rules, "unrevivable_duration", 600);
        if (!(other_cooldown + 1e-9 < my_cooldown)) continue;
        for (const auto& npc_petal : npc_state->petals[i]) {
          if (npc_petal.revive_target == fallen->life && npc_petal.entity.valid() &&
              store_.find(npc_petal.entity)) {
            better_reviver = true;
            break;
          }
        }
        if (better_reviver) break;
      }
      if (better_reviver) break;
    }
  }
  if (better_reviver) {
    slot.revive_seconds = slot.activation_seconds;
    return;
  }
  // Consumption happens only if rescue_player() succeeds when draining rescue_queue_.
  rescue_queue_.push_back({action.player->controller, action.player->life, fallen->life,
                           my_cooldown, true, slot.entity});
}

void WorldInstance::heal_burst(PetalAction& action) {
  auto& slot = action.slot;
  const auto& behavior_value = action.behavior;
  auto* body = action.body;
  auto* value = action.value;
  const auto* player = action.player;
  auto* owner = action.owner;
  if (slot.kind == Petal::fang) {
    // Fang heals from successful enemy damage in the contact pipeline;
    // it never leaves its orbit to chase an injured flower.
    action.advance_orbit();
    return;
  }
  // Account for heals already queued this tick so surplus Roses return
  // to orbit instead of all being consumed by the same small wound.
  const auto healing_capacity = [&](core::EntityId target, const EntityProfile& target_profile,
                                    core::LifeId life) {
    double capacity = petal_healing_capacity(target_profile, stats(life), elapsed_);
    for (const auto& change : pending_health_) {
      if (change.target == target && change.amount > 0) {
        capacity -= change.amount * std::clamp(1.0 - target_profile.status.heal_reduction, 0.0, 1.0);
      }
    }
    return std::max(0.0, capacity);
  };
  const double windup = slot.activation_seconds;
  if (slot.active_seconds + 1e-9 < windup) {
    action.advance_orbit();
    return;
  }
  core::EntityId heal_target;
  double missing = healing_capacity(player->body, *action.owner_profile, player->life);
  if (missing > 0) {
    heal_target = player->body;
  }
  const double radius = behavior_value.param("searchRadius", 220);
  if (!heal_target.valid() && action.pass.interactions.allows_team_healing() &&
      !action.pass.interactions.corrupted(slot.owner_life)) {
    for (const auto& [account, other] : players_.records()) {
      (void)account;
      if (other.phase != sim::PlayerPhase::alive || other.life == slot.owner_life) {
        continue;
      }
      const auto* other_body = store_.find(other.body);
      if (!other_body || (other_body->position - owner->position).length() > radius) {
        continue;
      }
      const auto* other_profile = profile(other.body);
      if (!other_profile) {
        continue;
      }
      const double current_missing = healing_capacity(other.body, *other_profile, other.life);
      // Appearance scans equipped slots. Only a better candidate needs
      // the Corruption check, after range and pending heals are known.
      if (current_missing > missing && !action.pass.interactions.corrupted(other.life)) {
        missing = current_missing;
        heal_target = other.body;
      }
    }
  }
  if (!heal_target.valid()) {
    action.advance_orbit();
    return;
  }
  const auto* target_body = store_.find(heal_target);
  const auto* target_profile_value = profile(heal_target);
  if (!target_body || !target_profile_value) {
    return;
  }
  const double contact_radius = target_profile_value->radius + value->radius + 2;
  if (!action.approach_recipient(target_body->position, contact_radius)) {
    return;
  }
  auto* target_profile = profile(heal_target);
  if (!target_profile) {
    return;
  }
  // Basil only boosts its own flower's healing received. Medic still
  // applies when an equipped Rose/Dahlia heals another flower.
  const double heal = slot.heal * (heal_target == player->body ? action.life_stats.heal_multiplier
                                                               : action.talents.medic);
  if (heal > 0) {
    pending_health_.push_back({heal_target, slot.entity, player->account, slot.owner_life, heal,
                               DamageKind::true_damage, DamageCause::petal_heal});
    record(event::PetalHeal{heal}, slot.entity, slot.owner_life, body->position);
  }
  consume_petal(action, PetalBreakCause::petal_heal);
}

void WorldInstance::update_contact_petal(PetalAction& action) {
  auto& slot = action.slot;
  const auto& behavior_value = action.behavior;
  auto* body = action.body;
  auto* value = action.value;
  const auto* player = action.player;
  auto* owner = action.owner;
  if (slot.kind == Petal::laser) {
    // The native angle uses the preceding petal and flower endpoints,
    // rather than the phase or the newly integrated orbit position.
    body->facing = core::normalized_or(body->position - action.owner_profile->previous_position,
                                       body->facing, 1e-9);
    action.advance_orbit();
    action.pass.laser_sources.push_back(slot.entity);
    return;
  }
  if (slot.kind == Petal::pollen) {
    if (action.ready()) {
      body->position = action.orbit_target;
      value->orbit = false;
      value->orbit_velocity = {};
      value->previous_position = body->position;
      value->lifetime = elapsed_ + behavior_value.param("groundLifetime", 5);
      record(event::GroundPetal{Petal::pollen, value->radius},
             slot.entity, slot.owner_life, body->position);
      slot.placed = {};
      action.detach();
      slot.active_seconds = 0;
    } else {
      action.advance_orbit();
    }
    return;
  }
  if (slot.kind == Petal::magic_eye) {
    if (player->attack && slot.active_seconds + 1e-9 >= slot.activation_seconds &&
        elapsed_ + 1e-9 >= slot.ability_timer && mana_[slot.owner_life] > 1e-9) {
      const double cost = mana_[slot.owner_life] * 0.5;
      if (spawn_lightning(slot.entity, player->account, slot.owner_life, owner->position,
                          cost * rarity_attribute(action.rules, "lightning_per_mana", 0) *
                              action.life_stats.damage_multiplier,
                          static_cast<int>(rarity_attribute(action.rules, "bounces", 7)),
                          behavior_value.param("range", 600), 0.3)) {
        spend_mana(slot, cost, ManaUse::magic_eye);
        slot.ability_timer = elapsed_ + slot.activation_seconds;
      }
    }
    return;
  }
  if (slot.kind == Petal::shell) {
    if (slot.active_seconds + 1e-9 < slot.activation_seconds) {
      action.advance_orbit();
      return;
    }
    core::EntityId recipient =
        action.owner_profile->status.undead(elapsed_) ? core::EntityId{} : player->body;
    double lowest_shield = recipient.valid() ? action.owner_profile->status.shield
                                             : std::numeric_limits<double>::max();
    // LOCAL-CHOICE: select an ally with less shield within the existing
    // healing search range; the wiki does not specify recipient priority.
    const double search_radius = behavior_value.param("searchRadius", 220.0);
    for (const auto& [account, ally] : players_.records()) {
      (void)account;
      const auto* ally_body = store_.find(ally.body);
      const auto* ally_profile = profile(ally.body);
      if (ally.phase == sim::PlayerPhase::alive && ally_body && ally_profile &&
          !action.pass.interactions.pvp_target(player->account, *ally_profile) &&
          !ally_profile->status.undead(elapsed_) &&
          ally_profile->status.burrow_until <= elapsed_ &&
          (ally_body->position - owner->position).length() < search_radius &&
          ally_profile->status.shield < lowest_shield) {
        lowest_shield = ally_profile->status.shield;
        recipient = ally.body;
      }
    }
    const auto* recipient_body = store_.find(recipient);
    auto* recipient_profile = profile(recipient);
    if (!recipient_body || !recipient_profile) {
      action.advance_orbit();
      return;
    }
    if (!action.approach_recipient(recipient_body->position,
                                   recipient_profile->radius + value->radius + 2)) {
      return;
    }
    const double shield = rarity_attribute(action.rules, "shield", 0);
    recipient_profile->status.shield += shield;
    recipient_profile->status.shield_max =
        std::max(recipient_profile->status.shield_max, recipient_profile->status.shield);
    record(event::PetalShield{shield, recipient}, slot.entity, slot.owner_life, body->position);
    consume_petal(action, PetalBreakCause::shell_shield);
    return;
  }
  if (slot.kind != Petal::orb) {
    action.advance_orbit();
    return;
  }
  const auto current_stats = player_stats(slot.owner_life);
  auto& mana = mana_[slot.owner_life];
  if (slot.active_seconds + 1e-9 < slot.activation_seconds || current_stats.max_mana <= 0 ||
      mana + 1e-9 >= current_stats.max_mana) {
    action.advance_orbit();
    return;
  }
  const auto to_owner = owner->position - body->position;
  if (to_owner.length() > action.owner_profile->radius + value->radius + 2) {
    const auto heading = core::normalized_or(to_owner, {1, 0}, 1e-9);
    body->position =
        advance_orbit_spring(body->position, owner->position, value->orbit_velocity, action.dt);
    body->facing = heading;
    return;
  }
  const double gain =
      std::min(rarity_attribute(action.rules, "mana", 0), current_stats.max_mana - mana);
  mana += gain;
  record(event::ManaGrant{gain}, slot.entity, slot.owner_life, body->position);
  consume_petal(action, PetalBreakCause::orb);
}

}  // namespace florr::world
