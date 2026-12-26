#include "world/world_instance.hpp"

#include "world/combat_math.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace florr::world {
namespace {

// A defeat can scatter thousands of unrelated stacks in one spatial cell.
// Index by stack identity as well as cell. Bucket collisions only add candidates;
// the exact owner, item and distance checks remain authoritative.
class MergeIndex {
 public:
  explicit MergeIndex(std::span<const DroppedItem> drops)
      : heads_(std::bit_ceil(drops.size()), end), next_(drops.size()) {
    for (std::uint32_t i = 0; i < drops.size(); ++i) {
      const auto& drop = drops[i];
      if (drop.pickup_attempted) continue;
      auto& head = heads_[bucket(drop, cell(drop.position.x), cell(drop.position.y))];
      next_[i] = head;
      head = i;
    }
  }

  template <typename Visit>
  void nearby(const DroppedItem& drop, Visit visit) const {
    // A diameter-wide search touches at most two cells on either axis.
    const auto x0 = cell(drop.position.x - limits::drop_merge_radius);
    const auto x1 = cell(drop.position.x + limits::drop_merge_radius);
    const auto y0 = cell(drop.position.y - limits::drop_merge_radius);
    const auto y1 = cell(drop.position.y + limits::drop_merge_radius);
    std::array bins{bucket(drop, x0, y0), bucket(drop, x1, y0),
                    bucket(drop, x0, y1), bucket(drop, x1, y1)};
    std::sort(bins.begin(), bins.end());
    const auto last = std::unique(bins.begin(), bins.end());
    for (auto bin = bins.begin(); bin != last; ++bin) {
      for (auto i = heads_[*bin]; i != end; i = next_[i]) visit(i);
    }
  }

 private:
  static constexpr auto end = std::numeric_limits<std::uint32_t>::max();
  static std::uint32_t cell(double position) {
    // External moves can put a drop outside the map, including negative cells.
    const auto n = std::floor(position / (3 * limits::drop_merge_radius));
    using Range = std::numeric_limits<std::int32_t>;
    const auto bounded = std::clamp<double>(n, Range::min(), Range::max());
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(bounded));
  }
  std::size_t bucket(const DroppedItem& drop, std::uint32_t x, std::uint32_t y) const {
    const auto owner = drop.owner.value();
    const auto key = owner ^ (owner >> 32) ^ (x * 73856093u) ^ (y * 19349663u) ^
                     (static_cast<unsigned>(drop.kind) * 83492791u) ^
                     (static_cast<unsigned>(drop.rarity) * 2654435761u);
    return key & (heads_.size() - 1);
  }
  std::vector<std::uint32_t> heads_, next_;
};
}  // namespace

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
  // A sweep often claims consecutive drops in creation order. Each callback
  // must see the previous batch retired, but need not recheck every survivor.
  const auto first = std::ranges::find(drops_, entities.front(), &DroppedItem::entity);
  if (static_cast<std::size_t>(drops_.end() - first) >= entities.size() &&
      std::equal(entities.begin(), entities.end(), first,
                 [](auto id, const DroppedItem& drop) { return id == drop.entity; })) {
    drops_.erase(first, first + static_cast<std::ptrdiff_t>(entities.size()));
    return;
  }
  std::erase_if(drops_, [&](const auto& drop) { return !store_.find(drop.entity); });
}

