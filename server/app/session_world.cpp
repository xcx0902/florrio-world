#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "wire/reader.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::app {

void Sessions::reload_spawn_area_settings() {
  auto settings = guests_.world_settings(true);
  world_->set_spawn_area_settings(settings.area_per_mob, std::move(settings.area_per_mob_overrides));
  if (router_) {
    for (const auto& [id, instance] : router_->worlds()) {
      (void)id;
      if (instance != world_) instance->share_spawn_settings(*world_);
    }
  }
}

namespace {
void discard_world_projection(LogicalSession& state) {
  // Social effects retain their original ticks across a map transfer. Private
  // roster entities are map-independent; invitations on the old view are
  // rebuilt with the destination view. Combat/source-map records are retired.
  std::erase_if(state.pending, [](const auto& entry) { return !entry.social; });
  for (auto& entry : state.pending) {
    std::erase_if(entry.records,
                  [](const auto& record) { return wire::Reader(record).u32() == view_handle; });
  }
}

void unique_deletions(std::vector<std::uint32_t>& deleted) {
  std::sort(deleted.begin(), deleted.end());
  deleted.erase(std::unique(deleted.begin(), deleted.end()), deleted.end());
}

void retire_map(LogicalSession& state) {
  collect_region_deletions(state, state.pending_deletions);
  state.pending_deletions.push_back(region_handle);
  state.pending_deletions.push_back(view_handle);
  unique_deletions(state.pending_deletions);
  discard_world_projection(state);
  state.pending_input.reset();
  state.world_baseline = false;
}
}  // namespace
void Session::leave_world() {
  sessions_.cancel_squad_invites(state_->identity);
  state_->squad_accounts.clear();
  const auto next_handle = next_player_handle(state_->entity_handle);
  state_->guild_accounts.clear();
  if (auto* world = state_->world; world != nullptr) {
    world->enqueue_leave(core::ConnectionId(state_->control_connection), sim::LeaveKind::voluntary);
    const auto spawn = world->spawn_point();
    state_->entity_x = static_cast<float>(spawn.x);
    state_->entity_y = static_cast<float>(spawn.y);
  }
  for (const auto& [entity, handle] : state_->wire_handles) {
    (void)entity;
    state_->pending_deletions.push_back(handle);
  }
  clear_petal_slots(*state_, state_->pending_deletions);
  unique_deletions(state_->pending_deletions);
  state_->entity_handle = next_handle;
  clear_entity_cache(*state_);
  state_->life = {};
  state_->body = {};
  state_->pending_input.reset();
  state_->playing = false;
  state_->join_requested_at.reset();
  state_->last_confirmed_tick = 0;
  state_->receipt_floor = state_->world_tick + 1;
  state_->spawn_pending = false;
  state_->follow_pending = false;
  state_->world_baseline = false;
  state_->transfer_animation = LogicalSession::TransferAnimation::none;
  state_->transfer_source_petals.clear();
  state_->start_page_pending = true;
  settle_equipment_slots();
  if (sessions_.router_ && sessions_.router_->abandon_termite_mound(state_->account)) {
    sync_world();
  }
}

