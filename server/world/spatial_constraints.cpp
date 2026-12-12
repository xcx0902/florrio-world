#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace florr::world {
namespace {
bool solid(const EntityProfile& value) {
  return value.kind == EntityKind::player ||
         (value.kind == EntityKind::mob && value.mob != Mob::fire_ant_burrow &&
          value.mob != Mob::termite_mound);
}
bool blocks_body_overlap(const EntityProfile& value) {
  return solid(value) && value.mob != Mob::ant_hole;
}
}  // namespace

WorldInstance::EntityQuery::EntityQuery(WorldInstance& world)
    : world_(world), previous_(world.entity_query_) {
  world_.entity_query_ = this;
}

WorldInstance::EntityQuery::~EntityQuery() { world_.entity_query_ = previous_; }

void WorldInstance::EntityQuery::prepare() {
  if (index_) return;
  index_.emplace(world_.map_->bounds(), 16, 8);
  for (const auto& [entity, value] : world_.profiles_) {
    const auto* body = world_.store_.find(entity);
    if (!body || !body->alive) continue;
    index_->insert(entity.slot, core::aabb_around(body->position, value.radius));
    maximum_radius_ = std::max(maximum_radius_, value.radius);
  }
}

void WorldInstance::EntityQuery::query(const core::Aabb& area, std::vector<std::size_t>& out) {
  prepare();
  index_->query(area, out);
}

double WorldInstance::EntityQuery::maximum_radius() {
  prepare();
  return maximum_radius_;
}

void WorldInstance::EntityQuery::refresh(core::EntityId entity) {
  if (!index_) return;
  // A tracked entity can retire and its slot be reused before the scope ends.
  const auto* body = world_.store_.find_slot(entity.slot);
  const auto* value = body ? world_.profile(body->id) : nullptr;
  if (!body || !body->alive || !value) {
    index_->remove(entity.slot);
    return;
  }
  index_->update(entity.slot, core::aabb_around(body->position, value->radius));
  maximum_radius_ = std::max(maximum_radius_, value->radius);
}

void WorldInstance::refresh_entity_query(core::EntityId entity) {
  if (entity_query_) entity_query_->refresh(entity);
}

bool WorldInstance::mob_underground(core::EntityId entity) const {
  const auto brain = mob_brains_.find(entity);
  if (brain != mob_brains_.end()) return brain->second.underground;
  const auto* value = profile(entity);
  return value && value->mob == Mob::worm;
}

core::QuadTree* WorldInstance::prepare_mob_placement(MobPlacementIndex* placement) {
  if (!placement) {
    return nullptr;
  }
  if (!placement->ready) {
    entity_index_.clear();
    store_.for_each([&](const sim::Body& body) {
      if (const auto* value = profile(body.id);
          body.alive && value && blocks_body_overlap(*value)) {
        entity_index_.insert(body.id.slot, core::aabb_around(body.position, value->radius));
      }
    });
    placement->ready = true;
  }
  return &entity_index_;
}

bool WorldInstance::position_available(core::Vec2 position, double radius, core::EntityId ignore,
                                       const core::QuadTree* index, bool underground_worm) const {
  if (!map_->reachable(position, radius) || map_->mob_blocked(position, radius)) {
    return false;
  }
  const auto overlaps_body = [&](const sim::Body& body) {
    if (body.id == ignore || !body.alive) {
      return false;
    }
    const auto* other = profile(body.id);
    return other && blocks_body_overlap(*other) && mob_underground(body.id) == underground_worm &&
           (!underground_worm || other->mob == Mob::worm) &&
           core::overlaps(position, radius + 0.01, body.position, other->radius);
  };
  if (index) {
    return !index->any(core::aabb_around(position, radius + 0.01), [&](std::size_t slot) {
      const auto* body = store_.find_slot(slot);
      return body && overlaps_body(*body);
    });
  }
  bool available = true;
  store_.for_each([&](const sim::Body& body) { available = available && !overlaps_body(body); });
  return available;
}

