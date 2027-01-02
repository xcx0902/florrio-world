#pragma once

#include "net/world_transform_decode.hpp"
#include "net/world_view_decode.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace florr::client::net {

struct HomeWorldRadius {
  std::uint8_t flags{};
  float value{};
};

struct HomeWorldTransform {
  WorldTransformState position;
  std::uint32_t map_handle{};
};

struct HomeWorldRegion {
  std::uint32_t map_handle{};
  std::uint16_t resource_kind{65535};
  std::uint32_t seed{};
  std::uint8_t flags{};
};

struct HomeWorldLinkedReferences {
  std::uint32_t parent_handle{};
  std::uint32_t second_handle{};
};

struct HomeWorldShopOffer {
  TypeRarity descriptor;
  std::uint8_t discount{};
};

struct HomeWorldShop {
  std::array<HomeWorldShopOffer, 10> offers{};
  double next_rotation{};
};

struct HomeWorldTime {
  double unix_seconds{};
  double monotonic_milliseconds{};
};

struct HomeWorldSceneFlags {
  std::uint8_t first{};
  std::uint8_t second{};
  std::uint8_t third{};
};

struct HomeWorldEntityCounts {
  std::size_t created{};
  std::size_t changed{};
  std::size_t deleted{};
  std::size_t unknown{};
  std::size_t total{};
};

struct HomeWorldEntity {
  std::uint32_t handle{};
  bool arriving{};
  std::optional<HomeWorldSceneFlags> scene_flags;
  std::optional<HomeWorldRadius> radius;
  std::optional<HomeWorldTransform> transform;
  std::optional<HomeWorldRegion> region;
  std::optional<WorldViewState> view;
  std::optional<HomeWorldLinkedReferences> linked_references;
  bool has_shop{};
  bool has_time{};
  std::optional<std::size_t> view_pool_index;
};

enum class HomeWorldSnapshotStatus {
  complete,
  malformed,
  unexpected_message,
  epoch_mismatch,
  unknown_header,
  unknown_component,
  unsupported_full_component,
  unsupported_component_owner,
  unknown_field,
  unsupported_command,
  reference_limit,
  invalid_reference_index,
};

struct HomeWorldSnapshotResult {
  HomeWorldSnapshotStatus status{HomeWorldSnapshotStatus::complete};
  std::uint32_t entity{};
  std::uint32_t component{};
  std::uint32_t field{};
  std::uint32_t command_tick{};
  std::uint32_t cursor{};
  std::uint32_t bit_cursor{};
  std::uint32_t tick{};
  std::uint32_t acknowledgment{};
  bool applied_entity_block{};

  [[nodiscard]] bool complete() const noexcept {
    return status == HomeWorldSnapshotStatus::complete;
  }
};

struct HomeWorldViewObserver {
  void* context{};
  void (*on_update)(void*, std::uint32_t owner, WorldViewField,
                    const WorldViewState&, WorldViewUpdateMode) noexcept{};
  void (*on_remove)(void*, std::uint32_t owner) noexcept{};

  void update(std::uint32_t owner, WorldViewField field,
              const WorldViewState& state, WorldViewUpdateMode mode) const noexcept {
    if (on_update) on_update(context, owner, field, state, mode);
  }
  void remove(std::uint32_t owner) const noexcept {
    if (on_remove) on_remove(context, owner);
  }
};

struct HomeWorldTransformObserver {
  void* context{};
  void (*on_install)(void*, std::uint32_t owner,
                     std::uint32_t parent) noexcept{};
  void (*on_change)(void*, std::uint32_t owner, WorldTransformField,
                    const WorldTransformState&) noexcept{};
  void (*on_parent)(void*, std::uint32_t owner,
                    std::uint32_t parent) noexcept{};
  void (*on_remove)(void*, std::uint32_t owner) noexcept{};

  void install(std::uint32_t owner, std::uint32_t parent) const noexcept {
    if (on_install) on_install(context, owner, parent);
  }
  void change(std::uint32_t owner, WorldTransformField field,
              const WorldTransformState& state) const noexcept {
    if (on_change) on_change(context, owner, field, state);
  }
  void parent(std::uint32_t owner, std::uint32_t target) const noexcept {
    if (on_parent) on_parent(context, owner, target);
  }
  void remove(std::uint32_t owner) const noexcept {
    if (on_remove) on_remove(context, owner);
  }
};

struct HomeWorldRegionObserver {
  void* context{};
  void (*on_install)(void*, std::uint32_t owner) noexcept{};
  void (*on_change)(void*, std::uint32_t owner,
                    std::uint32_t map_handle, std::uint16_t resource_kind,
                    std::uint32_t seed) noexcept{};
  void (*on_remove)(void*, std::uint32_t owner) noexcept{};

  void install(std::uint32_t owner) const noexcept {
    if (on_install) on_install(context, owner);
  }
  void change(std::uint32_t owner, std::uint32_t map_handle,
              std::uint16_t resource_kind, std::uint32_t seed) const noexcept {
    if (on_change) {
      on_change(context, owner, map_handle, resource_kind, seed);
    }
  }
  void remove(std::uint32_t owner) const noexcept {
    if (on_remove) on_remove(context, owner);
  }
};

struct HomeWorldSnapshotObserver {
  void* context{};
  void (*on_header)(void*, std::uint32_t tick, std::uint32_t acknowledgment){};

  void header(std::uint32_t tick, std::uint32_t acknowledgment) const {
    if (on_header) on_header(context, tick, acknowledgment);
  }
};

