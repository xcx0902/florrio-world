#include "world/world_instance.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>

namespace florr::world {
namespace {
// Original f2421 light bases. The final 25-unit fringe excludes cosmetic pulsing.
constexpr double flower_light = limits::pyramid_flower_light;
constexpr double summon_light = limits::pyramid_summon_light;
constexpr double drop_light = limits::pyramid_drop_light;
constexpr double light_fringe = limits::pyramid_light_fringe;
}

void WorldInstance::rebuild_pyramid_lights() const {
  if (!pyramid_light_dirty_ ||
      (map_->map_id() != "pyramid" && map_->map_id() != "br/pyramid")) {
    return;
  }
  pyramid_light_dirty_ = false;
  pyramid_lights_.clear();
  for (auto& [entity, radius] : pyramid_light_radii_) {
    (void)entity;
    radius = 0;
  }
  if (!pyramid_light_index_) {
    pyramid_light_index_.emplace(map_->bounds(), 8, 8);
  } else {
    pyramid_light_index_->clear();
  }
  for (const auto& [entity, value] : profiles_) {
    const auto* body = store_.find(entity);
    if (!body || !body->alive) {
      continue;
    }
    double radius{};
    if (value.kind == EntityKind::player) {
      radius = flower_light;
    } else if (value.kind == EntityKind::mob && value.owner.valid()) {
      radius = summon_light;
    } else if (value.kind == EntityKind::drop) {
      radius = drop_light;
    }
    if (radius > 0) {
      pyramid_light_radii_[entity] = radius + value.display_radius + light_fringe;
    }
  }
  for (const auto& slot : petal_slots_) {
    if (slot.kind != Petal::bulb || slot.disabled || slot.reload_remaining > 0 ||
        !petal_enabled(slot) || petals_disabled(slot.owner_life, slot.kind)) {
      continue;
    }
    const auto* body = store_.find(slot.entity);
    const auto* value = profile(slot.entity);
    const auto* owner = players_.find_life(slot.owner_life);
    const auto* flower = owner ? store_.find(owner->body) : nullptr;
    if (!body || !body->alive || !value || !flower || !flower->alive) {
      continue;
    }
    const auto rarity = client_rarity(slot.rarity);
    pyramid_light_radii_[body->id] =
        (rarity <= 7 ? 200 + 100 * rarity : 2000) + value->display_radius + light_fringe;
  }
  for (const auto& [entity, radius] : pyramid_light_radii_) {
    const auto* body = radius > 0 ? store_.find(entity) : nullptr;
    if (!body) {
      continue;
    }
    const auto index = pyramid_lights_.size();
    pyramid_lights_.push_back({body->position, radius});
    pyramid_light_index_->insert(index, core::aabb_around(body->position, radius));
  }
  for (const auto& warp : map_->warps()) {
    if (warp.kind != MapWarp::Kind::portal || warp.map.empty()) continue;
    const auto index = pyramid_lights_.size();
    constexpr double radius = flower_light + 100 + light_fringe;
    pyramid_lights_.push_back({warp.position, radius});
    pyramid_light_index_->insert(index, core::aabb_around(warp.position, radius));
  }
}

double WorldInstance::pyramid_light_radius(core::EntityId entity) const {
  if (map_->map_id() != "pyramid" && map_->map_id() != "br/pyramid") {
    return 0;
  }
  rebuild_pyramid_lights();
  const auto* radius = pyramid_light_radii_.find(entity);
  return radius ? *radius : 0;
}

bool WorldInstance::pyramid_illuminated(core::Vec2 point, double radius) const {
  if (map_->map_id() != "pyramid" && map_->map_id() != "br/pyramid") {
    return true;
  }
  rebuild_pyramid_lights();
  const auto padding = std::max(0.0, radius);
  return pyramid_light_index_ &&
         pyramid_light_index_->any(core::aabb_around(point, padding), [&](std::size_t index) {
           const auto& light = pyramid_lights_[index];
           const auto reach = light.radius + padding;
           return (point - light.position).squared_length() <= reach * reach;
         });
}

void WorldInstance::begin_pyramid_shift() {
  if ((map_->map_id() != "pyramid" && map_->map_id() != "br/pyramid") ||
      pyramid_changing()) {
    return;
  }
  pyramid_reset_at_ = elapsed_ + limits::pyramid_shift_warning;
  record(event::PyramidChanging{}, {}, {}, spawn_point());
}

void WorldInstance::update_pyramid() {
  if (map_->map_id() != "pyramid" && map_->map_id() != "br/pyramid") {
    return;
  }
  if (pyramid_changing() && elapsed_ + 1e-9 >= pyramid_reset_at_) {
    reset_pyramid();
  } else if (!pyramid_changing() && elapsed_ + 1e-9 >= pyramid_next_shift_) {
    begin_pyramid_shift();
  }
  if (pyramid_changing() || fixture_spawned_ || elapsed_ < pyramid_next_map_) {
    return;
  }
  pyramid_next_map_ =
      elapsed_ + rng_.unit(core::RngStream::ecology) * limits::pyramid_map_spawn_interval;
  const auto count = std::ranges::count_if(drops_, [this](const auto& drop) {
    const auto* value = profile(drop.entity);
    return value && value->map_pickup;
  });
  if (count >= static_cast<std::ptrdiff_t>(limits::pyramid_map_limit) ||
      drops_.size() >= maximum_drops ||
      store_.size() >= maximum_entities || map_->spawn_areas().empty()) {
    return;
  }
  const auto& bounds = map_->bounds();
  for (unsigned attempt = 0; attempt < limits::pyramid_spawn_attempts; ++attempt) {
    const core::Vec2 position{
        std::lerp(bounds.min_x, bounds.max_x, rng_.unit(core::RngStream::ecology)),
        std::lerp(bounds.min_y, bounds.max_y, rng_.unit(core::RngStream::ecology))};
    if (map_->blocked(position, 35)) {
      continue;
    }
    (void)spawn_map_pickup(position);
    return;
  }
}

void WorldInstance::reset_pyramid() {
  const auto seed = static_cast<std::uint32_t>(rng_.uniform_u64(core::RngStream::ecology));
  const auto next = std::make_shared<const GardenMap>(
      GardenMap::generate_pyramid(seed, catalog_->rift_mode()));
  std::vector<core::EntityId> removed, survivors;
  for (const auto& [entity, value] : profiles_) {
    if (value.kind == EntityKind::player ||
        (value.owner_life.valid() && value.kind == EntityKind::petal && value.orbit)) {
      continue;
    }
    if (value.kind == EntityKind::mob && !value.owner.valid() &&
        value.rarity == Rarity::super && value.health > 0 &&
        value.map_object == MapObjectKind::none) {
      survivors.push_back(entity);
    } else {
      removed.push_back(entity);
    }
  }
  // Spawn-slot pointers still refer to the old map while its mobs are erased.
  for (const auto entity : removed) {
    erase_entity(entity);
  }
  for (const auto entity : survivors) {
    profiles_.at(entity).spawn_area.reset();
  }
  map_ = next;
  rebuild_spawn_slots();
  entity_index_ = core::QuadTree(map_->bounds(), 16, 8);
  entity_query_index_ = core::QuadTree(map_->bounds(), 16, 8);
  entity_query_index_ready_ = false;
  entity_query_maximum_radius_ = 0;
  entity_query_radii_.clear();
  entity_query_maximum_radius_dirty_ = false;
  snapshot_grid_ = core::SnapshotGrid(map_->bounds());
  interest_grid_.reset();
  pyramid_light_index_.reset();
  pyramid_light_dirty_ = true;
  interest_index_state_ = InterestIndex::unavailable;
  pyramid_maps_.clear();
  reentry_points_.clear();
  checkpoints_.clear();
  input_queue_.clear();
  rescue_queue_.clear();
  for (const auto& [account, player] : players_.records()) {
    (void)account;
    auto* body = store_.find(player.body);
    if (!body) {
      continue;
    }
    const auto point = body->alive ? safe_near(spawn_point(), 256, nullptr, player.body)
                                  : std::optional<core::Vec2>{spawn_point()};
    const auto destination = point.value_or(spawn_point());
    const auto offset = destination - body->position;
    (void)players_.relocate(player.life, destination);
    for (auto& [entity, value] : profiles_) {
      if (entity != body->id && value.owner_life == player.life) {
        if (auto* owned = store_.find(entity)) {
          owned->position += offset;
          value.previous_position = owned->position;
        }
      }
      if (entity == body->id || value.owner_life == player.life) {
        value.velocity = {};
        value.knockback = {};
        value.knockback_displacement = {};
        value.portal_charging = false;
        value.portal_center.reset();
      }
    }
    if (auto* value = profile(body->id)) {
      value->previous_position = destination;
    }
    record(event::PyramidReturn{}, body->id, player.life, destination);
  }
  const auto& areas = map_->spawn_areas();
  const MapSpawnArea* farthest{};
  for (const auto& area : areas) {
    if (!farthest || area.difficulty > farthest->difficulty) {
      farthest = &area;
    }
  }
  for (const auto entity : survivors) {
    const auto* value = profile(entity);
    const MapSpawnArea* destination_area = farthest;
    if (value && farthest) {
      for (const auto& area : areas) {
        if (area.difficulty != farthest->difficulty ||
            (area.force_rarity && area.force_rarity != value->rarity) ||
            !std::ranges::any_of(area.mobs, [&](const auto& species) {
              return species.kind == value->mob;
            })) {
          continue;
        }
        destination_area = &area;
        if (area.force_rarity) break;
      }
    }
    core::Vec2 center = spawn_point();
    if (destination_area && !destination_area->spawn_rectangles.empty()) {
      const auto& rectangles = destination_area->spawn_rectangles;
      const auto& rectangle = rectangles[rng_.below(core::RngStream::ecology, rectangles.size())];
      center = {(rectangle.min_x + rectangle.max_x) / 2,
                (rectangle.min_y + rectangle.max_y) / 2};
    }
    auto* body = store_.find(entity);
    const auto position = value ? free_near(center, value->radius, entity) : std::nullopt;
    if (!body || !position) {
      erase_entity(entity);
      continue;
    }
    body->position = *position;
    auto& profile_value = profiles_.at(entity);
    profile_value.previous_position = *position;
    profile_value.velocity = {};
    profile_value.knockback = {};
    for (std::size_t index = 0; index < spawn_slots_.size(); ++index) {
      auto& slot = spawn_slots_[index];
      if ((slot.area->force_rarity && slot.area->force_rarity != profile_value.rarity) ||
          !slot.area->contains(*position) ||
          !std::ranges::any_of(slot.area->mobs, [&](const auto& species) {
            return species.kind == profile_value.mob;
          })) {
        continue;
      }
      profile_value.spawn_area = index;
      ++slot.population;
      break;
    }
    if (auto* brain = mob_brains_.find(entity)) {
      brain->target = {};
      brain->aggro = false;
      brain->provoked = false;
      brain->home = *position;
      brain->movement_velocity = {};
    }
  }
  ++map_revision_;
  pyramid_reset_at_ = 0;
  pyramid_next_shift_ = elapsed_ + limits::pyramid_shift_interval;
  pyramid_next_map_ = elapsed_ + limits::pyramid_map_spawn_interval;
  record(event::PyramidReset{seed}, {}, {}, spawn_point());
}

}  // namespace florr::world
