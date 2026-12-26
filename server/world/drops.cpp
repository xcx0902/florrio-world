#include "world/world_instance.hpp"

#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace florr::world {

void WorldInstance::collect_retryable_rewards(std::set<std::string>& keys) const {
  // Submitted batches stay in the queues until the world consumes their results.
  for (const auto& defeat : pending_mob_defeats_) keys.insert(defeat.key);
  for (const auto& pickup : pending_pickups_) keys.insert(pickup.drop.key);
  // An unconfirmed pickup can also be between attempts, outside the queue.
  for (const auto& drop : drops_) {
    if (drop.pickup_attempted) keys.insert(drop.key);
  }
  for (const auto& [account, player] : players_.records()) {
    if (player.life.valid()) keys.insert(sacrifice_key(player.life));
  }
}

void WorldInstance::finish_rewards() {
  next_defeat_commit_ = 0;
  commit_mob_defeats();
  commit_pickups();
}

void WorldInstance::commit_mob_defeats() {
  if ((!mob_defeat_handler_ && !defeat_batch_) || elapsed_ < next_defeat_commit_) {
    return;
  }
  while (!pending_mob_defeats_.empty()) {
    if (defeat_batch_) {
      if (submitted_defeats_.empty()) {
        const auto count =
            std::min<std::size_t>(limits::maximum_reward_batch, pending_mob_defeats_.size());
        const auto end = pending_mob_defeats_.begin() + static_cast<std::ptrdiff_t>(count);
        submitted_defeats_.assign(pending_mob_defeats_.begin(), end);
      }
      const auto committed = defeat_batch_(submitted_defeats_);
      if (!committed) return;
      const auto count = static_cast<std::ptrdiff_t>(submitted_defeats_.size());
      submitted_defeats_.clear();
      if (!*committed) {
        next_defeat_commit_ = elapsed_ + limits::drop_retry_seconds;
        return;
      }
      pending_mob_defeats_.erase(pending_mob_defeats_.begin(), pending_mob_defeats_.begin() + count);
      continue;
    }
    if (!mob_defeat_handler_(pending_mob_defeats_.front())) {
      next_defeat_commit_ = elapsed_ + limits::drop_retry_seconds;
      return;
    }
    pending_mob_defeats_.pop_front();
  }
}

void WorldInstance::erase_drops(std::span<const core::EntityId> entities) {
  if (entities.empty()) return;
  if (entities.size() == 1) {
    erase_entity(entities.front());
    return;
  }
  // Preserve retirement/free-list order, but compact the dense drop array once.
  for (const auto entity : entities) erase_entity_impl(entity, false);
  std::erase_if(drops_, [&](const auto& drop) { return !profile(drop.entity); });
}

void WorldInstance::update_drops(double dt, const TickTasks& tasks) {
  // Garden/Ant-Hell-2: cards share a birth position, then ease into their
  // polygon. Merge searches are delayed so the initial spread remains visible.
  const double fraction = -std::expm1(-9 * dt);
  tasks.for_each(drops_.size(), 256, [&](std::size_t i) {
    auto& drop = drops_[i];
    auto* body = store_.find(drop.entity);
    if (!body) return;
    drop.destination += body->position - drop.position;
    drop.position = body->position;
    const auto movement = (drop.destination - drop.position) * fraction;
    drop.position = map_->resolve_move(drop.position, movement, 35);
    body->position = drop.position;
  });
  if (catalog_->rift_mode()) return;
  std::vector<core::EntityId> merged;
  std::vector<std::uint8_t> retired;
  std::vector<std::size_t> candidates;
  for (auto target = drops_.rbegin(); target != drops_.rend(); ++target) {
    auto* target_profile = profile(target->entity);
    if ((!retired.empty() && retired[target->entity.slot]) || target->pickup_attempted || !target_profile ||
        target_profile->map_pickup ||
        (target_profile->lifetime > 0 && elapsed_ >= target_profile->lifetime) ||
        elapsed_ < target->next_merge_time) {
      continue;
    }
    target->next_merge_time = elapsed_ + limits::drop_retry_seconds;
    if (retired.empty()) {
      // The contact pass has joined all readers of this phase-local grid.
      snapshot_grid_.clear();
      retired.resize(profiles_.slot_count());
      for (std::uint32_t index = 0; index < drops_.size(); ++index) {
        snapshot_grid_.insert(index, core::aabb_around(drops_[index].position, 0));
      }
    }
    // Vector indices preserve the original oldest-source-first merge order.
    // Include off-map drops too: fixture spawns and external moves may leave them there.
    snapshot_grid_.query(core::aabb_around(target->position, limits::drop_merge_radius), candidates);
    for (const auto index : candidates) {
      const auto& source = drops_[index];
      if (source.owner != target->owner || source.kind != target->kind ||
          source.rarity != target->rarity) continue;
      const auto* source_profile = profile(source.entity);
      if (source.entity == target->entity || retired[source.entity.slot] ||
          source.pickup_attempted || !source_profile || source_profile->map_pickup ||
          (source_profile->lifetime > 0 && elapsed_ >= source_profile->lifetime) ||
          (source.position - target->position).length() > 150 ||
          source.count > std::numeric_limits<std::uint32_t>::max() - target->count) {
        continue;
      }
      target->count += source.count;
      target_profile->drop_count = static_cast<std::uint32_t>(target->count);
      if (target_profile->lifetime > 0) {
        target_profile->lifetime = source_profile->lifetime > 0 ? std::max(target_profile->lifetime,
                                                                           source_profile->lifetime)
                                                                : 0;
      }
      record(event::DropMerged{source.count, target->entity, source.owner, target->key},
             source.entity, {}, target->position);
      retired[source.entity.slot] = 1;
      merged.push_back(source.entity);
    }
  }
  std::sort(merged.begin(), merged.end());
  erase_drops(merged);
}

