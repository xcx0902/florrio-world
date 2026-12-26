#pragma once

#include "world/world_instance.hpp"

namespace florr::world {

struct SnapshotInterest {
  core::AccountId account;
  core::Vec2 center, half_extents;
  std::vector<core::EntityId> ids;
};
struct SnapshotSelection {
  // Complete render/reference closure for this publication, including retained
  // animation targets. Selected snapshots accept only their frozen observer AOIs.
  std::vector<core::EntityId> render;
  std::vector<SnapshotInterest> interests;
};

// A publication owns its values and its map resource. No simulation registry,
// profile pointer, lazy cache or event iterator crosses this boundary.
class WorldSnapshot {
 public:
  explicit WorldSnapshot(const WorldInstance& world, std::uint64_t event_floor,
                          std::optional<SnapshotSelection> selection = std::nullopt,
                          const TickTasks& tasks = {});
  [[nodiscard]] const WorldEntityView* find_view(core::EntityId id) const;
  [[nodiscard]] const sim::Body* find_body(core::EntityId id) const;
  [[nodiscard]] const sim::PlayerRecord* find_account(core::AccountId id) const;
  [[nodiscard]] const sim::PlayerRecord* find_life(core::LifeId id) const;
  [[nodiscard]] std::vector<core::EntityId> interest_ids(core::Vec2 center,
                                                       core::Vec2 half_extents) const;
  [[nodiscard]] std::vector<core::EntityId> observer_interest(core::AccountId account,
      core::Vec2 center, core::Vec2 half_extents) const;
  [[nodiscard]] bool illuminated(core::EntityId id) const;
  [[nodiscard]] std::size_t owned_bytes() const;
  [[nodiscard]] std::size_t entity_count() const { return entities_.size(); }
  [[nodiscard]] std::size_t view_count() const { return view_count_; }

