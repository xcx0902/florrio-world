#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "core/level_stats.hpp"
#include "core/rng.hpp"
#include "wire/passkey.hpp"
#include "wire/projection.hpp"
#include "wire/requests.hpp"

#include <algorithm>
#include <iostream>

namespace florr::app {

namespace server_command = wire::protocol::server_command;
namespace transport = wire::protocol::transport;
void Sessions::prune_expired(std::chrono::steady_clock::time_point now) {
  std::vector<std::shared_ptr<LogicalSession>> expired;
  while (!session_expiries_.empty() && session_expiries_.begin()->first <= now) {
    const auto deadline = session_expiries_.begin();
    const auto session = sessions_.find(deadline->second);
    expired.push_back(session->second);
    sessions_.erase(session);
    session_expiries_.erase(deadline);
  }
  for (const auto& state : expired) {
    auto* world = std::exchange(state->world, nullptr);
    const auto identity = by_identity_.find(state->identity);
    if (identity == by_identity_.end() || identity->second.lock() != state) continue;
    by_identity_.erase(identity);
    if (router_) world = router_->world_for(state->account);
    if (world && state->account.valid()) {
      world->enqueue_expire(state->account);
    }
    leave_squad(state->identity);
    if (router_ && world && world->map().map_id() == "crystal_room") {
      router_->reset_document(state->account, router_->persistent_map(state->account));
    }
  }
}

void Sessions::prune() {
  if (!session_expiries_.empty()) prune_expired(std::chrono::steady_clock::now());
}

void Sessions::expire_disconnected() {
  prune_expired(std::chrono::steady_clock::time_point::max());
}

std::shared_ptr<LogicalSession> Sessions::create(const std::string& account_token) {
  prune();
  if (sessions_.size() >= limits::maximum_sessions) {
    throw std::runtime_error("Local session capacity reached");
  }
  const auto identity = guests_.identify(account_token).token;
  // A fresh hello is a new document/group with its own ACKs and projection.
  // Only op49 may share a logical group. The newest group owns account control.
  auto state = std::make_shared<LogicalSession>();
  state->rift = rift_mode();
  state->group = next_group_++;
  bind_identity(*state, identity);
  do {
    state->connection_token = core::random_token();
  } while (sessions_.contains(state->connection_token));
  state->last_seen = std::chrono::steady_clock::now();
  sessions_.emplace(state->connection_token, state);
  by_identity_[identity] = state;
  known_accounts_.try_emplace(state->account, identity);
  return state;
}

bool Sessions::current(const std::shared_ptr<LogicalSession>& state) const {
  const auto found = by_identity_.find(state->identity);
  return found != by_identity_.end() && found->second.lock() == state && !state->access.revoked();
}

std::shared_ptr<LogicalSession> Sessions::resume(const std::string& connection_token) {
  prune();
  const auto found = sessions_.find(connection_token);
  if (found == sessions_.end()) {
    throw std::runtime_error("Unknown or expired connection token");
  }
  if (!current(found->second)) {
    throw std::runtime_error("Account control was replaced by a newer document");
  }
  if (found->second->connections.size() >= limits::maximum_physical_connections) {
    throw std::runtime_error("Too many physical session connections");
  }
  return found->second;
}

void Session::disconnect() {
  if (state_ && connection_) {
    const auto connection = connection_;
    const auto owner = sessions_.by_identity_.find(state_->identity);
    const bool current = owner != sessions_.by_identity_.end() && owner->second.lock() == state_;
    state_->connections.erase(connection_);
    state_->last_seen = std::chrono::steady_clock::now();
    if (state_->connections.empty()) {
      sessions_.session_expiries_.emplace(state_->last_seen + limits::session_expiry,
                                          state_->connection_token);
    }
    if (current && state_->account.valid()) {
      auto* world = sessions_.router_ ? sessions_.router_->world_for(state_->account) : state_->world;
      if (world) {
        world->enqueue_leave(core::ConnectionId(connection), sim::LeaveKind::disconnected);
        if (state_->playing && !state_->connections.empty() && !state_->access.revoked()) {
          if (state_->control_connection == connection) {
            state_->control_connection = *state_->connections.begin();
            world->enqueue_join(state_->account, core::ConnectionId(state_->control_connection));
          }
        }
      }
    }
    connection_ = 0;
  }
  closed_ = true;
}

Result Session::unsupported(std::uint64_t code, std::string reason) {
  // Bound the feedback state independently of attacker-chosen command IDs.
  if (state_->unsupported.contains(code)) {
    return {};
  }
  if (state_->unsupported.size() >= limits::maximum_unsupported_requests) {
    throw std::runtime_error("Too many unsupported request types");
  }
  state_->unsupported.insert(code);
  const std::array<wire::ReliableCommand, 1> commands{{
      {++state_->reliable_sequence,
       wire::notice_command("This action is not available yet.")},
  }};
  queue_reliable(commands);
  Result result{{}, false, std::move(reason)};
  flush_reliable(result.frames);
  sent_ += result.frames.size();
  return result;
}

std::optional<std::string> Sessions::online_map(const std::string& identity) const {
  const auto state = online(identity);
  if (!state) {
    return std::nullopt;
  }
  return state->world ? state->world->map().map_id() : std::string{};
}

std::vector<std::string> Sessions::online_identities() const {
  std::vector<std::string> result;
  for (const auto& [identity, weak] : by_identity_) {
    const auto state = weak.lock();
    if (state && !state->connections.empty()) {
      result.push_back(identity);
    }
  }
  return result;
}

std::vector<AdminMapPlayer> Sessions::online_players_in(
    const world::WorldInstance& instance) const {
  std::vector<AdminMapPlayer> players;
  for (const auto& [identity, weak] : by_identity_) {
    const auto state = weak.lock();
    if (!state || state->connections.empty() || state->world != &instance) continue;
    core::Vec2 position{state->entity_x, state->entity_y};
    bool alive = false;
    bool playing = state->playing;
    if (const auto* record = instance.players().find_account(state->account)) {
      if (const auto* body = instance.bodies().find(record->body)) {
        position = body->position;
        alive = record->phase == sim::PlayerPhase::alive && body->alive;
      }
    } else {
      playing = false;
    }
    players.push_back({store::public_account_id(identity), state->name, position,
                       core::level_from_experience(guests_.experience(identity)), playing, alive});
  }
  std::sort(players.begin(), players.end(), [](const AdminMapPlayer& a, const AdminMapPlayer& b) {
    if (a.playing != b.playing) return a.playing > b.playing;
    if (a.name != b.name) return a.name < b.name;
    return a.id < b.id;
  });
  return players;
}

Result Session::receive(std::span<const std::uint8_t> bytes) {
  if (closed_) {
    return {{}, true, {}};
  }
  try {
    if (bytes.size() > limits::maximum_inbound_frame_bytes) {
      throw std::runtime_error("Oversized protocol frame");
    }
    // Decode tentatively. A busy frame keeps its wire position, even if
    // outgoing snapshots advance the other half of the codec before retry.
    const auto previous = codec_;
    const auto frame = codec_.decode_client(bytes);
    ++received_;
    const auto retry = [&]() -> Result {
      codec_ = previous;
      --received_;
      return {.retry = true};
    };
    if (!identified_) {
      std::unique_lock<std::mutex> admission;
      if (frame[0] != transport::resume_hello) {
        admission = sessions_.guests_.try_write_access();
        if (!admission) return retry();
      }
      return identify(frame);
    }
    state_->last_seen = std::chrono::steady_clock::now();
    if (state_->access.revoked()) {
      throw std::runtime_error("Account token was reset");
    }
    if (!sessions_.current(state_)) {
      // A replaced document keeps its socket open in a read-only state. Closing
      // it here makes the original client's transport recovery immediately
      // reconnect and steal authority back from the newer document, so the
      // newest-wins policy would oscillate under ordinary old-page input.
      ++state_->stale_frames;
      return {};
    }
    switch (frame[0]) {
      case transport::client_reliable: {
        auto result = receive_reliable(frame);
        if (result.retry) return retry();
        return result;
      }
      case transport::client_world_receipt:
      case transport::client_reliable_receipt:
        return receive_receipt(frame);
      default:
        return unsupported((std::uint64_t{1} << 32) + frame[0],
                           "Unsupported client frame " + std::to_string(frame[0]));
    }
  } catch (const std::exception& error) {
    disconnect();
    ++sent_;
    return {{codec_.encode_server(wire::rejection_frame())}, true, error.what()};
  }
}

Result Session::identify(const Bytes& frame) {
  const bool resuming = frame[0] == transport::resume_hello;
  if (resuming) {
    state_ = sessions_.resume(wire::parse_resume_hello(frame));
  } else {
    const auto hello = wire::parse_guest_hello(frame);
    state_ = sessions_.create(hello.player_id);
    if (!state_->account.valid()) {
      state_->account = account_from_token(state_->identity);
    }
  }
  const bool was_disconnected = resuming && state_->connections.empty();
  connection_ = sessions_.next_connection_++;
  state_->connections.insert(connection_);
  if (was_disconnected) {
    sessions_.session_expiries_.erase(
        {state_->last_seen + limits::session_expiry, state_->connection_token});
  }
  state_->last_seen = std::chrono::steady_clock::now();
  sync_world();
  if (state_->account.valid()) {
    // A newly identified physical socket is the current controller. This
    // is the same deterministic newest-connection policy as the world
    // registry; old sockets keep reading but their inputs are rejected.
    state_->control_connection = connection_;
  }
  if (auto* world = state_->world; world != nullptr && state_->playing && state_->account.valid()) {
    world->enqueue_join(state_->account, core::ConnectionId(connection_));
  }
  identified_ = true;
  if (resuming) {
    if (!publishes()) {
      // This socket only joins the pool. A positive tick here could arrive
      // before a lower tick baseline on the publisher and make the native
      // reader skip that entire baseline. Tick zero confirms this physical
      // handshake without advancing the group's world stream or caches.
      ++sent_;
      return {{codec_.encode_server(
                  wire::snapshot_frame(state_->epoch, 0, state_->request_ack, {}, {}))},
              false,
              {}};
    }
    return resume_world();
  }
  state_->profile_version = sessions_.guests_.profile_version(state_->identity);
  state_->sent_profile_version = state_->profile_version;
  if (!sessions_.guests_.pending_pickups(state_->identity, 1).empty()) {
    state_->track_profile(1);
  }
  std::vector<wire::ReliableCommand> commands{
      {1, wire::identity_command(state_->access.token)},
      {2, wire::profile_command(stored_profile(sessions_.guests_, *state_,
                                               *sessions_.world_->catalog(), sessions_.router_,
                                               sessions_.unix_seconds()))},
      {++state_->reliable_sequence,
       wire::Writer{}.varuint(server_command::initialize).varuint(0).bytes},
      {++state_->reliable_sequence,
       wire::player_settings_command(stored_settings(sessions_.guests_, *state_))},
  };
  // The 52618cae native constructor waits for the first server challenge.
  // Its Add/Sign-in handlers request a replacement only after receiving it.
  if (sessions_.passkeys_.enabled() && !state_->playing) {
    state_->passkey_challenge = auth::Challenge::create();
    commands.push_back({++state_->reliable_sequence,
                        wire::passkey_challenge_command(state_->passkey_challenge.bytes)});
  }
  auto records = start_page_records(*state_);
  state_->world_tick = 1;
  state_->last_projection_tick = 1;
  state_->publisher_connection = connection_;
  sent_ += 3;
  return {{codec_.encode_server(wire::reliable_frame(state_->epoch, commands)),
           codec_.encode_server(wire::snapshot_frame(state_->epoch, state_->world_tick,
                                                     state_->request_ack, {}, records,
                                                     {})),
           codec_.encode_server(wire::connection_token_frame(state_->connection_token))},
          false,
          {}};
}

Result Session::receive_receipt(const Bytes& frame) {
  const auto receipt = wire::parse_client_receipt(frame);
  if (receipt.epoch != state_->epoch) {
    ++state_->stale_frames;
    return {};
  }
  // op4 contains an opaque ciphertext header, not a command sequence.
  // op2 confirms a bounded sent tick; neither changes request_ack.
  ++state_->receipts;
  if (frame[0] == transport::client_world_receipt) {
    // Only a tick sent after these effects on the same TCP stream proves
    // delivery. Another pooled socket's receipt (including tick zero) cannot.
    if (receipt.value <= state_->world_tick) {
      auto& pending = state_->pending_reliable;
      while (!pending.empty() && pending.front().connection == connection_ &&
             pending.front().tick != 0 && pending.front().tick <= receipt.value) {
        state_->pending_reliable_bytes -= pending.front().command.command.size();
        pending.pop_front();
      }
    }
    if (receipt.value < state_->receipt_floor) {
      ++state_->older_receipts;
    } else if (receipt.value > state_->world_tick) {
      ++state_->future_receipts;
    } else if (receipt.value < state_->last_confirmed_tick) {
      ++state_->older_receipts;
    } else {
      state_->last_confirmed_tick = receipt.value;
      if (sessions_.router_ && sessions_.current(state_) && state_->world &&
          !state_->world_progress_pending && state_->world_baseline) {
        sessions_.router_->confirm_projection(state_->account, *state_->world);
      }
    }
    // A bounded transport receipt retires the records it consumed even
    // during departure, when receipt_floor still blocks destination
    // authority. Keeping those records until the destination baseline
    // would fill the projection credit and stall the animation before
    // that baseline could be published.
    if (receipt.value <= state_->world_tick) {
      std::erase_if(state_->pending, [&](const auto& entry) {
        return entry.tick != 0 && entry.tick <= receipt.value;
      });
    }
    auto& deliveries = state_->profile_deliveries;
    if (!deliveries.empty() && deliveries.front().tick <= state_->last_confirmed_tick) {
      while (deliveries.size() > 1 && deliveries[1].tick <= state_->last_confirmed_tick) {
        deliveries.pop_front();
      }
      const auto version = deliveries.front().version;
      // A background reward commit may still be publishing its in-memory batch.
      const bool more = sessions_.rewards_.acknowledge_pickups_through(state_->identity, version);
      if (!more) {
        deliveries.pop_front();
      }
    }
  }
  return {};
}

Result Session::notice(std::string message) {
  if (!publishes()) {
    throw std::logic_error("Notice requires the publishing session");
  }
  const std::array<wire::ReliableCommand, 1> commands{{
      {++state_->reliable_sequence, wire::notice_command(message)},
  }};
  queue_reliable(commands);
  Result result;
  flush_reliable(result.frames);
  sent_ += result.frames.size();
  return result;
}

void Session::queue_reliable(std::span<const wire::ReliableCommand> commands) {
  if (!state_->reliable_credit()) {
    throw std::runtime_error("Reliable feedback backlog exceeded");
  }
  for (const auto& command : commands) {
    state_->pending_reliable_bytes += command.command.size();
    state_->pending_reliable.push_back({command});
  }
}

void Session::flush_reliable(std::vector<Bytes>& frames) {
  if (!publishes() || state_->publisher_connection != connection_) return;
  auto first = state_->pending_reliable.end();
  while (first != state_->pending_reliable.begin() && std::prev(first)->connection != connection_) {
    --first;
  }
  if (first == state_->pending_reliable.end()) return;
  std::vector<wire::ReliableCommand> commands;
  for (auto it = first; it != state_->pending_reliable.end(); ++it) {
    auto& pending = *it;
    commands.push_back(pending.command);
    pending.connection = connection_;
    pending.tick = 0;
  }
  if (!commands.empty()) {
    frames.push_back(codec_.encode_server(wire::reliable_frame(state_->epoch, commands)));
  }
}

void Session::mark_reliable(std::uint32_t tick) {
  if (!tick) return;
  for (auto it = state_->pending_reliable.rbegin(); it != state_->pending_reliable.rend(); ++it) {
    if (it->connection != connection_) continue;
    if (it->tick) break;
    it->tick = tick;
  }
}

}  // namespace florr::app
