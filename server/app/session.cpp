#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "core/rng.hpp"
#include "wire/passkey.hpp"
#include "wire/projection.hpp"
#include "wire/requests.hpp"

#include <algorithm>
#include <iostream>

namespace florr::app {

namespace server_command = wire::protocol::server_command;
namespace transport = wire::protocol::transport;

namespace {
std::uint64_t most_recent_connection(const LogicalSession& state) {
  std::uint64_t best{};
  auto best_time = std::chrono::steady_clock::time_point::min();
  for (const auto id : state.connections) {
    const auto it = state.connection_activity.find(id);
    const auto last = it != state.connection_activity.end() ? it->second : state.last_seen;
    if (!best || last > best_time || (last == best_time && id > best)) {
      best = id;
      best_time = last;
    }
  }
  return best;
}
}  // namespace

void Sessions::cancel_expiry(LogicalSession& state) {
  if (!state.expiry_deadline) return;
  session_expiries_.erase({*state.expiry_deadline, state.connection_token});
  state.expiry_deadline.reset();
}

void Sessions::schedule_expiry(LogicalSession& state) {
  if (state.expiry_deadline || !sessions_.contains(state.connection_token)) return;
  const auto deadline = state.last_seen + limits::session_expiry;
  state.expiry_deadline = deadline;
  session_expiries_.emplace(deadline, state.connection_token);
}

void Sessions::finalize_expired_session(const std::shared_ptr<LogicalSession>& state) {
  if (!state) return;
  auto* world = std::exchange(state->world, nullptr);
  const auto identity = by_identity_.find(state->identity);
  if (identity == by_identity_.end() || identity->second.lock() != state) return;
  log_activity(*state, "logout",
               "{\"playing\":" + std::string(state->playing ? "true" : "false") + "}");
  if (!guests_.transient() && !state->identity.empty()) {
    if (auto admission = guests_.try_write_access()) {
      try {
        const auto now_ms = static_cast<std::int64_t>(unix_seconds() * 1000.0);
        if (guests_.capture_profile_snapshot(state->identity, "logout", "离线自动快照", now_ms,
                                             5LL * 60 * 1000, false) > 0) {
          state->last_snapshot_ms = now_ms;
        }
      } catch (const std::exception&) {
      }
    }
  }
  by_identity_.erase(identity);
  if (router_) world = router_->world_for(state->account);
  if (world && state->account.valid()) {
    world->enqueue_expire(state->account);
    for (std::size_t i = 1; i < state->split_parts.size(); ++i) {
      if (state->split_parts[i].account.valid()) {
        world->enqueue_expire(state->split_parts[i].account);
      }
    }
  }
  leave_squad(state->identity);
  if (router_ && world && world->map().map_id() == "crystal_room") {
    router_->reset_document(state->account, router_->persistent_map(state->account));
  }
}

void Sessions::erase_session(const std::string& connection_token) {
  const auto found = sessions_.find(connection_token);
  if (found == sessions_.end()) return;
  cancel_expiry(*found->second);
  sessions_.erase(found);
}

void Sessions::invalidate_account_sessions(core::AccountId account) {
  if (!account.valid()) return;
  std::vector<std::shared_ptr<LogicalSession>> targets;
  for (auto it = sessions_.begin(); it != sessions_.end();) {
    if (it->second && it->second->account == account) {
      cancel_expiry(*it->second);
      targets.push_back(it->second);
      it = sessions_.erase(it);
    } else {
      ++it;
    }
  }
  for (const auto& state : targets) {
    state->connections.clear();
    state->connection_activity.clear();
    state->active_publisher_connection = 0;
    state->control_connection = 0;
    finalize_expired_session(state);
  }
}

void Sessions::invalidate_session(Session& session) {
  if (!session.state_) return;
  const auto state = session.state_;
  erase_session(state->connection_token);
  state->connections.clear();
  state->connection_activity.clear();
  state->active_publisher_connection = 0;
  state->control_connection = 0;
  finalize_expired_session(state);
}

void Sessions::prune_expired(std::chrono::steady_clock::time_point now) {
  std::vector<std::shared_ptr<LogicalSession>> expired;
  while (!session_expiries_.empty() && session_expiries_.begin()->first <= now) {
    const auto deadline = session_expiries_.begin();
    const auto session = sessions_.find(deadline->second);
    session_expiries_.erase(deadline);
    if (session == sessions_.end()) continue;
    session->second->expiry_deadline.reset();
    expired.push_back(session->second);
    sessions_.erase(session);
  }
  for (const auto& state : expired) {
    finalize_expired_session(state);
  }
}

void Sessions::prune() {
  if (!session_expiries_.empty()) prune_expired(std::chrono::steady_clock::now());
}

void Sessions::expire_disconnected() {
  prune_expired(std::chrono::steady_clock::time_point::max());
}

std::shared_ptr<LogicalSession> Sessions::create(const std::string& account_token,
                                                 const std::string& client_ip) {
  prune();
  while (sessions_.size() >= maximum_sessions_ && !session_expiries_.empty()) {
    // Reclaim the oldest disconnected session before rejecting a live login.
    const auto oldest = session_expiries_.begin();
    const auto session = sessions_.find(oldest->second);
    session_expiries_.erase(oldest);
    if (session == sessions_.end()) continue;
    const auto evicted = session->second;
    evicted->expiry_deadline.reset();
    sessions_.erase(session);
    finalize_expired_session(evicted);
  }
  if (sessions_.size() >= maximum_sessions_) {
    throw DisconnectError(wire::disconnect_reason::server_full,
                          "Local session capacity reached");
  }
  const auto identity =
      guests_.identify(account_token, guests_.cached_world_settings().value->allow_guests).token;
  if (const auto existing = by_identity_.find(identity); existing != by_identity_.end()) {
    if (const auto previous = existing->second.lock();
        previous && previous->connections.empty()) {
      erase_session(previous->connection_token);
    }
  }
  // A fresh hello is a new document/group with its own ACKs and projection.
  // Only op49 may share a logical group. The newest group owns account control.
  auto state = std::make_shared<LogicalSession>();
  state->rift = rift_mode();
  state->group = next_group_++;
  if (!client_ip.empty()) {
    state->client_ip = client_ip;
  }
  bind_identity(*state, identity);
  if (const auto lang = last_client_language_.find(identity);
      lang != last_client_language_.end()) {
    state->language = lang->second;
    state->language_authoritative = true;
  }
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
    throw DisconnectError(wire::disconnect_reason::invalid_token,
                          "Unknown or expired connection token");
  }
  if (!current(found->second)) {
    if (found->second->access.revoked()) {
      throw DisconnectError(wire::disconnect_reason::invalid_token, "Account token was reset");
    }
    if (found->second->connections.empty()) {
      erase_session(connection_token);
      throw DisconnectError(wire::disconnect_reason::invalid_token,
                            "Account control was replaced by a newer document");
    }
    // Keep the replaced tab quietly parked in read-only mode instead of
    // sending op 0 on an extra pooled socket, which would surface a spurious
    // disconnect modal and make clicking OK steal control back.
    throw DisconnectError(wire::disconnect_reason::invalid_token,
                          "Account control was replaced by a newer document", false);
  }
  auto& state = *found->second;
  if (state.connections.size() >= limits::maximum_physical_connections) {
    // Half-open mobile/background sockets can stay open until transport PING
    // closes them. Evict the stalest silent socket before rejecting a live
    // reconnect, preferring stale non-publisher sockets first.
    const auto now = std::chrono::steady_clock::now();
    std::uint64_t stalest_non_pub{}, stalest_any{};
    auto oldest_non_pub = std::chrono::steady_clock::time_point::max();
    auto oldest_any = std::chrono::steady_clock::time_point::max();
    for (const auto id : state.connections) {
      const auto activity_it = state.connection_activity.find(id);
      const auto last = activity_it != state.connection_activity.end() ? activity_it->second
                                                                       : state.last_seen;
      if (now - last < stale_publisher_timeout_) continue;
      if (last < oldest_any) {
        oldest_any = last;
        stalest_any = id;
      }
      if (id != state.active_publisher_connection && last < oldest_non_pub) {
        oldest_non_pub = last;
        stalest_non_pub = id;
      }
    }
    const auto stalest = stalest_non_pub ? stalest_non_pub : stalest_any;
    if (!stalest) {
      // Close only this extra socket without op 0 so a transient client-side
      // TCP drop race cannot kill an otherwise healthy 5-socket MultiStream.
      throw DisconnectError(wire::disconnect_reason::too_many_connections,
                            "Too many physical session connections", false);
    }
    state.connections.erase(stalest);
    state.connection_activity.erase(stalest);
    if (state.active_publisher_connection == stalest) {
      state.active_publisher_connection = 0;
    }
  }
  return found->second;
}

