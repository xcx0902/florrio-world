#include "app/session.hpp"
#include "wire/localized_chat.hpp"
#include "app/session_profile.hpp"
#include "app/world_projection.hpp"
#include "app/world_router.hpp"
#include "wire/identity.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::app {
namespace {
std::uint32_t remaining_rift_seconds(double elapsed) {
  return static_cast<std::uint32_t>(std::ceil(
      std::max(0.0, limits::rift_duration_seconds - elapsed)));
}
}
bool Sessions::join_rift(LogicalSession& state) {
  if (!rift_mode()) return true;
  if (rift_ended_ || rift_elapsed_ >= 600 || rift_players_.contains(state.account) ||
      rift_players_.size() >= 150) return false;
  RiftPlayer participant;
  participant.identity = state.identity;
  rift_players_.emplace(state.account, std::move(participant));
  rift_started_ = true;
  state.rift = true;
  state.rift_seconds = rift_elapsed_;
  state.rift_time_left = remaining_rift_seconds(rift_elapsed_);
  return true;
}
bool Sessions::revive_rift(LogicalSession& state) {
  const auto found = rift_players_.find(state.account);
  if (!rift_mode() || rift_ended_ || found == rift_players_.end() ||
      found->second.left || found->second.revived || rift_elapsed_ >= 600 ||
      state.rift_dead_at < 0 || !state.world) return false;
  const auto* player = state.world->players().find_account(state.account);
  if (!player || player->phase != sim::PlayerPhase::dead) return false;
  found->second.revived = true;
  found->second.revive_at = std::max(rift_elapsed_, state.rift_dead_at + 15);
  state.rift_revive_used = true;
  state.rift_revive_pending = true;
  return true;
}
void Sessions::rift_death(world::WorldInstance& instance, const world::WorldEvent& event) {
  const auto* death = std::get_if<world::event::Death>(&event.payload);
  const auto* record = death ? instance.players().find_life(event.life) : nullptr;
  if (!record) return;
  const auto participant = rift_players_.find(record->account);
  if (participant == rift_players_.end() || participant->second.death == event.life) return;
  participant->second.death = event.life;
  const auto current = by_identity_.find(participant->second.identity);
  const auto state = current == by_identity_.end() ? nullptr : current->second.lock();
  if (state) {
    state->rift_dead_at = rift_elapsed_;
    state->rift_revive_pending = false;
  }
  if (rift_ended_) return;
  if (death->source.account.valid() && death->source.account != record->account) {
    const auto killer = rift_players_.find(death->source.account);
    if (killer != rift_players_.end() && !killer->second.left) {
      const auto score = guests_.experience(participant->second.identity);
      guests_.add_score(killer->second.identity, score / 10 * 9 + score % 10 * 9 / 10);
    }
  }
  auto equipped = guests_.equipment(participant->second.identity);
  std::ranges::sort(equipped, [](const auto& a, const auto& b) {
    return a.rarity != b.rarity ? a.rarity > b.rarity : a.slot < b.slot;
  });
  if (equipped.size() > 3) equipped.resize(3);
  if (!equipped.empty()) {
    const auto key = "rift-death:" + std::to_string(instance.id().value()) + ":" +
                     std::to_string(event.life.value());
    const auto result = guests_.death_drop(participant->second.identity, key, equipped);
    if (result.committed && !result.replayed) {
      const auto first_drop = instance.drops().size();
      for (const auto& item : equipped) {
        const auto kind = world::petal_from_client(item.type);
        const auto rarity = world::rarity_from_client(static_cast<unsigned>(item.rarity));
        if (!kind || !rarity) continue;
        instance.spawn_drop(*kind, *rarity, event.position);
      }
      instance.spread_drops(first_drop, event.position);
      if (state) {
        state->equipment = {};
        for (const auto& item : guests_.equipment(state->identity))
          state->equipment.at(item.slot) = {item.type, static_cast<std::uint8_t>(item.rarity)};
        instance.enqueue_loadout(state->account, world_loadout(state->equipment));
      }
    }
  }
}
void Sessions::end_rift(std::optional<core::AccountId> winner) {
  if (rift_ended_) return;
  rift_ended_ = true;
  broadcast_chat(wire::localized_notice("Chat/MatchEnded"));
  if (winner) {
    const auto name = guests_.name(rift_players_.at(*winner).identity);
    broadcast_chat(wire::localized_notice("Chat/MatchWinner", {std::string_view(name)}));
  }
  for (auto& [account, participant] : rift_players_) {
    if (participant.left) continue;
    const auto current = by_identity_.find(participant.identity);
    const auto state = current == by_identity_.end() ? nullptr : current->second.lock();
    if (!state || state->connections.empty() || !state->playing) {
      participant.left = true;
      continue;
    }
    participant.winner = winner == account;
    state->rift_time_left = 0;
    participant.revive_at = -1;
    state->rift_revive_pending = false;
    state->rift_eliminated = !participant.winner;
    if (!router_ || !router_->rift_destination(account, core::ConnectionId(state->control_connection),
                                               participant.winner)) continue;
    auto* target = router_->world_for(account);
    target->enqueue_name(account, state->name);
    target->enqueue_loadout(account, world_loadout(state->equipment));
    target->set_rift_slots(account, guests_.equipment_slots(participant.identity));
    target->enqueue_level(account, 1);
    if (participant.winner) {
      const auto basic = target->spawn_drop(world::Petal::basic, world::Rarity::super,
                                            {1536, 3072}, account);
      const auto crown = target->spawn_drop(world::Petal::champion_crown, world::Rarity::unique,
                                            {2560, 3072}, account);
      target->profile(basic)->lifetime = target->profile(crown)->lifetime = 0;
    }
  }
}
void Sessions::update_rift(double dt) {
  if (!rift_mode() || !rift_started_) return;
  if (router_ && router_->stepping()) throw std::logic_error("Rift update requires a simulation boundary");
  rift_elapsed_ += dt;
  for (const auto& [route, instance] : router_->worlds()) {
    instance->set_rift_elapsed(rift_elapsed_);
    auto& cursor = rift_event_cursors_[instance->id()];
    std::vector<world::WorldEvent> deaths;
    for (auto event = instance->events_after(cursor); event != instance->events().end(); ++event)
      if (event->get<world::event::Death>()) deaths.push_back(*event);
    cursor = instance->event_cursor();
    // Death drops append world events, invalidating deque iterators.
    for (const auto& death : deaths) rift_death(*instance, death);
  }
  auto board = std::make_shared<world::HelScoreboard>();
  const auto time_left = rift_ended_ ? 0u : remaining_rift_seconds(rift_elapsed_);
  std::size_t pending{};
  for (auto& [account, participant] : rift_players_) {
    const auto current = by_identity_.find(participant.identity);
    const auto state = current == by_identity_.end() ? nullptr : current->second.lock();
    if (!state || state->connections.empty() || !state->playing) {
      if (!participant.left) {
        participant.left = true;
        router_->world_for(account)->enqueue_expire(account);
        // Continue still needs to publish and confirm the native start page.
        if (state && state->playing) state->rift_close = true;
      }
    }
    if (participant.left) continue;
    state->rift_seconds = rift_elapsed_;
    state->rift_time_left = time_left;
    state->rift_revive_used = participant.revived;
    auto* instance = router_->world_for(account);
    instance->set_rift_slots(account, guests_.equipment_slots(participant.identity));
    const auto* player = instance->players().find_account(account);
    if (!player || !player->life.valid()) { ++pending; continue; }
    if (!rift_ended_ && participant.revive_at >= 0) {
      if (player->phase == sim::PlayerPhase::alive) {
        guests_.reset_score(participant.identity);
        participant.revive_at = -1;
        state->rift_revive_pending = false;
        state->rift_dead_at = -1;
      } else {
        if (rift_elapsed_ >= participant.revive_at)
          instance->enqueue_respawn(player->controller, player->life);
        ++pending;
        continue;
      }
    }
    if (participant.revive_at >= 0) ++pending;
    if (!rift_ended_ && player->phase == sim::PlayerPhase::dead && !participant.revived &&
        rift_elapsed_ < 600 && state->rift_dead_at >= 0 &&
        rift_elapsed_ < state->rift_dead_at + 15) ++pending;
    if (participant.selected_at >= 0 && rift_elapsed_ >= participant.selected_at + 1)
      state->rift_close = true;
    if (player->phase != sim::PlayerPhase::alive) continue;
    const auto score = static_cast<std::uint64_t>(guests_.experience(participant.identity));
    if (auto* flower = instance->profile(player->body)) flower->hel_score = score;
    if (!rift_ended_) {
      ++board->alive;
      board->leaders.push_back({account, player->body, state->name, score});
    }
  }
  if (!rift_ended_) {
    std::ranges::sort(board->leaders, [](const auto& a, const auto& b) {
      return a.score != b.score ? a.score > b.score : a.account < b.account;
    });
    const auto winner = board->leaders.empty() ? std::optional<core::AccountId>{}
                                               : board->leaders.front().account;
    if (board->leaders.size() > 9) board->leaders.resize(9);
    for (const auto& [account, participant] : rift_players_) {
      const auto current = by_identity_.find(participant.identity);
      if (current != by_identity_.end()) if (const auto state = current->second.lock())
        state->rift_scoreboard = board;
    }
    if (rift_elapsed_ >= limits::rift_duration_seconds ||
        (rift_elapsed_ >= 600 && !pending && board->alive <= 1 && rift_players_.size() >= 2))
      end_rift(winner);
    else if (rift_elapsed_ >= 600 && !pending && board->alive == 0) end_rift({});
    const auto remaining = std::max(0.0, limits::rift_duration_seconds - rift_elapsed_);
    const auto minute = static_cast<unsigned>(std::ceil(remaining / 60));
    if (!rift_ended_ && minute <= 5 && minute != rift_ending_notice_) {
      rift_ending_notice_ = minute;
      broadcast_chat(wire::localized_notice("Chat/MatchEnding", {remaining}));
    }
  }
}
std::vector<bool> Sessions::rift_pickups(std::span<const world::PickupRequest> requests) {
  std::vector<bool> result;
  result.reserve(requests.size());
  for (const auto& [account, item] : requests) {
    auto participant = rift_players_.find(account);
    if (!item || participant == rift_players_.end()) { result.push_back(false); continue; }
    auto* instance = router_->world_for(account);
    if (instance->map().map_id() != "br/victory") {
      const auto claims = pickup_claims({&requests[result.size()], 1});
      const bool collected = !claims.empty() && guests_.claim_pickups(claims, rules_version_).front();
      result.push_back(collected);
      if (collected) refresh_admin_profile(participant->second.identity);
      continue;
    }
    auto& player = participant->second;
    const auto type = world::client_petal(item->kind);
    const auto rarity = static_cast<int>(world::client_rarity(item->rarity));
    if (!player.winner || !player.receipt.empty() || !rift_reward_issuer_ ||
        !((type == 1 && rarity == 7) || (type == 118 && rarity == 9))) {
      result.push_back(false);
      continue;
    }
    player.receipt = rift_reward_issuer_(type, rarity);
    player.selected_at = rift_elapsed_;
    result.push_back(true);
    broadcast_notice("Rift reward selected.", {255, 225, 80});
  }
  return result;
}
std::string Sessions::rift_receipt(const std::string& identity) const {
  for (const auto& [account, player] : rift_players_)
    if (player.identity == identity) return player.receipt;
  return {};
}
bool Sessions::acknowledge_rift_receipt(const std::string& identity) {
  for (auto& [account, player] : rift_players_) {
    if (player.identity == identity && !player.receipt.empty()) {
      player.receipt_ack = true;
      return true;
    }
  }
  return false;
}
bool Sessions::rift_shutdown_ready() const {
  if (!rift_mode() || !rift_started_ || !rift_ended_) return false;
  for (const auto& [account, player] : rift_players_) {
    // Keep in-memory receipts available until their recipients acknowledge delivery.
    if (!player.receipt.empty() && !player.receipt_ack) return false;
    const auto current = by_identity_.find(player.identity);
    const auto state = current == by_identity_.end() ? nullptr : current->second.lock();
    if (!state || state->connections.empty() || state->rift_close) continue;
    // A dead player remains in-game until Continue's start page is consumed.
    if (state->playing || state->start_page_pending ||
        state->last_confirmed_tick < state->receipt_floor) return false;
  }
  return true;
}
}  // namespace florr::app
