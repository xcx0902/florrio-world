#include "world/world_instance.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace florr::world {

const EntityProfile* WorldInstance::profile(core::EntityId id) const {
  return profiles_.find(id);
}

EntityProfile* WorldInstance::profile(core::EntityId id) {
  return profiles_.find(id);
}

core::EntityId WorldInstance::spawn_entity(EntityKind kind, std::string name, core::Vec2 position,
                                           double radius, double health, core::AccountId owner,
                                           core::LifeId owner_life) {
  if (!position.finite() || !(radius > 0) || !(health >= 0) || !std::isfinite(radius) ||
      !std::isfinite(health) || store_.size() >= maximum_entities) {
    throw std::invalid_argument("Invalid or saturated world entity spawn");
  }
  const auto entity = store_.insert(owner_life.valid() ? owner_life : lives_.next(), position);
  pyramid_light_dirty_ = true;
  interest_index_state_ = InterestIndex::unavailable;
  EntityProfile value;
  value.kind = kind;
  value.name = std::move(name);
  value.radius = radius;
  value.display_radius = radius;
  value.health = health;
  value.max_health = health;
  value.owner = owner;
  value.owner_life = owner_life;
  value.previous_position = position;
  profiles_[entity] = std::move(value);
  refresh_entity_query(entity);
  if (owner_life.valid()) {
    lives_.observe(owner_life);
  }
  return entity;
}

bool WorldInstance::erase_entity(core::EntityId entity) {
  return erase_entity_impl(entity, true);
}

bool WorldInstance::erase_entity_impl(core::EntityId entity, bool compact_drops) {
  if (const auto* npc = npc_states_.find(entity)) {
    std::vector<core::EntityId> petals;
    for (const auto& slot : npc->petals) {
      for (const auto& petal : slot) {
        if (petal.entity.valid()) petals.push_back(petal.entity);
      }
    }
    npc_states_.erase(entity);
    for (const auto petal : petals) erase_entity(petal);
  }
  if (auto* found = mob_brains_.find(entity)) {
    const auto warning = found->teleport_warning;
    if (warning.valid()) erase_entity(warning);
    const auto cogwheels = found->cogwheels;
    for (const auto cog : cogwheels) {
      erase_entity(cog);
    }
  }
  if (const auto* value = profile(entity);
      value && value->petal == Petal::cog && value->projectile_source.valid()) {
    if (auto* parent = mob_brains_.find(value->projectile_source)) {
      for (std::size_t index = 0; index < parent->cogwheels.size(); ++index) {
        if (parent->cogwheels[index] != entity) {
          continue;
        }
        parent->cogwheels[index] = {};
        const auto* rules = definition_for_rarity(Petal::cog, value->rarity);
        parent->cogwheel_reload_at[index] =
            elapsed_ + (rules ? rules->reload_seconds.value_or(0) : 0);
        break;
      }
    }
  }
  release_petal_effects(entity);
  if (!store_.erase(entity, false)) {
    return false;
  }
  pyramid_light_dirty_ = true;
  pyramid_light_radii_.erase(entity);
  refresh_entity_query(entity);
  if (const auto* value = profile(entity);
      value && value->owner.valid() &&
      (value->kind == EntityKind::mob || value->petal == Petal::coral)) {
    for (const auto i : petal_indices(value->owner_life)) {
      auto& slot = petal_slots_[i];
      if (std::erase(slot.summons, entity) == 0 || !slot.summons.empty() || !slot.behavior ||
          (slot.behavior->activation != PetalActivation::on_break && slot.kind != Petal::coral)) {
        continue;
      }
      const auto* player = players_.find_life(slot.owner_life);
      const double reload = player ? player_stats(player->life).reload_multiplier : 1;
      slot.start_reload(slot.reload_seconds * reload);
      slot.active_seconds = 0;
    }
  }
  // A Silverfish can die during this tick's contact pass. Release its Garbage
  // before projecting the snapshot so field44 never names a deleted carrier.
  if (auto* carrier = mob_brains_.find(entity)) {
    const auto child = carrier->carrying;
    if (auto* value = profile(child); value && value->mob == Mob::garbage &&
                                      value->projectile_attached &&
                                      value->projectile_source == entity) {
      value->projectile_attached = false;
      value->projectile_source = {};
      value->projectile_offset = {};
      if (auto* carried = mob_brains_.find(child)) {
        carried->carrier = {};
      }
    }
  }
  if (auto* brain = mob_brains_.find(entity)) {
    if (auto* parent = mob_brains_.find(brain->summoner)) {
      std::erase(parent->summons, entity);
    }
    mob_brains_.erase(entity);
  }
  interest_index_state_ = InterestIndex::unavailable;
  if (const auto* found = profile(entity)) {
    const auto& value = *found;
    if (value.map_object == MapObjectKind::target_dummy) dummy_chat_.erase(entity);
    if (value.kind == EntityKind::mob && value.rarity >= Rarity::super) {
      remove_rare_mob(entity, value);
      super_damage_.erase(entity);
    }
    if (value.kind == EntityKind::npc) std::erase(npc_ids_, entity);
    if (value.mob == Mob::termite_mound) {
      termite_mound_ids_.erase(entity);
    }
    if (value.spawn_area) {
      auto& slot = spawn_slots_.at(*value.spawn_area);
      --slot.population;
      // A newly freed position cancels any failed-placement backoff.
      slot.next_spawn = elapsed_ + slot.area->extra_spawn_delay;
    }
    if (compact_drops && value.kind == EntityKind::drop) {
      std::erase_if(drops_, [entity](const auto& drop) { return drop.entity == entity; });
    }
    profiles_.erase(entity);
  }
  return true;
}

}  // namespace florr::world