void WorldInstance::collect_drops() {
  if (drops_.empty()) return;
  struct Collector {
    const sim::PlayerRecord* player;
    core::Vec2 position;
    double radius;
  };
  std::vector<Collector> collectors;
  for (const auto& [account, player] : players_.records()) {
    if (player.phase != sim::PlayerPhase::alive) continue;
    const auto* body = store_.find(player.body);
    if (!body || !body->alive) continue;
    const auto stats = player_stats(player.life);
    const auto radius = combat_rules_.pickup_radius * stats.pickup_multiplier +
                        stats.pickup_bonus + talent_stats(account).pickup;
    collectors.push_back({&player, body->position, radius});
  }
  std::vector<core::EntityId> collected;
  for (auto& drop : drops_) {
    auto* value = profile(drop.entity);
    if (!value) continue;
    const bool reserved = drop.pickup_attempted && reserved_drops_.contains(drop.entity);
    if (value->lifetime > 0 && elapsed_ >= value->lifetime) {
      if (reserved) continue;
      collected.push_back(drop.entity);
      continue;
    }
    if (!value->map_pickup && !pickup_handler_ && !pickup_batch_) continue;
    const auto* owner = drop.owner.valid() ? players_.find_account(drop.owner) : nullptr;
    // Check the retained body each tick, including drops created after the owner died.
    if (owner && owner->phase == sim::PlayerPhase::dead && owner->controller.valid() &&
        !drop.death_pickup_life.valid()) {
      const auto* body = store_.find(owner->body);
      if (body && (body->position - drop.position).squared_length() <=
                      limits::death_pickup_radius * limits::death_pickup_radius) {
        drop.death_pickup_life = owner->life;
        drop.death_pickup_body = owner->body;
        if (!drop.pickup_attempted) value->next_action_time = elapsed_;
      }
    }
    if (reserved || value->next_action_time > elapsed_) continue;
    if (value->map_pickup) {
      for (const auto& [account, player] : players_.records()) {
        const auto* body = store_.find(player.body);
        if (player.phase != sim::PlayerPhase::alive || !body || !body->alive ||
            (body->position - drop.position).length() > player_radius + value->radius) {
          continue;
        }
        pyramid_maps_.insert(account);
        record(event::Pickup{{player.body, account, player.life}, event::Pickup::PyramidMap{}},
               drop.entity, player.life, drop.position);
        collected.push_back(drop.entity);
        break;
      }
      continue;
    }
    const auto reserve = [&](core::AccountId account, core::LifeId life, core::EntityId body) {
      // Preserve eligibility even if the collector leaves during a pending write.
      drop.pickup_attempted = true;
      pending_pickups_.push_back({drop, account, life, body});
      reserved_drops_.insert(drop.entity);
    };
    if (drop.death_pickup_life.valid()) {
      reserve(drop.owner, drop.death_pickup_life, drop.death_pickup_body);
      continue;
    }
    const auto try_pickup = [&](const Collector& collector) {
      const auto delta = collector.position - drop.position;
      if (std::abs(delta.x) > collector.radius || std::abs(delta.y) > collector.radius ||
          delta.length() > collector.radius) return false;
      const auto& player = *collector.player;
      reserve(player.account, player.life, player.body);
      return true;
    };
    if (drop.owner.valid()) {
      const auto found = std::ranges::lower_bound(collectors, drop.owner, {},
          [](const Collector& entry) { return entry.player->account; });
      if (found != collectors.end() && found->player == owner) try_pickup(*found);
    } else {
      // Account ordering arbitrates simultaneous claims on public drops.
      for (const auto& collector : collectors) {
        if (try_pickup(collector)) break;
      }
    }
  }
  erase_drops(collected);
}

