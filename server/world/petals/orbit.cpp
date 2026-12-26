#include "world/world_instance.hpp"

#include "world/petals/action.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::world {

core::Vec2 advance_orbit_spring(core::Vec2 position, core::Vec2 target, core::Vec2& velocity,
                                double dt) {
  constexpr double distance_scale = 0.0011111111111111111;
  constexpr double min_factor = 0.009999999776482582;
  // Petal-Attraction's free flight and return-to-orbit samples both saturate
  // near .035 units/ms^2 (.007 * 5). Petal-Attraction-2 independently confirms
  // the shared spring; see docs/recording/petal-attraction2.md for fit limits.
  constexpr double max_factor = 5.0;
  constexpr double acceleration = limits::orbit_acceleration;
  constexpr double damping_base = limits::spring_damping_per_ms;
  constexpr double drag_scale = limits::spring_drag_scale;
  // One native simulation interval is one nonlinear spring update. Desert and
  // Petal-Attraction-2 include >45 ms intervals; subdividing or snapping changes
  // their acceleration and the sustained circulation around training targets.
  const double milliseconds = dt * 1000;
  {
    const auto delta = target - position;
    const double distance_squared = delta.squared_length();
    const double distance = std::sqrt(distance_squared);
    const auto direction = distance >= velocity_epsilon ? delta * (1 / distance) : core::Vec2{1, 0};
    const double factor = std::clamp(distance_squared * distance_scale, min_factor, max_factor);
    velocity += direction * (milliseconds * acceleration * factor);
    const double damping = std::pow(damping_base, milliseconds);
    const double drag = drag_scale - damping * drag_scale;
    position += velocity * drag;
    velocity = velocity * damping;
  }
  if (std::abs(velocity.x) < velocity_epsilon) {
    velocity.x = 0;
  }
  if (std::abs(velocity.y) < velocity_epsilon) {
    velocity.y = 0;
  }
  return position;
}

namespace {

bool activation_satisfied(PetalActivation activation, const sim::PlayerRecord& player) {
  switch (activation) {
    case PetalActivation::attack:
      return player.attack;
    case PetalActivation::defend:
      return player.defend;
    case PetalActivation::attack_or_defend:
      return player.attack || player.defend;
    case PetalActivation::always:
      return true;
    case PetalActivation::passive:
    case PetalActivation::on_hit:
    case PetalActivation::on_break:
    case PetalActivation::on_death:
      return false;
  }
  return false;
}

}  // namespace