void Session::disconnect() {
  if (state_ && connection_) {
    const auto connection = connection_;
    const auto owner = sessions_.by_identity_.find(state_->identity);
    const bool current = owner != sessions_.by_identity_.end() && owner->second.lock() == state_;
    const bool was_member = state_->connections.erase(connection_) > 0;
    state_->connection_activity.erase(connection_);
    if (state_->active_publisher_connection == connection_) {
      state_->active_publisher_connection = most_recent_connection(*state_);
    }
    if (was_member) {
      state_->last_seen = std::chrono::steady_clock::now();
      if (state_->connections.empty()) {
        sessions_.log_activity(*state_, "disconnect",
                               "{\"playing\":" + std::string(state_->playing ? "true" : "false") +
                                   "}");
        if (!current) {
          sessions_.erase_session(state_->connection_token);
        } else {
          sessions_.schedule_expiry(*state_);
        }
      }
      if (current && state_->account.valid()) {
        auto* world = sessions_.router_ ? sessions_.router_->world_for(state_->account) : state_->world;
        if (world) {
          world->enqueue_leave(core::ConnectionId(connection), sim::LeaveKind::disconnected);
          if (state_->playing && !state_->connections.empty() && !state_->access.revoked()) {
            if (state_->control_connection == connection) {
              state_->control_connection = most_recent_connection(*state_);
              (void)world->try_enqueue_join(state_->account,
                                            core::ConnectionId(state_->control_connection));
            }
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

bool Sessions::online_playing(const std::string& identity) const {
  const auto state = online(identity);
  return state && state->playing;
}

std::string Sessions::online_ip(const std::string& identity) const {
  const auto state = online(identity);
  return state ? state->client_ip : std::string{};
}

std::vector<Sessions::OnlineIpEntry> Sessions::online_ip_snapshot() const {
  std::vector<OnlineIpEntry> out;
  out.reserve(by_identity_.size());
  for (const auto& [identity, weak] : by_identity_) {
    const auto state = weak.lock();
    if (!state || state->connections.empty() || state->client_ip.empty()) continue;
    out.push_back({identity,
                   state->public_id.empty() ? store::public_account_id(identity) : state->public_id,
                   state->name,
                   state->client_ip,
                   state->user_agent,
                   state->world ? state->world->map().map_id() : std::string{},
                   state->playing});
  }
  return out;
}

std::size_t Sessions::count_other_playing_on_ip(
    std::string_view ip, const std::string& exclude_identity) const {
  if (ip.empty()) return 0;
  std::size_t count = 0;
  for (const auto& [identity, weak] : by_identity_) {
    if (identity == exclude_identity) continue;
    const auto state = weak.lock();
    if (!state || state->connections.empty() || !state->playing || state->administrator) continue;
    if (state->client_ip == ip) ++count;
  }
  return count;
}

bool Sessions::try_claim_daily_stars(LogicalSession& state, double now) {
  const auto day = static_cast<std::int64_t>(std::floor((now + 8 * 3600) / 86400));
  const auto cached = guests_.cached_world_settings().value;
  if (!cached || cached->daily_login_stars == 0) {
    state.login_stars_day = day;
    state.login_stars_claimed = false;
    return false;
  }
  const auto& tuning = cached->gameplay_tuning;
  const std::uint32_t min_level = state.administrator ? 0u : tuning.daily_stars_min_level;
  const std::uint32_t max_per_ip = state.administrator ? 0u : tuning.daily_stars_max_per_ip;
  if (max_per_ip > 0 && !state.client_ip.empty()) {
    if (daily_stars_ip_day_ != day) {
      daily_stars_ip_claims_.clear();
      daily_stars_ip_day_ = day;
    }
    const auto it = daily_stars_ip_claims_.find(state.client_ip);
    if (it != daily_stars_ip_claims_.end() && !it->second.contains(state.identity) &&
        it->second.size() >= max_per_ip) {
      state.login_stars_day = day;
      state.login_stars_claimed = false;
      return false;
    }
  }
  const bool claimed = guests_.claim_daily_stars(state.identity, now, min_level);
  state.login_stars_day = day;
  state.login_stars_claimed = claimed;
  if (claimed && max_per_ip > 0 && !state.client_ip.empty()) {
    if (daily_stars_ip_day_ != day) {
      daily_stars_ip_claims_.clear();
      daily_stars_ip_day_ = day;
    }
    daily_stars_ip_claims_[state.client_ip].insert(state.identity);
  }
  return claimed;
}

Sessions::SkinResetOutcome Sessions::reset_all_custom_flower_skins() {
  SkinResetOutcome out;
  if (router_) {
    for (const auto& [route, instance] : router_->worlds()) {
      (void)route;
      if (!instance) continue;
      ++out.worlds;
      out.cleared += instance->clear_all_custom_flower_skins();
    }
  } else if (world_) {
    out.worlds = 1;
    out.cleared = world_->clear_all_custom_flower_skins();
  }
  return out;
}

Sessions::SkinResetOutcome Sessions::reset_custom_flower_skin(const std::string& identity) {
  SkinResetOutcome out;
  const auto account = account_from_token(identity);
  if (router_) {
    for (const auto& [route, instance] : router_->worlds()) {
      (void)route;
      if (!instance) continue;
      ++out.worlds;
      if (instance->clear_custom_flower_skin(account)) ++out.cleared;
    }
  } else if (world_) {
    out.worlds = 1;
    if (world_->clear_custom_flower_skin(account)) out.cleared = 1;
  }
  return out;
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
                       guests_.level(identity), playing, alive});
  }
  std::sort(players.begin(), players.end(), [](const AdminMapPlayer& a, const AdminMapPlayer& b) {
    if (a.playing != b.playing) return a.playing > b.playing;
    if (a.name != b.name) return a.name < b.name;
    return a.id < b.id;
  });
  return players;
}

Result Session::receive(std::span<const std::uint8_t> bytes,
                        std::optional<std::chrono::steady_clock::time_point> now_override) {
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
      store::Guests::WriteLock admission;
      if (frame[0] != transport::resume_hello) {
        admission = sessions_.guests_.try_write_access();
        if (!admission) return retry();
      }
      return identify(frame);
    }
    if (evicted()) {
      connection_ = 0;
      closed_ = true;
      return {{}, true, "Evicted stale session connection", false, true};
    }
    const auto now = now_override ? *now_override : std::chrono::steady_clock::now();
    state_->last_seen = now;
    state_->connection_activity[connection_] = now;
    if (state_->access.revoked()) {
      throw DisconnectError(wire::disconnect_reason::invalid_token, "Account token was reset");
    }
    if (!sessions_.current(state_)) {
      // A replaced document keeps its socket open in a read-only state. Closing
      // it here makes the original client's transport recovery immediately
      // reconnect and steal authority back from the newer document, so the
      // newest-wins policy would oscillate under ordinary old-page input.
      ++state_->stale_frames;
      return {};
    }
    if (state_->active_publisher_connection != connection_) {
      if (state_->active_publisher_connection == 0 ||
          !state_->connections.contains(state_->active_publisher_connection)) {
        state_->active_publisher_connection = connection_;
      } else {
        // If the current publisher socket went silent (e.g., half-open TCP while
        // other pooled sockets keep carrying live client traffic), promote this
        // active socket immediately instead of stalling until transport ping timeout.
        const auto pub_it = state_->connection_activity.find(state_->active_publisher_connection);
        const auto pub_last =
            pub_it != state_->connection_activity.end() ? pub_it->second : state_->last_seen;
        if (now - pub_last >= sessions_.stale_publisher_timeout_) {
          state_->active_publisher_connection = connection_;
        }
      }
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
  } catch (const DisconnectError& error) {
    disconnect();
    if (!error.send_frame) {
      return {{}, true, error.what(), false, true};
    }
    ++sent_;
    return {{codec_.encode_server(wire::rejection_frame(error.code))},
            true,
            error.what(),
            false,
            error.code != wire::disconnect_reason::protocol_error};
  } catch (const std::exception& error) {
    disconnect();
    ++sent_;
    return {{codec_.encode_server(wire::rejection_frame())}, true, error.what()};
  }
}

void Session::set_client_ip(std::string ip) {
  client_ip_ = std::move(ip);
  if (state_ && !client_ip_.empty()) {
    state_->client_ip = client_ip_;
  }
}

void Session::set_client_meta(std::string ip, std::string ua) {
  client_ip_ = std::move(ip);
  user_agent_ = std::move(ua);
  if (state_) {
    if (!client_ip_.empty()) state_->client_ip = client_ip_;
    if (!user_agent_.empty()) state_->user_agent = user_agent_;
  }
}

namespace {
std::int64_t activity_now_ms(const core::WallClock* clock) {
  const core::SystemWallClock system;
  return (clock ? clock : &system)->unix_milliseconds();
}
}  // namespace

void Sessions::log_activity(const LogicalSession& state, std::string_view event,
                            std::string detail_json) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::discrete;
  ev.event = std::string(event);
  ev.account = state.public_id.empty() ? store::public_account_id(state.identity) : state.public_id;
  ev.name = state.name;
  ev.ip = state.client_ip;
  ev.ua = state.user_agent;
  ev.map = state.world ? state.world->map().map_id() : std::string{};
  ev.detail_json = std::move(detail_json);
  activity_log_->record(std::move(ev));
}

void Sessions::log_craft_activity(const LogicalSession& state, std::uint32_t petal_type, int rarity,
                                  std::uint32_t attempts, std::uint32_t successes,
                                  std::uint32_t consumed, std::uint32_t produced) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::craft;
  ev.event = "craft";
  ev.account = state.public_id.empty() ? store::public_account_id(state.identity) : state.public_id;
  ev.name = state.name;
  ev.ip = state.client_ip;
  ev.ua = state.user_agent;
  ev.map = state.world ? state.world->map().map_id() : std::string{};
  ev.item_type = petal_type;
  ev.rarity = rarity;
  ev.attempts = attempts;
  ev.successes = successes;
  ev.consumed = consumed;
  ev.produced = produced;
  ev.force_immediate = rarity >= 7;
  activity_log_->record(std::move(ev));
}

