#include "sim/player_session.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace florr::sim {
namespace {
constexpr double maximum_tick_seconds = 1.0;
}  // namespace

PlayerRegistry::PlayerRegistry(EntityStore& store, LifeAuthority& authority,
                               core::WorldInstanceId world, core::IdSequence<core::LifeTag>& lives)
    : store_(store), authority_(authority), world_(world), lives_(lives) {
  if (!world_.valid()) {
    throw std::invalid_argument("PlayerRegistry requires a world instance");
  }
}

core::EntityId PlayerRegistry::spawn_body(PlayerRecord& record, core::Vec2 spawn) {
  if (!spawn.finite()) {
    throw std::invalid_argument("Player spawn must be finite");
  }
  life_accounts_.erase(record.life);
  record.life = lives_.next();
  record.body = store_.insert(record.life, spawn);
  record.phase = PlayerPhase::alive;
  record.lastInputSequence = 0;
  record.orbit_speed_control = 1;
  ++record.lifeEpoch;
  life_accounts_[record.life] = record.account;
  return record.body;
}

void PlayerRegistry::bind_controller(PlayerRecord& record, core::ConnectionId connection) {
  if (record.controller != connection) {
    record.lastInputSequence = 0;
    record.aimDistance = 0;
    record.attack = false;
    record.defend = false;
    record.orbit_speed_control = 1;
  }
  if (record.controller.valid() && !(record.controller == connection)) {
    authority_.release(record.controller);
    connections_.erase(record.controller);
  }
  record.controller = connection;
  if (connection.valid()) {
    const auto activated =
        authority_.activate(record.account, connection, record.life, record.body);
    if (activated != ActivateStatus::activated) {
      throw std::logic_error("Player control activation failed after a valid spawn");
    }
    connections_[connection] = record.account;
  }
}

JoinResult PlayerRegistry::join(core::AccountId account, core::ConnectionId connection,
                                core::Vec2 spawn) {
  if (!account.valid() || !connection.valid()) {
    return {false, false, PlayerPhase::none, {}, {}, "invalid-identity"};
  }
  if (auto* existing = find_account_mut(account)) {
    if (existing->phase == PlayerPhase::departed) {
      existing->phase = PlayerPhase::none;
      (void)spawn_body(*existing, spawn);
      bind_controller(*existing, connection);
      return {true, false, existing->phase, existing->life, existing->body, {}};
    }
    const bool rebound = existing->controller != connection;
    bind_controller(*existing, connection);
    return {true, rebound, existing->phase, existing->life, existing->body, {}};
  }
  auto& record = records_[account];
  record.account = account;
  (void)spawn_body(record, spawn);
  bind_controller(record, connection);
  return {true, false, record.phase, record.life, record.body, {}};
}

InputApplyStatus PlayerRegistry::apply_input(core::ConnectionId connection, core::LifeId life,
                                             const PlayerInput& input, double dt, double max_speed,
                                             double full_scale, double stop_threshold) {
  auto* record = find_connection_mut(connection);
  if (record == nullptr) {
    return InputApplyStatus::rejected;
  }
  if (record->life != life) {
    return InputApplyStatus::rejected;
  }
  if (record->phase != PlayerPhase::alive) {
    return InputApplyStatus::rejected;
  }
  if (!input.finite() || !(dt > 0) || dt > maximum_tick_seconds || !(max_speed > 0) ||
      !(full_scale > 0) || !(stop_threshold >= 0)) {
    return InputApplyStatus::rejected;
  }
  if (input.sequence <= record->lastInputSequence) {
    // A reliable retransmission or a delayed older record must not move the
    // current life a second time.
    return InputApplyStatus::rejected;
  }
  record->lastInputSequence = input.sequence;
  record->attack = input.attack();
  record->defend = input.defend();
  record->aimAngle = input.angle;
  record->aimDistance = input.distance;
  record->orbit_speed_control = input.orbit_speed_multiplier();
  return continue_input(connection, life, dt, max_speed, full_scale, stop_threshold);
}

InputApplyStatus PlayerRegistry::continue_input(core::ConnectionId connection, core::LifeId life,
                                                 double dt, double max_speed, double full_scale,
                                                 double stop_threshold) {
  const auto* record = find_connection(connection);
  if (!record || record->life != life || record->phase != PlayerPhase::alive ||
      !record->lastInputSequence || !(dt > 0) || dt > maximum_tick_seconds ||
      !(max_speed > 0) || !(full_scale > 0) || !(stop_threshold >= 0)) {
    return InputApplyStatus::rejected;
  }
  if (record->aimDistance <= stop_threshold) {
    return InputApplyStatus::stopped;
  }
  // Frozen f1937 scales movement by clamp(pointerDistance / 100, 0, 1).
  // The target distance is a speed control, so a near pointer must slow down
  // across the whole final 100 units rather than move at full speed until one tick away.
  const double strength = std::clamp(record->aimDistance / full_scale, 0.0, 1.0);
  const double distance = std::min(max_speed * dt * strength, record->aimDistance);
  if (!(distance > 0)) {
    return InputApplyStatus::stopped;
  }
  const auto direction = core::Vec2{std::cos(record->aimAngle), std::sin(record->aimAngle)};
  const auto result = authority_.move(connection, life, direction, distance);
  switch (result.status) {
    case InputStatus::applied:
      return InputApplyStatus::applied;
    case InputStatus::stopped:
      return InputApplyStatus::stopped;
    case InputStatus::rejected:
      return InputApplyStatus::rejected;
  }
  return InputApplyStatus::rejected;
}

