#include "world/world_instance.hpp"

#include "world/combat_math.hpp"

#include <algorithm>

namespace florr::world {

bool WorldInstance::populate_termite_mound(Rarity rarity) {
  if (!map_->map_id().starts_with("ant_hole") || store_.size() != 0) {
    return false;
  }
  MobPlacementIndex placement;
  auto* index = prepare_mob_placement(&placement);
  const auto& bounds = map_->playable_region();
  const auto place = [&](Mob kind, Rarity tier) {
    const double radius =
        kind == Mob::termite_overmind
            ? std::min(sample_mob_radius(kind, tier),
                       behavior(Mob::termite_mound).mechanic("interiorOvermindMaxRadius", 720))
            : sample_mob_radius(kind, tier);
    for (unsigned attempt = 0; attempt < limits::spawn_random_attempts; ++attempt) {
      const core::Vec2 point{
          bounds.min_x + rng_.unit(core::RngStream::ecology) * (bounds.max_x - bounds.min_x),
          bounds.min_y + rng_.unit(core::RngStream::ecology) * (bounds.max_y - bounds.min_y)};
      if (position_available(point, radius, {}, index)) {
        return spawn_mob_with_radius(kind, tier, point, radius, index);
      }
    }
    // Ultra-sized Overminds fit only a few chambers. A bounded grid fallback
    // keeps an unlucky random sample from making a valid entrance unusable.
    const double stride = map_->tile_size() / limits::termite_grid_stride_divisor;
    for (double y = bounds.min_y + radius; y < bounds.max_y - radius; y += stride) {
      for (double x = bounds.min_x + radius; x < bounds.max_x - radius; x += stride) {
        if (position_available({x, y}, radius, {}, index)) {
          return spawn_mob_with_radius(kind, tier, {x, y}, radius, index);
        }
      }
    }
    return core::EntityId{};
  };
  const std::array population{std::pair{Mob::termite_overmind, 1},
                              std::pair{Mob::termite_soldier, 26},
                              std::pair{Mob::termite_worker, 8}, std::pair{Mob::termite_baby, 5}};
  std::vector<core::EntityId> spawned;
  for (const auto& [kind, count] : population) {
    for (int number = 0; number < count; ++number) {
      // Jungle proves mixed tiers below the mound's tier; their distribution
      // is unrecovered. Only the Overmind is guaranteed to match its mound.
      const auto tier =
          kind == Mob::termite_overmind
              ? rarity
              : *rarity_from_client(static_cast<int>(rng_.unit(core::RngStream::ecology) *
                                                     (client_rarity(rarity) + 1)));
      const auto entity = place(kind, tier);
      if (!entity.valid()) {
        for (const auto previous : spawned) {
          erase_entity(previous);
        }
        return false;
      }
      spawned.push_back(entity);
    }
  }
  if (rng_.unit(core::RngStream::ecology) < 0.1) {
    const auto digger = place(Mob::digger, rarity);
    if (digger.valid()) spawned.push_back(digger);
  }
  // A failed placement above rolls back the entire interior.
  for (const auto entity : spawned) {
    const auto& resident = profiles_.at(entity);
    announce_spawn(resident.mob, resident.rarity);
  }
  return true;
}

std::optional<core::Vec2> WorldInstance::termite_mound_landing(core::AccountId account) {
  const auto& bounds = map_->playable_region();
  for (unsigned attempt = 0; attempt < limits::transfer_random_attempts; ++attempt) {
    const core::Vec2 point{
        bounds.min_x + rng_.unit(core::RngStream::ecology) * (bounds.max_x - bounds.min_x),
        bounds.min_y + rng_.unit(core::RngStream::ecology) * (bounds.max_y - bounds.min_y)};
    if (const auto landing = available_transfer_point(account, point)) {
      return landing;
    }
  }
  return available_transfer_point(account, spawn_point());
}

bool WorldInstance::evacuate_termite_mound(
    WorldInstance& destination, core::Vec2 position,
    const std::map<core::LifeId, core::LifeId>& returned_lives) {
  const auto remap_life = [&](core::LifeId life) {
    const auto found = returned_lives.find(life);
    return found != returned_lives.end() ? found->second : life;
  };
  const auto remap_time = [&](double time) {
    return time > elapsed_ ? destination.elapsed_ + time - elapsed_ : 0.0;
  };
  bool pending{};
  MobPlacementIndex placement;
  for (const auto& entity : visible_entities()) {
    const auto* original = profile(entity.id);
    if (!original || entity.kind != EntityKind::mob || original->owner.valid()) {
      continue;
    }
    const auto spawned = destination.spawn_mob_near(entity.mob, entity.rarity, position, 1,
                                                    destination.prepare_mob_placement(&placement));
    if (!spawned.valid()) {
      pending = true;
      continue;
    }
    auto* target = destination.profile(spawned);
    target->health = std::min(original->health, target->max_health);
    target->status = original->status;
    auto& status = target->status;
    status.poison_until = remap_time(status.poison_until);
    status.poison_life = remap_life(status.poison_life);
    for (auto& effect : status.poison_effects) {
      effect.until = remap_time(effect.until);
      effect.life = remap_life(effect.life);
    }
    status.slow_until = remap_time(status.slow_until);
    status.armor_debuff_until = remap_time(status.armor_debuff_until);
    for (auto& effect : status.armor_debuffs) {
      effect.until = remap_time(effect.until);
    }
    status.heal_reduction_until = remap_time(status.heal_reduction_until);
    for (auto& effect : status.healing_debuffs) {
      effect.second = remap_time(effect.second);
    }
    status.undead_until = remap_time(status.undead_until);
    status.invulnerable_until = remap_time(status.invulnerable_until);
    status.second_chance_until = remap_time(status.second_chance_until);
    status.shock_until = remap_time(status.shock_until);
    status.burrow_until = remap_time(status.burrow_until);
    status.corrupted_until = remap_time(status.corrupted_until);
    status.uranium_radiation_until = remap_time(status.uranium_radiation_until);
    status.barrel_radiation_until = remap_time(status.barrel_radiation_until);
    status.monstera_heal_until = remap_time(status.monstera_heal_until);
    status.web_slow_factor = 1;
    if (const auto found = contributions_.find(entity.id); found != contributions_.end()) {
      destination.contributions_[spawned] = found->second;
    }
    if (const auto found = super_damage_.find(entity.id); found != super_damage_.end()) {
      destination.super_damage_[spawned] = std::move(found->second);
    }
    erase_entity(entity.id);
  }
  const auto drops = drops_;
  for (const auto& drop : drops) {
    const auto* original = profile(drop.entity);
    if (!original || (original->lifetime > 0 && original->lifetime <= elapsed_)) {
      erase_entity(drop.entity);
      continue;
    }
    if (destination.drops_.size() >= maximum_drops ||
        destination.store_.size() >= maximum_entities) {
      pending = true;
      continue;
    }
    const auto point =
        destination.free_near(position, 35, {}, destination.prepare_mob_placement(&placement));
    if (!point) {
      pending = true;
      continue;
    }
    const auto spawned = destination.spawn_drop(
        drop.kind, drop.rarity, *point, drop.owner, drop.count);
    // A pending pickup may already reference this key; moving it must not mint
    // a second economy operation.
    destination.drops_.back().key = drop.key;
    destination.profile(spawned)->lifetime = remap_time(original->lifetime);
    erase_entity(drop.entity);
  }
  // Placement reused the shared index even when every transfer failed.
  // The next projection must rebuild it with petals, projectiles and drops.
  if (placement.ready) {
    destination.interest_index_state_ = InterestIndex::pending;
  }
  return !pending;
}

void WorldInstance::credit_diggers(const std::map<core::AccountId, double>& contributions) {
  for (const auto& [id, value] : profiles_) {
    if (value.kind != EntityKind::mob || value.mob != Mob::digger || value.health <= 0) {
      continue;
    }
    for (const auto& [account, contribution] : contributions) {
      if (contribution > 0) {
        contributions_[id][account] = std::max(contributions_[id][account], contribution);
      }
    }
  }
}

void WorldInstance::complete_termite_mound(core::EntityId mound,
                                           const std::map<core::AccountId, double>& contributions) {
  auto* value = profile(mound);
  if (!value || value->mob != Mob::termite_mound || value->health <= 0) {
    return;
  }
  contributions_[mound] = contributions;
  value->health = 0;
  record(event::TermiteMoundCleared{}, mound, {}, store_.find(mound)->position);
  settle_deaths();
}

}  // namespace florr::world
