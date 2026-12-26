#include "world/world_instance.hpp"

#include "world/petals/action.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::world {

namespace {
// LOCAL-CHOICE: both wikis establish eventual despawn, but neither the export
// nor these recordings identifies how long a dropped Uranium or Monstera remains alive.
constexpr double local_uranium_ground_seconds = 30.0;
constexpr double local_monstera_ground_seconds = 30.0;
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
  if (slot.kind == Petal::mark || support_petal(slot.kind, behavior_value)) {
    const PetalOwnerContext context{*owner, action.pass.interactions, 1, player,
                                    action.life_stats.heal_multiplier, action.talents.medic};
    if (const auto cause = update_support_petal({context, slot, *body, *value, behavior_value,
                                                action.rules, action.orbit_target, action.dt})) {
      consume_petal(action, *cause);
    }
    return;
  }
  switch (behavior_value.ability) {
    case PetalAbility::revive:
    case PetalAbility::heal_burst:
      // Only on-hit healing (Fang) stays in the ordinary attacking orbit.
      return action.advance_orbit();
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
      // Garden-3: the existing petal flies radially away from its orbit anchor,
      // retaining its orbit velocity. Mouse aim does not steer the launch.
      // LOCAL-FIT: 2200 is the radial impulse fit, not a decoded constant.
      const auto outward = core::normalized_or(body->position - action.anchor_body->position,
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
      if ((!player->attack && !player->defend) ||
          slot.active_seconds + 1e-9 < slot.activation_seconds) {
        action.advance_orbit();
        break;
      }
      // Keep the native petal entity anchored on the ground until destroyed,
      // swapped out, or unequipped; losing it teleports the owner back here.
      value->orbit = false;
      value->orbit_velocity = {};
      value->previous_position = body->position;
      value->lifetime = 0;
      value->effect_radius = behavior_value.param("radius", 26);
      record(event::PetalAnchor{}, slot.entity, slot.owner_life, body->position);
      slot.placed = slot.entity;
      slot.entity = {};
      break;
    }
    case PetalAbility::radiation: {
      action.advance_orbit();
      if (slot.active_seconds + 1e-9 >= slot.activation_seconds) {
        // LOCAL-FIT: first-life Desert-2 health/distance samples bracket
        // roughly 740..777 units; see docs/recording/desert2-deployment.md.
        value->effect_radius = behavior_value.param("radius", 750);
        if (player->attack || player->defend) {
          // Attack or defend throws the same native entity outward like Web.
          // Unlike Honey, Uranium frees the slot immediately: it can reload
          // and deploy further copies, and survives removal from the loadout.
          const auto outward = core::normalized_or(
              body->position - action.anchor_body->position,
              {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
          value->orbit = false;
          value->knockback =
              value->orbit_velocity * 1000 + outward * behavior_value.param("launchImpulse", 2200);
          value->orbit_velocity = {};
          value->lifetime =
              elapsed_ + behavior_value.param("groundLifetime", local_uranium_ground_seconds);
          record(event::GroundPetal{Petal::uranium, value->effect_radius},
                 slot.entity, slot.owner_life, body->position);
          slot.placed = {};
          action.detach();
        } else {
          action.pass.radiation_sources.push_back(slot.entity);
        }
      }
      break;
    }
    case PetalAbility::heal_aura: {
      action.advance_orbit();
      if (slot.kind == Petal::monstera) {
        if ((player->attack || player->defend) &&
            slot.active_seconds + 1e-9 >= slot.activation_seconds) {
          // Like Web/Uranium, throwing Monstera launches the entity radially
          // outward and frees the slot to reload and place additional copies.
          const auto outward = core::normalized_or(
              body->position - action.anchor_body->position,
              {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
          value->orbit = false;
          value->knockback =
              value->orbit_velocity * 1000 + outward * behavior_value.param("launchImpulse", 2200);
          value->orbit_velocity = {};
          value->previous_position = body->position;
          value->effect_radius = behavior_value.param("radius", 260);
          value->lifetime =
              elapsed_ + behavior_value.param("groundLifetime", local_monstera_ground_seconds);
          record(event::GroundPetal{Petal::monstera, value->effect_radius}, slot.entity,
                 slot.owner_life, body->position);
          slot.placed = {};
          action.detach();
        } else {
          action.pass.monstera_sources.push_back(slot.entity);
        }
        break;
      }
      if (slot.kind == Petal::starfish) {
        // The native Starfish tapers toward +X. Follow the actual spring endpoint,
        // including when a Moon has taken over as the orbit center.
        body->facing = core::normalized_or(body->position - action.anchor_body->position,
                                           {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
        break;
      }
      if (slot.kind == Petal::leaf || slot.kind == Petal::yucca) {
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
        const double heal = rarity_attribute(action.rules, "heal_per_second",
                                             behavior_value.param("healPerSecond", slot.heal)) *
                            healing_seconds;
        if (petal_healing_capacity(*action.owner_profile, action.life_stats, elapsed_) > 0) {
          pending_health_.push_back({player->body, slot.entity, player->account, slot.owner_life,
                                     heal * action.life_stats.heal_multiplier,
                                     DamageKind::true_damage, DamageCause::petal_heal_aura});
        }
      }
      break;
    }
    case PetalAbility::debuff_aura: {
      action.advance_orbit();
      if (slot.kind == Petal::honey) {
        if (action.ready()) {
          // Throw the original native petal entity radially outward like Web.
          // Mob targeting reads this ground Honey instead of taunting the flower.
          // The slot stays charged until this placed body is destroyed.
          const auto outward = core::normalized_or(
              body->position - action.anchor_body->position,
              {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
          value->orbit = false;
          value->knockback =
              value->orbit_velocity * 1000 + outward * behavior_value.param("launchImpulse", 2200);
          value->orbit_velocity = {};
          value->previous_position = body->position;
          value->effect_radius = behavior_value.param("radius", 2200.0);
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
        const auto anchor_previous =
            slot.active_seconds <= 1e-9 ? action.anchor_body->position
                                        : action.anchor_profile->previous_position;
        const auto orbit_outward = core::Vec2{std::cos(slot.phase), std::sin(slot.phase)};
        const auto outward =
            core::normalized_or(value->previous_position - anchor_previous, orbit_outward, 1e-9);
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
        record(event::PetalPropel{speed}, slot.entity, slot.owner_life, action.anchor_body->position);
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
              candidate->map_object != MapObjectKind::none ||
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

std::optional<PetalBreakCause> WorldInstance::approach_corpse(SupportAction& action) {
  auto& slot = action.slot;
  const auto* player = action.owner.player;
  const bool mark = player && action.value.petal == Petal::mark;
  // Pyramid: acquire immediately after recharge, then charge on the corpse.
  // An acquired leaf stays there when its flower moves out of search range.
  if (!mark && !action.owner.interactions.allows_revival()) {
    action.advance_orbit();
    return {};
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
    if (action.owner.interactions.corrupted(candidate->life)) {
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
    double nearest = action.search_radius();
    for (const auto& [account, other] : players_.records()) {
      (void)account;
      if (!eligible(&other)) {
        continue;
      }
      const auto* corpse = store_.find(other.body);
      const double distance = (corpse->position - action.owner.body.position).length();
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
    return {};
  }
  const bool reached = action.approach_recipient(corpse->position, 5);
  if (player) action.body.facing = {1, 0};
  if (!reached) return {};
  action.body.position = corpse->position;
  action.value.orbit_velocity = {};
  slot.revive_seconds += action.dt;
  if (slot.revive_seconds + 1e-9 < action.activation_seconds()) return {};
  if (mark) {
    if (catalog_->rift_mode() || map_->map_id() == "rift") return {};
    marked_lives_.insert(fallen->life);
    mark_requests_.push_back({fallen->account, fallen->controller, fallen->life,
                              player->account, action.value.rarity,
                              rarity_attribute(action.rules, "lock_in_hel",
                                               action.value.rarity >= Rarity::eternal ? 3600 : 300)});
    queue_chat(PlayerMarkedAnnouncement{fallen->account, player->account});
    return PetalBreakCause::dark_mark;
  }
  const double my_cooldown = rarity_attribute(action.rules, "unrevivable_duration", 600);
  if (!player) {
    // Titan runs after the player rescue queue and has no controller.
    refresh_entity_query(slot.entity);
    if (rescue_player(action.owner.body.life, fallen->life, 5, my_cooldown, true)) {
      return PetalBreakCause::yggdrasil_rescue;
    }
    return {};
  }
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
    slot.revive_seconds = action.activation_seconds();
    return {};
  }
  // Consumption happens only if rescue_player() succeeds when draining rescue_queue_.
  rescue_queue_.push_back({player->controller, player->life, fallen->life,
                           my_cooldown, true, slot.entity});
  return {};
}

std::optional<PetalBreakCause> WorldInstance::update_support_petal(SupportAction action) {
  if (action.behavior.ability == PetalAbility::revive || action.value.petal == Petal::mark) {
    return approach_corpse(action);
  }
  if (action.slot.active_seconds + 1e-9 < action.activation_seconds()) {
    action.advance_orbit();
    return {};
  }
  const auto& owner = action.owner;
  const auto* player = owner.player;
  const bool shell = action.value.petal == Petal::shell;
  // Account for heals already queued this tick so surplus Roses return
  // to orbit instead of all being consumed by the same small wound.
  const auto healing_capacity = [&](const sim::PlayerRecord& target, const EntityProfile& flower) {
    double capacity = petal_healing_capacity(flower, stats(target.life), elapsed_);
    if (capacity <= 0) return 0.0;
    const double received = std::clamp(1.0 - flower.status.heal_reduction, 0.0, 1.0);
    for (const auto& change : pending_health_) {
      if (change.target == target.body && change.amount > 0) {
        capacity -= change.amount * received;
      }
    }
    return std::max(0.0, capacity);
  };
  // Rose/Dahlia prefer their own flower, then the largest wound. Shell
  // compares the owner's shield against allies and keeps the owner on ties.
  core::EntityId recipient;
  double best = shell ? std::numeric_limits<double>::max() : 0;
  if (player) {
    const auto& flower = profiles_.at(player->body);
    if (!flower.status.undead(elapsed_)) {
      best = shell ? flower.status.shield : healing_capacity(*player, flower);
      if (shell || best > 0) recipient = player->body;
    }
  }
  const bool player_shell = player && shell;
  if (player_shell || ((shell || !recipient.valid()) && owner.interactions.allows_team_healing() &&
                       (!player || !owner.interactions.corrupted(player->life)))) {
    const double radius = action.search_radius();
    for (const auto& [account, other] : players_.records()) {
      (void)account;
      if (other.phase != sim::PlayerPhase::alive || other.life == owner.body.life) continue;
      const auto* other_body = store_.find(other.body);
      if (!other_body) continue;
      const double distance_sq = (other_body->position - owner.body.position).squared_length();
      if (player_shell ? distance_sq >= radius * radius : distance_sq > radius * radius) continue;
      const auto* flower = profile(other.body);
      if (!flower || flower->status.undead(elapsed_) ||
          ((shell || !player) && flower->status.burrow_until > elapsed_)) continue;
      const double score = shell ? flower->status.shield : healing_capacity(other, *flower);
      if (shell ? score >= best : score <= best) continue;
      if (player_shell ? owner.interactions.pvp_target(player->account, *flower)
                       : owner.interactions.corrupted(other.life)) continue;
      best = score;
      recipient = other.body;
    }
  }
  const auto* target = store_.find(recipient);
  auto* flower = profile(recipient);
  if (!target || !flower) {
    action.advance_orbit();
    return {};
  }
  if (!action.approach_recipient(target->position, flower->radius + action.value.radius + 2)) {
    return {};
  }
  const auto entity = action.slot.entity;
  const auto life = owner.body.life;
  if (shell) {
    const double shield = rarity_attribute(action.rules, "shield", 0);
    flower->status.shield += shield;
    flower->status.shield_max = std::max(flower->status.shield_max, flower->status.shield);
    record(event::PetalShield{shield, recipient}, entity, life, action.body.position);
    return PetalBreakCause::shell_shield;
  }
  // Basil only boosts its own flower's healing received. Medic still
  // applies when an equipped Rose/Dahlia heals another flower.
  const double heal = (action.rules ? action.rules->heal.value_or(0) : 0) *
                      (recipient == owner.body.id ? owner.self_healing : owner.ally_healing);
  if (heal <= 0) return {};
  pending_health_.push_back({recipient, entity, player ? player->account : core::AccountId{}, life,
                             heal, DamageKind::true_damage, DamageCause::petal_heal});
  record(event::PetalHeal{heal}, entity, life, action.body.position);
  return PetalBreakCause::petal_heal;
}

void WorldInstance::update_contact_petal(PetalAction& action) {
  auto& slot = action.slot;
  const auto& behavior_value = action.behavior;
  auto* body = action.body;
  auto* value = action.value;
  const auto* player = action.player;
  auto* owner = action.owner;
  if (slot.kind == Petal::laser) {
    // The native angle uses the preceding petal and orbit anchor endpoints,
    // rather than the phase or the newly integrated orbit position.
    body->facing = core::normalized_or(body->position - action.anchor_profile->previous_position,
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