void Sessions::log_km_activity(core::AccountId account, std::string_view map_id,
                               std::uint32_t mob_type, int rarity, std::uint32_t xp) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  const auto id_it = known_accounts_.find(account);
  if (id_it == known_accounts_.end()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::km;
  ev.event = "km";
  ev.account = store::public_account_id(id_it->second);
  ev.map = std::string(map_id);
  ev.item_type = mob_type;
  ev.rarity = rarity;
  ev.count = 1;
  ev.xp = xp;
  ev.force_immediate = rarity >= 7;
  if (const auto live = by_identity_.find(id_it->second); live != by_identity_.end()) {
    if (const auto sess = live->second.lock()) {
      ev.name = sess->name;
      ev.ip = sess->client_ip;
      ev.ua = sess->user_agent;
      if (!sess->public_id.empty()) ev.account = sess->public_id;
    }
  }
  activity_log_->record(std::move(ev));
}

void Sessions::log_pickup_activity(core::AccountId account, std::string_view map_id,
                                   std::uint32_t petal_type, int rarity, std::int64_t count) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  const auto id_it = known_accounts_.find(account);
  if (id_it == known_accounts_.end()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::pickup;
  ev.event = "pickup";
  ev.account = store::public_account_id(id_it->second);
  ev.map = std::string(map_id);
  ev.item_type = petal_type;
  ev.rarity = rarity;
  ev.count = count > 0 ? static_cast<std::uint64_t>(count) : 1;
  ev.force_immediate = rarity >= 7;
  if (const auto live = by_identity_.find(id_it->second); live != by_identity_.end()) {
    if (const auto sess = live->second.lock()) {
      ev.name = sess->name;
      ev.ip = sess->client_ip;
      ev.ua = sess->user_agent;
      if (!sess->public_id.empty()) ev.account = sess->public_id;
    }
  }
  activity_log_->record(std::move(ev));
}