void Session::sync_world() {
  if (!state_) {
    return;
  }
  if (state_->join_requested_at && state_->world &&
      state_->world->tick() > *state_->join_requested_at) {
    state_->join_requested_at.reset();
    const auto* player = state_->world->players().find_account(state_->account);
    if (!player || !player->life.valid() || player->phase == sim::PlayerPhase::departed) {
      // The join was processed but rejected. Restore the native Ready view;
      // queuing a leave here would detach a retry joining on the next step.
      state_->playing = false;
      state_->spawn_pending = false;
      state_->life = {};
      state_->body = {};
      state_->pending_input.reset();
      state_->follow_pending = false;
      state_->world_baseline = false;
      state_->last_confirmed_tick = 0;
      state_->receipt_floor = state_->world_tick + 1;
      state_->start_page_pending = true;
    }
  }
  if (!sessions_.router_) {
    return;
  }
  auto* destination = sessions_.router_->world_for(state_->account);
  if (!destination || destination == state_->world) {
    persist_world_progress();
    return;
  }
  if (state_->rift) {
    const auto* arrival = destination->players().find_account(state_->account);
    // Rift settlement queues a fresh join. Retire the source only when its
    // replacement can be projected in the same snapshot.
    if (!arrival || !arrival->life.valid() || !arrival->body.valid()) return;
  }
  if (sessions_.squad_scope(state_->world) != sessions_.squad_scope(destination)) {
    sessions_.leave_squad(state_->identity);
  }
  state_->squad_accounts.clear();
  if (!state_->playing) {
    retire_map(*state_);
    state_->world = destination;
    const auto spawn = destination->spawn_point();
    state_->entity_x = static_cast<float>(spawn.x);
    state_->entity_y = static_cast<float>(spawn.y);
    state_->life = {};
    state_->body = {};
    state_->follow_pending = false;
    state_->spawn_pending = false;
    state_->start_page_pending = true;
    state_->start_page_map_pending = true;
    state_->transfer_pending = false;
    state_->transfer_animation = LogicalSession::TransferAnimation::none;
    state_->transfer_source_petals.clear();
    state_->receipt_floor = state_->world_tick + 1;
    state_->event_cursor = destination->event_cursor();
    enqueue_progression(*state_, sessions_.guests_);
    destination->enqueue_name(state_->account, state_->name);
    destination->enqueue_loadout(state_->account, world_loadout(state_->equipment));
    state_->world_progress_pending = true;
    persist_world_progress();
    return;
  }
  state_->transfer_source_position = {state_->entity_x, state_->entity_y};
  state_->transfer_source_portal.reset();
  state_->transfer_source_spin_completed = false;
  bool immediate_transfer = state_->rift &&
      (destination->map().map_id() == "br/hel" || destination->map().map_id() == "br/victory");
  for (const auto& [identity, operation] : sessions_.router_->operations()) {
    (void)identity;
    if (operation.account == state_->account && operation.source_life == state_->life &&
        operation.committed()) {
      state_->transfer_source_position = operation.source_position;
      state_->transfer_source_portal = operation.source_portal;
      state_->transfer_source_spin_completed = operation.source_spin_completed;
      immediate_transfer = operation.immediate;
      break;
    }
  }
  const auto previous_body = state_->last_entities.find(state_->body);
  const auto previous_center = previous_body != state_->last_entities.end()
                                   ? previous_body->second.position
                                   : state_->transfer_source_position;
  state_->transfer_source_radius =
      previous_body != state_->last_entities.end() ? previous_body->second.radius : 25;
  state_->transfer_source_flags = previous_body != state_->last_entities.end()
                                      ? (previous_body->second.appearance_flags & ~3u) |
                                            (previous_body->second.attack ? 1u : 0u) |
                                            (previous_body->second.defend ? 2u : 0u)
                                      : 0;
  state_->transfer_petal_speed = state_->world->combat_rules().orbit_speed;
  if (const auto* moved = destination->players().find_account(state_->account)) {
    state_->transfer_petal_speed += destination->talent_stats(state_->account).rotation - 2.5 +
                                    destination->player_stats(moved->life).orbit_speed_multiplier -
                                    1;
  }
  if (const auto* equipped = destination->loadout(state_->account)) {
    const auto yin_yang = std::count_if(
        equipped->begin(), equipped->begin() + destination->talent_stats(state_->account).slots,
        [](const auto& slot) { return slot.kind == world::Petal::yin_yang; });
    if (yin_yang % 2) {
      state_->transfer_petal_speed = -state_->transfer_petal_speed;
    }
  }
  state_->transfer_source_petals.clear();
  for (const auto& [entity, handle] : state_->wire_handles) {
    const auto cached = state_->last_entities.find(entity);
    if (cached != state_->last_entities.end() && cached->second.kind == world::EntityKind::petal &&
        cached->second.owner_life == state_->life) {
      state_->transfer_source_petals.push_back({handle, cached->second.position - previous_center,
                                                cached->second.radius, wire_angle(cached->second)});
    }
  }
  state_->pending_deletions.push_back(state_->entity_handle);
  // Never accept old map receipts as confirmation of the destination baseline.
  retire_map(*state_);
  std::erase(state_->pending_deletions, 0u);
  state_->last_confirmed_tick = 0;
  // Departure receipts must not authorize destination input or close
  // the operation. Install the real floor when publishing its baseline.
  state_->receipt_floor = std::numeric_limits<std::uint32_t>::max();
  state_->transfer_pending = true;
  state_->transfer_source_handle = state_->entity_handle;
  state_->transfer_animation = immediate_transfer ? LogicalSession::TransferAnimation::none
                                                  : LogicalSession::TransferAnimation::queued;
  state_->world = destination;
  enqueue_progression(*state_, sessions_.guests_);
  state_->world_progress_pending = true;
  if (const auto* player = destination->players().find_account(state_->account)) {
    if (state_->life != player->life) {
      state_->entity_handle = next_player_handle(state_->entity_handle);
    }
    state_->life = player->life;
    state_->body = player->body;
    state_->follow_pending = true;
  }
  persist_world_progress();

  state_->event_cursor = destination->event_cursor();
}

