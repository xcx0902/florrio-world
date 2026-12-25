#include "world/world_instance.hpp"

#include "world/combat/damage.hpp"
#include "world/interactions.hpp"
#include "world/petals/action.hpp"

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
  const InteractionRules interactions(*this);
  if (!laser_sources.empty()) {
    snapshot_grid_.clear();
    store_.for_each([&](const sim::Body& body) {
      const auto* target = profile(body.id);
      if (body.alive && target && target->health > 0 && !mob_underground(body.id) &&
          interactions.can_target(AttackSource::any_player(), *target,
                                  InteractionRules::Attack::area)) {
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
          !interactions.can_target(AttackSource::player(value->owner), *target,
                                   InteractionRules::Attack::area)) {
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

void WorldInstance::apply_monstera_healing(std::vector<core::EntityId>& monstera_sources,
                                           double dt) {
  // Ground Monsteras continue healing without occupying their slot, just like
  // ground Uranium. Across all orbiting and ground copies, each player receives
  // only the strongest single distance-scaled heal.
  for (const auto& [entity, value] : profiles_) {
    if (value.kind == EntityKind::petal && value.petal == Petal::monstera && !value.orbit &&
        value.lifetime > elapsed_ && value.health > 0) {
      monstera_sources.push_back(entity);
    }
  }
  if (monstera_sources.empty()) {
    return;
  }
  const InteractionRules interactions(*this);
  const auto& behavior_value = petal_behavior(Petal::monstera);
  const double default_radius = behavior_value.param("radius", 260);
  const double default_rate = behavior_value.param("healPerSecond", 6.8);
  std::map<core::EntityId, DamageEvent> best_heals;
  for (const auto source : monstera_sources) {
    const auto* value = profile(source);
    const auto* body = store_.find(source);
    if (!value || !body || !body->alive || value->health <= 0 ||
        (!value->orbit && value->lifetime <= elapsed_)) {
      continue;
    }
    const auto* rules = definition_for_rarity(value->petal, value->rarity);
    const double rate = rarity_attribute(rules, "heal_per_second", default_rate);
    const double heal = rate * dt;
    const double radius = value->effect_radius > 0 ? value->effect_radius : default_radius;
    if (heal <= 0 || radius <= 0) {
      continue;
    }
    const auto* owner_player = players_.find_life(value->owner_life);
    const auto* owner_body = owner_player ? store_.find(owner_player->body) : nullptr;
    const auto center = (!value->orbit || !owner_body) ? body->position : owner_body->position;
    const double owner_heal_multiplier =
        owner_player ? stats(value->owner_life).heal_multiplier : 1.0;
    const double ally_heal_multiplier =
        value->owner.valid() ? talent_stats(value->owner).medic : 1.0;
    for (const auto& [account, other] : players_.records()) {
      if (other.phase != sim::PlayerPhase::alive) {
        continue;
      }
      if (other.life != value->owner_life && value->owner.valid() &&
          interactions.relation(value->owner, account) == InteractionRules::Relation::enemy) {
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
      other_profile->status.monstera_heal_until =
          std::max(other_profile->status.monstera_heal_until,
                   elapsed_ + std::max(dt * 3.0, 0.25));
      if (petal_healing_capacity(*other_profile, stats(other.life), elapsed_) <= 0) {
        continue;
      }
      const double heal_multiplier =
          other.life == value->owner_life ? owner_heal_multiplier : ally_heal_multiplier;
      const double falloff = std::max(0.0, 1.0 - distance / radius);
      DamageEvent change{other.body, source, value->owner, value->owner_life,
                         heal * heal_multiplier * falloff, DamageKind::true_damage,
                         DamageCause::petal_heal_aura};
      const auto found = best_heals.find(other.body);
      if (found == best_heals.end() || change.amount > found->second.amount) {
        best_heals.insert_or_assign(other.body, std::move(change));
      }
    }
  }
  for (auto& [target, change] : best_heals) {
    (void)target;
    pending_health_.push_back(std::move(change));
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
      if (body.alive && value && InteractionRules::radiation_target(std::nullopt, *value)) {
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
          !InteractionRules::radiation_target(value->owner_life, *target)) {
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
    auto* target = profile(hit.event.target);
    if (target && target->kind == EntityKind::player) {
      target->status.uranium_radiation_until =
          std::max(target->status.uranium_radiation_until,
                   elapsed_ + std::max(dt * 3.0, 0.25));
    }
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
