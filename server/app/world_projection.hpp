#pragma once

#include "app/session.hpp"
#include "world/world_snapshot.hpp"

namespace florr::app {

inline world::WorldRead published_world(const LogicalSession& state) {
  return {state.world, state.publication_snapshot};
}

inline core::Vec2 world_interest_extents(const LogicalSession& state) {
  const auto stats = published_world(state)->player_stats(state.life);
  const auto* player = published_world(state)->players().find_life(state.life);
  // Match the publication AOI, including motion and entity-radius padding.
  return world::player_view_extents(stats.vision_delta, player ? player->camera_zoom : 1.0) +
         core::Vec2{128, 128};
}

// Event pointers borrow the same immutable publication as PublishViews.
struct PublishEvents {
  using List = std::vector<const world::WorldEvent*>;
  PublishEvents(world::WorldRead world, std::uint64_t floor);
  [[nodiscard]] std::span<const world::WorldEvent* const> after(
      const List& events, std::uint64_t cursor) const;
  [[nodiscard]] const world::WorldEvent* drop_after(core::EntityId id, std::uint64_t cursor) const;
  std::uint64_t floor;
  List feedback, effects, drops;
};

// Each worker extends its own cache. Crowded maps share immutable flower
// views and the classification of events since the oldest admitted cursor.
class PublishViews {
 public:
  explicit PublishViews(world::WorldRead world) : world_(world) {}
  explicit PublishViews(const world::WorldInstance& world) : world_(&world) {}

  // The seed cache must outlive all of its workers.
  PublishViews for_worker() const {
    PublishViews worker(world_);
    worker.slots_ = slots_;
    worker.events_ = events_;
    return worker;
  }

  const PublishEvents& events(std::uint64_t cursor) {
    if (!events_ || cursor < events_->floor) {
      events_ = std::make_shared<PublishEvents>(world_, cursor);
    }
    return *events_;
  }

  const world::WorldEntityView* find(core::EntityId id) {
    if (world_.frozen()) return world_.frozen_view(id);
    if (id.slot >= slots_.size()) {
      slots_.resize(id.slot + 1);
    }
    auto& slot = slots_[id.slot];
    if (slot && slot->id == id) {
      return slot;
    }
    auto value = world_.view(id);
    if (!value) {
      return nullptr;
    }
    slot = &entities_.emplace_back(std::move(*value));
    return slot;
  }

 private:
  world::WorldRead world_;
  std::shared_ptr<const PublishEvents> events_;
  std::deque<world::WorldEntityView> entities_;
  std::vector<const world::WorldEntityView*> slots_;
};

inline constexpr std::uint32_t region_handle = 32771;
inline constexpr std::uint32_t view_handle = 32770;
// Field 89 bit 2 is the original client's start-page gate: with this bit set
// and no local player entity the title screen reaches status 0 and draws the
// Ready button. Clearing it enters the world. This is an observed consumer
// state, not a value the host writes into browser memory.
inline constexpr std::uint8_t ready_view_flags = 4;

std::uint16_t wire_angle(const world::WorldEntityView& entity);
Bytes world_clock_record();
void append_shop_projection(LogicalSession& state, std::vector<Bytes>& records, bool force = false);
void append_pyramid_map_command(LogicalSession& state, std::vector<Bytes>& commands,
                                bool force = false);
void append_transfer_motion(LogicalSession& state, double seconds, std::vector<Bytes>& records);
std::vector<Bytes> start_page_records(LogicalSession& state);
void recycle_wire_handles(LogicalSession& state, std::span<const std::uint32_t> deleted);
void clear_petal_slots(LogicalSession& state, std::vector<std::uint32_t>& deleted);
std::vector<Bytes> world_baseline_records(LogicalSession& state, PhaseDurations& phases,
                                          bool include_region, PublishViews& views);
std::vector<Bytes> world_delta_records(LogicalSession& state, PhaseDurations& phases,
                                       PublishViews& views, std::vector<Bytes>& commands);

void clear_entity_cache(LogicalSession& state);
void collect_region_deletions(LogicalSession& state, std::vector<std::uint32_t>& deleted);
std::uint32_t next_player_handle(std::uint32_t handle);

}  // namespace florr::app