void Session::persist_world_progress() {
  if (!state_ || !state_->world || !state_->world_progress_pending || !sessions_.current(state_)) {
    return;
  }
  if (const auto* checkpoint = state_->world->checkpoint_progress(state_->account)) {
    state_->world_progress_pending = !sessions_.commit_checkpoint(state_->account, *checkpoint);
    return;
  }
  try {
    sessions_.guests_.save_world_progress(
        state_->identity,
        store::WorldProgress{sessions_.router_ ? sessions_.router_->persistent_map(state_->account)
                                               : state_->world->map().map_id(),
                             "", "", 0, 0, 0, true,
                             sessions_.router_ ? sessions_.router_->selected_map(state_->account)
                                               : state_->world->map().map_id()});
    state_->world_progress_pending = false;
  } catch (const std::exception&) {
    // Ownership remains unique in memory. Retain Active and retry persistence
    // on following ticks; a receipt must not mark an unsaved transfer complete.
  }
}

std::string Session::request_transfer(std::string map, std::string warp, std::string operation) {
  if (!state_ || !state_->playing || !sessions_.current(state_) || !sessions_.router_) {
    return "{\"status\":\"rejected\",\"reason\":\"no-current-life\"}";
  }
  const auto result = sessions_.router_->transfer(
      state_->account, core::ConnectionId(state_->control_connection), state_->life, std::move(map),
      std::move(warp), std::move(operation));
  sync_world();
  return "{\"status\":\"" + std::string(transfer_phase_name(result.phase)) + "\",\"operation\":\"" +
         result.key + "\",\"replayed\":" + (result.replayed ? "true" : "false") + ",\"mapId\":\"" +
         state_->world->map().map_id() +
         "\",\"worldInstance\":" + std::to_string(state_->world->id().value()) + ",\"reason\":\"" +
         transfer_reason_name(result.reason) + "\"}";
}

bool Session::position_at_warp(std::uint32_t object) {
  return state_ && sessions_.router_ && sessions_.current(state_) &&
         sessions_.router_->position_at_warp(state_->account, object);
}

bool Session::position_at_checkpoint(std::uint32_t object) {
  if (!state_ || !state_->world || !sessions_.current(state_)) {
    return false;
  }
  const auto* player = state_->world->players().find_account(state_->account);
  if (!player || player->phase != sim::PlayerPhase::alive) {
    return false;
  }
  for (const auto& checkpoint : state_->world->map().checkpoints()) {
    if (!checkpoint.id.ends_with("/" + std::to_string(object))) {
      continue;
    }
    if (state_->world->map().blocked(checkpoint.center, 25)) {
      return false;
    }
    auto* body = state_->world->bodies().find(player->body);
    if (!body) {
      return false;
    }
    body->position = checkpoint.center;
    return true;
  }
  return false;
}

bool Session::position_at_npc(std::uint32_t type) {
  if (!state_ || !state_->playing || !state_->world || !sessions_.current(state_)) {
    return false;
  }
  auto& world = *state_->world;
  const auto* player = world.players().find_life(state_->life);
  auto* body = player ? world.bodies().find(player->body) : nullptr;
  auto* profile = player ? world.profile(player->body) : nullptr;
  if (!body || !profile || player->phase != sim::PlayerPhase::alive) {
    return false;
  }
  for (const auto& entity : world.visible_entities()) {
    if (entity.kind != world::EntityKind::npc ||
        world::client_map_object(entity.map_object) != type) {
      continue;
    }
    for (const core::Vec2 direction :
         {core::Vec2{1, 0}, core::Vec2{-1, 0}, core::Vec2{0, 1}, core::Vec2{0, -1}}) {
      const auto point = entity.position + direction * (entity.radius + profile->radius + 20);
      if (!world.map().blocked(point, profile->radius)) {
        body->position = point;
        profile->status.invulnerable_until = world.elapsed() + 300;
        profile->health = profile->max_health;
        return true;
      }
    }
  }
  return false;
}

bool Session::prepare_rescue(Session& target) {
  if (!state_ || !target.state_ || !state_->world || state_->world != target.state_->world) {
    return false;
  }
  auto* world = state_->world;
  const auto* rescuer = world->players().find_account(state_->account);
  const auto* victim = world->players().find_account(target.state_->account);
  if (!rescuer || !victim || rescuer->phase != sim::PlayerPhase::alive ||
      victim->phase != sim::PlayerPhase::alive) {
    return false;
  }
  const auto* victim_body = std::as_const(*world).bodies().find(victim->body);
  auto* rescuer_body = world->bodies().find(rescuer->body);
  if (!victim_body || !rescuer_body) {
    return false;
  }
  const auto position = victim_body->position + core::Vec2{80, 0};
  if (world->map().blocked(position, 25)) {
    return false;
  }
  rescuer_body->position = position;
  world::Loadout equipment{};
  equipment[0] = {*world::petal_from_sid("yggdrasil"), *world::rarity_from_client(4)};
  world->enqueue_loadout(state_->account, equipment);
  state_->equipment = {};
  state_->equipment[0] = {world::client_petal(equipment[0].kind), 4};
  world->enqueue_kill(victim->life);
  return true;
}

}  // namespace florr::app
