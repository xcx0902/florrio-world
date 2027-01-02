#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "app/world_projection.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/npc_rules.hpp"
#include "core/talents.hpp"
#include "wire/npc_projection.hpp"
#include "wire/passkey.hpp"
#include "wire/plinko_projection.hpp"
#include "wire/projection.hpp"
#include "wire/requests.hpp"

#include <algorithm>
#include <limits>
#include <random>

namespace florr::app {

namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
namespace {
// Durable operation IDs remain stable across randomized client wire IDs.
std::uint32_t equipment_operation(std::uint32_t command) {
  switch (command) {
    case client_command::swap_equipment:
      return store::equipment_operation::swap;
    case client_command::select_loadout:
      return store::equipment_operation::select_loadout;
    case client_command::equip_from_inventory:
      return store::equipment_operation::equip_from_inventory;
    case client_command::assign_secondary:
      return store::equipment_operation::assign_secondary;
    case client_command::unequip_to_inventory:
      return store::equipment_operation::unequip_to_inventory;
    default:
      throw std::logic_error("Unexpected equipment request");
  }
}

std::string name_feedback(const std::string& error) {
  if (error == "name-taken") {
    return "Nickname already taken.";
  }
  if (error == "name-permanent") {
    return "This name is permanent and cannot be changed later.";
  }
  if (error == "invalid-name") {
    return "Your name must be alphanumeric or _-, and contain 3~13 chars.";
  }
  return "Internal error, try again later.";
}

bool available_petal(const world::WorldCatalog& catalog, const store::EquipmentEntry& item) {
  if (!item.type) {
    return true;
  }
  const auto type = world::petal_from_client(item.type);
  const auto rarity = world::rarity_from_client(item.rarity);
  return type && rarity && catalog.petal(*type).rarities[*rarity];
}

std::optional<world::WorldEntityView> usable_npc(const LogicalSession& state,
                                               world::MapObjectKind kind,
                                               const WorldRouter* router) {
  if (!state.playing || !state.world || state.transfer_pending ||
      state.transfer_animation != LogicalSession::TransferAnimation::none ||
      (router && router->world_for(state.account) != state.world)) {
    return std::nullopt;
  }
  const auto active = state.active_account();
  const auto* player = state.world->players().find_account(active);
  if (!player || player->life != state.life || player->body != state.body) {
    return std::nullopt;
  }
  const auto& map = state.world->map().map_id();
  const bool correct_map =
      (kind == world::MapObjectKind::trader && map == "desert") ||
      (kind == world::MapObjectKind::oracle && map == "ocean") ||
      (kind == world::MapObjectKind::titan && map == "jungle") ||
      kind == world::MapObjectKind::assembler ||
      (kind == world::MapObjectKind::crystal && map == "crystal_room");
  return correct_map ? state.world->nearby_npc(active, kind) : std::nullopt;
}

std::optional<std::pair<std::uint32_t, std::uint8_t>> find_primary_splitter(
    const wire::Equipment& equipment, std::size_t slots) {
  const auto splitter_type = world::client_petal(world::Petal::splitter);
  const auto limit = std::min<std::size_t>(slots, equipment.size());
  std::optional<std::pair<std::uint32_t, std::uint8_t>> best;
  for (std::size_t slot = 0; slot < limit; ++slot) {
    if (equipment[slot].type == splitter_type &&
        (!best || equipment[slot].rarity > best->second)) {
      best = std::pair{static_cast<std::uint32_t>(slot), equipment[slot].rarity};
    }
  }
  return best;
}

std::size_t split_part_count(std::uint8_t rarity) {
  return rarity >= world::client_rarity(world::Rarity::eternal) ? 3u : 2u;
}

wire::Equipment remap_split_equipment(const wire::Equipment& before, std::size_t old_slots,
                                      std::size_t new_slots) {
  if (old_slots == new_slots) return before;
  wire::Equipment next{};
  for (std::size_t index = 0; index < std::min(old_slots, new_slots); ++index) {
    next[index] = before[index];
    next[new_slots + index] = before[old_slots + index];
  }
  return next;
}

std::map<std::pair<std::uint32_t, int>, std::int64_t> owned_inventory_counts(
    store::Guests& guests, const std::string& identity) {
  std::map<std::pair<std::uint32_t, int>, std::int64_t> counts;
  for (const auto& entry : guests.inventory(identity)) {
    counts[{entry.type, entry.rarity}] = entry.count;
  }
  return counts;
}

bool validate_split_inventory(store::Guests& guests, const std::string& identity,
                              std::span<const LogicalSession::SplitPartState> parts,
                              std::size_t override_index,
                              const wire::Equipment& override_equipment,
                              std::uint8_t active_splitter_rarity) {
  const auto owned = owned_inventory_counts(guests, identity);
  const auto splitter_type = world::client_petal(world::Petal::splitter);
  std::map<std::pair<std::uint32_t, int>, std::int64_t> used;
  for (std::size_t p = 0; p < parts.size(); ++p) {
    const auto& eq = p == override_index ? override_equipment : parts[p].equipment;
    const auto p_slots = core::talent_effects(parts[p].talents).slots;
    bool shared_splitter_counted = false;
    for (std::size_t s = 0; s < eq.size(); ++s) {
      const auto& item = eq[s];
      if (!item.type) continue;
      if (item.type == splitter_type && item.rarity == active_splitter_rarity &&
          s < p_slots && !shared_splitter_counted) {
        shared_splitter_counted = true;
        continue;
      }
      ++used[{item.type, static_cast<int>(item.rarity)}];
    }
  }
  ++used[{splitter_type, static_cast<int>(active_splitter_rarity)}];
  for (const auto& [key, count] : used) {
    const auto found = owned.find(key);
    const std::int64_t have = found == owned.end() ? 0 : found->second;
    if (count > have) return false;
  }
  return true;
}

std::uint32_t locked_minimum_slots(std::span<const std::size_t> locked) {
  return locked.empty() ? 0u : static_cast<std::uint32_t>(locked.back() + 1);
}

std::size_t split_slots_for(const LogicalSession& state, std::size_t part_index) {
  if (part_index < state.split_parts.size()) {
    std::size_t slots = core::talent_effects(state.split_parts[part_index].talents).slots;
    if (state.playing && state.world) {
      for (const auto locked :
           state.world->locked_equipment_slots(state.split_parts[part_index].account)) {
        slots = std::max(slots, locked + 1);
      }
    }
    return slots;
  }
  return 5;
}
}  // namespace

struct Session::Feedback {
  LogicalSession& state;
  std::vector<wire::ReliableCommand> commands;
  bool profile_changed{};
  bool settings_changed{};
  std::string name_error;