 private:
  friend class WorldRead;
  static constexpr std::size_t block_size = 256;
  struct ViewBlock {
    std::vector<WorldEntityView> values;
    std::size_t name_bytes{};
  };
  struct Entity {
    sim::Body body;
    double display_radius{};
    core::EntityId leader, attachment, owner;
    bool segment{}, illuminated{};
    std::uint32_t view{};
  };
  struct Player {
    sim::PlayerRecord record;
    PlayerStats stats;
    TalentEffects effects;
    std::shared_ptr<const TalentSet> talents;
    std::optional<Loadout> loadout;
    std::array<PetalSlotStatus, active_loadout_slots> slots;
    std::optional<WorldEntityView> npc;
    // Only flower profiles are needed by death-source projection.
    std::optional<EntityProfile> death;
    bool pyramid_map{};
  };
  [[nodiscard]] const Entity* entity(core::EntityId id) const;
  [[nodiscard]] const Player* player(core::AccountId id) const;
  [[nodiscard]] const Player* player(core::LifeId id) const;
  std::shared_ptr<const GardenMap> map_;
  core::WorldInstanceId id_;
  std::uint64_t tick_{}, revision_{}, cursor_{};
  double elapsed_{};
  bool changing_{};
  bool selected_{};
  std::vector<Entity> entities_;
  std::vector<ViewBlock> views_;
  std::size_t view_count_{};
  std::vector<std::uint32_t> slots_;
  core::SnapshotGrid grid_;
  std::map<core::AccountId, Player> players_;
  std::map<core::LifeId, core::AccountId> lives_;
  std::deque<WorldEvent> events_;
  std::map<core::AccountId, SnapshotInterest> interests_;
  HelScoreboard hel_scoreboard_;
};

// The live adapter preserves synchronous tools/tests. Frozen publication uses
// exactly the same projection code, with no fallback reads from live authority.
class WorldRead {
 public:
  WorldRead(const WorldInstance* live, const WorldSnapshot* frozen = nullptr)
      : live_(live), frozen_(frozen) {}
  explicit operator bool() const { return live_ != nullptr; }
  const WorldRead* operator->() const { return this; }
  const WorldRead& operator*() const { return *this; }
  [[nodiscard]] bool frozen() const { return frozen_ != nullptr; }
  [[nodiscard]] core::WorldInstanceId id() const { return frozen_ ? frozen_->id_ : live_->id(); }
  [[nodiscard]] const GardenMap& map() const { return frozen_ ? *frozen_->map_ : live_->map(); }
  [[nodiscard]] std::uint64_t tick() const { return frozen_ ? frozen_->tick_ : live_->tick(); }
  [[nodiscard]] std::uint64_t map_revision() const {
    return frozen_ ? frozen_->revision_ : live_->map_revision();
  }
  [[nodiscard]] double elapsed() const { return frozen_ ? frozen_->elapsed_ : live_->elapsed(); }
  [[nodiscard]] bool pyramid_changing() const {
    return frozen_ ? frozen_->changing_ : live_->pyramid_changing();
  }
  [[nodiscard]] core::Vec2 spawn_point() const { return map().spawn_point(); }
  [[nodiscard]] std::uint64_t event_cursor() const {
    return frozen_ ? frozen_->cursor_ : live_->event_cursor();
  }
  [[nodiscard]] const std::deque<WorldEvent>& events() const {
    return frozen_ ? frozen_->events_ : live_->events();
  }
  [[nodiscard]] std::deque<WorldEvent>::const_iterator events_after(std::uint64_t cursor) const;
  [[nodiscard]] std::optional<WorldEntityView> view(core::EntityId id) const;
  [[nodiscard]] const WorldEntityView* frozen_view(core::EntityId id) const {
    return frozen_ ? frozen_->find_view(id) : nullptr;
  }
  [[nodiscard]] std::vector<core::EntityId> interest_ids(core::Vec2 center,
                                                       core::Vec2 extents) const {
    return frozen_ ? frozen_->interest_ids(center, extents) : live_->interest_ids(center, extents);
  }
  [[nodiscard]] std::vector<core::EntityId> observer_interest(core::AccountId account,
      core::Vec2 center, core::Vec2 extents) const {
    return frozen_ ? frozen_->observer_interest(account, center, extents)
                   : live_->interest_ids(center, extents);
  }
  [[nodiscard]] bool illuminated(const WorldEntityView& value) const {
    return frozen_ ? frozen_->illuminated(value.id)
                   : live_->pyramid_illuminated(value.position, value.radius);
  }
  [[nodiscard]] const Loadout* loadout(core::AccountId account) const;
  [[nodiscard]] const TalentSet& player_talents(core::AccountId account) const;
  [[nodiscard]] TalentEffects talent_stats(core::AccountId account) const;
  [[nodiscard]] PlayerStats player_stats(core::LifeId life) const;
  [[nodiscard]] bool pyramid_has_map(core::AccountId account) const;
  [[nodiscard]] HelScoreboard hel_scoreboard() const {
    return frozen_ ? frozen_->hel_scoreboard_ : live_->hel_scoreboard();
  }
  [[nodiscard]] std::array<PetalSlotStatus, active_loadout_slots>
  petal_slot_status(core::LifeId life) const;
  [[nodiscard]] std::optional<WorldEntityView> nearby_npc(core::AccountId account) const;
  [[nodiscard]] const EntityProfile* profile(core::EntityId id) const;
  struct Players {
    const WorldInstance* live;
    const WorldSnapshot* frozen;
    const sim::PlayerRecord* find_account(core::AccountId id) const {
      return frozen ? frozen->find_account(id) : live->players().find_account(id);
    }
    const sim::PlayerRecord* find_life(core::LifeId id) const {
      return frozen ? frozen->find_life(id) : live->players().find_life(id);
    }
  };
  struct Bodies {
    const WorldInstance* live;
    const WorldSnapshot* frozen;
    const sim::Body* find(core::EntityId id) const {
      return frozen ? frozen->find_body(id) : live->bodies().find(id);
    }
  };
  [[nodiscard]] Players players() const { return {live_, frozen_}; }
  [[nodiscard]] Bodies bodies() const { return {live_, frozen_}; }

 private:
  const WorldInstance* live_;
  const WorldSnapshot* frozen_;
};

}  // namespace florr::world