std::optional<core::Vec2> WorldInstance::free_near(core::Vec2 position, double radius,
                                                   core::EntityId ignore,
                                                   const core::QuadTree* index,
                                                   bool underground_worm) const {
  if (!position.finite() || !(radius > 0) || !std::isfinite(radius)) {
    return {};
  }
  if (position_available(position, radius, ignore, index, underground_worm)) {
    return position;
  }
  const auto& bounds = map_->bounds();
  const double clearance = std::max(player_radius, radius);
  if (bounds.max_x - bounds.min_x < clearance * 2 || bounds.max_y - bounds.min_y < clearance * 2) {
    return {};
  }
  position.x = std::clamp(position.x, bounds.min_x + clearance, bounds.max_x - clearance);
  position.y = std::clamp(position.y, bounds.min_y + clearance, bounds.max_y - clearance);
  for (unsigned ring = 0; ring <= 16; ++ring) {
    const unsigned count = ring == 0 ? 1 : 16 * ring;
    for (unsigned sample = 0; sample < count; ++sample) {
      const double angle = tau * sample / count;
      const auto candidate =
          position + core::Vec2{std::cos(angle), std::sin(angle)} * (clearance * ring);
      if (position_available(candidate, radius, ignore, index, underground_worm)) {
        return candidate;
      }
    }
  }
  return {};
}

core::EntityId WorldInstance::spawn_mob_near(Mob kind, Rarity rarity, core::Vec2 position,
                                            double radius_scale, core::QuadTree* index) {
  const auto& definition = mob_definition(kind);
  if (!definition.rarities[rarity] || store_.size() >= maximum_entities) {
    return {};
  }
  // Sample once: the collision clearance and the resulting body's radius must
  // describe the same Rock or summoned unit.
  const double radius = sample_mob_radius(kind, rarity, radius_scale);
  const auto point = free_near(position, radius, {}, index, kind == Mob::worm);
  return point ? spawn_mob_with_radius(kind, rarity, *point, radius, index) : core::EntityId{};
}

