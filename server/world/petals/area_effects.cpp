#include "world/world_instance.hpp"

#include "world/combat/damage.hpp"

#include <algorithm>
#include <utility>

namespace florr::world {
namespace {
DamageEvent area_hit(core::EntityId source, const EntityProfile& petal, core::EntityId target,
                     double elapsed, double dt) {
  DamageEvent event;
  event.target = target;
  event.attacker = source;
  event.owner = petal.owner;
  event.attacker_life = petal.owner_life;
  event.interval_seconds = dt;
  event.interval_start = elapsed - dt;
  return event;
}
}  // namespace

void WorldInstance::apply_lasers(const std::vector<core::EntityId>& laser_sources, double dt) {
  if (!laser_sources.empty()) {
    snapshot_grid_.clear();
    store_.for_each([&](const sim::Body& body) {
      const auto* target = profile(body.id);
      if (body.alive && target && target->health > 0 && !mob_underground(body.id) &&
          (is_hostile_mob_body(*target) ||
           (target->kind == EntityKind::projectile && target->hostile) ||
           (map_->map_id() == "hel" && target->owner.valid() &&
            !target->native_web && is_friendly_target_body(*target)))) {
        snapshot_grid_.insert(body.id.slot, core::aabb_around(body.position, target->radius));
      }
    });
  }
  std::vector<std::size_t> laser_candidates;
  for (const auto source : laser_sources) {
    const auto* body = store_.find(source);
    const auto* value = profile(source);
    if (!body || !value || !body->alive || value->health <= 0) {
      continue;
    }
    const auto* rules = definition_for_rarity(value->petal, value->rarity);
    if (!rules) {
      continue;
    }
    const auto rate = rules->attributes.find("damage_per_second_lightning");
    if (rate == rules->attributes.end() || rate->second <= 0) {
      continue;
    }
    const auto& beam = petal_behavior(Petal::laser);
    const auto direction = core::normalized_or(body->facing, {1, 0}, 1e-9);
    const auto start = body->position + direction * beam.param("beamOffset", 12.5);
    const auto travel = direction * beam.param("beamLength", 600);
    const auto end = start + travel;
    const double half_width = beam.param("beamHalfWidth", 2.5);
    snapshot_grid_.query(
        {std::min(start.x, end.x) - half_width, std::min(start.y, end.y) - half_width,
         std::max(start.x, end.x) + half_width, std::max(start.y, end.y) + half_width},
        laser_candidates);
    for (const auto candidate : laser_candidates) {
      const auto* other = store_.find_slot(candidate);
      const auto* target = other ? profile(other->id) : nullptr;
      if (!other || !target || !other->alive || target->health <= 0 ||
          !(is_hostile_mob_body(*target) ||
            (target->kind == EntityKind::projectile && target->hostile) ||
            pvp_target(value->owner, *target))) {
        continue;
      }
      const double fraction =
          travel.squared_length() > 0
              ? std::clamp((other->position - start).dot(travel) / travel.squared_length(), 0.0,
                           1.0)
              : 0;
      if ((other->position - start - travel * fraction).length() > target->radius + half_width) {
        continue;
      }
      auto event = area_hit(source, *value, other->id, elapsed_, dt);
      event.amount = -rate->second * dt * stats(value->owner_life).damage_multiplier;
      event.kind = DamageKind::lightning;
      event.cause = DamageCause::laser_beam;
      apply_damage(event);
    }
  }
}

void WorldInstance::apply_radiation(std::vector<core::EntityId>& radiation_sources, double dt) {
  // Ground Uranium must continue radiating without an equipped slot. Select
  // one nearest source per owner/target across both orbiting and ground copies;
  // independent flowers still contribute independent radiation damage.
  for (const auto& [entity, value] : profiles_) {
    if (value.kind == EntityKind::petal && value.petal == Petal::uranium && !value.orbit &&
        value.lifetime > elapsed_ && value.health > 0) {
      radiation_sources.push_back(entity);
    }
  }
  struct RadiationHit {
    double distance{};
    DamageEvent event;
  };
  std::map<std::pair<core::LifeId, core::EntityId>, RadiationHit> radiation_hits;
  if (!radiation_sources.empty()) {
    snapshot_grid_.clear();
    store_.for_each([&](const sim::Body& body) {
      const auto* value = profile(body.id);
      if (body.alive && value &&
          (value->kind == EntityKind::player ||
           (value->kind == EntityKind::mob && !value->owner.valid()))) {
        snapshot_grid_.insert(body.id.slot, core::aabb_around(body.position, value->radius));
      }
    });
  }
  std::vector<std::size_t> radiation_candidates;
  for (const auto source : radiation_sources) {
    const auto* value = profile(source);
    const auto* body = store_.find(source);
    if (!value || !body || !body->alive || value->health <= 0 || value->effect_radius <= 0 ||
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
    snapshot_grid_.query(core::aabb_around(body->position, value->effect_radius),
                         radiation_candidates);
    for (const auto candidate : radiation_candidates) {
      const auto* other = store_.find_slot(candidate);
      const auto* target = other ? profile(other->id) : nullptr;
      if (!target || !other->alive ||
          (target->kind != EntityKind::mob && target->kind != EntityKind::player)) {
        continue;
      }
      const bool owner = target->kind == EntityKind::player &&
                         target->owner_life == value->owner_life;
      const bool wild_mob = target->kind == EntityKind::mob && !target->owner.valid();
      if (!owner && !wild_mob) {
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
      auto event = area_hit(source, *value, other->id, elapsed_, dt);
      event.amount = -damage * dt * (1.0 - distance / value->effect_radius);
      event.kind = DamageKind::poison;
      event.cause = DamageCause::radiation;
      radiation_hits.insert_or_assign(key, RadiationHit{distance, std::move(event)});
    }
  }
  for (const auto& [key, hit] : radiation_hits) {
    (void)key;
    apply_damage(hit.event);
    const auto* target = profile(hit.event.target);
    const auto* owner = players_.find_life(hit.event.attacker_life);
    auto* found = mob_brains_.find(hit.event.target);
    if (!target || !owner || !found || !found->behavior) {
      continue;
    }
    const bool radiation_passive = target->mob == Mob::sandstorm || target->mob == Mob::bubble ||
                                   target->mob == Mob::cactus || target->mob == Mob::bush ||
                                   target->mob == Mob::dandelion || target->mob == Mob::barrel ||
                                   target->mob == Mob::rock || target->mob == Mob::sponge ||
                                   target->mob == Mob::ant_baby || target->mob == Mob::moth;
    if (found->behavior->aggro != MobAggro::object && !radiation_passive &&
        !target->owner.valid()) {
      provoke_target(*found, hit.event.target, owner->body);
    }
  }
}

}  // namespace florr::world