void WorldInstance::commit_pickups() {
  std::vector<PickupRequest> requests;
  while (!pending_pickups_.empty()) {
    requests.clear();
    if (!submitted_pickups_) {
      submitted_pickups_ =
          pickup_batch_ ? std::min<std::size_t>(limits::maximum_reward_batch, pending_pickups_.size())
                        : 1;
      requests.reserve(submitted_pickups_);
      for (std::size_t i = 0; i < submitted_pickups_; ++i) {
        const auto& pickup = pending_pickups_[i];
        requests.push_back({pickup.account, &pickup.drop});
      }
    }
    std::optional<std::vector<bool>> results;
    try {
      if (pickup_batch_) {
        results = pickup_batch_(requests);
      } else {
        const auto& request = requests.front();
        results = std::vector<bool>{pickup_handler_(request.account, *request.drop)};
      }
    } catch (const std::exception&) {
      // An unconfirmed transaction must leave the original drop available for retry.
      results.emplace();
    }
    if (!results) break;
    std::vector<core::EntityId> collected;
    collected.reserve(submitted_pickups_);
    for (std::size_t i = 0; i < submitted_pickups_; ++i) {
      const auto& [drop, account, life, body] = pending_pickups_.front();
      if (auto* value = profile(drop.entity)) {
        if (i < results->size() && (*results)[i]) {
          record(event::Pickup{{body, account, life}, event::Pickup::Item{drop.count, drop.key}},
                 drop.entity, life, drop.position);
          if (drop.kind == Petal::sacrifice && drop.rarity >= Rarity::super &&
              !drop.owner.valid()) {
            queue_chat(PetalFoundAnnouncement{drop.kind, drop.rarity, account});
          }
          collected.push_back(drop.entity);
        } else {
          value->next_action_time = elapsed_ + limits::drop_retry_seconds;
          record(event::PickupPending{{body, account, life}}, drop.entity, life, drop.position);
        }
      }
      reserved_drops_.erase(drop.entity);
      pending_pickups_.pop_front();
    }
    erase_drops(collected);
    submitted_pickups_ = 0;
  }
}

core::EntityId WorldInstance::spawn_drop(Petal kind, Rarity rarity, core::Vec2 position,
                                         core::AccountId owner, std::uint64_t count) {
  const auto& definition = petal_definition(kind);
  (void)client_rarity(rarity);
  if (drops_.size() >= maximum_drops || !position.finite() || count == 0 ||
      count > std::numeric_limits<std::uint32_t>::max() ||
      drop_sequence_ == std::numeric_limits<std::uint64_t>::max()) {
    throw std::invalid_argument("Invalid or saturated world drop");
  }
  const auto entity = spawn_entity(EntityKind::drop, definition.name, position, 35, 1, owner);
  auto& value = profiles_.at(entity);
  value.rarity = rarity;
  value.petal = definition.kind;
  value.drop_count = static_cast<std::uint32_t>(count);
  value.lifetime = elapsed_ + mob_drop_lifetime;
  // Ordinary proximity collection waits for the native arrival animation.
  value.next_action_time = elapsed_ + limits::drop_action_cooldown_seconds;
  const auto key =
      drop_epoch_ + ":" + std::to_string(id_.value()) + ":drop:" + std::to_string(++drop_sequence_);
  drops_.push_back({entity, rarity, position, owner, key, kind, count, position,
                    elapsed_ + limits::drop_retry_seconds});
  return entity;
}

void WorldInstance::spread_drops(std::size_t first_drop, core::Vec2 center) {
  if (first_drop >= drops_.size()) return;
  const auto count = drops_.size() - first_drop;
  if (count <= 1) return;
  for (std::size_t index = 0; index < count; ++index) {
    const double angle = tau * static_cast<double>(index) / static_cast<double>(count);
    drops_[first_drop + index].destination =
        map_->resolve_move(center, core::Vec2{std::cos(angle), std::sin(angle)} * 75, 35);
  }
}

core::EntityId WorldInstance::spawn_map_pickup(core::Vec2 position) {
  if ((map_->map_id() != "pyramid" && map_->map_id() != "br/pyramid") ||
      drops_.size() >= maximum_drops ||
      !position.finite() || map_->blocked(position, 35)) {
    throw std::invalid_argument("Invalid Pyramid Map pickup");
  }
  const auto entity = spawn_entity(EntityKind::drop, "Map", position, 35, 1);
  auto& value = profiles_.at(entity);
  value.map_pickup = true;
  value.next_action_time = elapsed_ + limits::drop_action_cooldown_seconds;
  drops_.push_back({entity, Rarity::common, position, {}, "pyramid-map", Petal::none, 1,
                    position, elapsed_ + limits::drop_retry_seconds});
  return entity;
}

}  // namespace florr::world