void Sessions::log_equipment_activity(const LogicalSession& state, std::uint32_t op,
                                      std::size_t items, std::optional<std::size_t> loadout) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::equipment;
  ev.event = "equipment";
  ev.account = state.public_id.empty() ? store::public_account_id(state.identity) : state.public_id;
  ev.name = state.name;
  ev.ip = state.client_ip;
  ev.ua = state.user_agent;
  ev.map = state.world ? state.world->map().map_id() : std::string{};
  ev.item_type = op;
  ev.count = items;
  ev.rarity = loadout ? static_cast<std::int32_t>(*loadout) : -1;
  activity_log_->record(std::move(ev));
}

void Sessions::log_talents_activity(const LogicalSession& state, std::string_view action,
                                    std::optional<std::uint32_t> talent) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::talents;
  ev.event = "talents";
  ev.account = state.public_id.empty() ? store::public_account_id(state.identity) : state.public_id;
  ev.name = state.name;
  ev.ip = state.client_ip;
  ev.ua = state.user_agent;
  ev.map = state.world ? state.world->map().map_id() : std::string{};
  ev.detail_json = std::string(action);
  ev.rarity = talent ? static_cast<std::int32_t>(*talent) : -1;
  activity_log_->record(std::move(ev));
}

void Sessions::log_raw_activity(std::string_view event, std::string_view account_pub,
                                std::string_view name, std::string_view ip, std::string_view ua,
                                std::string_view map, std::string detail_json) const {
  if (!activity_log_ || !activity_log_->enabled()) return;
  core::ActivityLog::Event ev;
  ev.ts_ms = activity_now_ms(clock_);
  ev.kind = core::ActivityLog::Kind::discrete;
  ev.event = std::string(event);
  ev.account = std::string(account_pub);
  ev.name = std::string(name);
  ev.ip = std::string(ip);
  ev.ua = std::string(ua);
  ev.map = std::string(map);
  ev.detail_json = std::move(detail_json);
  activity_log_->record(std::move(ev));
}

