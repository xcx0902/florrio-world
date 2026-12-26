#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/interactions.hpp"

#include <algorithm>
#include <cmath>
#include <ranges>
#include <tuple>
#include <utility>

namespace florr::world {

namespace {
using Attack = InteractionRules::Attack;

int rarity_gap(Rarity stronger, Rarity weaker) {
  return static_cast<int>(client_rarity(stronger)) - static_cast<int>(client_rarity(weaker));
}

double web_slow_factor(Rarity web, Rarity target, bool electric, bool hostile) {
  // Spider-Web records both Legendary and Mythic trails holding a flower at
  // about 93.75 / 312.5 = 30% speed. Other hostile ordinary webs share this fit.
  if (hostile && !electric) {
    return 0.3;
  }
  const int gap = rarity_gap(web, target);
  if (electric) {
    // Only gaps one and two are stated in the wiki. This linear continuation
    // for the other gaps is a local fit, not a recovered server formula.
    return std::clamp(0.825 - 0.025 * gap, 0.10, 1.0);
  }
  // Garden-3 isolates Ultra petal Web against C/U/R targets. This exponential
  // curve reproduces their steady speeds; other gaps remain an empirical fit.
  return std::pow(0.7, std::pow(1.5, gap));
}

}  // namespace
void WorldInstance::update_projectiles(double dt) {
  const InteractionRules interactions(*this);
  EntityQuery targets(*this);
  std::vector<std::size_t> nearby;
  std::map<core::LifeId, std::uint32_t> antennae;
  bool antennae_ready{};
  std::vector<core::EntityId> expired;
  std::vector<core::EntityId> landed_webs;
  for (auto& [entity, value] : profiles_) {
    auto* body = store_.find(entity);
    if (value.web_flight && body && body->alive) {
      EntityQuery::Track track{targets, entity};
      const double decay = std::pow(limits::spring_damping_per_ms, dt * 1000);
      const auto next_velocity = value.velocity * decay;
      // LOCAL-FIT: the recording brackets a near-10 terminal speed, but one
      // flight survives an extra tick; its exact landing phase is unresolved.
      if (next_velocity.length() <= petal_behavior(value.petal).param("settleSpeed", 10)) {
        // The ground descriptor uses the previous flying-petal position.
        landed_webs.push_back(entity);
      } else {
        value.previous_position = body->position;
        body->position += value.velocity * (limits::spring_integral_ms / 1000.0 * (1 - decay));
        value.velocity = next_velocity;
      }
      continue;
    }
    if (value.kind != EntityKind::projectile || !body || !body->alive) {
      continue;
    }
    EntityQuery::Track track{targets, entity};
    if (value.projectile_attached) {
      const auto* source = store_.find(value.projectile_source);
      if (!source || !source->alive) {
        expired.push_back(entity);
        continue;
      }
      if (const auto* owner = profile(value.projectile_source);
          owner && (owner->mob == Mob::hornet || owner->mob == Mob::wasp)) {
        if (value.projectile_age > 0) {
          value.projectile_offset = {-owner->radius * 47.0 / 30.0, 0};
        }
        value.projectile_age += dt;
      } else if (value.native_projectile_type == 7) {
        value.projectile_age += dt;
      }
      const double angle = std::atan2(source->facing.y, source->facing.x);
      value.previous_position = body->position;
      body->position = source->position + core::rotate(value.projectile_offset, angle);
      body->facing = value.native_projectile_type == 9
                         ? core::rotate(value.projectile_heading, angle)
                         : core::normalized_or(body->position - source->position, {1, 0}, 1e-9);
      continue;  // The finite attached seeds start their TTL only on release.
    }
    if (!value.owner_life.valid() && !value.hostile) {
      continue;  // display fixture
    }
    const bool carrot_flight = value.petal == Petal::carrot && value.owner_life.valid();
    const bool missile_flight = (value.petal == Petal::missile || carrot_flight) &&
                                value.projectile_cruise_speed > 0 && value.owner_life.valid();
    const bool mecha_flight = value.native_projectile_type == 11 ||
                              (value.petal == Petal::mecha_missile &&
                               value.petal_projectile_acceleration > 0 && value.owner_life.valid());
    const bool launch_step = (missile_flight || mecha_flight) && value.projectile_age == 0;
    const double flight_age = value.projectile_age;
    const bool native_launch_clock =
        value.native_projectile_type == 2 || value.native_projectile_type == 3 ||
        value.native_projectile_type == 6 || value.native_projectile_type == 7 ||
        value.native_projectile_type == 9 || value.native_projectile_type == 13;
    if (native_launch_clock || missile_flight || mecha_flight) {
      // Release is observed at this step's time. TTL starts there even though
      // the launch interval already advances the position.
      if (value.projectile_age > 0 || value.native_projectile_type == 13) {
        value.lifetime -= dt;
      }
      value.projectile_age += dt;
    } else {
      value.lifetime -= dt;
    }
    auto thrust_heading = core::normalized_or(value.velocity, body->facing, 1e-9);
    if (value.petal == Petal::mecha_missile && value.owner_life.valid()) {
      if (!antennae_ready) {
        for (const auto& slot : petal_slots_) {
          if (slot.loadout_slot >= active_loadout_slots || slot.kind != Petal::mecha_antennae ||
              !petal_enabled(slot) || petals_disabled(slot.owner_life, slot.kind)) {
            continue;
          }
          auto& rarity = antennae[slot.owner_life];
          rarity = std::max(rarity, client_rarity(slot.rarity));
        }
        antennae_ready = true;
      }
      const auto found = antennae.find(value.owner_life);
      value.homing = found != antennae.end() && found->second >= client_rarity(value.rarity);
    }
    if (value.native_projectile_type == 11 && value.homing) {
      // The sideways launch can put the missile well outside its own search
      // radius. Keep the shooter's lock while the target remains visible.
      const auto* target = store_.find(value.attraction_target);
      const auto* victim = profile(value.attraction_target);
      if (target && target->alive && victim && victim->health > 0 && !victim->invisible &&
          victim->status.burrow_until <= elapsed_ && !mob_underground(target->id) &&
          (victim->kind != EntityKind::player || !map_->petals_disabled(target->position))) {
        thrust_heading =
            core::normalized_or(target->position - body->position, thrust_heading, 1e-9);
      } else {
        value.homing = false;
      }
    } else if (value.homing) {
      const sim::Body* best{};
      const double search_range = value.effect_radius > 0 ? value.effect_radius : 500;
      const auto* owner = value.owner_life.valid() ? players_.find_life(value.owner_life) : nullptr;
      const auto* owner_body =
          owner && owner->phase == sim::PlayerPhase::alive ? store_.find(owner->body) : nullptr;
      const auto anchor = owner_body && owner_body->alive ? owner_body->position : body->position;
      double best_distance = std::numeric_limits<double>::max();
      const auto search_homing = [&](core::Vec2 query_center) {
        targets.query(core::aabb_around(query_center, search_range), nearby);
        for (const auto slot : nearby) {
          const auto* other = store_.find_slot(slot);
          if (!other) {
            continue;
          }
          const auto* other_profile = profile(other->id);
          if (!other_profile || other->id == entity || !other->alive || other_profile->health <= 0 ||
              mob_underground(other->id)) {
            continue;
          }
          if (!interactions.can_target(AttackSource::effect(value), *other_profile, Attack::direct)) {
            continue;
          }
          if ((other->position - query_center).length() >= search_range) {
            continue;
          }
          const double distance = (other->position - anchor).length();
          if (distance < best_distance) {
            best = other;
            best_distance = distance;
          }
        }
      };
      search_homing(anchor);
      if (!best && (anchor - body->position).squared_length() > 1.0) {
        search_homing(body->position);
      }
      if (best) {
        const auto desired = core::normalized_or(best->position - body->position,
                                                 {value.velocity.x, value.velocity.y}, 1e-9);
        if (mecha_flight) {
          thrust_heading = desired;
        } else {
          const double speed = value.velocity.length();
          value.velocity = desired * speed;
        }
      }
    }
    if (!missile_flight && !mecha_flight) {
      body->facing = core::normalized_or(value.velocity, body->facing, 1e-9);
    }
    value.previous_position = body->position;
    const bool wasp_flight = value.native_projectile_type == 7 &&
                             value.projectile_curve_amplitude > 0 &&
                             value.projectile_cruise_speed > 0;
    if (!wasp_flight && value.projectile_curve_amplitude > 0 &&
        value.projectile_heading.squared_length() > 0) {
      const double angle = value.projectile_curve_amplitude *
                           std::sin(value.projectile_curve_frequency * (flight_age + dt * 0.5));
      const double speed = value.velocity.length();
      value.velocity = core::rotate(value.projectile_heading, angle) * speed;
      if (!native_launch_clock) {
        value.projectile_age += dt;
      }
      body->facing = core::normalized_or(value.velocity, body->facing, 1e-9);
    }
    if (wasp_flight) {
      // Jungle/Jungle-2: the curved 600-unit drive and straight 1400-unit
      // launch boost are independent vectors. The loading clock supplies the
      // curve phase; release itself retains the straight launch heading.
      const double angle = flight_age == 0
                               ? 0
                               : value.projectile_curve_amplitude *
                                     std::sin(value.projectile_curve_phase +
                                              value.projectile_curve_frequency * flight_age);
      const auto heading = core::rotate(value.projectile_heading, angle);
      const auto drive = heading * value.projectile_cruise_speed;
      body->facing = core::normalized_or(drive + value.petal_projectile_inertia,
                                         value.projectile_heading, 1e-9);
      const double decay = std::pow(limits::spring_damping_per_ms, dt * 1000);
      body->position += drive * dt +
                        value.petal_projectile_inertia *
                            (limits::spring_integral_ms / 1000.0 * (1 - decay));
      value.petal_projectile_inertia = value.petal_projectile_inertia * decay;
      value.velocity = drive + value.petal_projectile_inertia;
    } else if (missile_flight) {
      const double decay = std::pow(limits::spring_damping_per_ms, dt * 1000);
      const auto displacement =
          value.projectile_heading * (value.projectile_cruise_speed * dt) +
          value.petal_projectile_inertia * (limits::spring_integral_ms / 1000.0 * (1 - decay));
      value.petal_projectile_inertia = value.petal_projectile_inertia * decay;
      if (carrot_flight) {
        // Wiki: Carrot redirects shortly before wall contact; fall back to
        // tighter clearance when launched right beside a wall.
        const double padded = value.radius * 1.5;
        const double bounce_radius = !map_->blocked(body->position, padded)
                                         ? padded
                                         : (!map_->blocked(body->position, value.radius)
                                                ? value.radius
                                                : 0.0);
        const auto bounce = map_->resolve_bounce(body->position, displacement, bounce_radius);
        body->position = bounce.position;
        if (bounce.bounced) {
          value.projectile_heading = bounce.direction;
          value.petal_projectile_inertia =
              bounce.direction * value.petal_projectile_inertia.length();
        }
      } else {
        body->position += displacement;
      }
      value.velocity =
          value.projectile_heading * value.projectile_cruise_speed + value.petal_projectile_inertia;
      body->facing = value.projectile_heading;
    } else if (mecha_flight) {
      const double decay = std::pow(limits::spring_damping_per_ms, dt * 1000);
      if (!launch_step) {
        value.velocity += thrust_heading * (value.petal_projectile_acceleration * dt);
      }
      body->position +=
          value.velocity * (limits::spring_integral_ms / 1000.0 * (1 - decay));
      value.velocity = value.velocity * decay;
      if (!launch_step) {
        body->facing = core::normalized_or(value.velocity, body->facing, 1e-9);
      }
    } else if (value.projectile_speed_response > 0 && value.projectile_cruise_speed > 0) {
      const double response = value.projectile_speed_response;
      const double speed = value.velocity.length();
      const auto heading = core::normalized_or(value.velocity, body->facing, 1e-9);
      const double cruise = value.projectile_cruise_speed;
      const double decay =
          native_launch_clock ? std::pow(limits::spring_damping_per_ms, dt * 1000)
                              : std::exp(-response * dt);
      // Garden-3 Hornet and Jungle-2 Mantis independently resolve the native
      // .992/ms retention and 125ms kernel for their 1400-unit launch boost.
      const double travel = native_launch_clock
                                ? limits::spring_integral_ms / 1000.0 * (1 - decay)
                                : (1 - decay) / response;
      body->position += heading * (cruise * dt + (speed - cruise) * travel);
      value.velocity = heading * (cruise + (speed - cruise) * decay);
    } else if (value.native_projectile_type == 8) {
      // Ocean-3 Pearls start stationary and retain collision impulses under
      // the same 125 ms, .992/ms damping kernel as flowers and mobs.
      const double decay = std::pow(limits::spring_damping_per_ms, dt * 1000);
      body->position +=
          value.velocity * (limits::spring_integral_ms / 1000.0 * (1 - decay));
      value.velocity = value.velocity * decay;
    } else {
      body->position += value.velocity * dt;
    }
    if (value.lifetime <= (missile_flight || mecha_flight ? 1e-9 : 0)) {
      record(event::ProjectileExpired{}, entity, body->life, body->position);
      expired.push_back(entity);
    }
  }
  for (const auto entity : expired) {
    erase_entity(entity);
  }
  for (const auto entity : landed_webs) {
    break_petal(entity, PetalBreakCause::web_landed);
  }
}

bool WorldInstance::spawn_lightning(core::EntityId source, core::AccountId owner, core::LifeId life,
                                    core::Vec2 position, double damage, int bounces, double radius,
                                    double shock_seconds, core::EntityId first_target) {
  const InteractionRules interactions(*this);
  const auto origin_side = AttackSource::owned_or_wild(owner);
  std::set<core::EntityId> hit;
  if (source.valid()) {
    hit.insert(source);
  }
  auto origin = position;
  const auto* source_profile = profile(source);
  const bool battery = source_profile && source_profile->petal == Petal::battery;
  const bool lightning = source_profile && source_profile->petal == Petal::lightning;
  const bool jellyfish = source_profile && source_profile->mob == Mob::jellyfish;
  const double bounce_range =
      battery || lightning ? petal_behavior(Petal::battery).param("chainRange", 300) : radius;
  const auto* source_body = battery ? nullptr : store_.find(source);
  auto visual_origin = source_body ? source_body->position : position;
  core::EntityId last = source;
  std::vector<std::size_t> candidates;
  bool discharged = false;
  for (int index = 0; index < bounces; ++index) {
    core::EntityId best{};
    // Battery's first search measures flower-center to target-edge. Following
    // jumps measure edge to edge, and choose the nearest edge rather than center.
    // Ocean-2 Jellyfish arcs reach a gap of 498 across multiple body sizes.
    const auto* previous = index > 0 ? profile(last) : source_profile;
    const double origin_radius =
        previous && (jellyfish || ((battery || lightning) && index > 0)) ? previous->radius : 0;
    double best_distance = index == 0 ? radius : bounce_range;
    core::EntityId rubber;
    double rubber_distance = best_distance;
    if (!jellyfish && index == 0 && first_target.valid()) {
      const auto* first = store_.find(first_target);
      const auto* target = profile(first_target);
      if (first && first->alive && target && target->health > 0 &&
          !(target->kind == EntityKind::mob &&
            behavior(target->mob).mechanic("immuneMobEffects", 0) != 0) &&
          interactions.can_target(origin_side, *target, Attack::direct)) {
        best = first_target;
      }
    }
    const auto consider = [&](const sim::Body& body) {
      const auto offset = body.position - origin;
      if (!body.alive || hit.contains(body.id)) {
        return;
      }
      const auto* target = profile(body.id);
      if (!target) {
        return;
      }
      if (jellyfish) {
        if (target->health <= 0 || target->invisible) {
          return;
        }
        // Keep an independent nearest Rubber. A closer flower must not
        // shrink its search radius or make the result depend on slot order.
        if (target->kind == EntityKind::petal && target->petal == Petal::rubber && target->orbit &&
            !target->hostile && target->owner.valid()) {
          const double distance = offset.length() - origin_radius - target->radius;
          if (distance <= rubber_distance) {
            rubber_distance = distance;
            rubber = body.id;
          }
          return;
        }
        if (target->kind != EntityKind::player || target->status.burrow_until > elapsed_ ||
            map_->petals_disabled(body.position)) {
          return;
        }
      }
      if (!interactions.can_target(origin_side, *target, Attack::chain) || target->health <= 0 ||
          (target->kind == EntityKind::mob &&
           behavior(target->mob).mechanic("immuneMobEffects", 0) != 0)) {
        return;
      }
      const double padding = battery || lightning || jellyfish ? origin_radius + target->radius : 0;
      if (std::abs(offset.x) > best_distance + padding ||
          std::abs(offset.y) > best_distance + padding) {
        return;
      }
      const double distance = offset.length() - padding;
      if (distance <= best_distance) {
        best = body.id;
        best_distance = distance;
      }
    };
    if (!best.valid()) {
      const auto area = core::aabb_around(origin, best_distance + origin_radius);
      if (entity_query_ && area.valid()) {
        // The index stores body radii. Battery also includes the previous target's radius.
        entity_query_->query(area, candidates);
        for (auto slot : candidates) {
          if (const auto* body = store_.find_slot(slot)) {
            consider(*body);
          }
        }
      } else {
        store_.for_each(consider);
      }
    }
    if (rubber.valid()) {
      best = rubber;
    }
    if (!best.valid()) {
      break;
    }
    hit.insert(best);
    discharged = true;
    const auto* body = store_.find(best);
    auto* target = profile(best);
    const bool missile = target->kind == EntityKind::projectile || target->native_projectile_type;
    if (!missile) {
      DamageEvent event;
      event.target = best;
      event.attacker = source;
      event.owner = owner;
      event.attacker_life = life;
      event.amount = -damage;
      event.kind = DamageKind::lightning;
      event.cause = DamageCause::lightning;
      apply_damage(event);
      if (shock_seconds > 0) {
        if (auto* head = profile(target->health_owner)) {
          target = head;
        }
        target->status.shock_until = std::max(target->status.shock_until, elapsed_ + shock_seconds);
        target->knockback = {};
        target->velocity = {};
      }
    }
    record(event::LightningArc{visual_origin, missile
             ? 0 : damage, event::LightningArc::Origin::chain, {last, owner, life}},
           best, body->life, body->position);

    origin = body->position;
    visual_origin = body->position;
    last = best;
  }
  return discharged;
}

core::EntityId WorldInstance::spawn_effect_petal(Petal kind, Rarity rarity, std::string name,
                                                 core::Vec2 position, double radius,
                                                 core::Vec2 velocity, double lifetime,
                                                 core::LifeId owner_life, core::AccountId owner) {
  const auto entity = spawn_entity(EntityKind::projectile, std::move(name), position, radius,
                                   radius > 0 ? 1 : 1, owner, owner_life);
  auto& value = profiles_.at(entity);
  value.petal = kind;
  value.rarity = rarity;
  value.velocity = velocity;
  value.lifetime = lifetime;
  value.previous_position = position;
  value.hostile = !owner.valid();
  return entity;
}

core::EntityId WorldInstance::spawn_ground_petal(Petal kind, Rarity rarity, core::Vec2 position,
                                                 double radius, double lifetime, double damage,
                                                 core::LifeId owner_life) {
  if (store_.size() >= maximum_entities) {
    return {};
  }
  const auto& definition = petal_definition(kind);
  const auto entity =
      spawn_entity(EntityKind::petal, definition.name, position, radius, 1, {}, owner_life);
  auto& value = profiles_.at(entity);
  value.petal = definition.kind;
  value.rarity = rarity;
  value.damage = damage;
  value.lifetime = lifetime > 0 ? elapsed_ + lifetime : 0;
  value.orbit = false;
  value.effect_radius = radius;
  value.native_web = kind == Petal::web || kind == Petal::electric_web;
  if (const auto* owner = players_.find_life(owner_life)) {
    value.owner = owner->account;
    if (value.native_web) {
      value.projectile_source = owner->body;
    }
  }
  if (kind == Petal::pollen) {
    if (const auto* rules = definition_for_rarity(kind, rarity)) {
      value.max_health = rules->health.value_or(1);
      value.health = value.max_health;
    }
  }
  record(event::GroundPetal{kind, radius}, entity, {}, position);
  return entity;
}

// Range checks use the body that was touched. Faction and status belong to its health owner.
EntityProfile& WorldInstance::health_owner(EntityProfile& part) {
  auto* head = profile(part.health_owner);
  return head ? *head : part;
}

void WorldInstance::refresh_web_slow(const TickTasks& tasks) {
  const InteractionRules interactions(*this);
  struct BeforeMovement {
    std::vector<std::pair<core::EntityId, const EntityProfile*>> webs;
    std::vector<EntityProfile*> shared_health;
    std::size_t player_webs{};
  };
  auto blocks = tasks.collect<BeforeMovement>(profiles_.slot_count(), 2048,
                                              [&](std::size_t slot, BeforeMovement& block) {
    auto* entry = profiles_.find_slot(slot);
    if (!entry) return;
    auto& [entity, value] = *entry;
    if (const auto* body = store_.find(entity)) value.previous_position = body->position;
    value.status.web_slow_factor = 1;
    value.status.web_slow_electric = false;
    if (value.native_web && !(value.health <= 0 || value.lifetime <= 0)) {
      block.webs.emplace_back(entity, &value);
      if (!value.hostile) ++block.player_webs;
    }
    if (value.health_owner.valid()) {
      block.shared_health.push_back(&value);
    }
  });
  // Dense fields (notably Sewers) can have many more webs than eligible
  // victims. Reuse one pre-movement grid rather than querying every web
  // against all other webs. Sparse fields can use the live tree directly.
  std::size_t web_count{}, player_webs{};
  for (const auto& block : blocks) {
    web_count += block.webs.size();
    player_webs += block.player_webs;
  }
  constexpr std::size_t grid_threshold = 64;
  const bool dense = web_count >= grid_threshold;
  const bool wild_only = player_webs < grid_threshold && web_count - player_webs >= grid_threshold;
  if (dense) {
    snapshot_grid_.clear();
    for (auto& [id, part] : profiles_) {
      if (!InteractionRules::in_contact_index(part, true) || part.health <= 0) continue;
      if (wild_only && !interactions.can_target({AttackSource::Side::wild, {}},
                                                health_owner(part), Attack::ground)) continue;
      if (const auto* body = store_.find(id); body && body->alive) {
        snapshot_grid_.insert(id.slot, core::aabb_around(body->position, part.radius));
      }
    }
  }
  std::vector<std::size_t> candidates;
  for (const auto& [entity, source] : blocks | std::views::transform(&BeforeMovement::webs) |
                                          std::views::join) {
    // Lifetime expiry is settled after movement in update_ground_petals. The
    // recording's expiry frame still contains the final slowed interval;
    // its next movement frame accelerates without a residual Web timer.
    const auto& web = *source;
    const auto* body = store_.find(entity);
    if (!body || !body->alive) {
      continue;
    }
    const double radius = std::max(web.effect_radius, web.radius);
    const auto area = core::aabb_around(body->position, radius);
    if (dense && (!wild_only || web.hostile)) {
      snapshot_grid_.query(area, candidates);
    } else {
      live_index().query_if(area, candidates, [&](std::size_t slot) {
        const auto* entry = profiles_.find_slot(slot);
        return entry && InteractionRules::in_contact_index(entry->second, true);
      });
    }
    for (const auto slot : candidates) {
      const auto* other = store_.find_slot(slot);
      if (!other || !other->alive) {
        continue;
      }
      auto* part = profile(other->id);
      if (!part || part->health <= 0 ||
          (other->position - body->position).length() > radius + part->radius) {
        continue;
      }
      auto* target = &health_owner(*part);
      if (!interactions.can_target(AttackSource::effect(web), *target, Attack::ground)) {
        continue;
      }
      if (target->kind == EntityKind::mob) {
        const auto& rules = behavior(target->mob);
        if (rules.mechanic("immuneMobEffects", 0) != 0 ||
            rules.defends(MobDefenseKind::immune_web)) {
          continue;
        }
      }
      const bool electric = web.petal == Petal::electric_web;
      const double factor = web_slow_factor(web.rarity, target->rarity, electric, web.hostile);
      if (factor < target->status.web_slow_factor) {
        target->status.web_slow_factor = factor;
        target->status.web_slow_rarity = web.rarity;
        target->status.web_slow_electric = electric;
      }
    }
  }
  for (auto* value : blocks | std::views::transform(&BeforeMovement::shared_health) |
                         std::views::join) {
    if (const auto* head = profile(value->health_owner)) {
      value->status.web_slow_factor = head->status.web_slow_factor;
      value->status.web_slow_rarity = head->status.web_slow_rarity;
      value->status.web_slow_electric = head->status.web_slow_electric;
    }
  }
}

void WorldInstance::update_ground_petals(double dt) {
  const InteractionRules interactions(*this);
  std::vector<core::EntityId> expired;
  std::vector<std::size_t> candidates;
  std::map<std::tuple<core::EntityId, core::LifeId, core::EntityId>, DamageEvent> electric_damage;
  for (auto& [entity, value] : profiles_) {
    if (value.kind != EntityKind::petal || value.orbit) {
      continue;
    }
    auto* body = store_.find(entity);
    if (!body) {
      continue;
    }
    if (value.lifetime > 0 && elapsed_ >= value.lifetime) {
      record(event::GroundPetalExpired{}, entity, {}, body->position);
      expired.push_back(entity);
      continue;
    }
    const auto& behavior_value = petal_behavior(value.petal);
    const auto ability = behavior_value.ability;
    if (value.lifetime <= 0 || !behavior_value.defined ||
        (ability != PetalAbility::web && ability != PetalAbility::poison)) {
      continue;
    }
    // Slow was applied before movement. Only damaging webs need a second query.
    if (ability == PetalAbility::web && (value.petal != Petal::electric_web || value.damage <= 0)) {
      continue;
    }
    const double radius = std::max(value.effect_radius, value.radius);
    const auto apply_effect = [&](const sim::Body& other) {
      if (other.id == entity || !other.alive) {
        return;
      }
      auto* part = profile(other.id);
      if (!part || (other.position - body->position).length() > radius + part->radius) {
        return;
      }
      const auto* target = &health_owner(*part);
      if (!interactions.can_target(AttackSource::effect(value), *target, Attack::ground)) {
        return;
      }
      if (target->kind == EntityKind::mob) {
        if (behavior(target->mob).mechanic("immuneMobEffects", 0) != 0) {
          return;
        }
        auto* found = mob_brains_.find(other.id);
        if (found && found->behavior && found->behavior->defends(MobDefenseKind::immune_web)) {
          return;
        }
      }
      DamageEvent event;
      event.target = other.id;
      event.attacker = entity;
      event.owner = value.owner;
      event.attacker_life = value.owner_life;
      event.amount = -value.damage * dt;
      event.interval_seconds = dt;
      if (ability == PetalAbility::web) {
        event.kind = DamageKind::lightning;
        event.cause = DamageCause::electric_web;
        const auto key = std::tuple{other.id, value.owner_life,
                                    value.owner_life.valid() ? core::EntityId{} : entity};
        auto [entry, inserted] = electric_damage.try_emplace(key, event);
        if (!inserted && event.amount < entry->second.amount) {
          entry->second = event;
        }
      } else {
        event.kind = DamageKind::poison;
        event.cause = value.hostile ? DamageCause::mob_pollen : DamageCause::pollen_poison;
        apply_damage(event);
      }
    };
    const auto area = core::aabb_around(body->position, radius);
    if (area.valid() && area.intersects(map_->bounds())) {
      snapshot_grid_.query(area, candidates);
      for (const auto candidate : candidates) {
        const auto* entry = profiles_.find_slot(candidate);
        if (!entry || !InteractionRules::in_contact_index(entry->second, true)) continue;
        if (const auto* other = store_.find_slot(candidate)) {
          apply_effect(*other);
        }
      }
    } else {
      store_.for_each(apply_effect);
    }
  }
  for (const auto& [key, event] : electric_damage) {
    (void)key;
    apply_damage(event);
  }
  for (const auto entity : expired) {
    erase_entity(entity);
  }
}

void WorldInstance::explode_petal(core::EntityId entity, EntityProfile& petal,
                                  core::Vec2 position) {
  if (petal.petal == Petal::coral) {
    if (petal.coral_depth >= 2) return;
    const auto indices = petal_indices(petal.owner_life);
    const auto found = std::ranges::find_if(indices, [&](std::size_t i) {
      const auto& candidate = petal_slots_[i];
      return candidate.kind == Petal::coral &&
             (candidate.entity == entity ||
              std::ranges::find(candidate.summons, entity) != candidate.summons.end());
    });
    if (found == indices.end()) return;
    auto& slot = petal_slots_[*found];
    const auto parent = petal;
    for (std::uint8_t index = 0; index < 2; ++index) {
      const auto child = spawn_entity(EntityKind::petal, parent.name, position,
                                       parent.radius * std::sqrt(.5), parent.max_health * .5,
                                       parent.owner, parent.owner_life);
      auto& piece = profiles_.at(child);
      piece.petal = Petal::coral;
      piece.rarity = parent.rarity;
      piece.damage = parent.damage * .5;
      piece.orbit = true;
      piece.orbit_radius = parent.orbit_radius;
      piece.orbit_phase = parent.orbit_phase;
      piece.orbit_velocity = parent.orbit_velocity;
      piece.previous_position = position;
      piece.coral_depth = parent.coral_depth + 1;
      piece.coral_branch = parent.coral_branch * 2 + index;
      slot.summons.push_back(child);
    }
    record(event::PetalSplit{parent.coral_depth + 1}, entity, parent.owner_life, position);
    return;
  }
  if (petal.petal == Petal::broccoli) {
    const auto parent = petal;
    const auto* rules = definition_for_rarity(Petal::broccoli, parent.rarity);
    core::EntityId ignored;
    if (const auto last_hit = last_damage_.find(entity); last_hit != last_damage_.end()) {
      ignored = last_hit->second.attacker;
      if (const auto* attacker = profile(ignored);
          attacker && attacker->kind == EntityKind::projectile &&
          attacker->projectile_source.valid()) {
        ignored = attacker->projectile_source;
      }
    }
    const auto heading = core::normalized_or(parent.orbit_velocity, {1, 0}, 1e-9);
    const double base = std::atan2(heading.y, heading.x);
    for (int index = 0; index < 3; ++index) {
      const double angle = base + tau * index / 3;
      const core::Vec2 direction{std::cos(angle), std::sin(angle)};
      const auto child = spawn_effect_petal(Petal::broccoli, parent.rarity, parent.name, position,
                                            5, direction * 2000, 1, parent.owner_life, parent.owner);
      auto& pellet = profiles_.at(child);
      pellet.health = pellet.max_health =
          rarity_attribute(rules, "missile_health", parent.max_health / 3);
      pellet.damage = rarity_attribute(rules, "missile_damage", parent.damage / 3);
      pellet.native_projectile_type = 13;
      pellet.projectile_source = entity;
      pellet.projectile_cruise_speed = 600;
      pellet.projectile_speed_response = -1000 * std::log(.992);
      pellet.ignore = ignored;
    }
    record(event::PetalExplode{event::PetalExplode::Method::broccoli, 3},
           entity, parent.owner_life, position);
    return;
  }
  const auto& behavior_value = petal_behavior(petal.petal);
  const int count = std::max(1, static_cast<int>(behavior_value.param("children", 3)));
  const double speed = behavior_value.param("childSpeed", 380);
  const double damage = behavior_value.param("childDamage", petal.damage);
  const double spread = behavior_value.param("childSpread", tau / static_cast<double>(count));
  const double base = std::atan2(petal.velocity.y, petal.velocity.x);
  for (int index = 0; index < count; ++index) {
    const double angle = base + spread * static_cast<double>(index);
    const core::Vec2 direction{std::cos(angle), std::sin(angle)};
    const auto child = spawn_effect_petal(petal.petal, petal.rarity, petal.name, position, 8,
                                          direction * speed, 1.2, petal.owner_life, petal.owner);
    auto& child_profile = profiles_.at(child);
    child_profile.damage = damage;
    child_profile.chain_bounces = static_cast<int>(behavior_value.param("childChain", 0));
  }
  record(event::PetalExplode{event::PetalExplode::Method::explode, count},
         entity, petal.owner_life, position);
}

}  // namespace florr::world
