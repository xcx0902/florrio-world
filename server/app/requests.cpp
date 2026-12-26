#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "app/world_projection.hpp"
#include "core/hash.hpp"
#include "core/npc_rules.hpp"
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
  const auto* player = state.world->players().find_account(state.account);
  if (!player || player->life != state.life || player->body != state.body) {
    return std::nullopt;
  }
  const auto& map = state.world->map().map_id();
  const bool correct_map =
      (kind == world::MapObjectKind::trader && map == "desert") ||
      (kind == world::MapObjectKind::oracle && map == "ocean") ||
      (kind == world::MapObjectKind::titan && map == "jungle") ||
      (kind == world::MapObjectKind::assembler && map == "factory") ||
      (kind == world::MapObjectKind::crystal && map == "crystal_room");
  return correct_map ? state.world->nearby_npc(state.account, kind) : std::nullopt;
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
  std::unique_lock<std::mutex> admission;
  if (std::ranges::any_of(batch.records, [&](const auto& request) {
        return request.sequence > state_->request_ack &&
               request.command != client_command::input &&
               request.command != client_command::renderer_state &&
               request.command != client_command::renderer_scale &&
               request.command != client_command::chat_command &&
               request.command != client_command::ready;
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
    throw std::runtime_error("Account token was reset");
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
        if (!sessions_.join_rift(*state_)) {
          feedback.reject("rift-match-unavailable");
          return;
        }
        // The native Ready button queues its request with a single 1.
        // Entering the world is the authoritative session transition; it
        // is never inferred from a client-side gate or written into the
        // browser. The next publisher tick commits the spawn records.
        auto& world = *state_->world;
        world.enqueue_join(state_->account, core::ConnectionId(connection_));
        state_->join_requested_at = world.tick();
        // Effects before the Ready transition are not part of this view.
        state_->event_cursor = world.event_cursor();
        state_->playing = true;
        state_->spawn_pending = true;
        state_->control_connection = connection_;
      }
      break;
    case client_command::continue_after_death:
      if (state_->playing && state_->life.valid()) {
        // Continue precedes the shared leave-run request.
        if (auto* world = state_->world; world != nullptr) {
          const auto* player = world->players().find_life(state_->life);
          if (player != nullptr && player->phase == sim::PlayerPhase::dead) {
            leave_world();
          }
        }
      }
      break;
    case client_command::leave_run:
      if (state_->playing) {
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
                                               catalog.shop_rules(), sessions_.unix_seconds());
      } else {
        store::ShopOffer offer;
        offer.type = fields.varuint();
        if (offer.type) offer.rarity = fields.u8();
        const auto discount = fields.varuint();
        if (discount > wire::limits::maximum_shop_discount || !fields.empty()) {
          feedback.reject("invalid-shop-purchase");
          break;
        }
        offer.discount = static_cast<std::uint8_t>(discount);
        outcome = sessions_.guests_.buy_shop_petal(state_->identity, key, offer,
                                                    catalog.shop_rules(), sessions_.unix_seconds());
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
      const auto key = state_->operation_key(request.sequence);
      const auto locked = state_->playing && state_->world
                              ? state_->world->locked_bandage_slot(state_->account)
                              : std::nullopt;
      const auto outcome = sessions_.guests_.change_talents(
          state_->identity, key, talent, request.command != client_command::refund_talent,
          locked ? static_cast<std::uint32_t>(*locked + 1) : 0);
      if (outcome.committed) {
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
    case client_command::chat_command:
      break;  // Recognize the legacy record for sequencing only.
    default:
      if (sessions_.rift_mode()) return;
      sessions_.receive_social(*state_, request.command, request.payload);
      break;
  }
}

void Session::handle_input(const wire::ClientRequest& request) {
  ++state_->input_requests;
  wire::Reader fields(request.payload);
  const auto buttons = fields.varuint();
  if (buttons > std::numeric_limits<std::uint8_t>::max()) {
    throw std::runtime_error("Unsupported input button flags");
  }
  const auto angle = fields.f32();
  const auto distance = fields.f32();
  const auto field3 = fields.u8();
  const auto zoom = fields.f32();
  const sim::PlayerInput input{
      request.sequence, static_cast<std::uint8_t>(buttons), angle, distance, field3, zoom};
  const auto control = core::ConnectionId(
      state_->control_connection != 0 ? state_->control_connection : connection_);
  if (auto* world = state_->world; world != nullptr && state_->life.valid() &&
                                   !state_->transfer_pending &&
                                   state_->transfer_animation == LogicalSession::TransferAnimation::none &&
                                   state_->last_confirmed_tick >= state_->receipt_floor) {
    // The native Rift death screen holds input bit 3 while waiting for Revive.
    if (state_->rift && (buttons & 8)) sessions_.revive_rift(*state_);
    world->enqueue_input(control, state_->life, input);
  } else if (!state_->life.valid() && state_->receipt_floor == 0) {
    state_->pending_input = input;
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
      !settings.extra_fields.empty()) {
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
    } else if (settings.hide_other_petals) {
      state_->hide_other_petals = *settings.hide_other_petals;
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
    if (outcome.committed && !outcome.replayed && outcome.success && outcome.produced) {
      sessions_.announce_craft(*state_, item.type, item.rarity + 1, outcome.produced);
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
                            ? state_->world->locked_bandage_slot(state_->account)
                            : std::nullopt;
    if (valid) {
      outcome = sessions_.guests_.change_equipment(
          state_->identity, key, equipment_operation(request.command), items, loadout_index, locked);
    } else {
      outcome.error = "invalid-equipment";
    }
    if (outcome.committed && !outcome.replayed && loadout_index) {
      state_->selected_loadout = static_cast<std::uint8_t>(*loadout_index);
    }
    refresh_equipment();
  }
  feedback.profile_changed = true;
  if (!outcome.error.empty()) {
    feedback.reject(outcome.error);
  }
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
  if (request.command == client_command::assemble) {
    const auto recipe = fields.u8();
    const auto rarity = fields.varuint();
    const auto count = fields.varuint();
    if (!npc || npc->assembler_recipe != recipe ||
        world::client_rarity(npc->rarity) != rarity) {
      outcome.error = "assembler-offer-unavailable";
    } else {
      outcome = sessions_.guests_.assemble(state_->identity, key, recipe,
                                           static_cast<int>(rarity), count, now);
      if (outcome.committed && !outcome.replayed && outcome.success) {
        for (const auto& output : core::assembler_recipes[recipe].outputs) {
          if (!output.type) continue;
          sessions_.announce_craft(*state_, output.type, static_cast<int>(rarity),
                                   output.count * count);
        }
      }
    }
    if (recipe < core::assembler_recipes.size() && rarity <= wire::limits::maximum_rarity) {
      feedback.send(wire::assemble_result_command(outcome.success, recipe,
                                                  static_cast<std::uint8_t>(rarity), count));
    }
  } else {
    const auto selected = request.command == client_command::absorb ? fields.varuint() : 0;
    if (request.command == client_command::absorb) (void)fields.varuint();
    const auto type = fields.varuint();
    const int rarity = type ? fields.u8() : 0;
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
