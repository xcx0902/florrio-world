#pragma once

#include "sim/authority.hpp"
#include "sim/entity_store.hpp"
#include "sim/player_input.hpp"

#include <cstdint>
#include <map>
#include <optional>
#include <utility>

namespace florr::sim {

enum class PlayerPhase : std::uint8_t { none, alive, dead, departed };
enum class LeaveKind : std::uint8_t { voluntary, disconnected, expired, transfer };
enum class PlayerError : std::uint8_t {
  none,
  invalid_identity,
  unknown_life,
  already_dead,
  not_alive,
  unknown_body,
  unauthorized_connection,
  stale_life,
  not_dead,
  invalid_spawn,
  unknown_account,
};

struct PlayerRecord {
  core::AccountId account;
  core::ConnectionId controller;
  core::LifeId life;
  core::EntityId body;
  PlayerPhase phase{PlayerPhase::none};
  std::uint64_t lifeEpoch{};  // increments on every spawn/respawn
  std::uint32_t lastInputSequence{};
  bool attack{};
  bool defend{};
  double aimAngle{};
  double aimDistance{};
  double orbit_speed_control{1};  // Accepted input's 30%..100% rotation multiplier.
  double camera_zoom{1};  // Native renderer's user zoom, before server vision scale.
};

struct JoinResult {
  bool ok{};
  bool rebound{};
  PlayerPhase phase{PlayerPhase::none};
  core::LifeId life;
  core::EntityId body;
  PlayerError reason{PlayerError::none};
};

struct RespawnResult {
  bool ok{};
  PlayerPhase phase{PlayerPhase::none};
  core::LifeId life;
  core::EntityId body;
  PlayerError reason{PlayerError::none};
};

struct DeathResult {
  bool ok{};
  core::LifeId life;
  core::LifeId successor;
  core::EntityId body;
  PlayerError reason{PlayerError::none};
};

struct LeaveResult {
  bool ok{};
  bool bodyRemoved{};
  PlayerPhase phase{PlayerPhase::none};
  PlayerError reason{PlayerError::none};
};

// Player life/control state machine. It owns no wire handle and no browser
// state. The world instance supplies spawn positions and calls it only at tick
// boundaries.
//
//   none --join--> alive --kill--> dead --respawn--> alive (new LifeId)
//     ^              |                 |
//     |              +--disconnect--> alive (no controller; reconnect rebinds)
//     +-------------- +--voluntary/expired--> departed
class PlayerRegistry {
 public:
  PlayerRegistry(EntityStore& store, LifeAuthority& authority, core::WorldInstanceId world,
                 core::IdSequence<core::LifeTag>& lives);

  [[nodiscard]] JoinResult join(core::AccountId account, core::ConnectionId connection,
                                core::Vec2 spawn);
  // Applies the latest command-65 snapshot. Only the controller of the named
  // life may change attack/defend or movement. `dt` is bounded by the caller.
  [[nodiscard]] InputApplyStatus apply_input(core::ConnectionId connection, core::LifeId life,
                                             const PlayerInput& input, double dt,
                                             double max_speed, double full_scale,
                                             double stop_threshold);
  // Input is a held relative movement vector. The native writer sends changes,
  // so ticks without a new reliable record must continue the accepted input.
  [[nodiscard]] InputApplyStatus continue_input(core::ConnectionId connection, core::LifeId life,
                                                double dt, double max_speed, double full_scale,
                                                double stop_threshold);
  [[nodiscard]] DeathResult kill(core::LifeId life);
  [[nodiscard]] RespawnResult respawn(core::ConnectionId connection, core::LifeId life,
                                      core::Vec2 spawn);
  [[nodiscard]] LeaveResult leave(core::ConnectionId connection, LeaveKind kind);
  // Session expiry removes the body through the same world tick as any other
  // leave. It releases any stale control ticket first.
  [[nodiscard]] LeaveResult expire(core::AccountId account);
  [[nodiscard]] bool relocate(core::LifeId life, core::Vec2 position);

  [[nodiscard]] const PlayerRecord* find_account(core::AccountId account) const;
  [[nodiscard]] const PlayerRecord* find_connection(core::ConnectionId connection) const;
  [[nodiscard]] const PlayerRecord* find_life(core::LifeId life) const;
  [[nodiscard]] const std::map<core::AccountId, PlayerRecord>& records() const { return records_; }
  // Includes dead and disconnected players until their life is released.
  template <typename Visitor>
  void for_each_present(Visitor&& visit) const {
    for (const auto& [life, account] : life_accounts_) {
      visit(records_.at(account));
    }
  }
  [[nodiscard]] std::size_t live_count() const;

 private:
  LeaveResult release_player(PlayerRecord& record, LeaveKind kind);
  InputApplyStatus advance_player(const PlayerRecord& record, double dt, double max_speed,
                                  double full_scale, double stop_threshold);
  [[nodiscard]] PlayerRecord* find_account_mut(core::AccountId account);
  [[nodiscard]] PlayerRecord* find_connection_mut(core::ConnectionId connection);
  [[nodiscard]] PlayerRecord* find_life_mut(core::LifeId life);
  void bind_controller(PlayerRecord& record, core::ConnectionId connection);
  [[nodiscard]] core::EntityId spawn_body(PlayerRecord& record, core::Vec2 spawn);

  EntityStore& store_;
  LifeAuthority& authority_;
  core::IdSequence<core::LifeTag>& lives_;
  std::map<core::AccountId, PlayerRecord> records_;
  std::map<core::ConnectionId, core::AccountId> connections_;
  std::map<core::LifeId, core::AccountId> life_accounts_;
};

}  // namespace florr::sim