void WorldInstance::update_petals(double dt, const TickTasks& tasks) {
  sync_champion_petals();
  PetalPass pass(*this);
  prepare_petals(pass, dt, tasks);
  for (const auto& slot : petal_slots_) {
    if (slot.kind != Petal::coral || slot.summons.empty() || slot.disabled) continue;
    for (const auto entity : slot.summons) {
      const auto* piece = profile(entity);
      if (!piece) continue;
      PetalSlot view;
      view.owner_life = slot.owner_life;
      view.entity = entity;
      view.loadout_slot = slot.loadout_slot;
      view.kind = slot.kind;
      view.rarity = slot.rarity;
      view.behavior = slot.behavior;
      view.radius = slot.radius;
      view.health = piece->max_health;
      view.damage = piece->damage;
      view.copies = 1u << piece->coral_depth;
      view.copy_index = piece->coral_branch;
      view.phase = slot.phase;
      view.active_seconds = slot.active_seconds;
      pass.coral_pieces.push_back(std::move(view));
    }
  }
  // Split Coral pieces share their equipped slot's phase and the ordinary
  // spring/attraction path, without becoming extra equipped slots.
  for (auto& piece : pass.coral_pieces) {
    pass.active_petals.emplace_back(&piece, piece.behavior);
  }
  // Reloads can create or retire an anchor in this pass. Resolve it only after
  // preparation, and retain its identity so Bubble uses the same live body.
  for (const auto& [slot, behavior] : pass.active_petals) {
    (void)behavior;
    const auto* value = profile(slot->entity);
    if (slot->kind == Petal::moon && value && value->health > 0) {
      pass.orbit_anchors.emplace(slot->owner_life, slot->entity);
    }
  }
  std::vector<std::size_t> nearby_mobs;
  for (const auto& [active, behavior] : pass.active_petals) {
    auto& slot = *active;
    const auto* player = players_.find_life(slot.owner_life);
    auto* owner = player ? store_.find(player->body) : nullptr;
    const auto* owner_profile = player ? profile(player->body) : nullptr;
    auto* body = store_.find(slot.entity);
    auto* value = profile(slot.entity);
    if (!player || !owner || !owner_profile || !body || !value) {
      continue;
    }
    EntityQuery::Track track{pass.targets, slot.entity};
    if (value->health <= 0) {
      break_petal(slot.entity, PetalBreakCause::health_depleted);
      continue;
    }
    const auto& behavior_value = *behavior;
    const auto& life_stats = stats(player->life);
    const auto talents = talent_stats(player->account);
    if (slot.kind == Petal::clay) {
      // Factory radius changes use the flower's preceding movement interval,
      // including Bubble recoil, rather than the orbiting petal's distance.
      if (slot.travel_origin_known) {
        slot.travel_distance += (owner_profile->previous_position - slot.travel_origin).length();
      }
      slot.travel_origin = owner_profile->previous_position;
      slot.travel_origin_known = true;
      const double maximum_radius = behavior_value.param("maximumRadius", 30);
      value->radius = std::min(maximum_radius, slot.radius + slot.travel_distance *
                                                         behavior_value.param("radiusPerTravelUnit", .025));
      value->display_radius = value->radius;
      if (const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
          rules && rules->damage_range) {
        const double radius_span = maximum_radius - slot.radius;
        const double progress = radius_span > 0
                                    ? std::clamp((value->radius - slot.radius) / radius_span,
                                                 0.0, 1.0)
                                    : 1.0;
        slot.damage = rules->damage_range->front() +
                      (rules->damage_range->back() - rules->damage_range->front()) * progress;
        value->damage = slot.damage;
      }
    }
    if (slot.kind == Petal::tomato) {
      if (const auto* tomato_rules = definition_for_rarity(slot.kind, slot.rarity);
          tomato_rules && tomato_rules->damage_range) {
        // Activation is the catalog's one-second delay. Growth then takes one
        // second; the local radius choice is a modest 1.5x visual/collision scale.
        constexpr double growth_seconds = 1.0;
        constexpr double maximum_radius_scale = 1.5;
        const double progress = std::clamp(
            (slot.active_seconds - slot.activation_seconds) / growth_seconds, 0.0, 1.0);
        const auto& damage_range = *tomato_rules->damage_range;
        slot.damage = damage_range.front() + (damage_range.back() - damage_range.front()) * progress;
        value->damage = slot.damage;
        value->radius = slot.radius * (1.0 + (maximum_radius_scale - 1.0) * progress);
        value->display_radius = value->radius;
      }
    }
    const bool wearable = petal_definition(slot.kind).passive;
    const auto& rules = petal_definition(slot.kind).rarities[slot.rarity];
    if (slot.kind != Petal::moon) value->previous_position = body->position;
    const bool defending_stance = player->defend && !player->attack;
    value->orbit_radius =
        player->attack ? combat_rules_.attack_radius + talents.reach + life_stats.attack_range_bonus
        : defending_stance ? combat_rules_.defend_radius
                           : combat_rules_.neutral_radius;
    if (player->attack) {
      value->orbit_radius += behavior_value.param("attackRangeBonus", 0.0);
    }
    // Defensive, healing, utility, summon, and throwable/projectile petals keep
    // their neutral target when attacking; they still retract normally when defending.
    const bool non_extending =
        slot.kind == Petal::magnet || slot.kind == Petal::rose || slot.kind == Petal::dahlia ||
        slot.kind == Petal::poo || slot.kind == Petal::plank || slot.kind == Petal::root ||
        slot.kind == Petal::bubble || slot.kind == Petal::magic_bubble ||
        slot.kind == Petal::orb || slot.kind == Petal::shell ||
        slot.kind == Petal::cotton || slot.kind == Petal::magic_cotton ||
        slot.kind == Petal::sponge || slot.kind == Petal::powder || slot.kind == Petal::totem ||
        slot.kind == Petal::battery || slot.kind == Petal::nazar || slot.kind == Petal::bulb ||
        slot.kind == Petal::yucca || slot.kind == Petal::starfish ||
        slot.kind == Petal::yggdrasil || slot.kind == Petal::mark || slot.kind == Petal::ankh ||
        slot.kind == Petal::web || slot.kind == Petal::electric_web ||
        slot.kind == Petal::honey || slot.kind == Petal::monstera ||
        slot.kind == Petal::uranium || slot.kind == Petal::wax ||
        slot.kind == Petal::amulet || slot.kind == Petal::basil || slot.kind == Petal::lotus ||
        slot.kind == Petal::shovel || slot.kind == Petal::rubber || slot.kind == Petal::compass ||
        slot.kind == Petal::beetle_egg || slot.kind == Petal::ant_egg ||
        slot.kind == Petal::stick || slot.kind == Petal::magic_stick ||
        slot.kind == Petal::square || slot.kind == Petal::mimic ||
        behavior_value.ability == PetalAbility::projectile ||
        behavior_value.ability == PetalAbility::multi_projectile ||
        behavior_value.ability == PetalAbility::bouncing_projectile;
    if (non_extending && !defending_stance) {
      value->orbit_radius = combat_rules_.neutral_radius;
    }
    if (slot.kind == Petal::orb) {
      value->orbit_radius = combat_rules_.defend_radius;
    }
    if (slot.kind == Petal::sawblade && player->attack) {
      value->orbit_radius = combat_rules_.attack_radius;
    }
    if (slot.kind == Petal::pollen && player->attack) {
      value->orbit_radius = combat_rules_.attack_radius;
    }
    if (slot.kind == Petal::rock && player->attack) {
      // LOCAL-CHOICE: the wiki establishes a shorter attack extension, but
      // neither the export nor these recordings identifies its exact ratio.
      const double scale = std::clamp(behavior_value.param("attackExtensionScale", 0.75), 0.0, 1.0);
      value->orbit_radius = combat_rules_.neutral_radius +
                            (value->orbit_radius - combat_rules_.neutral_radius) * scale;
    }
    if (slot.kind == Petal::wing && player->attack) {
      // LOCAL-FIT: Garden shows repeated Wing excursions reaching roughly
      // 560 units while ordinary petals remain near 130. The exact cadence
      // and simulation time step were not recovered from these samples.
      // The native sprite supplies its own spin; only its orbit target moves.
      const double wave =
          0.5 - 0.5 * std::cos(slot.active_seconds * behavior_value.param("oscillationSpeed", 5.0));
      value->orbit_radius += behavior_value.param("oscillationRange", 400.0) * wave;
    }
    const auto anchor = pass.orbit_anchors.find(slot.owner_life);
    const auto* moon = anchor != pass.orbit_anchors.end() ? store_.find(anchor->second) : nullptr;
    const auto* moon_profile = moon ? profile(moon->id) : nullptr;
    // The orbit clears its centre's body, including a rarity-sized Moon.
    value->orbit_radius += (moon_profile ? moon_profile->radius : owner_profile->radius) - player_radius;
    value->orbit_phase = slot.phase;
    // Sewers free-flight inversion matches the preceding flower endpoint
    // (median radius residual .00265), while the new endpoint misses by 6.65.
    // Control and knockback already advanced the flower earlier in this tick.
    const auto center = moon ? moon->position : owner_profile->previous_position;
    auto orbit_target = center + core::Vec2{std::cos(slot.phase), std::sin(slot.phase)} *
                                     value->orbit_radius * behavior_value.param("orbitScale", 1.0);
    if (slot.kind == Petal::faster) {
      // LOCAL-CHOICE: Faster makes small irregular movements within its orbit.
      // Randomize only a bounded target offset; the orbit spring keeps motion
      // smooth and the offset can never accumulate into a drifting orbit.
      if (elapsed_ >= slot.attack_timer) {
        slot.attack_timer = elapsed_ + behavior_value.param("jitterInterval", 0.25);
        slot.ability_timer = rng_.unit(core::RngStream::effects) * tau;
      }
      orbit_target += core::Vec2{std::cos(slot.ability_timer), std::sin(slot.ability_timer)} *
                      behavior_value.param("jitterRadius", 4.0);
    }
    if (wearable) {
      orbit_target = owner->position;
      value->orbit_radius = 0;
      value->orbit = false;
    } else {
      const bool has_body = rules && (rules->health.has_value() || rules->damage.has_value() ||
                                      slot.kind == Petal::privet);
      value->orbit = has_body && owner_profile->status.burrow_until <= elapsed_;
    }
    if (!wearable && slot.copies > 1 && slot.kind != Petal::orange &&
        (slot.kind == Petal::coral ||
         !separate_orbit_copies(slot.kind, slot.rarity, rules ? &*rules : nullptr,
                                player->attack))) {
      const double base_angle =
          behavior_value.ability == PetalAbility::multi_projectile ? slot.phase : 0.0;
      const double angle = base_angle + tau * static_cast<double>(slot.copy_index) / slot.copies;
      const double radius = slot.copies == 2 ? slot.radius : slot.radius * 1.35;
      orbit_target += core::Vec2{std::cos(angle), std::sin(angle)} * radius;
    }
    if (slot.kind == Petal::orange) {
      // LOCAL-FIT: the three recorded parts are about 50 units from their
      // centre, whose orbit is another 50 units beyond an ordinary petal.
      // Their triangle rotates slowly relative to the flower's shared orbit.
      const double cluster_radius = behavior_value.param("clusterRadius", 50.0);
      const double angle = slot.phase + elapsed_ * behavior_value.param("clusterSpin", 0.25) +
                           tau * static_cast<double>(slot.copy_index) / slot.copies;
      orbit_target += core::Vec2{std::cos(slot.phase), std::sin(slot.phase)} * cluster_radius;
      orbit_target += core::Vec2{std::cos(angle), std::sin(angle)} * cluster_radius;
    }
    if (owner_profile->status.burrow_until > elapsed_ && !wearable) {
      body->position =
          advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
      continue;
    }
    if (slot.kind == Petal::root) {
      const double interval = std::max(0.001, rarity_attribute(rules, "interval", 2.0));
      const int limit = static_cast<int>(rarity_attribute(rules, "limit", 10.0));
      if (slot.attack_timer <= 0) {
        slot.attack_timer = elapsed_ - dt + interval;
      }
      const int before = slot.charges;
      while (elapsed_ + 1e-9 >= slot.attack_timer) {
        slot.charges = std::min(limit, slot.charges + 1);
        slot.attack_timer += interval;
      }
      if (slot.charges != before) {
        recompute_player_stats(slot.owner_life);
      }
    }
    if (slot.kind == Petal::powder) {
      const int cap = static_cast<int>(
          rarity_attribute(rules, "max_mob_rarity_index",
                           std::max(0, static_cast<int>(client_rarity(slot.rarity)) - 2)));
      // LOCAL-CHOICE: the wiki specifies proximity, but gives no numeric range.
      const double range = behavior_value.param("mobDetectionRadius", 600.0);
      bool disabled = false;
      pass.targets.query(core::aabb_around(owner->position, range), pass.nearby_targets);
      for (const auto other_slot : pass.nearby_targets) {
        const auto* other = store_.find_slot(other_slot);
        if (!other) {
          continue;
        }
        const auto* candidate = profile(other->id);
        if (candidate && other->alive && is_hostile_mob_body(*candidate) &&
            static_cast<int>(client_rarity(candidate->rarity)) > cap &&
            (other->position - owner->position).length() < range + candidate->radius) {
          disabled = true;
          break;
        }
      }
      if (disabled) {
        break_petal(slot.entity, PetalBreakCause::powder_mob_rarity);
        recompute_player_stats(slot.owner_life);
        continue;
      }
    }
    // Lentil affects ordinary damaging petals (including itself), never fired
    // projectiles. Its exported bonus is already a
    // distance; multiplying it by eight inflated Ultra Lentils' reach.
    const bool attracted =
        (slot.damage > 0 || slot.kind == Petal::lightning || slot.kind == Petal::triangle ||
         slot.kind == Petal::domino || slot.kind == Petal::privet) &&
        !wearable && !non_extending &&
        slot.kind != Petal::moon && slot.kind != Petal::pollen && slot.kind != Petal::laser &&
        behavior_value.ability != PetalAbility::web &&
        behavior_value.ability != PetalAbility::radiation &&
        (behavior_value.ability != PetalAbility::heal_burst || slot.kind == Petal::fang) &&
        (behavior_value.ability != PetalAbility::knockback || slot.kind == Petal::heavy) &&
        (behavior_value.ability != PetalAbility::debuff_aura || slot.kind == Petal::bur);
    if (attracted) {
      // LOCAL-FIT: 27*sqrt(radius/40) approximates Desert's acquisition
      // cutoffs at radii40/65/280/295/370/385 and the no-Lentil Sewers
      // controls. Marginal counterexamples and force ambiguity are retained
      // in docs/recording/desert-physics.md; this is not recovered server code.
      const double base_range = 27.0 * std::sqrt(std::max(0.0, value->orbit_radius) / 40.0);
      const double range =
          behavior_value.param("baseAttractionRange", base_range) + life_stats.petal_attraction;
      double best = std::numeric_limits<double>::max();
      core::Vec2 best_point{};
      core::EntityId best_target;
      bool found = false;
      const auto attraction_ready = [&](core::EntityId target) {
        if (slot.kind != Petal::glass) {
          return true;
        }
        const auto cooldown = value->contact_cooldowns.find(target);
        // Glass returns to orbit after hitting this mob, even with Lentil.
        // Check the deadline here: contacts prune expired entries later in
        // the tick, and an expired entry must not postpone reacquisition.
        return cooldown == value->contact_cooldowns.end() || cooldown->second <= elapsed_;
      };
      snapshot_grid_.query(core::aabb_around(orbit_target, range), nearby_mobs);
      for (const auto entity_slot : nearby_mobs) {
        const auto* other = store_.find_slot(entity_slot);
        if (!other || !other->alive) {
          continue;
        }
        const auto* other_profile = profile(other->id);
        if (!other_profile ||
            !pass.interactions.can_target(AttackSource::player(player->account), *other_profile,
                                          InteractionRules::Attack::attraction) ||
            mob_underground(other->id) ||
            !attraction_ready(other->id)) {
          continue;
        }
        const auto orbit_offset = orbit_target - other->position;
        const double distance =
            std::max(0.0, (body->position - other->position).length() - other_profile->radius);
        // Retain the local nearest-body-edge tie/ranking policy; this capture
        // does not isolate official multi-target priorities.
        if (distance >= best || orbit_offset.length() - other_profile->radius >= range) {
          continue;
        }
        best = distance;
        // The measured acceleration points from the current petal to the mob
        // centre, not toward a projected contact point. Preserve its inertia.
        best_point = other->position;
        best_target = other->id;
        found = true;
      }
      if (found) {
        // Merely staying eligible does not renew the same hold every tick.
        // A new target, or a new acquisition after expiry, starts another hold.
        if (value->attraction_target != best_target || value->attraction_until <= elapsed_) {
          value->attraction_until = elapsed_ + 0.2;
        }
        value->attraction_target = best_target;
      }
      // Desert's live Scorpions are released about 200 ms after acquisition,
      // including after retracting at owner-edge >550. Sewers independently
      // shows the same timed release at both owner-edge79 and204. A fixed
      // owner-distance limit cannot explain those trajectories.
      const auto* tracked = store_.find(value->attraction_target);
      const auto* tracked_profile = profile(value->attraction_target);
      if (!found && tracked && tracked->alive && tracked_profile &&
          pass.interactions.can_target(AttackSource::player(player->account), *tracked_profile,
                                       InteractionRules::Attack::attraction) &&
          !mob_underground(tracked->id) &&
          attraction_ready(tracked->id) && value->attraction_until > elapsed_) {
        best_point = tracked->position;
        found = true;
      } else if (!found) {
        value->attraction_target = {};
        value->attraction_until = 0;
      }
      if (found) {
        orbit_target = best_point;
      }
    } else {
      value->attraction_target = {};
      value->attraction_until = 0;
    }
    PetalAction action{slot,
                       behavior_value,
                       rules ? &*rules : nullptr,
                       player,
                       owner,
                       owner_profile,
                       moon ? moon : owner,
                       moon_profile ? moon_profile : owner_profile,
                       body,
                       value,
                       life_stats,
                       talents,
                       orbit_target,
                       dt,
                       activation_satisfied(behavior_value.activation, *player),
                       pass};
    apply_ability(action);
    // Only wearables attach to the flower. Other petals can cross map geometry.
    if (wearable) {
      if (auto* current = store_.find(slot.entity)) {
        current->position = owner->position;
        value->orbit_velocity = {};
      }
    }
  }

  apply_monstera_healing(pass.monstera_sources, dt);
  apply_lasers(pass.laser_sources, dt);
  const double bubble_retention = std::pow(.992, dt * 1000);
  for (const auto& [life, impulse] : pass.bubble_impulses) {
    const auto* player = players_.find_life(life);
    const auto anchor = pass.orbit_anchors.find(life);
    const auto target = anchor != pass.orbit_anchors.end() ? anchor->second
                                                         : player ? player->body : core::EntityId{};
    auto* body = store_.find(target);
    auto* value = profile(target);
    if (!body || !value) {
      continue;
    }
    // Existing recoil was integrated before the ability pass. Integrate only
    // the new impulse here, in the pop tick, then retain its damped velocity.
    const auto travel = impulse * (.125 * (1 - bubble_retention));
    const auto before = body->position;
    body->position = value->petal == Petal::moon
                         ? map_->resolve_mob_move(before, travel, value->radius)
                         : map_->resolve_move(before, travel, value->radius);
    refresh_entity_query(target);
    value->knockback_displacement += body->position - before;
    value->knockback += impulse * bubble_retention;
  }

  for (const auto& [life, until] : pass.pending_burrows) {
    const auto* owner = players_.find_life(life);
    auto* value = owner ? profile(owner->body) : nullptr;
    if (!value) {
      continue;
    }
    value->status.burrow_until = std::max(value->status.burrow_until, until);
    value->status.burrow_duration =
        std::max(value->status.burrow_duration, std::max(0.0, until - elapsed_));
    const auto* body = store_.find(owner->body);
    const bool retain_healing = body && !map_->petals_disabled(body->position);
    for (auto& slot : petal_slots_) {
      if (slot.owner_life == life && petals_disabled(life, slot.kind)) {
        disable_slot(slot, retain_healing && petal_enabled(slot));
      }
    }
    recompute_player_stats(life);
  }

  apply_radiation(pass.radiation_sources, dt);
}

}  // namespace florr::world