void WorldInstance::resolve_body_collisions(double dt) {
  // Positions give average travel, while impacts exchange retained velocity.
  // Invert the same .992/ms, 125ms kernel used by update_knockback. Sewers
  // contact tails support this conversion for the steering component too.
  const double exponent = std::log(.992) * dt * 1000;
  const double retained_per_travel = std::exp(exponent) / (.125 * -std::expm1(exponent));
  // Repair external attachment/teleport writes independently of contact response.
  std::vector<core::EntityId> misplaced;
  for (auto& [id, value] : profiles_) {
    if (!solid(value) || value.projectile_attached) {
      continue;
    }
    const auto* body = store_.find(id);
    if (!body || !body->alive) {
      continue;
    }
    // The map is immutable. Stationary bodies with unchanged clearance do not
    // need the same navigation and wall sweeps on every tick.
    if (value.reachable_radius == value.radius && value.reachable_position == body->position) {
      continue;
    }
    if (!map_->reachable(body->position, value.radius)) {
      misplaced.push_back(id);
    } else {
      value.reachable_position = body->position;
      value.reachable_radius = value.radius;
    }
  }
  // Only a repair needs an index of all solids, including bodies excluded
  // from the contact pass below.
  if (!misplaced.empty()) {
    entity_index_.clear();
    for (const auto& [id, value] : profiles_) {
      if (!solid(value)) {
        continue;
      }
      if (const auto* body = store_.find(id); body && body->alive) {
        entity_index_.insert(id.slot, core::aabb_around(body->position, value.radius));
      }
    }
  }
  for (const auto id : misplaced) {
    auto* body = store_.find(id);
    auto* value = profile(id);
    if (!body || !value) continue;
    auto point = free_near(body->position, value->radius, id, &entity_index_,
                           mob_underground(id));
    if (!point && value->reachable_radius >= 0 &&
        map_->reachable(value->reachable_position, value->radius) &&
        !map_->mob_blocked(value->reachable_position, value->radius)) {
      point = value->reachable_position;
    }
    if (!point) {
      // A crowded landing is not a death. Find valid terrain without treating
      // other bodies as walls; leave separation to the contact pass below.
      const core::QuadTree terrain_only(map_->bounds());
      point = free_near(body->position, value->radius, id, &terrain_only,
                        mob_underground(id));
    }
    if (point) {
      value->knockback_displacement += *point - body->position;
      body->position = *point;
      value->reachable_position = *point;
      value->reachable_radius = value->radius;
      entity_index_.update(id.slot, core::aabb_around(*point, value->radius));
    }
  }

  struct ContactBody {
    sim::Body* body;
    EntityProfile* profile;
    core::Vec2 velocity;
    bool dynamic;
    bool underground;
    bool ordinary_flower;
  };
  std::vector<ContactBody> bodies;
  std::vector<std::size_t> body_by_slot(
      profiles_.empty() ? 0 : static_cast<std::size_t>(profiles_.rbegin()->first.slot) + 1);
  bodies.reserve(store_.size());
  entity_index_.clear();
  auto brain = mob_brains_.cbegin();
  for (auto& [id, value] : profiles_) {
    const bool body_solid = solid(value);
    if (!body_solid && !(value.kind == EntityKind::petal && (value.orbit || value.web_flight)) &&
        !(value.kind == EntityKind::projectile && value.lifetime > 0 &&
          !value.native_web && !value.projectile_attached)) continue;
    auto* body = store_.find(id);
    if (!body || !body->alive || value.health <= 0 || value.radius <= 0) {
      continue;
    }
    while (brain != mob_brains_.cend() && brain->first < id) {
      ++brain;
    }
    const auto* state =
        brain != mob_brains_.cend() && brain->first == id ? &brain->second : nullptr;
    if (state && state->hatch_time > 0 && state->hatch_time == elapsed_) {
      continue;
    }
    const bool underground = state ? state->underground : value.mob == Mob::worm;
    if (value.status.burrow_until > elapsed_ ||
        (underground && value.mob != Mob::worm) ||
        (value.kind == EntityKind::player && map_->shortcut(body->position))) continue;
    // Fixed bodies participate in contact response without receiving impulses.
    const bool fixed = value.projectile_attached ||
        (body_solid && (value.map_object != MapObjectKind::none || value.mob == Mob::ant_hole ||
                       value.mob == Mob::rock ||
                       value.mob == Mob::cactus || value.mob == Mob::sponge ||
                       (value.kind == EntityKind::mob && catalog_ &&
                        behavior(value.mob).mechanic("immovable", 0) != 0) ||
                       (value.mob == Mob::worm && !underground)));
    const auto velocity = body_solid
        ? (body->position - value.previous_position - value.knockback_displacement) *
              retained_per_travel +
              value.knockback
        : value.kind == EntityKind::petal && !value.web_flight
            ? value.orbit_velocity * 1000 : value.velocity;
    // Corruption remains active even while its equipped slot is disabled.
    const bool ordinary_flower = value.kind == EntityKind::player &&
        std::ranges::none_of(petal_slots_, [&](const auto& slot) {
          return slot.owner_life == body->life && slot.kind == Petal::corruption;
        });
    body_by_slot[id.slot] = bodies.size() + 1;
    bodies.push_back({body, &value, velocity, !fixed, underground, ordinary_flower});
    entity_index_.insert(id.slot, core::aabb_around(body->position, value.radius));
  }

  // Freeze candidate lists before any correction in this contact pass.
  // Sort the retained slots so each pair is resolved once in ascending order.
  std::vector<std::size_t> pool, offsets{0};
  offsets.reserve(bodies.size() + 1);
  for (std::size_t first = 0; first < bodies.size(); ++first) {
    const auto& entry = bodies[first];
    const auto area = core::aabb_around(entry.body->position, entry.profile->radius);
    (void)entity_index_.any(area, [&](std::size_t slot) {
      const auto second = body_by_slot[slot];
      if (second > first + 1) {
        pool.push_back(second - 1);
      }
      return false;
    });
    std::sort(pool.begin() + static_cast<std::ptrdiff_t>(offsets.back()), pool.end());
    offsets.push_back(pool.size());
  }
  const auto maternal_egg = [&](const ContactBody& egg, const ContactBody& queen) {
    if (egg.profile->mob != Mob::ant_egg) {
      return false;
    }
    const auto brain = mob_brains_.find(egg.body->id);
    return brain != mob_brains_.end() && brain->second.summoner == queen.body->id;
  };
  const auto maternal_fly = [&](const ContactBody& fly, const ContactBody& garbage) {
    if (fly.profile->mob != Mob::fly || garbage.profile->mob != Mob::garbage) {
      return false;
    }
    const auto brain = mob_brains_.find(fly.body->id);
    return brain != mob_brains_.end() && brain->second.summoner == garbage.body->id;
  };
  const auto push = [&](ContactBody& entry, core::Vec2 displacement) {
    if (!entry.dynamic) return;
    auto& body = *entry.body;
    const auto& value = *entry.profile;
    if (value.kind == EntityKind::mob) {
      body.position = map_->resolve_mob_move(body.position, displacement, value.radius);
    } else if (value.kind == EntityKind::player) {
      body.position = map_->resolve_move(body.position, displacement, value.radius);
    } else {
      body.position += displacement;
    }
  };
  const auto impulse = [](ContactBody& entry, core::Vec2 delta) {
    if (!entry.dynamic) return;
    entry.velocity += delta;
    auto& value = *entry.profile;
    if (solid(value)) value.knockback += delta;
    else if (value.kind == EntityKind::petal && !value.web_flight)
      value.orbit_velocity += delta / 1000;
    else value.velocity += delta;
  };
  const auto response_scale = [](const ContactBody& flower, const ContactBody& other) {
    // Reduced Leech-body response is stated by the wiki; 0.25 remains local.
    if (flower.profile->health_owner.valid() && other.profile->kind == EntityKind::player)
      return 0.25;
    return 1.0;
  };
  const auto flower_kick = [&](const ContactBody& flower, const ContactBody& other) {
    if (flower.profile->kind != EntityKind::player) return 0.0;
    // Sewers fits the base kick to 200 units/s and the exported Rubber +1.5
    // to an additive 1500 units/s, independently of the reflection term.
    double kick = 200;
    if (other.profile->kind == EntityKind::player ||
        flower.profile->status.undead(elapsed_) || petals_disabled(flower.body->life)) return kick;
    for (const auto& slot : petal_slots_) {
      // Rubber's collision bonus remains active during its reload.
      if (slot.owner_life != flower.body->life || slot.kind != Petal::rubber ||
          !petal_enabled(slot)) continue;
      if (const auto* rules = definition_for_rarity(slot.kind, slot.rarity)) {
        if (const auto attr = rules->attributes.find("flower_knockback");
            attr != rules->attributes.end()) kick += 1000 * attr->second;
      }
    }
    return kick;
  };
  std::map<core::AccountId, std::vector<core::AccountId>> summon_squads;
  for (std::size_t first = 0; first < bodies.size(); ++first) {
    auto& left = bodies[first];
    for (std::size_t cursor = offsets[first]; cursor < offsets[first + 1]; ++cursor) {
      auto& right = bodies[pool[cursor]];
      auto& a = *left.profile;
      auto& b = *right.profile;
      if (left.underground != right.underground || (!left.dynamic && !right.dynamic)) continue;
      if ((a.kind == EntityKind::mob && a.owner.valid() && right.ordinary_flower) ||
          (b.kind == EntityKind::mob && b.owner.valid() && left.ordinary_flower)) continue;
      // Native en_US/changelog.txt, February 6th 2025: Sandstorms phase
      // through non-flower entities while retaining their contact damage.
      if ((a.mob == Mob::sandstorm && b.kind != EntityKind::player) ||
          (b.mob == Mob::sandstorm && a.kind != EntityKind::player)) continue;
      // Garden-3 Soldier Ants and Ant-Hell Beetles meet their own siblings
      // at the sum of their radii, but cross their owner's flower and petals.
      if (a.owner.valid() && a.owner == b.owner &&
          (a.kind != EntityKind::mob || b.kind != EntityKind::mob)) continue;
      // The native changelog separately exempts other squad members' mobs.
      if (a.kind == EntityKind::mob && b.kind == EntityKind::mob &&
          a.owner.valid() && b.owner.valid() && a.owner != b.owner && squad_handler_) {
        auto [entry, inserted] = summon_squads.try_emplace(a.owner);
        if (inserted) {
          entry->second = external_call([&] { return squad_handler_(a.owner); });
        }
        if (std::ranges::find(entry->second, b.owner) != entry->second.end()) continue;
      }
      // Garden-3 pins flower contacts to holeRadius + flowerRadius. Wild
      // mobs, including the hole's centre-spawned ants, share its allegiance
      // and can cross it; a summoned enemy mob still meets the solid rim.
      if ((a.mob == Mob::ant_hole || b.mob == Mob::ant_hole) &&
          a.kind == EntityKind::mob && b.kind == EntityKind::mob && a.owner == b.owner) continue;
      const auto family_a = a.health_owner.valid() ? a.health_owner : left.body->id;
      const auto family_b = b.health_owner.valid() ? b.health_owner : right.body->id;
      if (family_a == family_b) continue;
      // Effects use the same PvE target gates as the damage pass. Friendly
      // petals must not push another flower or interfere with healing flights.
      const auto hits = [](const EntityProfile& effect, const EntityProfile& target) {
        if (solid(effect)) return false;
        if (effect.hostile) {
          return is_friendly_target_body(target) && target.kind != EntityKind::projectile;
        }
        return effect.owner.valid() && is_hostile_mob_body(target);
      };
      if ((!solid(a) || !solid(b)) && !hits(a, b) && !hits(b, a)) continue;
      if (a.projectile_source == right.body->id || b.projectile_source == left.body->id ||
          a.ignore == right.body->id || b.ignore == left.body->id) continue;
      if (maternal_egg(left, right) || maternal_egg(right, left)) continue;
      // Recorded Flies cross their own living Garbage, while siblings and
      // unrelated Garbage still meet at the sum of their collision radii.
      if (maternal_fly(left, right) || maternal_fly(right, left)) continue;

      // Admit contacts with the wire's binary32 geometry, then respond in f64.
      const float admission_x = static_cast<float>(right.body->position.x) -
                                static_cast<float>(left.body->position.x);
      const float admission_y = static_cast<float>(right.body->position.y) -
                                static_cast<float>(left.body->position.y);
      const float admission_reach = static_cast<float>(a.radius) + static_cast<float>(b.radius);
      if (admission_x * admission_x + admission_y * admission_y >=
          admission_reach * admission_reach) continue;
      const auto delta = right.body->position - left.body->position;
      const double squared = delta.squared_length();
      const double distance = std::sqrt(squared);
      const auto normal = distance >= 2.220446049250313e-16
                              ? delta / distance : core::Vec2{1, 0};
      const double reach = a.radius + b.radius;
      const double overlap = squared < reach * reach ? reach - distance : 0;
      const bool mass_path = left.dynamic && right.dynamic;
      // Radius-squared weighting is consistent with the recorded separation
      // and velocity-change samples (docs/recording/sewers-knockback.md).
      const double effective_a = a.radius * a.radius;
      const double effective_b = b.radius * b.radius;
      const double total = effective_a + effective_b;
      const double weight_a = effective_b / total;
      const double weight_b = effective_a / total;
      // A residual overlap is not an incoming impact. Reflecting a separating
      // pair pulls it back together and repeatedly amplifies Rubber's response
      // as other contacts in a crowd keep the bodies overlapping.
      const double normal_velocity = (left.velocity - right.velocity).dot(normal);
      const double incoming = distance > 0 ? std::max(0.0, normal_velocity) : 0;
      const double response_a = 2 * incoming * (mass_path ? weight_a : 1);
      const double response_b = 2 * incoming * (mass_path ? weight_b : 1);
      const double received_a = response_scale(left, right);
      const double received_b = response_scale(right, left);
      // Both impulses use the pair's velocities before either has been updated.
      // Training targets project petals out without reflecting or zeroing
      // their spring velocity. Petal-Attraction-2's continuous replay reproduces
      // surface circulation and brief lift/recontact with this position-only
      // correction (docs/recording/petal-attraction2.md).
      const bool training_petal =
          (a.map_object == MapObjectKind::target_dummy && b.kind == EntityKind::petal) ||
          (b.map_object == MapObjectKind::target_dummy && a.kind == EntityKind::petal);
      if (!training_petal) {
        impulse(left, normal * (-response_a * received_a));
        impulse(right, normal * (response_b * received_b));
      }
      const auto before_a = left.body->position;
      const auto before_b = right.body->position;
      if (mass_path) {
        push(left, normal * (-overlap * weight_a));
        push(right, normal * (overlap * weight_b));
      } else {
        push(left, normal * -overlap);
        const auto residual = right.body->position - left.body->position;
        const double residual_distance = residual.length();
        if (residual_distance < reach) {
          push(right, core::normalized_or(residual, normal, 0) * (reach - residual_distance));
        }
      }
      // Resting/incoming flower contacts receive the base outward kick. A
      // separating residual overlap only needs the geometric correction.
      if (distance > 0 && normal_velocity >= 0) {
        impulse(left, normal * -flower_kick(left, right));
        impulse(right, normal * flower_kick(right, left));
      }
      if ((a.kind == EntityKind::player && b.kind == EntityKind::mob) ||
          (b.kind == EntityKind::player && a.kind == EntityKind::mob)) {
        const bool first_player = a.kind == EntityKind::player;
        const auto& flower = first_player ? left : right;
        const auto& mob = first_player ? right : left;
        const auto flower_before = first_player ? before_a : before_b;
        const auto mob_before = first_player ? before_b : before_a;
        record("knockback", flower.body->id, flower.body->life, flower.body->position,
               (flower.body->position - flower_before).length(), "mob-contact", mob.body->id);
        record("knockback", mob.body->id, mob.body->life, mob.body->position,
               (mob.body->position - mob_before).length(), "body-contact", flower.body->id,
               flower.profile->owner, flower.body->life);
      }
    }
  }
}