// Owns the homepage's decoded snapshot state. Physical socket reconnects do not
// reset this owner; callers reset only when replacing the logical session.
class HomeWorld {
 public:
  void reset(std::uint32_t epoch = 0) noexcept;
  // Attach before consuming snapshots. The observer borrows values only for
  // the synchronous notification; it never receives stored entity pointers.
  void set_view_observer(HomeWorldViewObserver observer) noexcept {
    view_observer_ = observer;
  }
  void set_transform_observer(HomeWorldTransformObserver observer) noexcept {
    transform_observer_ = observer;
  }
  void set_region_observer(HomeWorldRegionObserver observer) noexcept {
    region_observer_ = observer;
  }

  // Takes the complete logical snapshot, including opcode and epoch. Unsupported
  // payloads remain unread; preceding entity/component mutations are retained.
  [[nodiscard]] HomeWorldSnapshotResult apply_snapshot(
      std::span<const std::byte> frame,
      HomeWorldSnapshotObserver observer = {});

  [[nodiscard]] const WorldViewState* first_view() const noexcept;
  [[nodiscard]] std::optional<std::uint32_t> first_view_handle() const noexcept;
  [[nodiscard]] const HomeWorldEntity* resolve(
      std::uint32_t handle) const noexcept;
  [[nodiscard]] std::span<const std::uint32_t> view_handles() const noexcept {
    return view_handles_;
  }
  [[nodiscard]] const HomeWorldShop* shop() const noexcept {
    return shop_owner_ ? &shop_ : nullptr;
  }
  [[nodiscard]] const HomeWorldTime* time() const noexcept {
    return time_owner_ ? &time_ : nullptr;
  }
  [[nodiscard]] std::size_t entity_count() const noexcept {
    return entities_.size();
  }
  [[nodiscard]] HomeWorldEntityCounts debug_entity_counts() const noexcept;
  [[nodiscard]] std::uint32_t epoch() const noexcept { return epoch_; }
  [[nodiscard]] std::uint32_t tick() const noexcept { return tick_; }
  [[nodiscard]] std::uint32_t maximum_tick() const noexcept {
    return maximum_tick_;
  }
  [[nodiscard]] std::uint32_t acknowledgment() const noexcept {
    return acknowledgment_;
  }

 private:
  enum class ReferenceKind {
    transform_map,
    linked_parent,
    linked_second,
    view_follow,
    view_entry,
  };
  struct ReferenceLocation {
    std::uint32_t owner{};
    ReferenceKind kind{};
    std::size_t index{};

    bool operator==(const ReferenceLocation&) const = default;
  };
  struct ReferenceHash {
    std::size_t operator()(const ReferenceLocation& location) const noexcept;
  };
  struct ReferenceTargets {
    std::uint32_t transform_map{};
    std::uint32_t linked_parent{};
    std::uint32_t linked_second{};
    std::uint32_t view_follow{};
    std::vector<std::uint32_t> view_entries;

    [[nodiscard]] std::uint32_t& at(ReferenceLocation location) noexcept;
  };
  struct EntityDecodeContext {
    HomeWorld& world;
    std::uint32_t owner{};
  };

  [[nodiscard]] HomeWorldSnapshotResult read_entity_block(PacketReader& reader);
  [[nodiscard]] HomeWorldSnapshotResult read_record(
      PacketReader& reader, HomeWorldEntity& entity, std::uint8_t header);
  [[nodiscard]] HomeWorldSnapshotStatus ensure_component(
      HomeWorldEntity& entity, std::uint32_t component);
  [[nodiscard]] HomeWorldSnapshotResult read_full(
      PacketReader& reader, HomeWorldEntity& entity);
  [[nodiscard]] HomeWorldSnapshotResult read_sparse(
      PacketReader& reader, HomeWorldEntity& entity);
  void erase(std::uint32_t handle) noexcept;
  void detach_references(std::uint32_t owner) noexcept;
  void detach_reference(
      std::uint32_t target, ReferenceLocation location) noexcept;
  [[nodiscard]] std::uint32_t assign_reference(
      ReferenceLocation location, std::uint32_t target);
  void resize_view_references(std::uint32_t owner, std::size_t count);
  void refresh_references(std::uint32_t target, bool live) noexcept;
  void set_reference_value(
      HomeWorldEntity& entity, ReferenceLocation location,
      std::uint32_t target) noexcept;
  [[nodiscard]] static std::uint32_t& reference_value(
      HomeWorldEntity& entity, ReferenceLocation location) noexcept;
  [[nodiscard]] static WorldViewReferenceObserver reference_observer(
      EntityDecodeContext& context) noexcept;
  [[nodiscard]] static WorldViewObserver update_observer(
      EntityDecodeContext& context) noexcept;
  [[nodiscard]] static WorldTransformObserver transform_observer(
      EntityDecodeContext& context) noexcept;

  std::unordered_map<std::uint16_t, HomeWorldEntity> entities_;
  std::unordered_map<std::uint32_t, ReferenceTargets> reference_targets_;
  std::unordered_map<std::uint32_t,
                     std::unordered_set<ReferenceLocation, ReferenceHash>>
      referencing_;
  std::vector<std::uint32_t> view_handles_;
  HomeWorldViewObserver view_observer_;
  HomeWorldTransformObserver transform_observer_;
  HomeWorldRegionObserver region_observer_;
  HomeWorldShop shop_;
  HomeWorldTime time_;
  std::optional<std::uint32_t> shop_owner_;
  std::optional<std::uint32_t> time_owner_;
  std::uint32_t epoch_{};
  std::uint32_t tick_{};
  std::uint32_t maximum_tick_{};
  std::uint32_t acknowledgment_{};
  HomeWorldEntityCounts entity_counts_{};
};

}  // namespace florr::client::net