DeathResult PlayerRegistry::kill(core::LifeId life) {
  auto* record = find_life_mut(life);
  if (record == nullptr) {
    return {false, life, {}, {}, "unknown-life"};
  }
  if (record->phase == PlayerPhase::dead) {
    return {false, life, {}, record->body, "already-dead"};
  }
  if (record->phase != PlayerPhase::alive) {
    return {false, life, {}, record->body, "not-alive"};
  }
  if (!authority_.kill(life)) {
    return {false, life, {}, record->body, "unknown-body"};
  }
  record->phase = PlayerPhase::dead;
  record->attack = false;
  record->defend = false;
  ++record->lifeEpoch;
  return {true, life, {}, record->body, {}};
}

RespawnResult PlayerRegistry::respawn(core::ConnectionId connection, core::LifeId life,
                                      core::Vec2 spawn) {
  auto* record = find_connection_mut(connection);
  if (record == nullptr) {
    return {false, PlayerPhase::none, {}, {}, "unauthorized-connection"};
  }
  if (record->life != life) {
    return {false, record->phase, record->life, record->body, "stale-life"};
  }
  if (record->phase != PlayerPhase::dead) {
    return {false, record->phase, record->life, record->body, "not-dead"};
  }
  if (!spawn.finite()) {
    return {false, record->phase, record->life, record->body, "invalid-spawn"};
  }
  authority_.release(connection);
  connections_.erase(connection);
  if (record->body.valid()) {
    store_.erase(record->body);
  }
  (void)spawn_body(*record, spawn);
  bind_controller(*record, connection);
  return {true, record->phase, record->life, record->body, {}};
}

LeaveResult PlayerRegistry::leave(core::ConnectionId connection, LeaveKind kind) {
  auto* record = find_connection_mut(connection);
  if (record == nullptr) {
    return {false, false, PlayerPhase::none, "unauthorized-connection"};
  }
  record->attack = false;
  record->defend = false;
  record->controller = {};
  connections_.erase(connection);
  authority_.release(connection);
  if (kind == LeaveKind::disconnected) {
    return {true, false, record->phase, {}};
  }
  if (record->body.valid() && store_.find(record->body) != nullptr) {
    store_.erase(record->body);
  }
  life_accounts_.erase(record->life);
  record->phase = PlayerPhase::departed;
  record->life = {};
  record->body = {};
  return {true, true, record->phase, {}};
}

LeaveResult PlayerRegistry::expire(core::AccountId account) {
  auto* record = find_account_mut(account);
  if (record == nullptr) {
    return {false, false, PlayerPhase::none, "unknown-account"};
  }
  if (record->controller.valid()) {
    connections_.erase(record->controller);
    authority_.release(record->controller);
  }
  record->controller = {};
  if (record->body.valid() && store_.find(record->body) != nullptr) {
    store_.erase(record->body);
  }
  life_accounts_.erase(record->life);
  record->phase = PlayerPhase::departed;
  record->life = {};
  record->body = {};
  record->attack = false;
  record->defend = false;
  return {true, true, record->phase, {}};
}

JoinResult PlayerRegistry::reattach(core::AccountId account, core::ConnectionId connection) {
  auto* record = find_account_mut(account);
  if (record == nullptr) {
    return {false, false, PlayerPhase::none, {}, {}, "unknown-account"};
  }
  if (!connection.valid()) {
    return {false, false, record->phase, record->life, record->body, "invalid-identity"};
  }
  const bool rebound = record->controller != connection;
  bind_controller(*record, connection);
  return {true, rebound, record->phase, record->life, record->body, {}};
}

const PlayerRecord* PlayerRegistry::find_account(core::AccountId account) const {
  const auto found = records_.find(account);
  return found == records_.end() ? nullptr : &found->second;
}
const PlayerRecord* PlayerRegistry::find_connection(core::ConnectionId connection) const {
  const auto found = connections_.find(connection);
  return found == connections_.end() ? nullptr : find_account(found->second);
}
const PlayerRecord* PlayerRegistry::find_life(core::LifeId life) const {
  const auto found = life_accounts_.find(life);
  return found == life_accounts_.end() ? nullptr : find_account(found->second);
}
PlayerRecord* PlayerRegistry::find_account_mut(core::AccountId account) {
  const auto found = records_.find(account);
  return found == records_.end() ? nullptr : &found->second;
}
PlayerRecord* PlayerRegistry::find_connection_mut(core::ConnectionId connection) {
  const auto found = connections_.find(connection);
  return found == connections_.end() ? nullptr : find_account_mut(found->second);
}
PlayerRecord* PlayerRegistry::find_life_mut(core::LifeId life) {
  const auto found = life_accounts_.find(life);
  return found == life_accounts_.end() ? nullptr : find_account_mut(found->second);
}
std::size_t PlayerRegistry::live_count() const {
  return static_cast<std::size_t>(std::count_if(
      records_.begin(), records_.end(),
      [](const auto& entry) { return entry.second.phase == PlayerPhase::alive; }));
}
}  // namespace florr::sim