std::uint32_t WorldInstance::flower_appearance(core::LifeId life) const {
  if (const auto* player = players_.find_life(life);
      player && player->phase == sim::PlayerPhase::dead) {
    const auto* flower = profile(player->body);
    return flower ? flower->death_appearance_flags : 0;
  }
  // Frozen f874 -> f633 uses component 1 +12, independently of the loadout
  // descriptors. f633's factories identify these masks (e.g. 4 -> type 17,
  // 16 -> type 43, 16384 -> type 100). See combat-projection.md.
  if (petals_disabled(life)) {
    return 0;
  }
  std::uint32_t flags = 0;
  for (const auto& slot : petal_slots_) {
    if (slot.owner_life != life || !petal_enabled(slot)) {
      continue;
    }
    switch (slot.kind) {
      case Petal::antennae:
        flags |= 4;
        break;
      case Petal::cutter:
        flags |= 8;
        break;
      case Petal::third_eye:
        flags |= 16;
        break;
      case Petal::magic_eye:
        flags |= 128;
        break;
      case Petal::disc:
        flags |= 256;
        break;
      case Petal::corruption:
        flags |= 512;
        break;
      case Petal::mecha_antennae:
        flags |= 16384;
        break;
      case Petal::bandage:
        flags |= 32768;
        break;
      case Petal::pharaoh_crown:
        flags |= 65536;
        break;
      case Petal::goggles:
        flags |= 131072;
        break;
      case Petal::champion_crown:
        flags |= 262144;
        break;
      default:
        break;
    }
  }
  return flags;
}

}  // namespace florr::world
