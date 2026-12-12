#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>

namespace florr::world {

core::Vec2 advance_orbit_spring(core::Vec2 position, core::Vec2 target, core::Vec2& velocity,
                                double dt) {
  constexpr double distance_scale = 0.0011111111111111111;
  constexpr double min_factor = 0.009999999776482582;
  // Petal-Attraction's free flight and return-to-orbit samples both saturate
  // near .035 units/ms^2 (.007 * 5). Petal-Attraction-2 independently confirms
  // the shared spring; see docs/recording/petal-attraction2.md for fit limits.
  constexpr double max_factor = 5.0;
  constexpr double acceleration = 0.007;
  constexpr double damping_base = 0.992;
  constexpr double drag_scale = 124.99999999999989;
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

// LOCAL-CHOICE: both wikis establish eventual despawn, but neither the export
// nor these recordings identifies how long a dropped Uranium remains alive.
constexpr double local_uranium_ground_seconds = 30.0;

bool can_attract_petals(const EntityProfile& profile) {
  return is_hostile_mob_body(profile) && profile.health > 0 &&
         profile.mob != Mob::assembler && profile.mob != Mob::termite_mound;
}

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

bool WorldInstance::petal_enabled(const PetalSlot& slot) const {
  if (slot.kind == Petal::none || slot.kind == Petal::mimic) return false;
  if (petal_definition(slot.kind).stackable) return true;
  for (const auto& other : petal_slots_) {
    if (other.owner_life != slot.owner_life || other.kind != slot.kind || &other == &slot) {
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

bool WorldInstance::petals_disabled(core::LifeId life) const {
  const auto* owner = players_.find_life(life);
  const auto* body = owner ? store_.find(owner->body) : nullptr;
  const auto* value = owner ? profile(owner->body) : nullptr;
  return !owner || owner->phase != sim::PlayerPhase::alive || !body || !value ||
         value->status.burrow_until > elapsed_ || map_->petals_disabled(body->position);
}

double WorldInstance::petal_rotation_speed(core::LifeId life) const {
  const auto* player = players_.find_life(life);
  if (!player || petals_disabled(life)) return 0;
  const auto yin_yangs = std::count_if(petal_slots_.begin(), petal_slots_.end(),
      [&](const auto& slot) {
        return slot.owner_life == life && slot.kind == Petal::yin_yang &&
               slot.copy_index == 0 && petal_enabled(slot);
      });
  const double direction = yin_yangs % 2 == 0 ? 1.0 : -1.0;
  return (combat_rules_.orbit_speed + talent_stats(player->account).rotation - 2.5 +
          player_stats(life).orbit_speed_multiplier - 1) * player->orbit_speed_control * direction;
}

void WorldInstance::update_petals(double dt) {
  EntityQuery targets(*this);
  std::vector<std::size_t> nearby_targets;
  std::optional<std::map<core::LifeId, std::size_t>> magic_summons;
  std::map<core::LifeId, core::Vec2> orbit_centers;
  std::map<core::LifeId, double> orbit_speeds;
  std::map<core::LifeId, double> cog_advances;
  std::map<core::LifeId, double> pending_burrows;
  std::map<core::LifeId, core::Vec2> bubble_impulses;
  std::vector<core::EntityId> radiation_sources;
  std::vector<core::EntityId> laser_sources;
  for (const auto& [account, player] : players_.records()) {
    (void)account;
    orbit_speeds[player.life] = petal_rotation_speed(player.life);
  }
  // Mob positions do not advance until after this ability pass. Index them
  // once so ordinary petal attraction never scans all world entities per petal.
  core::QuadTree attraction_index(map_->bounds(), 16, 8);
  if (!petal_slots_.empty()) {
    for (const auto& [id, candidate] : profiles_) {
      if (!can_attract_petals(candidate) || mob_underground(id)) {
        continue;
      }
      if (const auto* body = store_.find(id); body && body->alive) {
        attraction_index.insert(id.slot, core::aabb_around(body->position, candidate.radius));
      }
    }
  }
  std::vector<std::size_t> nearby_mobs;
  const auto disable_slot = [&](PetalSlot& slot) {
    if (slot.disabled) return;
    slot.disabled = true;
    // Disabling is not a petal death: Egg summons and break explosions must
    // not trigger when entering a shortcut or suppressing a redundant copy.
    remove_petal_summons(slot);
    erase_entity(slot.entity);
    slot.entity = {};
    slot.active_seconds = 0;
    slot.attack_timer = 0;
    slot.ability_timer = 0;
    if (slot.kind == Petal::root) slot.charges = 0;
    slot.reload_duration = slot.reload_seconds * stats(slot.owner_life).reload_multiplier;
    slot.reload_remaining = slot.reload_duration;
    slot.swapped_reload = false;
  };
  for (auto& slot : petal_slots_) {
    if (!petal_enabled(slot) || petals_disabled(slot.owner_life)) continue;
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
    if (slot.kind != Petal::moon) {
      continue;
    }
    const auto* moon = store_.find(slot.entity);
    if (moon != nullptr) {
      orbit_centers[slot.owner_life] = moon->position;
    }
  }

  std::vector<std::pair<PetalSlot*, const PetalBehavior*>> active_petals;
  active_petals.reserve(petal_slots_.size());
  // Finish shell breaks and reloads before deriving the shared orbit layout.
  for (auto& slot : petal_slots_) {
    if (slot.kind == Petal::none) {
      continue;
    }
    const auto* player = players_.find_life(slot.owner_life);
    auto* owner = player ? store_.find(player->body) : nullptr;
    if (!player || !owner || player->phase != sim::PlayerPhase::alive) {
      continue;
    }
    if (!petal_enabled(slot) || petals_disabled(slot.owner_life)) {
      disable_slot(slot);
      continue;
    }
    if (slot.disabled) {
      // A re-enabled petal starts its complete recharge now. Time spent
      // disabled cannot finish either an existing reload or an ability delay.
      slot.disabled = false;
      slot.reload_duration = slot.reload_seconds * stats(slot.owner_life).reload_multiplier;
      slot.reload_remaining = slot.reload_duration;
      continue;
    }
    const auto& behavior_value = petal_behavior(slot.kind);
    if (slot.behavior == nullptr && behavior_value.defined) {
      slot.behavior = &behavior_value;
    }
    const auto* owner_profile = profile(player->body);
    if (!owner_profile) {
      continue;
    }
    const auto& life_stats = stats(player->life);
    // Yucca and Starfish keep healing during destruction/recharge of their sprite.
    // Apply it before the missing-body path, once per equipped slot.
    const bool equipped_healing = (slot.kind == Petal::yucca && player->defend) ||
        (slot.kind == Petal::starfish &&
         owner_profile->health < owner_profile->max_health * 0.75);
    if (equipped_healing && slot.copy_index == 0 &&
        owner_profile->status.burrow_until <= elapsed_ &&
        owner_profile->health < owner_profile->max_health) {
      const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
      if (rules) {
        const auto healing = rules->attributes.find("heal_per_second");
        if (healing != rules->attributes.end()) {
          pending_health_.push_back({player->body, slot.entity, player->account, slot.owner_life,
                                     healing->second * dt * life_stats.heal_multiplier,
                                     DamageKind::true_damage, "petal-heal-aura"});
        }
      }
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
      break_petal(slot.entity, "health-depleted");
      continue;
    }
    if (!body) {
      if (behavior_value.ability == PetalAbility::summon &&
          behavior_value.activation == PetalActivation::on_break && !slot.summons.empty()) {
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
      if (slot.kind == Petal::card) {
        // Card becomes a random petal of its own rarity each cycle.
        std::vector<const PetalDefinition*> pool;
        for (const auto& candidate : catalog_->petals()) {
          if (candidate.kind == Petal::card || candidate.kind == Petal::mimic ||
              candidate.kind == Petal::corruption || candidate.kind == Petal::none) {
            continue;
          }
          if (!candidate.rarities[slot.rarity]) {
            continue;
          }
          pool.push_back(&candidate);
        }
        if (!pool.empty()) {
          const auto index = static_cast<std::size_t>(rng_.unit(core::RngStream::effects) *
                                                      static_cast<double>(pool.size()));
          const auto& chosen = *pool[std::min(index, pool.size() - 1)];
          const auto& rules = *chosen.rarities[slot.rarity];
          slot.kind = chosen.kind;
          slot.name = chosen.name;
          slot.effect = chosen.effect;
          slot.behavior = &petal_behavior(chosen.kind);
          slot.radius = chosen.simulation_radius;
          slot.health = rules.health.value_or(1.0);
          slot.damage = rules.damage.value_or(0.0);
          slot.heal = rules.heal.value_or(0.0);
          slot.activation_seconds = rules.activation_seconds.value_or(0.0);
          slot.reload_seconds = rules.reload_seconds.value_or(0.0);
          record("card-transform", slot.entity, slot.owner_life, owner->position, 0,
                 std::string(petal_sid(chosen.kind)));
        }
      }
      const auto entity = materialize_petal(slot);
      if (entity.valid())
        record("petal-recharged", entity, slot.owner_life, owner->position, 0, "reload");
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
    active_petals.emplace_back(&slot, &behavior_value);
  }

  for (const auto& [account, player] : players_.records()) {
    (void)account;
    if (player.phase == sim::PlayerPhase::alive) {
      space_equipped_petals(player.life, 0, true);
    }
  }

  for (const auto& [active, behavior] : active_petals) {
    auto& slot = *active;
    const auto* player = players_.find_life(slot.owner_life);
    auto* owner = player ? store_.find(player->body) : nullptr;
    const auto* owner_profile = player ? profile(player->body) : nullptr;
    auto* body = store_.find(slot.entity);
    auto* value = profile(slot.entity);
    if (!player || !owner || !owner_profile || !body || !value) continue;
    EntityQuery::Track track{targets, slot.entity};
    if (value->health <= 0) {
      break_petal(slot.entity, "health-depleted");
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
      value->radius = std::min(behavior_value.param("maximumRadius", 30),
          slot.radius + slot.travel_distance * behavior_value.param("radiusPerTravelUnit", .025));
      value->display_radius = value->radius;
    }
    const bool wearable = petal_definition(slot.kind).passive;
    const auto& rules = petal_definition(slot.kind).rarities[slot.rarity];
    const auto attribute = [&](std::string_view key, double fallback) {
      if (!rules) {
        return fallback;
      }
      const auto found = rules->attributes.find(std::string(key));
      return found == rules->attributes.end() ? fallback : found->second;
    };
    value->previous_position = body->position;
    const bool defending_stance = player->defend && !player->attack;
    value->orbit_radius = player->attack ? combat_rules_.attack_radius + talents.reach +
                                              life_stats.attack_range_bonus
                          : defending_stance ? combat_rules_.defend_radius
                                             : combat_rules_.neutral_radius;
    if (player->attack) {
      value->orbit_radius += behavior_value.param("attackRangeBonus", 0.0);
    }
    // Defensive petals and unlaunched projectiles keep their neutral target
    // when attacking; they still retract normally in the defensive stance.
    if ((slot.kind == Petal::magnet || slot.kind == Petal::rose ||
         slot.kind == Petal::dahlia || slot.kind == Petal::poo ||
         slot.kind == Petal::plank || slot.kind == Petal::root ||
         slot.kind == Petal::bubble || slot.kind == Petal::orb ||
         behavior_value.ability == PetalAbility::projectile ||
         behavior_value.ability == PetalAbility::multi_projectile ||
         behavior_value.ability == PetalAbility::bouncing_projectile) && !defending_stance) {
      value->orbit_radius = combat_rules_.neutral_radius;
    }
    if (slot.kind == Petal::orb) value->orbit_radius = combat_rules_.defend_radius;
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
      const double wave = 0.5 - 0.5 * std::cos(
          slot.active_seconds * behavior_value.param("oscillationSpeed", 5.0));
      value->orbit_radius += behavior_value.param("oscillationRange", 400.0) * wave;
    }
    // Air/Soil push petals outward only after the larger flower fits.
    value->orbit_radius += owner_profile->radius - player_radius;
    value->orbit_phase = slot.phase;
    // Sewers free-flight inversion matches the preceding flower endpoint
    // (median radius residual .00265), while the new endpoint misses by 6.65.
    // Control and knockback already advanced the flower earlier in this tick.
    const auto center = orbit_centers.count(slot.owner_life) > 0
        ? orbit_centers[slot.owner_life] : owner_profile->previous_position;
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
      const bool has_body = rules && (rules->health.has_value() || rules->damage.has_value());
      value->orbit = has_body && owner_profile->status.burrow_until <= elapsed_;
    }
    if (!wearable && slot.copies > 1 && slot.kind != Petal::light &&
        slot.kind != Petal::ant_egg && slot.kind != Petal::pollen &&
        slot.kind != Petal::orange) {
      const double angle = tau * static_cast<double>(slot.copy_index) / slot.copies;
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
      // Defensive Oranges still draw, but have no body interactions.
      value->orbit = value->orbit && !defending_stance;
    }
    if (owner_profile->status.burrow_until > elapsed_ && !wearable) {
      body->position =
          advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
      continue;
    }
    if (slot.kind == Petal::root) {
      const double interval = std::max(0.001, attribute("interval", 2.0));
      const int limit = static_cast<int>(attribute("limit", 10.0));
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
      const int cap = static_cast<int>(attribute(
          "max_mob_rarity_index", std::max(0, static_cast<int>(client_rarity(slot.rarity)) - 2)));
      // LOCAL-CHOICE: the wiki specifies proximity, but gives no numeric range.
      const double range = behavior_value.param("mobDetectionRadius", 600.0);
      bool disabled = false;
      targets.query(core::aabb_around(owner->position, range), nearby_targets);
      for (const auto other_slot : nearby_targets) {
        const auto* other = store_.find_slot(other_slot);
        if (!other) continue;
        const auto* candidate = profile(other->id);
        if (candidate && other->alive && is_hostile_mob_body(*candidate) &&
            static_cast<int>(client_rarity(candidate->rarity)) > cap &&
            (other->position - owner->position).length() < range + candidate->radius) {
          disabled = true;
          break;
        }
      }
      if (disabled) {
        break_petal(slot.entity, "powder-mob-rarity");
        recompute_player_stats(slot.owner_life);
        continue;
      }
    }
    // Lentil affects ordinary damaging petals (including itself), never fired
    // projectiles or fixed orbit layouts. Its exported bonus is already a
    // distance; multiplying it by eight inflated Ultra Lentils' reach.
    const bool attracted = slot.damage > 0 && !wearable &&
        slot.kind != Petal::orange && slot.kind != Petal::wing &&
        slot.kind != Petal::pollen &&
        behavior_value.ability != PetalAbility::projectile &&
        behavior_value.ability != PetalAbility::multi_projectile &&
        behavior_value.ability != PetalAbility::bouncing_projectile &&
        behavior_value.ability != PetalAbility::web &&
        behavior_value.ability != PetalAbility::radiation &&
        (behavior_value.ability != PetalAbility::heal_burst || slot.kind == Petal::fang) &&
        behavior_value.ability != PetalAbility::knockback &&
        (behavior_value.ability != PetalAbility::debuff_aura || slot.kind == Petal::bur);
    if (attracted) {
      // LOCAL-FIT: 27*sqrt(radius/40) approximates Desert's acquisition
      // cutoffs at radii40/65/280/295/370/385 and the no-Lentil Sewers
      // controls. Marginal counterexamples and force ambiguity are retained
      // in docs/recording/desert-physics.md; this is not recovered server code.
      const double base_range = 27.0 * std::sqrt(std::max(0.0, value->orbit_radius) / 40.0);
      const double range = behavior_value.param("baseAttractionRange", base_range) +
                           life_stats.petal_attraction;
      double best = std::numeric_limits<double>::max();
      core::Vec2 best_point{};
      core::EntityId best_target;
      bool found = false;
      attraction_index.query(core::aabb_around(orbit_target, range), nearby_mobs);
      for (const auto entity_slot : nearby_mobs) {
        const auto* other = store_.find_slot(entity_slot);
        if (!other || !other->alive) {
          continue;
        }
        const auto* other_profile = profile(other->id);
        if (!other_profile || !can_attract_petals(*other_profile) || mob_underground(other->id)) {
          continue;
        }
        const auto orbit_offset = orbit_target - other->position;
        const double distance = std::max(0.0,
            (body->position - other->position).length() - other_profile->radius);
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
          can_attract_petals(*tracked_profile) &&
          !mob_underground(tracked->id) && value->attraction_until > elapsed_) {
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
    const bool activate = activation_satisfied(behavior_value.activation, *player);
    auto consume = [&](const char* cause) {
      break_petal(slot.entity, cause);
      slot.attack_timer = elapsed_ + slot.reload_seconds * life_stats.reload_multiplier;
    };

    switch (behavior_value.ability) {
      case PetalAbility::heal_burst: {
        if (slot.kind == Petal::fang) {
          // Fang heals from successful enemy damage in the contact pipeline;
          // it never leaves its orbit to chase an injured flower.
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        // Account for heals already queued this tick so surplus Roses return
        // to orbit instead of all being consumed by the same small wound.
        const auto missing_health = [&](core::EntityId target, const EntityProfile& target_profile) {
          double health = target_profile.health;
          for (const auto& change : pending_health_) {
            if (change.target == target && change.amount > 0) {
              health += change.amount * std::clamp(
                  1.0 - target_profile.status.heal_reduction, 0.0, 1.0);
            }
          }
          return std::max(0.0, target_profile.max_health - health);
        };
        const double windup = slot.activation_seconds;
        if (slot.active_seconds + 1e-9 < windup) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        core::EntityId heal_target;
        double missing = missing_health(player->body, *owner_profile);
        if (missing > 0) heal_target = player->body;
        const double radius = behavior_value.param("searchRadius", 220);
        const bool share_healing = map_->map_id() != "hel" && map_->map_id() != "rift" &&
                                   !(flower_appearance(slot.owner_life) & 512u);
        for (const auto& [account, other] : players_.records()) {
          (void)account;
          if (heal_target == player->body || !share_healing ||
              other.phase != sim::PlayerPhase::alive || other.life == slot.owner_life ||
              (flower_appearance(other.life) & 512u)) {
            continue;
          }
          const auto* other_body = store_.find(other.body);
          const auto* other_profile = profile(other.body);
          if (!other_body || !other_profile) {
            continue;
          }
          if ((other_body->position - owner->position).length() > radius) {
            continue;
          }
          const double current_missing = missing_health(other.body, *other_profile);
          if (current_missing <= 0) {
            continue;
          }
          if (current_missing > missing) {
            missing = current_missing;
            heal_target = other.body;
          }
        }
        if (!heal_target.valid()) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        const auto* target_body = store_.find(heal_target);
        const auto* target_profile_value = profile(heal_target);
        if (!target_body || !target_profile_value) {
          break;
        }
        const double contact_radius = target_profile_value->radius + value->radius + 2;
        const auto before = body->position;
        body->position = advance_orbit_spring(
            body->position, target_body->position, value->orbit_velocity, dt);
        const auto travel = body->position - before;
        const double fraction = travel.squared_length() > 1e-9
            ? std::clamp((target_body->position - before).dot(travel) /
                             travel.squared_length(), 0.0, 1.0) : 0;
        if ((target_body->position - (before + travel * fraction)).length() > contact_radius) {
          body->facing = core::normalized_or(target_body->position - body->position,
                                            body->facing, 1e-9);
          break;
        }
        auto* target_profile = profile(heal_target);
        if (!target_profile || target_profile->health >= target_profile->max_health) {
          break;
        }
        // Basil only boosts its own flower's healing received. Medic still
        // applies when an equipped Rose/Dahlia heals another flower.
        const double heal = slot.heal * (heal_target == player->body
            ? life_stats.heal_multiplier : talents.medic);
        if (heal > 0) {
          pending_health_.push_back({heal_target, slot.entity, player->account, slot.owner_life,
                                     heal, DamageKind::true_damage, "petal-heal"});
          record("petal-heal", slot.entity, slot.owner_life, body->position, heal);
        }
        consume("petal-heal");
        break;
      }
      case PetalAbility::projectile:
      case PetalAbility::bouncing_projectile:
      case PetalAbility::multi_projectile: {
        const bool missile = slot.kind == Petal::missile || slot.kind == Petal::magic_missile ||
                             slot.kind == Petal::mecha_missile;
        if (missile) {
          const auto facing_center = slot.kind == Petal::magic_missile
              ? owner->position : owner_profile->previous_position;
          body->facing = core::normalized_or(body->position - facing_center,
              {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
        }
        if (!activate) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        if (slot.active_seconds + 1e-9 < slot.activation_seconds) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        auto aim = missile ? body->facing
                           : core::Vec2{std::cos(player->aimAngle), std::sin(player->aimAngle)};
        // Missile auto-aim: angle slightly toward the closest hostile mob.
        const double aim_range = behavior_value.param("aimRange", 320);
        if (slot.kind != Petal::mecha_missile) {
          double best = aim_range;
          core::Vec2 best_point{};
          bool found{};
          for (const auto& other : store_.snapshot()) {
            const auto* target_profile = profile(other.id);
            if (!target_profile || !other.alive || target_profile->health <= 0 ||
                !is_hostile_mob_body(*target_profile) || mob_underground(other.id)) {
              continue;
            }
            const auto desired = core::normalized_or(other.position - body->position, aim, 1e-9);
            if (std::acos(std::clamp(desired.dot(aim), -1.0, 1.0)) >
                behavior_value.param("aimCone", 0.9)) continue;
            const double distance = (other.position - body->position).length();
            if (distance >= best) {
              continue;
            }
            best = distance;
            best_point = other.position;
            found = true;
          }
          if (found) {
            const auto desired = core::normalized_or(best_point - body->position, aim, 1e-9);
            aim = desired;
          }
        }
        const int count = behavior_value.ability == PetalAbility::multi_projectile
            ? static_cast<int>(petal_copies(slot.owner_life, slot.kind, slot.rarity, slot.loadout_slot))
            : 1;
        const double speed = behavior_value.param("speed", combat_rules_.projectile_speed);
        if (missile) {
          const auto launched = slot.entity;
          const bool recorded_flight =
              slot.kind == Petal::missile || slot.kind == Petal::mecha_missile;
          auto launch_velocity = value->orbit_velocity;
          if (recorded_flight) {
            // The launch interval still applies the orbit spring's force,
            // then the projectile integrator advances this same body once.
            (void)advance_orbit_spring(body->position, orbit_target, launch_velocity, dt);
            launch_velocity = launch_velocity *
                (1000 / std::pow(.992, dt * 1000));
          }
          value->kind = EntityKind::projectile;
          value->orbit = false;
          value->orbit_velocity = {};
          value->velocity = aim * speed;
          value->projectile_heading = aim;
          value->projectile_age = 0;
          if (recorded_flight) {
            value->velocity = launch_velocity +
                aim * behavior_value.param("launchImpulse",
                    slot.kind == Petal::missile ? 2000 : 1000);
            if (slot.kind == Petal::missile) {
              value->projectile_cruise_speed = speed;
              value->petal_projectile_inertia = value->velocity - aim * speed;
            } else {
              value->petal_projectile_acceleration = behavior_value.param("acceleration", 4000);
            }
          }
          value->lifetime = behavior_value.param("lifetime", combat_rules_.projectile_lifetime);
          value->damage = slot.damage * life_stats.damage_multiplier;
          value->effect_radius = behavior_value.param("homingRange", 500);
          value->projectile_source = player->body;
          body->facing = aim;
          record("projectile-launched", launched, slot.owner_life, body->position,
                 value->damage, "petal-launch", launched, player->account, slot.owner_life);
          slot.entity = {};
          slot.reload_remaining = slot.reload_seconds * life_stats.reload_multiplier;
          slot.reload_duration = slot.reload_remaining;
          slot.swapped_reload = false;
          slot.active_seconds = 0;
          break;
        }
        const double spread = count > 1 ? tau / static_cast<double>(count) : 0;
        const double base_angle = std::atan2(aim.y, aim.x);
        for (int index = 0; index < count; ++index) {
          const double angle = base_angle + spread * static_cast<double>(index);
          const core::Vec2 direction{std::cos(angle), std::sin(angle)};
          const auto projectile = spawn_effect_petal(
              slot.kind, slot.rarity, slot.name, body->position, slot.radius, direction * speed,
              behavior_value.param("lifetime", combat_rules_.projectile_lifetime), slot.owner_life,
              player->account);
          auto& projectile_profile = profiles_.at(projectile);
          projectile_profile.health = value->health;
          projectile_profile.max_health = value->max_health;
          projectile_profile.damage = slot.damage * life_stats.damage_multiplier;
          projectile_profile.bounces = static_cast<int>(behavior_value.param("bounces", 0));
          projectile_profile.piercing = behavior_value.param("pierce", 0) > 0;
          projectile_profile.chain_bounces = static_cast<int>(behavior_value.param("chain", 0));
          projectile_profile.chain_damage = projectile_profile.damage;
          projectile_profile.poison_on_hit = attribute("poison", 0);
          projectile_profile.poison_seconds = projectile_profile.poison_on_hit > 0 ? 3.0 : 0;
          projectile_profile.homing = behavior_value.param("homing", 0) > 0;
          projectile_profile.effect_radius = behavior_value.param("homingRange", 500);
          if (store_.find(projectile)) {
            store_.find(projectile)->facing = direction;
          }
          record("projectile-launched", projectile, slot.owner_life, body->position,
                 projectile_profile.damage, "petal-launch", slot.entity, player->account,
                 slot.owner_life);
        }
        consume("petal-launch");
        break;
      }
      case PetalAbility::web: {
        if (!activate) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        if (slot.active_seconds + 1e-9 < slot.activation_seconds) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        // Garden-3: the existing petal flies radially away from its flower,
        // retaining its orbit velocity. Mouse aim does not steer the launch.
        // LOCAL-FIT: 2200 is the radial impulse fit, not a decoded constant.
        const auto outward = core::normalized_or(body->position - owner->position,
            {std::cos(slot.phase), std::sin(slot.phase)}, 1e-9);
        value->velocity = value->orbit_velocity * 1000 +
                          outward * behavior_value.param("launchImpulse", 2200);
        value->web_flight = true;
        value->orbit = false;
        record("web-launched", slot.entity, slot.owner_life, body->position,
               value->velocity.length(), "petal-web");
        break;
      }
      case PetalAbility::summon: {
        if (!activate) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        if (slot.active_seconds + 1e-9 < slot.activation_seconds) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        if (slot.kind == Petal::champion_crown) {
          // Champion's Crown hands out Basic petals; the world layer grants them
          // as pickups because inventory lives in the session layer.
          if (elapsed_ < slot.attack_timer) {
            break;
          }
          const double radius = behavior_value.param("radius", 320);
          const int limit = static_cast<int>(behavior_value.param("limit", 25));
          int granted = 0;
          for (const auto& [account, other] : players_.records()) {
            (void)account;
            if (other.phase != sim::PlayerPhase::alive || granted >= limit) {
              continue;
            }
            const auto* other_body = store_.find(other.body);
            if (!other_body) {
              continue;
            }
            if ((other_body->position - owner->position).length() > radius) {
              continue;
            }
            const auto quantity = base_drop_multiplier();
            spawn_drop(Petal::basic, Rarity::super, other_body->position, other.life, quantity);
            ++granted;
            record("champion-grant", slot.entity, slot.owner_life, other_body->position, quantity,
                   "champion-crown");
          }
          slot.attack_timer = elapsed_ + 60.0;
          break;
        }
        if (behavior_value.summon_kind != Mob::none) {
          const bool continuous = slot.kind == Petal::stick || slot.kind == Petal::magic_stick;
          const bool magic = slot.kind == Petal::magic_stick;
          if (magic) {
            if (!magic_summons) {
              magic_summons.emplace();
              for (const auto& [entity, mob] : profiles_) {
                (void)entity;
                if (mob.kind == EntityKind::mob && mob.petal == Petal::magic_stick &&
                    mob.health > 0) ++(*magic_summons)[mob.owner_life];
              }
            }
            if (static_cast<long>((*magic_summons)[slot.owner_life]) >=
                    static_cast<long>(behavior_value.param("maxSummons", 15)) ||
                mana_[slot.owner_life] + 1e-9 < attribute("spawn_mana_cost", 0)) break;
          }
          // Desert: one allied Sandstorm every 5 s, each alive for 20 s. The
          // exported count of four is the steady-state population of one Stick,
          // not a four-mob volley followed by a reload.
          const int count = continuous ? 1 :
              std::max(1, static_cast<int>(behavior_value.param("count", 1)));
          if (continuous) {
            body->position =
                advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          }
          for (int index = 0; index < count; ++index) {
            const double angle = tau * static_cast<double>(index) / static_cast<double>(count);
            const auto spawn_position =
                owner->position + core::Vec2{std::cos(angle), std::sin(angle)} * 60;
            const auto summoned =
                spawn_mob_near(behavior_value.summon_kind, slot.rarity, spawn_position,
                               summoned_mob_radius_scale(behavior_value.summon_kind, slot.rarity));
            if (!summoned.valid()) {
              continue;
            }
            if (magic && !spend_mana(slot, attribute("spawn_mana_cost", 0), "sandstorm-spawn")) {
              erase_entity(summoned);
              continue;
            }
            auto& summoned_profile = profiles_.at(summoned);
            summoned_profile.petal = slot.kind;
            summoned_profile.owner = player->account;
            summoned_profile.owner_life = slot.owner_life;
            summoned_profile.max_health = attribute("mob_health", summoned_profile.max_health);
            summoned_profile.damage = attribute("mob_damage", summoned_profile.damage);
            summoned_profile.max_health *= talents.summoner;
            summoned_profile.damage *= talents.summoner;
            summoned_profile.health = summoned_profile.max_health;
            if (magic) ++(*magic_summons)[slot.owner_life];
            if (const double duration = attribute("duration", 0); duration > 0) {
              summoned_profile.lifetime = elapsed_ + duration;
            }
            slot.summons.push_back(summoned);
            record("petal-summon", summoned, slot.owner_life, spawn_position, 1,
                   std::string(mob_sid(behavior_value.summon_kind)));
          }
          if (continuous) {
            slot.active_seconds = std::max(0.0, slot.active_seconds - slot.activation_seconds);
            break;
          }
        }
        consume("petal-summon");
        break;
      }
      case PetalAbility::teleport: {
        if ((!player->attack && !player->defend) ||
            slot.active_seconds + 1e-9 < slot.activation_seconds) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        // Place the anchor on the ground and free the orbit slot.
        record("petal-anchor", slot.entity, slot.owner_life, owner->position, 0, "ankh");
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
        slot.entity = {};
        slot.reload_remaining = slot.reload_seconds * life_stats.reload_multiplier;
        slot.reload_duration = slot.reload_remaining;
        slot.swapped_reload = false;
        break;
      }
      case PetalAbility::radiation: {
        body->position =
            advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
        if (slot.active_seconds + 1e-9 >= slot.activation_seconds) {
          value->effect_radius = behavior_value.param("radius", 220);
          if (player->attack || player->defend) {
            // Attack or defend places the same native entity on the ground.
            // Unlike Honey, Uranium frees the slot immediately: it can reload
            // and deploy further copies, and survives removal from the loadout.
            value->orbit = false;
            value->orbit_velocity = {};
            value->lifetime = elapsed_ + behavior_value.param(
                "groundLifetime", local_uranium_ground_seconds);
            record("ground-petal", slot.entity, slot.owner_life, body->position,
                   value->effect_radius, "uranium");
            slot.entity = {};
            slot.placed = {};
            slot.reload_remaining = slot.reload_seconds * life_stats.reload_multiplier;
            slot.reload_duration = slot.reload_remaining;
            slot.swapped_reload = false;
            slot.active_seconds = 0;
          } else {
            radiation_sources.push_back(slot.entity);
          }
        }
        break;
      }
      case PetalAbility::heal_aura: {
        body->position =
            advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
        if (slot.kind == Petal::yucca || slot.kind == Petal::starfish) {
          break;
        }
        double healing_seconds = dt;
        if (slot.kind == Petal::totem) {
          healing_seconds = 0;
          for (const double expiry : value->healing_stack_expiry) {
            healing_seconds += std::clamp(expiry - (elapsed_ - dt), 0.0, dt);
          }
          std::erase_if(value->healing_stack_expiry,
                        [&](double expiry) { return expiry <= elapsed_ + 1e-9; });
          value->petal_counter = static_cast<double>(value->healing_stack_expiry.size());
          if (healing_seconds <= 0) break;
        }
        // Tooltip healing is a per-second rate, including the non-linear
        // Ultra+ scaling exported by the frozen client. Integrate actual time;
        // the old quarter-strength pulse also ignored the petal's rarity.
        {
          const double radius = behavior_value.param("radius", 200);
          const double heal = attribute("heal_per_second",
              behavior_value.param("healPerSecond", slot.heal)) * healing_seconds;
          for (const auto& [account, other] : players_.records()) {
            (void)account;
            if (other.phase != sim::PlayerPhase::alive) {
              continue;
            }
            // Only Monstera shares this passive healing with nearby flowers.
            if (slot.kind != Petal::monstera && other.life != slot.owner_life) {
              continue;
            }
            const auto* other_body = store_.find(other.body);
            const auto* other_profile = profile(other.body);
            if (!other_body || !other_profile) {
              continue;
            }
            if ((other_body->position - owner->position).length() > radius) {
              continue;
            }
            if (other_profile->health >= other_profile->max_health &&
                (slot.kind != Petal::totem || life_stats.shield_conversion <= 0)) {
              continue;
            }
            // Basil boosts its owner's healing; Medic also applies to allies.
            const double heal_multiplier = other.life == slot.owner_life
                ? life_stats.heal_multiplier : talents.medic;
            pending_health_.push_back({other.body, slot.entity, player->account, slot.owner_life,
                                       heal * heal_multiplier, DamageKind::true_damage,
                                       "petal-heal-aura"});
          }
        }
        break;
      }
      case PetalAbility::debuff_aura: {
        body->position =
            advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
        if (slot.kind == Petal::honey) {
          if (activate && slot.active_seconds + 1e-9 >= slot.activation_seconds) {
            // Keep the original native petal entity at its drop position. Mob
            // targeting reads this ground Honey instead of taunting the flower.
            value->orbit = false;
            value->effect_radius = behavior_value.param("radius", 220.0);
            value->lifetime = 0;
            slot.placed = slot.entity;
            slot.entity = {};
            slot.reload_remaining = slot.reload_seconds * life_stats.reload_multiplier;
            slot.reload_duration = slot.reload_remaining;
            slot.swapped_reload = false;
            record("ground-petal", slot.placed, slot.owner_life, body->position,
                   value->effect_radius, "honey");
          }
          break;
        }
        if (slot.kind == Petal::poo) {
          // Poo reduces its owner's detection range through derived stats.
          // Emitting a taunt here inverted its documented effect.
          break;
        }
        if (slot.active_seconds + 1e-9 >= slot.activation_seconds &&
            elapsed_ >= slot.attack_timer) {
          provoke_mobs(slot.entity, player->account, slot.owner_life, body->position,
                       attribute("radius", behavior_value.param("radius", 300)), true);
          slot.attack_timer = elapsed_ + 1.0;
        }
        break;
      }
      case PetalAbility::knockback: {
        body->position =
            advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
        // Sewers' nine four-Bubble bursts fit 1400 units/s per petal, using
        // the preceding flower/petal endpoints. Sum before integration so
        // opposing Bubbles cancel and slot order cannot change the direction.
        const bool bubble = slot.kind == Petal::bubble || slot.kind == Petal::magic_bubble;
        if (bubble && player->defend && slot.active_seconds + 1e-9 >= slot.activation_seconds) {
          const auto orbit_outward = core::Vec2{std::cos(slot.phase), std::sin(slot.phase)};
          const auto outward = core::normalized_or(value->previous_position -
                                                    owner_profile->previous_position,
                                                    orbit_outward, 1e-9);
          const auto direction = slot.kind == Petal::magic_bubble
              ? core::normalized_or(owner->position - owner_profile->previous_position,
                                    player->aimDistance > 1e-3
                                        ? core::Vec2{std::cos(player->aimAngle), std::sin(player->aimAngle)}
                                        : core::Vec2{}, 1e-9)
              : outward * -1;
          const double speed = behavior_value.param("propelSpeed", 1400);
          bubble_impulses[slot.owner_life] += direction * speed;
          record("petal-propel", slot.entity, slot.owner_life, owner->position, speed, "bubble");
          consume("petal-propel");
        }
        break;
      }
      case PetalAbility::block: {
        body->position =
            advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
        if (slot.kind == Petal::shovel && player->defend &&
            slot.active_seconds + 1e-9 >= slot.activation_seconds) {
          const double seconds = behavior_value.param("burrowSeconds", 2.0);
          // Ground petals deploy before the flower retracts its orbit. Commit
          // burrowing after this pass so equipped-slot order cannot suppress
          // a ready Uranium's simultaneous defensive deployment.
          pending_burrows[slot.owner_life] =
              std::max(pending_burrows[slot.owner_life], elapsed_ + seconds);
          record("petal-burrow", slot.entity, slot.owner_life, owner->position, seconds, "shovel");
          consume("petal-burrow");
        }
        break;
      }
      case PetalAbility::revive: {
        // Yggdrasil acts on a fallen flower; it never cancels its owner's death.
        // The original client already renders the petal, corpse and new life.
        if (map_->map_id() == "hel" || slot.active_seconds + 1e-9 < slot.activation_seconds) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        const sim::PlayerRecord* fallen = nullptr;
        double nearest = behavior_value.param("searchRadius", 220);
        for (const auto& [account, other] : players_.records()) {
          if (other.phase != sim::PlayerPhase::dead || !other.controller.valid() ||
              unrevivable_until_[account] > elapsed_) {
            continue;
          }
          const auto* corpse = store_.find(other.body);
          if (!corpse) {
            continue;
          }
          const double distance = (corpse->position - owner->position).length();
          if (distance < nearest) {
            nearest = distance;
            fallen = &other;
          }
        }
        const auto* corpse = fallen ? store_.find(fallen->body) : nullptr;
        if (!corpse) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        if ((corpse->position - body->position).length() > 50) {
          body->position += core::normalized_or(corpse->position - body->position, {1, 0}, 1e-9) *
                            std::min(300 * dt, (corpse->position - body->position).length());
          break;
        }
        rescue_queue_.push_back({player->controller, player->life, fallen->life,
                                 attribute("unrevivable_duration", 600)});
        consume("yggdrasil-rescue");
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
        if (slot.kind == Petal::laser) {
          // The native angle uses the preceding petal and flower endpoints,
          // rather than the phase or the newly integrated orbit position.
          body->facing = core::normalized_or(
              body->position - owner_profile->previous_position, body->facing, 1e-9);
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          laser_sources.push_back(slot.entity);
          break;
        }
        if (slot.kind == Petal::pollen) {
          if (activate && slot.active_seconds + 1e-9 >= slot.activation_seconds) {
            body->position = orbit_target;
            value->orbit = false;
            value->orbit_velocity = {};
            value->previous_position = body->position;
            value->lifetime = elapsed_ + behavior_value.param("groundLifetime", 5);
            record("ground-petal", slot.entity, slot.owner_life, body->position,
                   value->radius, "pollen");
            slot.entity = {};
            slot.placed = {};
            slot.reload_remaining = slot.reload_seconds * life_stats.reload_multiplier;
            slot.reload_duration = slot.reload_remaining;
            slot.swapped_reload = false;
            slot.active_seconds = 0;
          } else {
            body->position =
                advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          }
          break;
        }
        if (slot.kind == Petal::magic_eye) {
          if (player->attack &&
              slot.active_seconds + 1e-9 >= slot.activation_seconds &&
              elapsed_ + 1e-9 >= slot.ability_timer && mana_[slot.owner_life] > 1e-9) {
            const double cost = mana_[slot.owner_life] * 0.5;
            if (spawn_lightning(slot.entity, player->account, slot.owner_life, owner->position,
                                cost * attribute("lightning_per_mana", 0) *
                                    life_stats.damage_multiplier,
                                static_cast<int>(attribute("bounces", 7)),
                                behavior_value.param("range", 600), 0.3)) {
              spend_mana(slot, cost, "magic-eye");
              slot.ability_timer = elapsed_ + slot.activation_seconds;
            }
          }
          break;
        }
        if (slot.kind == Petal::shell) {
          if (slot.active_seconds + 1e-9 < slot.activation_seconds) {
            body->position =
                advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
            break;
          }
          core::EntityId recipient = player->body;
          double lowest_shield = owner_profile->status.shield;
          // LOCAL-CHOICE: select an ally with less shield within the existing
          // healing search range; the wiki does not specify recipient priority.
          const double search_radius = behavior_value.param("searchRadius", 220.0);
          for (const auto& [account, ally] : players_.records()) {
            (void)account;
            const auto* ally_body = store_.find(ally.body);
            const auto* ally_profile = profile(ally.body);
            if (ally.phase == sim::PlayerPhase::alive && ally_body && ally_profile &&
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
            break;
          }
          const auto offset = recipient_body->position - body->position;
          if (offset.length() > recipient_profile->radius + value->radius + 2) {
            const auto heading = core::normalized_or(offset, {1, 0}, 1e-9);
            body->position += heading * std::min(offset.length(),
                dt * behavior_value.param("approachSpeed", 300.0));
            break;
          }
          const double shield = attribute("shield", 0);
          recipient_profile->status.shield += shield;
          recipient_profile->status.shield_max = std::max(
              recipient_profile->status.shield_max, recipient_profile->status.shield);
          record("petal-shield", slot.entity, slot.owner_life, body->position, shield,
                 "shell", recipient);
          consume("shell-shield");
          break;
        }
        if (slot.kind != Petal::orb) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        const auto current_stats = player_stats(slot.owner_life);
        auto& mana = mana_[slot.owner_life];
        if (slot.active_seconds + 1e-9 < slot.activation_seconds ||
            current_stats.max_mana <= 0 || mana + 1e-9 >= current_stats.max_mana) {
          body->position =
              advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
          break;
        }
        const auto to_owner = owner->position - body->position;
        if (to_owner.length() > owner_profile->radius + value->radius + 2) {
          const auto heading = core::normalized_or(to_owner, {1, 0}, 1e-9);
          body->position =
              advance_orbit_spring(body->position, owner->position, value->orbit_velocity, dt);
          body->facing = heading;
          break;
        }
        const double gain = std::min(attribute("mana", 0), current_stats.max_mana - mana);
        mana += gain;
        record("mana-grant", slot.entity, slot.owner_life, body->position, gain, "orb");
        consume("orb");
        break;
      }
      case PetalAbility::buff:
      case PetalAbility::transform:
      case PetalAbility::passive:
      case PetalAbility::explode_on_break:
        if (slot.kind == Petal::moon) {
          // The Moon is an orbit anchor: it stays where it was placed.
          break;
        }
        body->position =
            advance_orbit_spring(body->position, orbit_target, value->orbit_velocity, dt);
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
            targets.query(core::aabb_around(owner->position, nearest), nearby_targets);
            for (const auto other_slot : nearby_targets) {
              const auto* other = store_.find_slot(other_slot);
              if (!other) continue;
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
            body->facing = core::normalized_or(magnet->position - body->position,
                                               body->facing, 1e-9);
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
            body->facing = core::normalized_or(target->position - owner->position,
                                               body->facing, 1e-9);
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
    // Only wearables attach to the flower. Other petals can cross map geometry.
    if (wearable) {
      if (auto* current = store_.find(slot.entity)) {
        current->position = owner->position;
        value->orbit_velocity = {};
      }
    }
  }

  core::QuadTree laser_index(map_->bounds(), 16, 8);
  if (!laser_sources.empty()) {
    store_.for_each([&](const sim::Body& body) {
      const auto* target = profile(body.id);
      if (body.alive && target && target->health > 0 && !mob_underground(body.id) &&
          (is_hostile_mob_body(*target) ||
           (target->kind == EntityKind::projectile && target->hostile))) {
        laser_index.insert(body.id.slot, core::aabb_around(body.position, target->radius));
      }
    });
  }
  std::vector<std::size_t> laser_candidates;
  for (const auto source : laser_sources) {
    const auto* body = store_.find(source);
    const auto* value = profile(source);
    if (!body || !value || !body->alive || value->health <= 0) continue;
    const auto* rules = definition_for_rarity(value->petal, value->rarity);
    if (!rules) continue;
    const auto rate = rules->attributes.find("damage_per_second_lightning");
    if (rate == rules->attributes.end() || rate->second <= 0) continue;
    const auto& beam = petal_behavior(Petal::laser);
    const auto direction = core::normalized_or(body->facing, {1, 0}, 1e-9);
    const auto start = body->position + direction * beam.param("beamOffset", 12.5);
    const auto travel = direction * beam.param("beamLength", 600);
    const auto end = start + travel;
    const double half_width = beam.param("beamHalfWidth", 2.5);
    laser_index.query({std::min(start.x, end.x) - half_width,
                       std::min(start.y, end.y) - half_width,
                       std::max(start.x, end.x) + half_width,
                       std::max(start.y, end.y) + half_width}, laser_candidates);
    for (const auto candidate : laser_candidates) {
      const auto* other = store_.find_slot(candidate);
      const auto* target = other ? profile(other->id) : nullptr;
      if (!other || !target || !other->alive || target->health <= 0) continue;
      const double fraction = travel.squared_length() > 0
          ? std::clamp((other->position - start).dot(travel) / travel.squared_length(), 0.0, 1.0)
          : 0;
      if ((other->position - start - travel * fraction).length() >
          target->radius + half_width) continue;
      DamageEvent event;
      event.target = other->id;
      event.attacker = source;
      event.owner = value->owner;
      event.attacker_life = value->owner_life;
      event.amount = -rate->second * dt * stats(value->owner_life).damage_multiplier;
      event.kind = DamageKind::lightning;
      event.interval_seconds = dt;
      event.interval_start = elapsed_ - dt;
      event.cause = "laser-beam";
      apply_damage(event);
    }
  }

  const double bubble_retention = std::pow(.992, dt * 1000);
  for (const auto& [life, impulse] : bubble_impulses) {
    const auto* player = players_.find_life(life);
    auto* flower = player ? store_.find(player->body) : nullptr;
    auto* value = player ? profile(player->body) : nullptr;
    if (!flower || !value) continue;
    // Existing recoil was integrated before the ability pass. Integrate only
    // the new impulse here, in the pop tick, then retain its damped velocity.
    const auto travel = impulse * (.125 * (1 - bubble_retention));
    const auto before = flower->position;
    flower->position = map_->resolve_move(before, travel, value->radius);
    value->knockback_displacement += flower->position - before;
    value->knockback += impulse * bubble_retention;
    for (const auto& slot : petal_slots_) {
      if (slot.kind != Petal::moon || slot.owner_life != life) continue;
      if (auto* moon = store_.find(slot.entity)) {
        moon->position += travel;
        if (auto* anchor = profile(slot.entity)) anchor->knockback += impulse * bubble_retention;
      }
    }
  }

  for (const auto& [life, until] : pending_burrows) {
    const auto* owner = players_.find_life(life);
    auto* value = owner ? profile(owner->body) : nullptr;
    if (!value) continue;
    value->status.burrow_until = std::max(value->status.burrow_until, until);
    for (auto& slot : petal_slots_) {
      if (slot.owner_life == life) disable_slot(slot);
    }
    recompute_player_stats(life);
  }

  // Ground Uranium must continue radiating without an equipped slot. Select
  // one nearest source per owner/target across both orbiting and ground copies;
  // independent flowers still contribute independent radiation damage.
  for (const auto& [entity, value] : profiles_) {
    if (value.kind == EntityKind::petal && value.petal == Petal::uranium &&
        !value.orbit && value.lifetime > elapsed_ && value.health > 0) {
      radiation_sources.push_back(entity);
    }
  }
  struct RadiationHit {
    double distance{};
    DamageEvent event;
  };
  std::map<std::pair<core::LifeId, core::EntityId>, RadiationHit> radiation_hits;
  core::QuadTree radiation_index(map_->bounds(), 16, 8);
  if (!radiation_sources.empty()) {
    store_.for_each([&](const sim::Body& body) {
      const auto* value = profile(body.id);
      if (body.alive && value &&
          (value->kind == EntityKind::mob || value->kind == EntityKind::player)) {
        radiation_index.insert(body.id.slot, core::aabb_around(body.position, value->radius));
      }
    });
  }
  std::vector<std::size_t> radiation_candidates;
  for (const auto source : radiation_sources) {
    const auto* value = profile(source);
    const auto* body = store_.find(source);
    if (!value || !body || !body->alive ||
        value->health <= 0 || value->effect_radius <= 0 ||
        (!value->orbit && value->lifetime <= elapsed_)) {
      continue;
    }
    const auto* rules = definition_for_rarity(value->petal, value->rarity);
    if (!rules) {
      continue;
    }
    const auto rate = rules->attributes.find("poison_per_second");
    if (rate == rules->attributes.end()) {
      continue;
    }
    const double damage = rate->second * petal_behavior(value->petal).param("tickScale", 1.0);
    radiation_index.query(core::aabb_around(body->position, value->effect_radius),
                          radiation_candidates);
    for (const auto candidate : radiation_candidates) {
      const auto* other = store_.find_slot(candidate);
      const auto* target = other ? profile(other->id) : nullptr;
      if (!target || !other->alive ||
          (target->kind != EntityKind::mob && target->kind != EntityKind::player)) {
        continue;
      }
      const double distance = (other->position - body->position).length();
      if (distance >= value->effect_radius) {
        continue;
      }
      const auto key = std::pair{value->owner_life, other->id};
      if (const auto found = radiation_hits.find(key);
          found != radiation_hits.end() && found->second.distance <= distance) {
        continue;
      }
      DamageEvent event;
      event.target = other->id;
      event.attacker = source;
      event.owner = value->owner;
      event.attacker_life = value->owner_life;
      // Distance falloff is documented; this linear curve and 220-unit range
      // remain LOCAL. The 75% reduction applies only to other flowers: the
      // owner and every mob receive the full rate before poison mitigation.
      const bool other_flower = target->kind == EntityKind::player &&
                                target->owner != value->owner;
      event.amount = -damage * dt * (1.0 - distance / value->effect_radius) *
                     (other_flower ? 0.25 : 1.0);
      event.kind = DamageKind::poison;
      event.interval_seconds = dt;
      event.interval_start = elapsed_ - dt;
      event.cause = "radiation";
      radiation_hits.insert_or_assign(key, RadiationHit{distance, std::move(event)});
    }
  }
  for (const auto& [key, hit] : radiation_hits) {
    (void)key;
    apply_damage(hit.event);
    const auto* target = profile(hit.event.target);
    const auto* owner = players_.find_life(hit.event.attacker_life);
    const auto found = mob_brains_.find(hit.event.target);
    if (!target || !owner || found == mob_brains_.end() || !found->second.behavior) {
      continue;
    }
    const bool radiation_passive = target->mob == Mob::sandstorm || target->mob == Mob::bubble ||
        target->mob == Mob::cactus || target->mob == Mob::bush || target->mob == Mob::dandelion ||
        target->mob == Mob::barrel || target->mob == Mob::rock || target->mob == Mob::sponge ||
        target->mob == Mob::ant_baby || target->mob == Mob::moth;
    if (found->second.behavior->aggro != MobAggro::object && !radiation_passive &&
        !target->owner.valid()) {
      found->second.aggro = true;
      found->second.provoked = true;
      found->second.memory_until = elapsed_ + 6;
      found->second.target = owner->body;
    }
  }
}

}  // namespace florr::world