  explicit Feedback(LogicalSession& session) : state(session) {}
  void send(Bytes command) { commands.push_back({++state.reliable_sequence, std::move(command)}); }
  void reject(const std::string& reason) {
    send(wire::notice_command("Action rejected: " + reason));
  }
};

Result Session::receive_reliable(const Bytes& frame) {
  // Check the epoch before parsing the potentially large command body.
  // Other baselines cannot advance this connection's cumulative ACK.
  wire::Reader envelope(frame);
  (void)envelope.u8();
  if (envelope.varuint() != state_->epoch) {
    ++state_->stale_frames;
    return {};
  }
  const auto batch = wire::parse_client_requests(frame);
  // Reserve the entire batch before changing its cumulative ACK or applying
  // any prefix. Movement and telemetry stay independent of the WAL writer.
  store::Guests::WriteLock admission;
  if (std::ranges::any_of(batch.records, [&](const auto& request) {
        return request.sequence > state_->request_ack &&
               request.command != client_command::input &&
               request.command != client_command::renderer_state &&
               request.command != client_command::renderer_scale &&
               request.command != client_command::ready &&
               !wire::is_ignored_native_client_command(request.command);
      })) {
    // Bound retained feedback before accepting any new durable side effects.
    // Closing this socket preserves earlier results for the native resume path.
    if (!state_->reliable_credit()) {
      throw std::runtime_error("Reliable feedback backlog exceeded");
    }
    admission = sessions_.guests_.try_write_access();
    if (!admission) return {.retry = true};
  }
  if (state_->access.revoked()) {
    throw DisconnectError(wire::disconnect_reason::invalid_token, "Account token was reset");
  }
  Feedback feedback(*state_);
  for (const auto& request : batch.records) {
    if (!request.sequence) {
      continue;  // Known transient records carry no gameplay side effect.
    }
    if (request.sequence <= state_->request_ack) {
      ++state_->duplicate_requests;
      continue;
    }
    if (request.sequence != state_->request_ack + 1) {
      ++state_->gap_requests;
      continue;
    }
    if (update_ban()) {
      const bool active_banned_cmd =
          request.command == client_command::chat ||
          request.command == client_command::ready ||
          request.command == client_command::squad_invite ||
          request.command == client_command::squad_accept ||
          request.command == client_command::guild_create ||
          request.command == client_command::guild_invite ||
          request.command == client_command::select_map ||
          request.command == client_command::craft ||
          request.command == client_command::buy_shop_petal ||
          request.command == client_command::trade ||
          request.command == client_command::plinko;
      if (active_banned_cmd) {
        const auto strikes = ++state_->banned_request_strikes;
        if (request.command == client_command::chat || strikes >= 3) {
          sessions_.record_social_activity(*state_, true, std::chrono::steady_clock::now());
        }
        if (strikes >= 3) {
          const auto result = reject(wire::disconnect_reason::banned,
                                     "Banned account continued sending requests");
          sessions_.invalidate_session(*this);
          return result;
        }
      }
      ++state_->accepted_requests;
      state_->request_ack = request.sequence;
      continue;
    }
    handle_request(request, feedback);
    ++state_->accepted_requests;
    state_->request_ack = request.sequence;
  }
  if (!feedback.name_error.empty()) {
    feedback.send(wire::notice_command(name_feedback(feedback.name_error)));
  }
  if (feedback.settings_changed) {
    feedback.send(wire::player_settings_command(stored_settings(sessions_.guests_, *state_)));
  }
  if (feedback.profile_changed) {
    append_profile_commands(feedback.commands, state_->world_tick + 1);
    if (!sessions_.guests_.transient() && !state_->identity.empty()) {
      const auto now_ms = static_cast<std::int64_t>(sessions_.unix_seconds() * 1000.0);
      constexpr std::int64_t kPeriodicSnapshotIntervalMs = 30LL * 60 * 1000;
      const bool need_initial = state_->last_snapshot_ms == 0;
      const bool need_periodic =
          !need_initial && (now_ms - state_->last_snapshot_ms >= kPeriodicSnapshotIntervalMs);
      if (need_initial || need_periodic) {
        store::Guests::WriteLock snap_admission;
        if (!admission) snap_admission = sessions_.guests_.try_write_access();
        if (admission || snap_admission) {
          try {
            if (need_initial) {
              (void)sessions_.guests_.ensure_initial_profile_snapshot(state_->identity, now_ms);
            } else {
              (void)sessions_.guests_.capture_profile_snapshot(
                  state_->identity, "periodic", "在线定时自动快照", now_ms,
                  kPeriodicSnapshotIntervalMs, false);
            }
            state_->last_snapshot_ms = now_ms;
          } catch (const std::exception&) {
          }
        }
      }
    }
  }
  Result result;
  if (!feedback.commands.empty()) {
    queue_reliable(feedback.commands);
    // Pool members accept requests, but only the publisher delivers effects.
    // Otherwise a later sequence on another socket can suppress this result.
    if (state_->publisher_connection == connection_) flush_reliable(result.frames);
    sent_ += result.frames.size();
  }
  if (batch.opaque_tail) {
    const auto& request = *batch.opaque_tail;
    state_->last_unsupported_payload = core::hex_encode(request.bytes);
    auto notice = unsupported(request.command, "Unsupported reliable request " +
                                                 std::to_string(request.command) + " at sequence " +
                                                 std::to_string(request.sequence));
    result.reason = std::move(notice.reason);
    for (auto& response : notice.frames) result.frames.push_back(std::move(response));
  }
  return result;
}

void Session::handle_request(const wire::ClientRequest& request, Feedback& feedback) {
  if (update_ban()) return;
  if (wire::is_ignored_native_client_command(request.command)) return;
  if (sessions_.rift_mode()) {
    switch (request.command) {
      case client_command::passkey_challenge:
      case client_command::passkey_create:
      case client_command::passkey_get:
      case client_command::craft:
      case client_command::plinko:
      case client_command::trade:
      case client_command::oracle_craft:
      case client_command::forge:
      case client_command::assemble:
      case client_command::absorb:
      case client_command::select_map:
      case client_command::activate_bonus:
      case client_command::buy_shop_petal:
      case client_command::lock_shop:
      case client_command::buy_talent:
      case client_command::refund_talent:
      case client_command::reset_talents:
        return;
      case client_command::nickname:
        feedback.profile_changed = true;
        return;
      default: break;
    }
  }
  switch (request.command) {
    case client_command::passkey_challenge:
    case client_command::passkey_create:
    case client_command::passkey_get:
      handle_passkey(request, feedback);
      break;
    case client_command::input:
      handle_input(request);
      break;
    case client_command::settings:
      handle_settings(request, feedback);
      break;
    case client_command::client_environment: {
      wire::Reader fields(request.payload);
      (void)fields.u8();
      (void)fields.cstring();
      (void)fields.cstring();
      const auto lang = fields.cstring();
      if (!lang.empty() && !state_->language_authoritative &&
          !sessions_.has_authoritative_language(state_->identity)) {
        state_->language = Sessions::normalize_client_language(lang);
      }
      break;
    }
    case client_command::swap_equipment:
    case client_command::craft:
    case client_command::select_loadout:
    case client_command::equip_from_inventory:
    case client_command::assign_secondary:
    case client_command::unequip_to_inventory:
      handle_equipment(request, feedback);
      break;
    case client_command::plinko: {
      wire::Reader fields(request.payload);
      const auto roll = fields.varuint();
      const auto type = fields.varuint();
      const int rarity = type ? fields.u8() : 0;
      store::EconomyResult outcome;
      // Plinko is also available from Hel's native home/inventory tabs. The
      // assigned world, current logical session and transfer state are authoritative.
      if (!sessions_.current(state_) || !state_->world ||
          state_->world->map().map_id() != "hel" || state_->transfer_pending ||
          state_->transfer_animation != LogicalSession::TransferAnimation::none ||
          (sessions_.router_ && sessions_.router_->world_for(state_->account) != state_->world)) {
        outcome.error = "plinko-requires-hel";
      } else {
        outcome = sessions_.guests_.plinko(
            state_->identity, state_->operation_key(request.sequence), roll, type, rarity,
            [&] {
              return std::uniform_int_distribution<std::uint32_t>(
                  0, store::limits::maximum_plinko_path)(sessions_.npc_random_);
            });
      }
      std::array<std::uint32_t, wire::limits::rarity_slots> payouts{};
      if (outcome.committed && outcome.plinko_path && rarity >= 0 &&
          rarity < static_cast<int>(wire::limits::rarity_slots))
        payouts[static_cast<std::size_t>(rarity)] = outcome.produced;
      feedback.send(wire::plinko_result_command(roll, outcome.plinko_path, payouts));
      if (outcome.committed && !outcome.replayed) {
        sessions_.log_activity(*state_, "plinko",
                               "{\"type\":" + std::to_string(type) +
                                   ",\"rarity\":" + std::to_string(rarity) +
                                   ",\"produced\":" + std::to_string(outcome.produced) + "}");
      }
      feedback.profile_changed = true;
      if (!outcome.committed) feedback.reject(outcome.error);
      break;
    }
    case client_command::trade:
    case client_command::oracle_craft:
    case client_command::forge:
    case client_command::assemble:
    case client_command::absorb:
      handle_npc(request, feedback);
      break;
    case client_command::renderer_state:
      ++state_->renderer_state_requests;
      break;
    case client_command::renderer_scale:
      ++state_->scale_telemetry_requests;
      break;
    case client_command::initialize:
      if (!state_->playing) {
        // Play as guest clears the native account-ready flag even when the
        // preconnected socket has already received its preview profile.
        feedback.send(
            wire::profile_command(stored_profile(sessions_.guests_, *state_,
                *sessions_.world_->catalog(), sessions_.router_, sessions_.unix_seconds())));
      }
      break;
    case client_command::ready:
      if (request.payload == Bytes{1} && !state_->playing) {
        auto& world = *state_->world;
        const auto current_tick = world.tick();
        const auto transition = transition_clock();
        if (state_->world_transition_tick == transition &&
            state_->world_transitions_in_tick >= 2) {
          feedback.reject("too-many-transitions");
          return;
        }
        if (!state_->administrator && !state_->client_ip.empty()) {
          const auto cached = sessions_.guests_.cached_world_settings().value;
          const auto max_per_ip = cached ? cached->gameplay_tuning.max_playing_per_ip : 0u;
          if (max_per_ip > 0 &&
              sessions_.count_other_playing_on_ip(state_->client_ip, state_->identity) >=
                  max_per_ip) {
            const bool zh = state_->language.starts_with("zh");
            feedback.send(wire::notice_command(
                zh ? ("[系统] 当前 IP 同时在图账号数已达上限（" + std::to_string(max_per_ip) +
                      "），请先退出其他小号再进入。")
                   : ("[System] Concurrent playing accounts from this IP reached the limit (" +
                      std::to_string(max_per_ip) + ")."),
                {255, 130, 120}));
            feedback.reject("ip-playing-limit");
            return;
          }
        }
        if (!sessions_.join_rift(*state_)) {
          feedback.reject("rift-match-unavailable");
          return;
        }
        // The native Ready button queues its request with a single 1.
        // Entering the world is the authoritative session transition; it
        // is never inferred from a client-side gate or written into the
        // browser. The next publisher tick commits the spawn records.
        if (!world.try_enqueue_join(state_->account, core::ConnectionId(connection_))) {
          feedback.reject("world-busy");
          return;
        }
        if (state_->world_transition_tick != transition) {
          state_->world_transition_tick = transition;
          state_->world_transitions_in_tick = 1;
        } else {
          ++state_->world_transitions_in_tick;
        }
        state_->join_requested_at = current_tick;
        // Effects before the Ready transition are not part of this view.
        state_->event_cursor = world.event_cursor();
        state_->playing = true;
        state_->spawn_pending = true;
        state_->control_connection = connection_;
        if (state_->restart_recovery_pending) {
          sessions_.consume_restart_player_recovery(state_->identity);
          state_->restart_recovery_pending = false;
          const auto sq_outcome = sessions_.restore_restart_squad(*state_);
          const bool zh = state_->language.starts_with("zh");
          std::string msg;
          if (sq_outcome == Sessions::RestartSquadOutcome::joined) {
            msg = zh ? "[系统] 已自动恢复重启前的位置与小队。"
                     : "[System] Restored your pre-restart position and squad.";
          } else if (sq_outcome == Sessions::RestartSquadOutcome::waiting) {
            msg = zh ? "[系统] 已自动恢复重启前的位置（队友上线后将自动恢复小队）。"
                     : "[System] Restored your pre-restart position (squad will auto-restore when teammates return).";
          } else {
            msg = zh ? "[系统] 已自动恢复重启前的位置。"
                     : "[System] Restored your pre-restart position.";
          }
          feedback.send(wire::notice_command(msg, {110, 235, 145}));
        }
        sessions_.log_activity(*state_, "enter_map", "{}");
      }
      break;
    case client_command::continue_after_death:
      if (state_->playing && state_->life.valid()) {
        // Continue precedes the shared leave-run request.
        if (auto* world = state_->world; world != nullptr) {
          bool all_dead = false;
          if (state_->is_split()) {
            all_dead = true;
            for (const auto& part : state_->split_parts) {
              const auto* rec = world->players().find_account(part.account);
              if (rec && rec->phase == sim::PlayerPhase::alive) {
                all_dead = false;
                break;
              }
            }
          } else {
            const auto* player = world->players().find_life(state_->life);
            all_dead = player != nullptr && player->phase == sim::PlayerPhase::dead;
          }
          if (all_dead) {
            leave_world();
          }
        }
      }
      break;
    case client_command::leave_run:
      if (state_->playing) {
        if (state_->world) {
          const auto transition = transition_clock();
          if (state_->world_transition_tick != transition) {
            state_->world_transition_tick = transition;
            state_->world_transitions_in_tick = 1;
          } else if (state_->world_transitions_in_tick < 255) {
            ++state_->world_transitions_in_tick;
          }
        }
        sessions_.log_activity(*state_, "leave_run", "{}");
        leave_world();
      }
      break;
    case client_command::select_map: {
      const auto error = select_start_map(wire::Reader(request.payload).varuint());
      if (!error.empty()) {
        feedback.reject(error);
      } else {
        feedback.profile_changed = true;
      }
      break;
    }
    case client_command::activate_bonus: {
      const auto key = state_->operation_key(request.sequence);
      const auto outcome =
          sessions_.guests_.activate_bonus(state_->identity, key, sessions_.unix_seconds());
      // Both manual and native auto activation use opcode 11. Re-send
      // the authoritative profile even if another socket already activated it.
      feedback.profile_changed = true;
      if (!outcome.committed) {
        feedback.reject(outcome.error);
      }
      break;
    }
    case client_command::buy_shop_petal:
    case client_command::lock_shop: {
      const auto& catalog = *sessions_.world_->catalog();
      const auto cached_settings = sessions_.guests_.cached_world_settings();
      const auto shop_rules = catalog.cached_effective_shop_rules(
          cached_settings.cache_id, cached_settings.value->gameplay_tuning);
      const auto key = state_->operation_key(request.sequence);
      wire::Reader fields(request.payload);
      store::EconomyResult outcome;
      if (request.command == client_command::lock_shop) {
        const auto locked = fields.u8();
        if (locked > 1 || !fields.empty()) {
          feedback.reject("invalid-shop-lock");
          break;
        }
        outcome = sessions_.guests_.lock_shop(state_->identity, key, locked != 0,
                                               *shop_rules, sessions_.unix_seconds());
        if (outcome.committed && !outcome.replayed) {
          sessions_.log_activity(*state_, "shop_lock",
                                 "{\"locked\":" + std::string(locked ? "true" : "false") + "}");
        }
      } else {
        store::ShopOffer offer;
        offer.type = fields.varuint();
        if (offer.type) offer.rarity = fields.u8();
        const auto discount = fields.varuint();
        if (discount > wire::limits::maximum_shop_discount ||
            !wire::limits::is_valid_shop_discount(static_cast<std::uint8_t>(discount)) ||
            !fields.empty()) {
          feedback.reject("invalid-shop-purchase");
          break;
        }
        offer.discount = static_cast<std::uint8_t>(discount);
        outcome = sessions_.guests_.buy_shop_petal(state_->identity, key, offer,
                                                    *shop_rules, sessions_.unix_seconds());
        if (outcome.committed && !outcome.replayed) {
          sessions_.log_activity(*state_, "shop_buy",
                                 "{\"petalType\":" + std::to_string(offer.type) +
                                     ",\"rarity\":" + std::to_string(offer.rarity) +
                                     ",\"discount\":" + std::to_string(offer.discount) + "}");
        }
      }
      feedback.profile_changed = true;
      if (!outcome.committed) feedback.reject(outcome.error);
      break;
    }
    case client_command::nickname: {
      // The original title dialog submits its permanent nickname as one
      // C string. Accept it once, persist it, and project the accepted
      // name through the profile and world entity names.
      wire::Reader fields(request.payload);
      const auto requested = fields.cstring(wire::limits::maximum_nickname_request_bytes);
      if (!fields.empty()) {
        feedback.name_error = "invalid-name";
      } else {
        const auto outcome = sessions_.guests_.set_name(state_->identity, requested);
        if (outcome.committed) {
          state_->name = outcome.name;
          state_->profile_version = outcome.version;
          feedback.profile_changed = true;
          if (auto* world = state_->world; world != nullptr) {
            world->enqueue_name(state_->account, outcome.name);
          }
        } else {
          feedback.name_error = outcome.error;
          feedback.profile_changed = true;
        }
      }
      break;
    }
    case client_command::buy_talent:
    case client_command::refund_talent:
    case client_command::reset_talents: {
      std::optional<std::uint32_t> talent;
      if (request.command != client_command::reset_talents) {
        talent = wire::Reader(request.payload).varuint();
      }
      if (handle_split_talents(request, talent, feedback)) {
        break;
      }
      const auto key = state_->operation_key(request.sequence);
      const auto locked = state_->playing && state_->world
                              ? state_->world->locked_equipment_slots(state_->account)
                              : std::vector<std::size_t>{};
      const auto outcome = sessions_.guests_.change_talents(
          state_->identity, key, talent, request.command != client_command::refund_talent,
          locked_minimum_slots(locked));
      if (outcome.committed) {
        if (!outcome.replayed) {
          sessions_.log_talents_activity(
              *state_,
              request.command == client_command::reset_talents   ? "reset"
              : request.command == client_command::refund_talent ? "refund"
                                                                 : "buy",
              talent);
        }
        state_->last_auto_saved_loadout.reset();
        const int active_slot = state_->ui_preferences.active_talent_preset;
        if (active_slot >= 0 && active_slot < 20) {
          sessions_.guests_.save_talent_preset(state_->identity,
                                               static_cast<std::uint32_t>(active_slot),
                                               std::nullopt, false);
        }
        if (state_->world) {
          state_->world->enqueue_talents(state_->account,
                                         sessions_.guests_.talents(state_->identity));
        }
        clear_petal_slots(*state_, state_->pending_deletions);
        refresh_equipment();
      } else {
        feedback.reject(outcome.error);
      }
      feedback.profile_changed = true;
      break;
    }
    case client_command::chat_command: {
      if (sessions_.rift_mode()) break;
      wire::Reader reader(request.payload);
      const auto raw = reader.cstring();
      sessions_.receive_chat_command(*state_, raw);
      break;
    }
    default:
      if (sessions_.rift_mode()) return;
      sessions_.receive_social(*state_, request.command, request.payload);
      break;
  }
}

void Session::handle_input(const wire::ClientRequest& request) {
  ++state_->input_requests;
  wire::Reader fields(request.payload);
  auto buttons = fields.varuint();
  // Native 52618cae f2416 sets bits 28..30 (Y/J/N admin hotkeys; J toggles a
  // persistent static byte that survives OK-reconnects) whenever component 29
  // (admin_channels, world+6) is present on the client. Strip those three bits
  // for admin sessions instead of disconnecting with ProtocolError.
  constexpr std::uint32_t kNativeAdminInputMask = 0x70000000u;
  if (state_->administrator || state_->admin_channels_handle != 0 ||
      state_->admin_channels_ever_sent) {
    buttons &= ~kNativeAdminInputMask;
  }
  if (buttons > std::numeric_limits<std::uint8_t>::max()) {
    throw std::runtime_error("Unsupported input button flags");
  }
  const auto angle = fields.f32();
  const auto distance = fields.f32();
  const auto field3 = fields.u8();
  const auto zoom = fields.f32();
  const sim::PlayerInput input{
      request.sequence, static_cast<std::uint8_t>(buttons), angle, distance, field3, zoom};
  state_->last_input = input;
  const bool confirmed = state_->last_confirmed_tick >= state_->receipt_floor;
  if (auto* world = state_->world; world != nullptr && state_->life.valid()) {
    if (const auto* rec = world->players().find_life(state_->life);
        rec && rec->phase == sim::PlayerPhase::alive &&
        (confirmed || !state_->revive_input_pending || (buttons & 3u) != 0)) {
      state_->last_alive_buttons = static_cast<std::uint8_t>(buttons & 3u);
    }
  }
  const auto control = state_->active_connection(connection_);
  if (auto* world = state_->world; world != nullptr && state_->life.valid() &&
                                   !state_->transfer_pending &&
                                   state_->transfer_animation == LogicalSession::TransferAnimation::none &&
                                   confirmed) {
    state_->revive_input_pending = false;
    state_->pending_input.reset();
    // The native Rift death screen holds input bit 3 while waiting for Revive.
    if (state_->rift && (buttons & 8)) sessions_.revive_rift(*state_);
    world->enqueue_input(control, state_->life, input);
  } else if ((!state_->life.valid() && state_->receipt_floor == 0) ||
             (state_->revive_input_pending && !state_->transfer_pending &&
              state_->transfer_animation == LogicalSession::TransferAnimation::none)) {
    sim::PlayerInput merged = input;
    if (state_->revive_input_pending && (merged.buttons & 3u) == 0 && state_->last_alive_buttons) {
      merged.buttons =
          static_cast<std::uint8_t>((merged.buttons & ~3u) | state_->last_alive_buttons);
    }
    state_->pending_input = merged;
  }
}

void Session::handle_passkey(const wire::ClientRequest& request, Feedback& feedback) {
  bool authenticated{};
  try {
    if (!sessions_.passkeys_.enabled() || state_->playing) {
      throw std::runtime_error("Passkey requires the title screen and a configured origin");
    }
    if (request.command == client_command::passkey_challenge) {
      state_->passkey_challenge = auth::Challenge::create();
      feedback.send(wire::passkey_challenge_command(state_->passkey_challenge.bytes));
    } else {
      const auto challenge = state_->passkey_challenge.consume();
      if (request.command == client_command::passkey_create) {
        const auto credential = wire::parse_passkey_create(request.payload);
        auth::verify_registration(sessions_.passkeys_, challenge, credential.public_key,
                                  credential.algorithm, credential.client_data);
        if (!sessions_.guests_.add_passkey(
                {auth::base64url(credential.credential_id), state_->identity,
                 auth::base64url(credential.public_key), store::public_account_id(state_->identity),
                 credential.algorithm, 0})) {
          throw std::runtime_error("Passkey registration could not be committed");
        }
      } else {
        const auto assertion = wire::parse_passkey_get(request.payload);
        const auto credential = sessions_.guests_.passkey(auth::base64url(assertion.credential_id));
        if (!credential || assertion.user_handle != credential->user_handle) {
          throw std::runtime_error("Unknown Passkey");
        }
        const auto counter = auth::verify_assertion(
            sessions_.passkeys_, challenge, auth::unbase64url(credential->public_key),
            credential->algorithm, assertion.client_data, assertion.authenticator_data,
            assertion.signature, credential->sign_count);
        if (!sessions_.guests_.advance_passkey_counter(credential->credential_id,
                                                       credential->sign_count, counter)) {
          throw std::runtime_error("Passkey counter changed");
        }
        if (credential->account != state_->identity) {
          // Preserve this document's reliable stream and every pooled
          // socket. Its world projection is replaced on the next tick.
          const auto previous = sessions_.by_identity_.find(state_->identity);
          if (previous != sessions_.by_identity_.end() && previous->second.lock() == state_) {
            sessions_.by_identity_.erase(previous);
          }
          sessions_.bind_identity(*state_, credential->account);
          sessions_.by_identity_[state_->identity] = state_;
          sessions_.known_accounts_[state_->account] = state_->identity;
          state_->pending.clear();
          state_->pending_input.reset();
          state_->pending_deletions.push_back(region_handle);
          state_->pending_deletions.push_back(view_handle);
          clear_entity_cache(*state_);
          state_->event_cursor = state_->world ? state_->world->event_cursor() : 0;
          state_->start_page_pending = true;
          state_->start_page_map_pending = true;
          state_->world_baseline = false;
          state_->receipt_floor = state_->world_tick + 1;
        }
        feedback.send(wire::identity_command(state_->access.token));
        feedback.send(wire::player_settings_command(stored_settings(sessions_.guests_, *state_)));
      }
      authenticated = true;
    }
  } catch (const std::exception&) {
    state_->passkey_challenge.bytes.clear();
    feedback.send(wire::Writer{}.varuint(server_command::passkey_failed).bytes);
    feedback.send(wire::notice_command("Passkey authentication failed. Please try again."));
  }
  if (authenticated) {
    feedback.profile_changed = true;
  }
}

void Session::handle_settings(const wire::ClientRequest& request, Feedback& feedback) {
  const auto settings = wire::parse_player_settings(request.payload);
  const auto previous_social = state_->social_settings;
  const bool previous_equip_drops = state_->equip_drops;
  const bool previous_hide_other_petals = state_->hide_other_petals;
  auto social = state_->social_settings;
  const auto merge = [](bool& value, const std::optional<bool>& update) {
    if (update) {
      value = *update;
    }
  };
  merge(social.auto_join_squads, settings.auto_join_squads);
  merge(social.receive_squad_invites, settings.receive_squad_invites);
  merge(social.local_chat, settings.local_chat);
  merge(social.whispers, settings.whispers);
  merge(social.squad_chat, settings.squad_chat);
  merge(social.guild_chat, settings.guild_chat);
  const bool social_changed =
      social.auto_join_squads != previous_social.auto_join_squads ||
      social.receive_squad_invites != previous_social.receive_squad_invites ||
      social.local_chat != previous_social.local_chat ||
      social.whispers != previous_social.whispers ||
      social.squad_chat != previous_social.squad_chat ||
      social.guild_chat != previous_social.guild_chat;
  if (settings.auto_join_squads || settings.receive_squad_invites || settings.local_chat ||
      settings.whispers || settings.squad_chat || settings.guild_chat) {
    if (sessions_.guests_.save_social_settings(state_->identity, social)) {
      state_->social_settings = social;
      if (!social.receive_squad_invites) {
        sessions_.squad_invites_.erase(state_->identity);
      }
      feedback.settings_changed = true;
    }
  }
  std::vector<store::SavedLoadout> loadouts;
  bool valid = true;
  for (const auto& saved : settings.loadouts) {
    store::SavedLoadout loadout;
    loadout.index = saved.index;
    loadout.zoom = saved.zoom;
    for (std::uint32_t slot = 0; slot < saved.equipment.size(); ++slot) {
      const auto& item = saved.equipment[slot];
      if (!item.type) {
        continue;
      }
      loadout.equipment.push_back({slot, item.type, item.rarity});
      if (!available_petal(*sessions_.world_->catalog(), loadout.equipment.back())) {
        valid = false;
      }
    }
    loadouts.push_back(std::move(loadout));
  }
  if (!loadouts.empty() || settings.auto_save || settings.auto_activate_bonus ||
      settings.equip_drops || !settings.extra_fields.empty()) {
    const auto previous_settings =
        !loadouts.empty() && state_->ui_preferences.auto_switch_talents
            ? std::optional<store::PlayerSettings>{sessions_.guests_.settings(state_->identity)}
            : std::nullopt;
    const auto& previous_loadouts =
        previous_settings ? previous_settings->loadouts : std::vector<store::SavedLoadout>{};
    store::EconomyResult outcome;
    if (valid) {
      const auto key = state_->operation_key(request.sequence);
      outcome =
          sessions_.guests_.save_settings(state_->identity, key, loadouts, settings.auto_save,
                                          settings.auto_activate_bonus, settings.extra_fields);
    } else {
      outcome.error = "invalid-loadout";
    }
    if (!outcome.error.empty()) {
      feedback.reject(outcome.error);
    } else {
      if (settings.equip_drops) {
        state_->equip_drops = *settings.equip_drops;
      }
      if (settings.hide_other_petals) {
        state_->hide_other_petals = *settings.hide_other_petals;
      }
      if (outcome.committed && !outcome.replayed && state_->ui_preferences.auto_switch_talents &&
          !loadouts.empty() && (!state_->is_split() || state_->active_split_part == 0)) {
        constexpr std::uint32_t kMaxTalentPresetSlots = 20;
        const bool other_setting_changed =
            social_changed ||
            (settings.equip_drops.has_value() &&
             *settings.equip_drops != previous_equip_drops) ||
            (settings.hide_other_petals.has_value() &&
             *settings.hide_other_petals != previous_hide_other_petals) ||
            (previous_settings && settings.auto_save.has_value() &&
             *settings.auto_save != previous_settings->auto_save) ||
            (previous_settings && settings.auto_activate_bonus.has_value() &&
             *settings.auto_activate_bonus != previous_settings->auto_activate_bonus) ||
            (previous_settings && !settings.extra_fields.empty() &&
             settings.extra_fields != previous_settings->extra_fields);
        std::vector<std::uint32_t> changed;
        for (const auto& next_loadout : loadouts) {
          if (next_loadout.index >= kMaxTalentPresetSlots) continue;
          const auto prev = std::ranges::find_if(previous_loadouts, [&](const auto& item) {
            return item.index == next_loadout.index;
          });
          if (prev == previous_loadouts.end() || prev->equipment != next_loadout.equipment ||
              prev->zoom != next_loadout.zoom) {
            changed.push_back(next_loadout.index);
          }
        }
        std::optional<std::uint32_t> target_slot;
        if (changed.size() == 1) {
          target_slot = changed[0];
        } else if (!other_setting_changed) {
          if (loadouts.size() == 1 && loadouts[0].index < kMaxTalentPresetSlots) {
            target_slot = loadouts[0].index;
          } else if (state_->selected_loadout < kMaxTalentPresetSlots) {
            target_slot = state_->selected_loadout;
          }
        }
        // Guard against a trailing auto-save SaveSettings packet arriving right after
        // select_loadout already auto-saved the outgoing slot and switched talents.
        if (target_slot && state_->last_auto_saved_loadout &&
            *target_slot == *state_->last_auto_saved_loadout &&
            *target_slot != state_->selected_loadout &&
            (std::chrono::steady_clock::now() - state_->last_auto_saved_at) <
                std::chrono::milliseconds(1500)) {
          state_->last_auto_saved_loadout.reset();
          target_slot.reset();
        }
        if (target_slot) {
          if (sessions_.guests_.save_talent_preset(state_->identity, *target_slot, std::nullopt,
                                                   true)) {
            state_->ui_preferences.active_talent_preset = static_cast<int>(*target_slot);
            state_->last_auto_saved_loadout.reset();
          }
        }
      }
    }
    feedback.settings_changed = true;
  }
}

void Session::handle_equipment(const wire::ClientRequest& request, Feedback& feedback) {
  settle_equipment_slots();
  wire::Reader fields(request.payload);
  const auto key = state_->operation_key(request.sequence);
  const auto descriptor = [&](std::uint32_t slot) {
    const auto type = fields.varuint();
    const int rarity = type ? fields.u8() : 0;
    return store::EquipmentEntry{slot, type, rarity};
  };
  store::EconomyResult outcome;
  if (request.command == client_command::craft) {
    const auto selected = fields.varuint();
    const auto observed = fields.varuint();
    const auto item = descriptor(0);
    const auto& catalog = *sessions_.world_->catalog();
    const auto type = world::petal_from_client(item.type);
    const auto from = world::rarity_from_client(item.rarity);
    const auto to = world::rarity_from_client(item.rarity + 1);
    const bool valid = type && from && to && catalog.petal(*type).rarities[*from] &&
                       catalog.petal(*type).rarities[*to];
    if (valid) {
      std::mt19937 random(std::random_device{}());
      outcome = sessions_.guests_.craft(
          state_->identity, key, item.type, item.rarity, selected, observed, [&] {
            return store::CraftRoll{std::generate_canonical<double, 32>(random),
                                    std::uniform_int_distribution<std::uint32_t>(1, 4)(random)};
          });
    } else {
      outcome.error = "invalid-craft";
    }
    // Native craft result: bool, source descriptor, outputs, consumed.
    // The following profile supplies the authoritative absolute inventory.
    auto result = wire::Writer{}
                      .varuint(server_command::craft_result)
                      .u8(outcome.success ? 1 : 0)
                      .varuint(item.type);
    if (item.type) {
      result.u8(static_cast<std::uint8_t>(item.rarity));
    }
    result.varuint(outcome.produced).varuint(outcome.consumed);
    feedback.send(result.bytes);
    if (outcome.committed && !outcome.replayed) {
      sessions_.log_craft_activity(*state_, item.type, item.rarity, 1,
                                   outcome.success ? 1u : 0u, outcome.consumed, outcome.produced);
      if (outcome.success && outcome.produced) {
        sessions_.announce_craft(*state_, item.type, item.rarity + 1, outcome.produced);
      }
    }
  } else {
    std::vector<store::EquipmentEntry> items;
    std::optional<std::uint32_t> loadout_index;
    if (request.command == client_command::select_loadout) {
      loadout_index = fields.u8();
      for (std::uint32_t slot = 0; slot < wire::limits::maximum_loadout_slots; ++slot) {
        const auto item = descriptor(slot);
        if (item.type) {
          items.push_back(item);
        }
      }
      // Empty saved loadouts still need an explicit empty descriptor.
      if (items.empty()) {
        items.push_back({0, 0, 0});
      }
    } else {
      const auto slot = fields.u8();
      items.push_back(descriptor(slot));
      if (request.command == client_command::swap_equipment) {
        const auto other = fields.u8();
        items.push_back(descriptor(other));
      }
    }
    const auto valid = std::all_of(items.begin(), items.end(), [&](const auto& item) {
      return available_petal(*sessions_.world_->catalog(), item);
    });
    const auto locked = state_->playing && state_->world
                            ? state_->world->locked_equipment_slots(state_->account)
                            : std::vector<std::size_t>{};
    constexpr std::uint32_t kMaxTalentPresetSlots = 20;
    if (valid && request.command == client_command::select_loadout && loadout_index &&
        *loadout_index < kMaxTalentPresetSlots && state_->ui_preferences.auto_switch_talents &&
        (!state_->is_split() || state_->active_split_part == 0)) {
      const auto saved_settings = sessions_.guests_.settings(state_->identity);
      if (saved_settings.auto_save && state_->selected_loadout < kMaxTalentPresetSlots &&
          state_->selected_loadout != *loadout_index) {
        if (sessions_.guests_.save_talent_preset(state_->identity, state_->selected_loadout,
                                                 std::nullopt, false)) {
          state_->last_auto_saved_loadout = state_->selected_loadout;
          state_->last_auto_saved_at = std::chrono::steady_clock::now();
        }
      }
      const auto switched = sessions_.guests_.apply_talent_preset(
          state_->identity, *loadout_index, locked_minimum_slots(locked));
      if (switched.committed) {
        state_->ui_preferences.active_talent_preset = static_cast<int>(*loadout_index);
        state_->profile_version = std::max(state_->profile_version, switched.version);
        if (state_->world) {
          state_->world->enqueue_talents(state_->account,
                                         sessions_.guests_.talents(state_->identity));
        }
        clear_petal_slots(*state_, state_->pending_deletions);
        if (state_->is_split()) refresh_equipment();
      } else if (state_->ui_preferences.active_talent_preset != -1) {
        // Switching to a loadout with no saved talent preset clears the previously active preset
        // so later edits on this loadout cannot accidentally overwrite the old loadout's preset.
        state_->ui_preferences.active_talent_preset = -1;
        sessions_.guests_.save_ui_preferences(state_->identity, state_->ui_preferences);
      }
    }
    if (state_->is_split()) {
      if (!valid) {
        outcome.error = "invalid-equipment";
      } else if (handle_split_equipment(request, items, loadout_index, feedback)) {
        feedback.profile_changed = true;
        return;
      }
    } else {
      if (valid) {
        outcome = sessions_.guests_.change_equipment(
            state_->identity, key, equipment_operation(request.command), items, loadout_index,
            std::span<const std::size_t>{locked});
      } else {
        outcome.error = "invalid-equipment";
      }
      if (outcome.committed && !outcome.replayed) {
        if (loadout_index) {
          state_->selected_loadout = static_cast<std::uint8_t>(*loadout_index);
        }
        sessions_.log_equipment_activity(*state_, equipment_operation(request.command),
                                         items.size(), loadout_index);
      }
      refresh_equipment();
      if (outcome.committed) {
        const auto slots = sessions_.guests_.equipment_slots(state_->identity);
        if (const auto splitter = find_primary_splitter(state_->equipment, slots)) {
          // Never begin a split while the player is dead or in Bandage fake-death;
          // otherwise equipping Soul Splitter after dying would create phantom or
          // newly living split clones (infinite self-revive).
          if (!state_->playing ||
              (state_->world && state_->world->player_can_split(state_->account))) {
            begin_split(splitter->second);
          }
        }
      }
    }
  }
  feedback.profile_changed = true;
  if (!outcome.error.empty()) {
    feedback.reject(outcome.error);
  }
}

void Session::begin_split(std::uint8_t splitter_rarity) {
  if (state_->playing && (!state_->world || !state_->world->player_can_split(state_->account))) {
    return;
  }
  const auto count = split_part_count(splitter_rarity);
  if (!sessions_.allow_split_squads()) {
    sessions_.leave_squad(state_->identity);
    sessions_.cancel_squad_invites(state_->identity);
    state_->squad_accounts.clear();
  }
  const auto base_talents = sessions_.guests_.talents(state_->identity);
  const auto saved_clone_talents = sessions_.guests_.split_talents(state_->identity);
  const auto restore_clone_talents = [&](std::size_t idx) {
    // Talents bought for this clone earlier persist across deaths; drop them only when
    // they no longer fit the owner's talent budget (e.g. after an admin reset). An
    // explicitly cleared clone stays cleared instead of inheriting the primary's talents.
    if (idx < saved_clone_talents.size() && saved_clone_talents[idx] &&
        sessions_.guests_.within_talent_budget(*saved_clone_talents[idx],
                                               sessions_.guests_.level(state_->identity))) {
      return *saved_clone_talents[idx];
    }
    return base_talents;
  };
  const auto base_conn = core::ConnectionId(
      state_->control_connection != 0 ? state_->control_connection : connection_);
  const auto splitter_type = world::client_petal(world::Petal::splitter);
  const auto base_slots = sessions_.guests_.equipment_slots(state_->identity);
  const auto base_splitter = find_primary_splitter(state_->equipment, base_slots);
  const std::uint32_t splitter_slot =
      (base_splitter && base_splitter->first < wire::Equipment{}.size()) ? base_splitter->first : 0;
  state_->split_parts.clear();
  state_->split_parts.resize(count);
  state_->split_parts[0] = {state_->account, base_conn, state_->life, state_->body,
                            state_->equipment, base_talents, state_->selected_loadout};
  wire::Equipment sibling_equipment{};
  sibling_equipment[splitter_slot] = {splitter_type, splitter_rarity};
  for (std::size_t idx = 1; idx < count; ++idx) {
    state_->split_parts[idx] = {
        world::split_part_account(state_->account, static_cast<std::uint8_t>(idx)),
        world::split_part_connection(base_conn, static_cast<std::uint8_t>(idx)),
        {},
        {},
        sibling_equipment,
        restore_clone_talents(idx),
        0,
    };
  }
  state_->active_split_part = 0;
  if (sessions_.allow_split_squads() && !sessions_.split_single_squad_slot()) {
    if (const auto membership = sessions_.squad_members_.find(state_->identity);
        membership != sessions_.squad_members_.end()) {
      if (const auto found = sessions_.squads_.find(membership->second);
          found != sessions_.squads_.end() &&
          sessions_.squad_total_slots(found->second) > wire::limits::squad_capacity) {
        sessions_.leave_squad(state_->identity);
        sessions_.cancel_squad_invites(state_->identity);
        state_->squad_accounts.clear();
      }
    }
  }
  sync_split_world();
}

void Session::sync_split_world() {
  if (!state_->is_split() || !state_->world || !state_->playing) return;
  const auto base_conn = core::ConnectionId(
      state_->control_connection != 0 ? state_->control_connection : connection_);
  if (!base_conn.valid()) return;
  std::vector<world::Loadout> part_loadouts;
  std::vector<core::TalentSet> part_talents;
  part_loadouts.reserve(state_->split_parts.size());
  part_talents.reserve(state_->split_parts.size());
  for (const auto& part : state_->split_parts) {
    part_loadouts.push_back(world_loadout(part.equipment));
    part_talents.push_back(part.talents);
  }
  if (!state_->world->sync_split_group(state_->account, base_conn, state_->split_parts.size(),
                                       state_->active_split_part, part_loadouts, part_talents)) {
    return;
  }
  for (std::size_t idx = 0; idx < state_->split_parts.size(); ++idx) {
    auto& part = state_->split_parts[idx];
    part.connection = idx == 0 ? base_conn
                               : world::split_part_connection(base_conn, static_cast<std::uint8_t>(idx));
    if (const auto* rec = state_->world->players().find_account(part.account)) {
      part.life = rec->life;
      part.body = rec->body;
    }
  }
}

void Session::cycle_split_part() {
  if (!state_->is_split()) return;
  sync_split_world();
  const auto next_index = (state_->active_split_part + 1) % state_->split_parts.size();
  state_->active_split_part = next_index;
  if (state_->world) {
    state_->world->set_split_active(state_->account, next_index);
  }
  auto& next = state_->split_parts[next_index];
  if (state_->world) {
    if (const auto* rec = state_->world->players().find_account(next.account)) {
      next.life = rec->life;
      next.body = rec->body;
    }
  }
  state_->equipment = next.equipment;
  state_->selected_loadout = next.selected_loadout;
  state_->life = next.life;
  state_->body = next.body;
  if (const auto found = state_->wire_handles.find(next.body);
      found != state_->wire_handles.end()) {
    state_->entity_handle = found->second;
  } else if (next_index == 0) {
    state_->entity_handle = state_->base_player_handle;
  } else if (next.body.valid()) {
    state_->entity_handle = state_->allocate_handle();
    state_->wire_handles[next.body] = state_->entity_handle;
  }
  state_->follow_pending = true;
  state_->camera_glide_steps = 6;
  if (state_->last_input && state_->life.valid() && state_->world) {
    auto carried = *state_->last_input;
    const auto trigger_seq = state_->request_ack + 1;
    carried.sequence = std::max(carried.sequence, trigger_seq);
    if (const auto* rec = state_->world->players().find_life(state_->life)) {
      carried.sequence = std::max(carried.sequence, rec->lastInputSequence + 1);
    }
    state_->pending_input = carried;
  } else {
    state_->pending_input.reset();
  }
  clear_petal_slots(*state_, state_->pending_deletions);
  state_->last_npc_interaction.clear();
  state_->last_equipment.erase(state_->body);
  state_->last_talents.erase(state_->body);
  state_->profile_refresh_pending = true;
}

void Session::unsplit_session(bool preserve_active_position) {
  if (!state_->is_split()) return;
  const auto prev_part0_life = state_->split_parts[0].life;
  const auto part0_equipment = state_->split_parts[0].equipment;
  const auto part0_selected = state_->split_parts[0].selected_loadout;
  if (state_->world) {
    state_->world->clear_split_group(state_->account, preserve_active_position);
  }
  state_->split_parts.clear();
  state_->active_split_part = 0;
  state_->equipment = part0_equipment;
  state_->selected_loadout = part0_selected;
  if (state_->world) {
    if (const auto* base = state_->world->players().find_account(state_->account)) {
      if (prev_part0_life.valid() && prev_part0_life != base->life) {
        state_->base_player_handle = next_player_handle(state_->base_player_handle);
      }
      state_->life = base->life;
      state_->body = base->body;
      if (const auto found = state_->wire_handles.find(base->body);
          found != state_->wire_handles.end()) {
        state_->entity_handle = found->second;
      } else {
        state_->entity_handle = state_->base_player_handle;
      }
    }
  }
  state_->follow_pending = true;
  state_->camera_glide_steps = 0;
  if (state_->last_input && state_->life.valid() && state_->world) {
    auto carried = *state_->last_input;
    const auto trigger_seq = state_->request_ack + 1;
    carried.sequence = std::max(carried.sequence, trigger_seq);
    if (const auto* rec = state_->world->players().find_life(state_->life)) {
      carried.sequence = std::max(carried.sequence, rec->lastInputSequence + 1);
    }
    state_->pending_input = carried;
  } else {
    state_->pending_input.reset();
  }
  clear_petal_slots(*state_, state_->pending_deletions);
  state_->last_npc_interaction.clear();
  state_->last_equipment.erase(state_->body);
  state_->last_talents.erase(state_->body);
  state_->profile_refresh_pending = true;
}

bool Session::handle_split_talents(const wire::ClientRequest& request,
                                   std::optional<std::uint32_t> talent, Feedback& feedback) {
  if (!state_->is_split()) return false;
  const auto active_idx = state_->active_split_part;
  if (active_idx == 0) {
    const auto key = state_->operation_key(request.sequence);
    const auto locked = state_->playing && state_->world
                            ? state_->world->locked_equipment_slots(state_->account)
                            : std::vector<std::size_t>{};
    const auto outcome = sessions_.guests_.change_talents(
        state_->identity, key, talent, request.command != client_command::refund_talent,
        locked_minimum_slots(locked));
    if (outcome.committed) {
      const int active_slot = state_->ui_preferences.active_talent_preset;
      if (active_slot >= 0 && active_slot < 20) {
        sessions_.guests_.save_talent_preset(state_->identity,
                                             static_cast<std::uint32_t>(active_slot),
                                             std::nullopt, false);
      }
      const auto updated_talents = sessions_.guests_.talents(state_->identity);
      state_->split_parts[0].talents = updated_talents;
      if (state_->world) {
        state_->world->enqueue_talents(state_->account, updated_talents);
      }
      clear_petal_slots(*state_, state_->pending_deletions);
      refresh_equipment();
      const auto slots = split_slots_for(*state_, 0);
      if (!find_primary_splitter(state_->split_parts[0].equipment, slots)) {
        unsplit_session(true);
      }
    } else {
      feedback.reject(outcome.error);
    }
    feedback.profile_changed = true;
    return true;
  }
  if (talent && !core::talent_definition(*talent)) {
    feedback.reject("invalid-talent");
    feedback.profile_changed = true;
    return true;
  }
  auto& part = state_->split_parts[active_idx];
  const auto old_slots = split_slots_for(*state_, active_idx);
  auto after = part.talents;
  const bool unlock = request.command != client_command::refund_talent;
  if (!talent) {
    after.clear();
  } else if (unlock) {
    const auto* def = core::talent_definition(*talent);
    for (const auto dep : def->deps) {
      if (!after.contains(dep)) {
        feedback.reject("talent-prerequisite");
        feedback.profile_changed = true;
        return true;
      }
    }
    after.insert(*talent);
    const auto level = sessions_.guests_.level(state_->identity);
    if (!sessions_.guests_.within_talent_budget(after, level)) {
      feedback.reject("insufficient-talent-points");
      feedback.profile_changed = true;
      return true;
    }
  } else {
    after.erase(*talent);
    bool removed{};
    do {
      removed = false;
      for (const auto& def : core::talent_definitions()) {
        if (after.contains(def.id) &&
            std::any_of(def.deps.begin(), def.deps.end(),
                        [&](auto dep) { return !after.contains(dep); })) {
          after.erase(def.id);
          removed = true;
        }
      }
    } while (removed);
  }
  std::size_t new_slots = core::talent_effects(after).slots;
  if (state_->playing && state_->world) {
    for (const auto locked : state_->world->locked_equipment_slots(part.account)) {
      new_slots = std::max(new_slots, locked + 1);
    }
  }
  part.talents = std::move(after);
  // Clone talents are not part of the profile; persist them so they survive the group's death.
  (void)sessions_.guests_.save_split_talents(state_->identity,
                                             static_cast<std::uint32_t>(active_idx),
                                             part.talents);
  if (new_slots != old_slots) {
    part.equipment = remap_split_equipment(part.equipment, old_slots, new_slots);
    state_->equipment = part.equipment;
  }
  if (state_->world) {
    state_->world->enqueue_talents(part.account, part.talents);
    state_->world->enqueue_loadout(part.account, world_loadout(part.equipment));
  }
  state_->last_talents.erase(state_->body);
  state_->last_equipment.erase(state_->body);
  clear_petal_slots(*state_, state_->pending_deletions);
  if (!find_primary_splitter(part.equipment, new_slots)) {
    const auto p0_slots = split_slots_for(*state_, 0);
    const auto p0_splitter = find_primary_splitter(state_->split_parts[0].equipment, p0_slots);
    unsplit_session(true);
    if (p0_splitter) {
      const auto p0_locked = state_->playing && state_->world
                                 ? state_->world->locked_equipment_slots(state_->account)
                                 : std::vector<std::size_t>{};
      (void)sessions_.guests_.change_equipment(
          state_->identity, state_->operation_key(request.sequence) + ":unsplit",
          store::equipment_operation::unequip_to_inventory,
          {{p0_splitter->first, world::client_petal(world::Petal::splitter),
            static_cast<int>(p0_splitter->second)}},
          std::nullopt, std::span<const std::size_t>{p0_locked});
      refresh_equipment();
    }
  }
  feedback.profile_changed = true;
  return true;
}

bool Session::handle_split_equipment(const wire::ClientRequest& request,
                                     const std::vector<store::EquipmentEntry>& items,
                                     std::optional<std::uint32_t> loadout_index,
                                     Feedback& feedback) {
  const auto active_idx = state_->active_split_part;
  const auto active_slots = split_slots_for(*state_, active_idx);
  const auto splitter_type = world::client_petal(world::Petal::splitter);
  const auto current_splitter = find_primary_splitter(state_->equipment, active_slots);
  // Clicking the equipped Soul Splitter on the hotbar sends assign_secondary on that primary slot;
  // selecting Soul Splitter of the same rarity from inventory sends equip_from_inventory.
  if (current_splitter && items.size() == 1 && items[0].type == splitter_type &&
      static_cast<std::uint8_t>(items[0].rarity) == current_splitter->second) {
    if (request.command == client_command::assign_secondary && items[0].slot < active_slots &&
        state_->equipment[items[0].slot].type == splitter_type) {
      cycle_split_part();
      feedback.profile_changed = true;
      return true;
    }
    if (request.command == client_command::equip_from_inventory &&
        items[0].slot < active_slots) {
      cycle_split_part();
      feedback.profile_changed = true;
      return true;
    }
  }
  for (const auto& item : items) {
    if (item.slot >= 2 * active_slots || item.slot >= wire::limits::maximum_loadout_slots) {
      feedback.reject("invalid-equipment");
      return true;
    }
  }
  const auto active_account = state_->active_account();
  const auto locked_slots = state_->playing && state_->world
                                ? state_->world->locked_equipment_slots(active_account)
                                : std::vector<std::size_t>{};
  wire::Equipment after = state_->equipment;
  std::vector<std::pair<std::size_t, wire::Equipment::value_type>> locked_items;
  for (const auto slot : locked_slots) {
    if (slot >= active_slots || !after[slot].type) {
      feedback.reject("bandage-locked");
      return true;
    }
    locked_items.emplace_back(slot, after[slot]);
    if (!loadout_index && std::ranges::any_of(items, [&](const auto& item) {
          return item.slot == slot;
        })) {
      feedback.reject(after[slot].type == world::client_petal(world::Petal::bandage)
                          ? "bandage-locked"
                          : "petal-locked");
      return true;
    }
  }
  const auto matches = [&](const store::EquipmentEntry& expected) {
    const auto& cur = after[expected.slot];
    return cur.type == expected.type &&
           (expected.type == 0 || cur.rarity == static_cast<std::uint8_t>(expected.rarity));
  };
  const auto set_slot = [&](std::uint32_t slot, std::uint32_t type, int rarity) {
    after[slot] = type ? wire::Equipment::value_type{type, static_cast<std::uint8_t>(rarity)}
                       : wire::Equipment::value_type{};
  };
  const auto op = equipment_operation(request.command);
  if ((op == store::equipment_operation::equip_from_inventory ||
       op == store::equipment_operation::assign_secondary) &&
      items.size() == 1) {
    set_slot(items[0].slot, items[0].type, items[0].rarity);
  } else if (op == store::equipment_operation::unequip_to_inventory && items.size() == 1 &&
             matches(items[0])) {
    set_slot(items[0].slot, 0, 0);
  } else if (op == store::equipment_operation::swap && items.size() == 2 &&
             items[0].slot != items[1].slot && matches(items[0]) && matches(items[1])) {
    set_slot(items[0].slot, items[1].type, items[1].rarity);
    set_slot(items[1].slot, items[0].type, items[0].rarity);
  } else if (op == store::equipment_operation::select_loadout) {
    after = {};
    auto available = owned_inventory_counts(sessions_.guests_, state_->identity);
    for (std::size_t p = 0; p < state_->split_parts.size(); ++p) {
      if (p == active_idx) continue;
      const auto& eq = state_->split_parts[p].equipment;
      const auto p_slots = split_slots_for(*state_, p);
      bool shared_skipped = false;
      for (std::size_t s = 0; s < eq.size(); ++s) {
        const auto& item = eq[s];
        if (!item.type) continue;
        if (current_splitter && item.type == splitter_type &&
            item.rarity == current_splitter->second && s < p_slots && !shared_skipped) {
          shared_skipped = true;
          continue;
        }
        if (const auto found = available.find({item.type, static_cast<int>(item.rarity)});
            found != available.end() && found->second > 0) {
          --found->second;
        }
      }
    }
    for (const auto& [slot, item] : locked_items) {
      after[slot] = item;
      if (const auto found = available.find({item.type, static_cast<int>(item.rarity)});
          found != available.end() && found->second > 0) {
        --found->second;
      }
    }
    for (const auto& item : items) {
      if (std::ranges::any_of(locked_items, [&](const auto& entry) {
            return entry.first == item.slot;
          })) {
        continue;
      }
      if (item.type) {
        const auto found = available.find({item.type, item.rarity});
        if (found == available.end() || found->second <= 0) continue;
        --found->second;
      }
      set_slot(item.slot, item.type, item.rarity);
    }
  } else {
    feedback.reject("stale-equipment");
    return true;
  }
  const auto next_splitter = find_primary_splitter(after, active_slots);
  const auto key = state_->operation_key(request.sequence);
  if (!next_splitter) {
    // Removing Soul Splitter from primary slots merges the flower back into one.
    const auto p0_slots = split_slots_for(*state_, 0);
    const auto p0_splitter = find_primary_splitter(state_->split_parts[0].equipment, p0_slots);
    unsplit_session(true);
    const auto p0_locked = state_->playing && state_->world
                               ? state_->world->locked_equipment_slots(state_->account)
                               : std::vector<std::size_t>{};
    store::EconomyResult outcome;
    if (active_idx == 0) {
      outcome = sessions_.guests_.change_equipment(state_->identity, key, op, items, loadout_index,
                                                   std::span<const std::size_t>{p0_locked});
      if (outcome.committed && !outcome.replayed) {
        if (loadout_index) {
          state_->selected_loadout = static_cast<std::uint8_t>(*loadout_index);
        }
        sessions_.log_equipment_activity(*state_, equipment_operation(request.command),
                                         items.size(), loadout_index);
      }
    } else if (p0_splitter) {
      outcome = sessions_.guests_.change_equipment(
          state_->identity, key, store::equipment_operation::unequip_to_inventory,
          {{p0_splitter->first, splitter_type, static_cast<int>(p0_splitter->second)}},
          std::nullopt, std::span<const std::size_t>{p0_locked});
    }
    refresh_equipment();
    feedback.profile_changed = true;
    if (!outcome.error.empty()) {
      feedback.reject(outcome.error);
    }
    return true;
  }
  const auto next_rarity = next_splitter->second;
  const bool rarity_changed = !current_splitter || current_splitter->second != next_rarity;
  auto candidate_parts = state_->split_parts;
  if (rarity_changed) {
    for (std::size_t p = 0; p < candidate_parts.size(); ++p) {
      if (p == active_idx) continue;
      const auto p_slots = split_slots_for(*state_, p);
      if (const auto sp = find_primary_splitter(candidate_parts[p].equipment, p_slots)) {
        candidate_parts[p].equipment[sp->first].rarity = next_rarity;
      }
    }
  }
  if (!validate_split_inventory(sessions_.guests_, state_->identity, candidate_parts, active_idx,
                                after, next_rarity)) {
    feedback.reject("item-not-available");
    return true;
  }
  if (active_idx == 0) {
    const auto outcome = sessions_.guests_.change_equipment(
        state_->identity, key, op, items, loadout_index,
        std::span<const std::size_t>{locked_slots});
    if (!outcome.committed) {
      feedback.reject(outcome.error);
      return true;
    }
  }
  state_->split_parts = std::move(candidate_parts);
  state_->split_parts[active_idx].equipment = after;
  if (loadout_index) {
    state_->split_parts[active_idx].selected_loadout = static_cast<std::uint8_t>(*loadout_index);
    state_->selected_loadout = static_cast<std::uint8_t>(*loadout_index);
  }
  state_->equipment = after;
  state_->last_equipment.erase(state_->body);
  if (rarity_changed) {
    const auto target_count = split_part_count(next_rarity);
    const auto base_conn = core::ConnectionId(
        state_->control_connection != 0 ? state_->control_connection : connection_);
    const auto base_talents = state_->split_parts[0].talents;
    if (target_count < state_->split_parts.size()) {
      state_->split_parts.resize(target_count);
      if (state_->active_split_part >= target_count) {
        state_->active_split_part = 0;
        state_->equipment = state_->split_parts[0].equipment;
        state_->selected_loadout = state_->split_parts[0].selected_loadout;
        state_->life = state_->split_parts[0].life;
        state_->body = state_->split_parts[0].body;
        state_->entity_handle = state_->base_player_handle;
        state_->follow_pending = true;
      }
    } else if (target_count > state_->split_parts.size()) {
      const auto p0_slots_upg = split_slots_for(*state_, 0);
      const auto p0_sp_upg = find_primary_splitter(state_->split_parts[0].equipment, p0_slots_upg);
      const std::uint32_t upg_slot =
          (p0_sp_upg && p0_sp_upg->first < wire::Equipment{}.size())
              ? p0_sp_upg->first
              : (next_splitter->first < wire::Equipment{}.size() ? next_splitter->first : 0);
      wire::Equipment sibling_equipment{};
      sibling_equipment[upg_slot] = {splitter_type, next_rarity};
      const auto saved_clone_talents = sessions_.guests_.split_talents(state_->identity);
      for (std::size_t idx = state_->split_parts.size(); idx < target_count; ++idx) {
        auto part_talents = base_talents;
        // A clone added by a rarity upgrade keeps the talents persisted for that part.
        if (idx < saved_clone_talents.size() && saved_clone_talents[idx] &&
            sessions_.guests_.within_talent_budget(*saved_clone_talents[idx],
                                                   sessions_.guests_.level(state_->identity))) {
          part_talents = *saved_clone_talents[idx];
        }
        state_->split_parts.push_back({
            world::split_part_account(state_->account, static_cast<std::uint8_t>(idx)),
            world::split_part_connection(base_conn, static_cast<std::uint8_t>(idx)),
            {},
            {},
            sibling_equipment,
            part_talents,
            0,
        });
      }
    }
    if (active_idx != 0) {
      const auto p0_slots = split_slots_for(*state_, 0);
      if (const auto p0_sp = find_primary_splitter(state_->split_parts[0].equipment, p0_slots)) {
        const auto p0_locked = state_->playing && state_->world
                                   ? state_->world->locked_equipment_slots(state_->account)
                                   : std::vector<std::size_t>{};
        (void)sessions_.guests_.change_equipment(
            state_->identity, key + ":sync-rarity",
            store::equipment_operation::equip_from_inventory,
            {{p0_sp->first, splitter_type, static_cast<int>(next_rarity)}}, std::nullopt,
            std::span<const std::size_t>{p0_locked});
      }
    }
    sync_split_world();
    feedback.profile_changed = true;
    if (sessions_.allow_split_squads() && !sessions_.split_single_squad_slot()) {
      sessions_.reconcile_squads();
    }
  }
  if (state_->world) {
    state_->world->enqueue_loadout(state_->active_account(), world_loadout(state_->equipment));
  }
  return true;
}

void Session::handle_npc(const wire::ClientRequest& request, Feedback& feedback) {
  wire::Reader fields(request.payload);
  const auto key = state_->operation_key(request.sequence);
  const auto now = sessions_.unix_seconds();
  store::NpcResult outcome;
  const auto kind = request.command == client_command::trade ? world::MapObjectKind::trader
                    : request.command == client_command::oracle_craft ? world::MapObjectKind::oracle
                    : request.command == client_command::forge ? world::MapObjectKind::titan
                    : request.command == client_command::absorb ? world::MapObjectKind::crystal
                                                              : world::MapObjectKind::assembler;
  const auto npc = sessions_.current(state_)
                       ? usable_npc(*state_, kind, sessions_.router_)
                       : std::nullopt;
  std::uint32_t log_type{}, log_selected{}, log_recipe{}, log_count{};
  int log_rarity{};
  if (request.command == client_command::assemble) {
    const auto recipe = fields.u8();
    const auto rarity = fields.varuint();
    const auto count = fields.varuint();
    log_recipe = recipe;
    log_rarity = static_cast<int>(rarity);
    log_count = count;
    const bool is_custom =
        npc && recipe == wire::limits::custom_assembler_recipe && npc->custom_assembler_recipe;
    if (!npc || npc->assembler_recipe != recipe ||
        (!is_custom && world::client_rarity(npc->rarity) != rarity)) {
      outcome.error = "assembler-offer-unavailable";
    } else if (npc->assembler_uses_remaining &&
               (count == 0 || count > *npc->assembler_uses_remaining)) {
      outcome.error = "assembler-uses-exceeded";
    } else if (is_custom) {
      outcome = sessions_.guests_.assemble_custom(
          state_->identity, key, *npc->custom_assembler_recipe, count, now);
      if (outcome.committed && !outcome.replayed && outcome.success) {
        for (const auto& output : npc->custom_assembler_recipe->outputs) {
          if (!output.type) continue;
          sessions_.announce_craft(*state_, output.type, static_cast<int>(output.rarity),
                                   output.count * count);
        }
        if (state_->world && npc->assembler_uses_remaining) {
          state_->world->consume_assembler_uses(npc->id, count);
        }
      }
    } else {
      outcome = sessions_.guests_.assemble(state_->identity, key, recipe,
                                           static_cast<int>(rarity), count, now);
      if (outcome.committed && !outcome.replayed && outcome.success) {
        for (const auto& output : core::assembler_recipes[recipe].outputs) {
          if (!output.type) continue;
          sessions_.announce_craft(*state_, output.type, static_cast<int>(rarity),
                                   output.count * count);
        }
        if (state_->world && npc->assembler_uses_remaining) {
          state_->world->consume_assembler_uses(npc->id, count);
        }
      }
    }
    if (recipe <= wire::limits::maximum_assembler_recipe &&
        rarity <= wire::limits::maximum_rarity) {
      feedback.send(wire::assemble_result_command(outcome.success, recipe,
                                                  static_cast<std::uint8_t>(rarity), count));
    }
  } else {
    const auto selected = request.command == client_command::absorb ? fields.varuint() : 0;
    if (request.command == client_command::absorb) (void)fields.varuint();
    const auto type = fields.varuint();
    const int rarity = type ? fields.u8() : 0;
    log_type = type;
    log_rarity = rarity;
    log_selected = selected;
    if (!npc) {
      outcome.error = "npc-unavailable";
    } else if (request.command == client_command::trade) {
      outcome = sessions_.guests_.trade(state_->identity, key, type, rarity, now);
    } else if (request.command == client_command::oracle_craft) {
      outcome = sessions_.guests_.oracle_craft(state_->identity, key, type, rarity, now);
      if (outcome.committed && !outcome.replayed && outcome.success) {
        sessions_.announce_craft(*state_, type, rarity + 1, outcome.produced);
      }
    } else if (request.command == client_command::absorb) {
      outcome = sessions_.guests_.absorb(state_->identity, key, {{type, rarity, selected}}, now);
      if (outcome.committed) enqueue_progression(*state_, sessions_.guests_);
    } else if (rarity != wire::limits::maximum_droppable_rarity ||
               !core::forgeable_petal(type)) {
      outcome.error = "invalid-forge";
    } else if (state_->pending_forge) {
      outcome.error = "forge-pending";
    } else {
      const auto delay = std::uniform_real_distribution<double>(0, 5)(sessions_.npc_random_);
      state_->pending_forge =
          LogicalSession::PendingForge{key, type, state_->world->id(), npc->id,
                                       state_->life, now + delay};
      return;
    }
    if (request.command == client_command::trade) {
      feedback.send(wire::trade_result_command(outcome.success));
    } else if (request.command == client_command::oracle_craft) {
      feedback.send(wire::oracle_craft_result_command(outcome.success));
    } else if (request.command == client_command::forge) {
      feedback.send(wire::forge_result_command(false));
    } else if (type > 0 && type <= wire::limits::maximum_item_type &&
               rarity <= wire::limits::maximum_droppable_rarity) {
      feedback.send(wire::absorb_result_command(selected, type, static_cast<std::uint8_t>(rarity),
                                               outcome.success));
    }
  }
  if (outcome.committed && !outcome.replayed) {
    const char* npc_kind = request.command == client_command::trade        ? "trade"
                           : request.command == client_command::oracle_craft ? "oracle"
                           : request.command == client_command::forge        ? "forge"
                           : request.command == client_command::absorb       ? "absorb"
                                                                             : "assemble";
    std::string detail = "{\"npc\":" + core::quote_json(npc_kind);
    if (request.command == client_command::assemble) {
      detail += ",\"recipe\":" + std::to_string(log_recipe) +
                ",\"rarity\":" + std::to_string(log_rarity) +
                ",\"count\":" + std::to_string(log_count);
    } else {
      detail += ",\"petalType\":" + std::to_string(log_type) +
                ",\"rarity\":" + std::to_string(log_rarity);
      if (request.command == client_command::absorb) {
        detail += ",\"selected\":" + std::to_string(log_selected);
      }
    }
    detail += ",\"success\":" + std::string(outcome.success ? "true" : "false") +
              ",\"consumed\":" + std::to_string(outcome.consumed) +
              ",\"produced\":" + std::to_string(outcome.produced) +
              ",\"xp\":" + std::to_string(outcome.experience_gained) + "}";
    sessions_.log_activity(*state_, "npc", std::move(detail));
  }
  feedback.profile_changed = true;
  if (!outcome.error.empty()) feedback.reject(outcome.error);
}

void Session::finish_forge() {
  if (!sessions_.current(state_) || !state_->pending_forge ||
      state_->pending_forge->ready_at > sessions_.unix_seconds()) {
    return;
  }
  const auto attempt = std::move(*state_->pending_forge);
  state_->pending_forge.reset();
  const auto npc = usable_npc(*state_, world::MapObjectKind::titan, sessions_.router_);
  store::NpcResult outcome;
  if (!npc || state_->world->id() != attempt.world || state_->life != attempt.life ||
      npc->id != attempt.npc) {
    outcome.error = "npc-unavailable";
  } else {
    outcome = sessions_.guests_.forge(state_->identity, attempt.operation, attempt.type,
                                      sessions_.unix_seconds());
  }
  if (outcome.committed) {
    if (!outcome.replayed) {
      sessions_.log_activity(*state_, "npc",
                             "{\"npc\":\"forge\",\"petalType\":" + std::to_string(attempt.type) +
                                 ",\"success\":" + std::string(outcome.success ? "true" : "false") +
                                 ",\"produced\":" + std::to_string(outcome.produced) + "}");
    }
    if (outcome.success && !outcome.replayed) {
      sessions_.announce_craft(*state_, attempt.type, world::client_rarity(world::Rarity::unique),
                               outcome.produced);
    }
    sessions_.invalidate_forge_projection();
    refresh_equipment();
    if (!outcome.displaced_account.empty()) {
      sessions_.refresh_admin_profile(outcome.displaced_account);
    }
  }
  sessions_.queue_social(*state_, wire::forge_result_command(outcome.success));
  if (!outcome.error.empty()) {
    sessions_.queue_social(*state_, wire::notice_command("Action rejected: " + outcome.error));
  }
}

}  // namespace florr::app