void WorldInstance::update_drops(double dt, const TickTasks& tasks) {
  // Garden/Ant-Hell-2: cards share a birth position, then ease into their
  // polygon. Merge searches are delayed so the initial spread remains visible.
  const double fraction = -std::expm1(-9 * dt);
  using Indices = std::vector<std::size_t>;
  const bool merge = !catalog_->rift_mode();
  const auto due = tasks.collect<Indices>(drops_.size(), 512, [&](std::size_t i, Indices& ready) {
    auto& drop = drops_[i];
    auto* body = store_.find(drop.entity);
    if (!body) return;
    if (merge && !drop.pickup_attempted && elapsed_ >= drop.next_merge_time) ready.push_back(i);
    if (drop.position == drop.destination && body->position == drop.position) return;
    drop.destination += body->position - drop.position;
    drop.position = body->position;
    const auto movement = (drop.destination - drop.position) * fraction;
    drop.position = map_->resolve_move(drop.position, movement, 35);
    body->position = drop.position;
  });
  if (std::ranges::all_of(due, [](const auto& block) { return block.empty(); })) return;
  std::vector<core::EntityId> merged;
  std::vector<std::uint8_t> retired(drops_.size());
  Indices candidates;
  const MergeIndex stacks(drops_);
  const auto eligible = [&](const EntityProfile* value) {
    return value && !value->map_pickup && !(value->lifetime > 0 && elapsed_ >= value->lifetime);
  };
  const auto merge_into = [&](std::size_t index) {
    if (retired[index]) return;
    auto* target = &drops_[index];
    auto* target_profile = profile(target->entity);
    if (!eligible(target_profile)) return;
    target->next_merge_time = elapsed_ + limits::drop_retry_seconds;
    if (target->count == std::numeric_limits<std::uint32_t>::max()) return;
    // A kill can leave many owners' items in one cell. Sort only compatible
    // stacks, retaining oldest-first order for overflow and chained merges.
    candidates.clear();
    stacks.nearby(*target, [&](std::uint32_t i) {
      if (i == index || retired[i]) return;
      const auto& source = drops_[i];
      if (source.owner == target->owner && source.kind == target->kind &&
          source.rarity == target->rarity &&
          (source.position - target->position).length() <= limits::drop_merge_radius) {
        candidates.push_back(i);
      }
    });
    std::sort(candidates.begin(), candidates.end());
    for (const auto i : candidates) {
      const auto& source = drops_[i];
      const auto* source_profile = profile(source.entity);
      if (!eligible(source_profile) ||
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
      retired[i] = 1;
      merged.push_back(source.entity);
    }
  };
  for (auto block = due.rbegin(); block != due.rend(); ++block) {
    for (auto i = block->rbegin(); i != block->rend(); ++i) merge_into(*i);
  }
  std::sort(merged.begin(), merged.end());
  erase_drops(merged);
}

void WorldInstance::collect_drops(const TickTasks& tasks) {
  if (drops_.empty()) return;
  struct Collector {
    const sim::PlayerRecord* player;
    core::Vec2 position;
    double radius;
    bool alive;
  };
  std::vector<Collector> collectors;
  collectors.reserve(players_.records().size());
  for (const auto& [account, player] : players_.records()) {
    const auto* body = store_.find(player.body);
    if (!body) continue;
    if (player.phase == sim::PlayerPhase::dead && player.controller.valid()) {
      collectors.push_back({&player, body->position, 0, false});
      continue;
    }
    if (player.phase != sim::PlayerPhase::alive || !body->alive) continue;
    const auto stats = player_stats(player.life);
    const auto radius = combat_rules_.pickup_radius * stats.pickup_multiplier +
                        stats.pickup_bonus + talent_stats(account).pickup;
    collectors.push_back({&player, body->position, radius, true});
  }
  const bool index_public = collectors.size() >= 16 && drops_.size() >= 32 &&
      std::ranges::any_of(drops_, [](const auto& d) { return !d.owner.valid(); });
  if (index_public) {
    // The contact pass has joined every reader of the previous snapshot.
    snapshot_grid_.clear();
    for (std::uint32_t i = 0; i < collectors.size(); ++i) {
      if (!collectors[i].alive) continue;
      snapshot_grid_.insert(i, core::aabb_around(collectors[i].position, collectors[i].radius));
    }
  }
  struct Claim {
    std::size_t index;
    EntityProfile* value;  // Null for expiration.
    const sim::PlayerRecord* player;  // Null for a retained death pickup.
  };
  using Claims = std::vector<Claim>;
  const auto blocks = tasks.collect<Claims>(drops_.size(), 512, [&](std::size_t i, Claims& claims) {
    auto& drop = drops_[i];
    auto* value = profile(drop.entity);
    if (!value) return;
    if (value->lifetime > 0 && elapsed_ >= value->lifetime) {
      if (!value->pickup_reserved) claims.push_back({i, nullptr, nullptr});
      return;
    }
    if (!value->map_pickup && !pickup_handler_ && !pickup_batch_) return;
    const Collector* owner{};
    if (drop.owner.valid() && !drop.death_pickup_life.valid()) {
      const auto found = std::ranges::lower_bound(collectors, drop.owner, {},
          [](const Collector& entry) { return entry.player->account; });
      if (found == collectors.end() || found->player->account != drop.owner) return;
      owner = &*found;
      // A private drop may arrive after death or while a write is pending.
      if (!owner->alive && (owner->position - drop.position).squared_length() <=
                              limits::death_pickup_radius * limits::death_pickup_radius) {
        drop.death_pickup_life = owner->player->life;
        drop.death_pickup_body = owner->player->body;
        if (!drop.pickup_attempted) value->next_action_time = elapsed_;
      }
    }
    if (value->pickup_reserved || value->next_action_time > elapsed_) return;
    if (value->map_pickup) {
      for (const auto& collector : collectors) {
        if (!collector.alive ||
            (collector.position - drop.position).length() > player_radius + value->radius) {
          continue;
        }
        claims.push_back({i, value, collector.player});
        break;
      }
      return;
    }
    if (drop.death_pickup_life.valid()) {
      claims.push_back({i, value, nullptr});
      return;
    }
    const auto in_range = [&](const Collector& collector) {
      const auto delta = collector.position - drop.position;
      return collector.alive && std::abs(delta.x) <= collector.radius &&
             std::abs(delta.y) <= collector.radius &&
             delta.length() <= collector.radius;
    };
    const sim::PlayerRecord* winner{};
    if (owner) {
      if (in_range(*owner)) winner = owner->player;
    } else if (index_public) {
      // Grid traversal is unordered; the first account in registry order wins.
      auto best = collectors.size();
      snapshot_grid_.for_each(core::aabb_around(drop.position, 0), [&](std::uint32_t index) {
        if (index < best && in_range(collectors[index])) best = index;
      });
      if (best < collectors.size()) winner = collectors[best].player;
    } else {
      const auto found = std::ranges::find_if(collectors, in_range);
      if (found != collectors.end()) winner = found->player;
    }
    if (winner) claims.push_back({i, value, winner});
  });
  std::vector<core::EntityId> collected;
  for (const auto& block : blocks) {
    for (const auto& [index, value, player] : block) {
      auto& drop = drops_[index];
      if (value && value->map_pickup) {
        pyramid_maps_.insert(player->account);
        record(event::Pickup{{player->body, player->account, player->life}, event::Pickup::PyramidMap{}},
               drop.entity, player->life, drop.position);
      } else if (value) {
        drop.pickup_attempted = true;
        pending_pickups_.push_back({drop, player ? player->account : drop.owner,
                                    player ? player->life : drop.death_pickup_life,
                                    player ? player->body : drop.death_pickup_body});
        value->pickup_reserved = true;
        continue;
      }
      collected.push_back(drop.entity);
    }
  }
  erase_drops(collected);
}

void WorldInstance::commit_pickups() {
  std::vector<PickupRequest> requests;
  std::vector<core::EntityId> collected;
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
    collected.clear();
    collected.reserve(submitted_pickups_);
    for (std::size_t i = 0; i < submitted_pickups_; ++i) {
      const auto& [drop, account, life, body] = pending_pickups_.front();
      if (auto* value = profile(drop.entity)) {
        value->pickup_reserved = false;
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
