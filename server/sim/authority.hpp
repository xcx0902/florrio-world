#pragma once

#include "sim/entity_store.hpp"
#include "sim/player_input.hpp"

#include <functional>
#include <map>
#include <optional>
#include <string_view>
#include <utility>

namespace florr::sim {

enum class ActivateStatus : std::uint8_t {
  activated,
  invalid_identity,
  unknown_body,
  life_mismatch,
  life_owned,
};

using InputStatus = InputApplyStatus;

enum class InputError : std::uint8_t {
  none,
  unauthorized_connection,
  stale_life,
  wrong_world,
  dead,
  non_finite,
  invalid_distance,
};

struct InputResult {
  InputStatus status{InputStatus::rejected};
  InputError error{InputError::none};
  core::Vec2 position;
};

[[nodiscard]] std::string_view input_error_name(InputError error);

// A connection may only move the body its current life
// ticket names. Rebinding the connection to a new life revokes the old ticket,
// so a late/old-life input cannot reach another live body. The full player
// state machine (death choices, reconnect policy, map transfer) builds on
// this contract. This class owns no wire handle and no browser state.
class LifeAuthority {
 public:
  using MovementFilter =
      std::function<core::Vec2(core::EntityId body, core::Vec2 from, core::Vec2 target)>;

  explicit LifeAuthority(EntityStore& store, double max_input_distance = 1e6);

  // The collision filter returns the furthest free point for the body and
  // proposed target. Without map geometry, the target is unobstructed.
  void set_movement_filter(MovementFilter filter) { movement_filter_ = std::move(filter); }

  // Binds one connection to one life/body pair owned by an account. A life can
  // only be controlled by one connection at a time; activating a new life on
  // the same connection revokes the previous ticket.
  [[nodiscard]] ActivateStatus activate(core::AccountId account, core::ConnectionId connection,
                                        core::LifeId life, core::EntityId body);
  // Ends control without killing the body (disconnect or map transfer).
  void release(core::ConnectionId connection);
  // Marks the body dead. Its ticket stays, so late input is rejected as dead
  // rather than silently reaching a successor body.
  bool kill(core::LifeId life);

  // Applies a movement input at a tick boundary. `direction` is a raw direction
  // (not necessarily normalized); `distance` is in simulation units.
  [[nodiscard]] InputResult move(core::ConnectionId connection, core::LifeId life,
                                 core::Vec2 direction, double distance);

  [[nodiscard]] std::optional<core::LifeId> current_life(core::ConnectionId connection) const;
  [[nodiscard]] std::optional<core::EntityId> body_of(core::ConnectionId connection) const;

  struct Ticket {
    core::AccountId account;
    core::LifeId life;
    core::EntityId body;
  };
  [[nodiscard]] const std::map<core::ConnectionId, Ticket>& tickets() const { return tickets_; }

 private:
  EntityStore& store_;
  double max_input_distance_;
  MovementFilter movement_filter_;
  std::map<core::ConnectionId, Ticket> tickets_;
  std::map<core::LifeId, core::ConnectionId> life_owner_;
  std::map<core::LifeId, core::EntityId> life_bodies_;
};

}  // namespace florr::sim