Result Session::identify(const Bytes& frame) {
  const bool resuming = frame[0] == transport::resume_hello;
  if (resuming) {
    state_ = sessions_.resume(wire::parse_resume_hello(frame));
  } else {
    const auto hello = wire::parse_guest_hello(frame);
    state_ = sessions_.create(hello.player_id, client_ip_);
    if (!state_->account.valid()) {
      state_->account = account_from_token(state_->identity);
    }
  }
  if (!client_ip_.empty()) {
    state_->client_ip = client_ip_;
  }
  if (!user_agent_.empty()) {
    state_->user_agent = user_agent_;
  }
  if (state_->ban_until && *state_->ban_until > sessions_.unix_seconds() &&
      (sessions_.chat_spam_summary(state_->identity).chat_spam_hits >= 3 ||
       state_->banned_request_strikes >= 3)) {
    const auto reject_token = state_->connection_token;
    if (state_->connections.empty()) {
      sessions_.erase_session(reject_token);
    }
    state_.reset();
    closed_ = true;
    ++sent_;
    return {{codec_.encode_server(wire::rejection_frame(wire::disconnect_reason::banned))},
            true,
            "Banned spammer account",
            false,
            true};
  }
  const bool was_disconnected = resuming && state_->connections.empty();
  const auto now = std::chrono::steady_clock::now();
  connection_ = sessions_.next_connection_++;
  state_->connections.insert(connection_);
  state_->connection_activity[connection_] = now;
  if (state_->active_publisher_connection == 0 ||
      !state_->connections.contains(state_->active_publisher_connection)) {
    state_->active_publisher_connection = connection_;
  } else if (resuming) {
    // If the existing publisher has gone silent (e.g. a mobile app switch left
    // a half-open TCP socket behind), immediately hand publishing to this live
    // resumed socket instead of leaving the client waiting on tick-0 handshakes.
    const auto pub_it = state_->connection_activity.find(state_->active_publisher_connection);
    const auto pub_last =
        pub_it != state_->connection_activity.end() ? pub_it->second : state_->last_seen;
    if (now - pub_last >= sessions_.stale_publisher_timeout_) {
      state_->active_publisher_connection = connection_;
    }
  }
  if (was_disconnected) {
    sessions_.cancel_expiry(*state_);
  }
  state_->last_seen = now;
  sync_world();
  if (state_->account.valid()) {
    // A newly identified physical socket is the current controller. This
    // is the same deterministic newest-connection policy as the world
    // registry; old sockets keep reading but their inputs are rejected.
    state_->control_connection = connection_;
  }
  if (auto* world = state_->world; world != nullptr && state_->playing && state_->account.valid()) {
    (void)world->try_enqueue_join(state_->account, core::ConnectionId(connection_));
  }
  identified_ = true;
  if (!resuming || was_disconnected) {
    sessions_.log_activity(*state_, resuming ? "resume" : "login",
                           "{\"resuming\":" + std::string(resuming ? "true" : "false") +
                               ",\"admin\":" + std::string(state_->administrator ? "true" : "false") +
                               "}");
    if (!sessions_.guests_.transient() && !state_->identity.empty()) {
      const auto now_ms = static_cast<std::int64_t>(sessions_.unix_seconds() * 1000.0);
      store::Guests::WriteLock snap_admission;
      if (resuming) snap_admission = sessions_.guests_.try_write_access();
      if (!resuming || snap_admission) {
        try {
          (void)sessions_.guests_.ensure_initial_profile_snapshot(state_->identity, now_ms);
        } catch (const std::exception&) {
        }
      }
      if (state_->last_snapshot_ms == 0) state_->last_snapshot_ms = now_ms;
    }
  }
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

Result Session::reject(std::uint32_t reason, std::string log_reason) {
  const bool orderly = reason != wire::disconnect_reason::protocol_error;
  if (closed_) {
    return {{}, true, std::move(log_reason), false, orderly};
  }
  disconnect();
  ++sent_;
  return {{codec_.encode_server(wire::rejection_frame(reason))},
          true,
          std::move(log_reason),
          false,
          orderly};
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
