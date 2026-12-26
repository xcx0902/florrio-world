#include "world/world_instance.hpp"

#include "core/id.hpp"
#include "world/combat_math.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace florr::world {

std::optional<core::Vec2> WorldInstance::safe_near(core::Vec2 center, double radius,
                                                   const MapShape* region,
                                                   core::EntityId ignore) const {
  if (!center.finite() || !(radius >= 0)) {
    return {};
  }
  // A Pyramid reset relocates survivors before the new map's tree is ready.
  const auto* blockers = entity_query_index_ready_ ? &entity_query_index_ : nullptr;
  for (unsigned sample = 0; sample < 129; ++sample) {
    const double angle = static_cast<double>(sample % 16) * tau / 16;
    const double distance = sample == 0 ? 0 : radius * std::ceil(sample / 16.0) / 8;
    const auto point = center + core::Vec2{std::cos(angle), std::sin(angle)} * distance;
    if ((region && !region->contains(point, 0)) || map_->blocked(point, player_radius)) {
      continue;
    }
    if (position_available(point, player_radius, ignore, blockers)) {
      return point;
    }
  }
  return {};
}

const CheckpointProgress* WorldInstance::checkpoint_progress(core::AccountId account) const {
  const auto found = checkpoints_.find(account);
  return found == checkpoints_.end() ? nullptr : &found->second;
}

void WorldInstance::restore_checkpoint(core::AccountId account,
                                       const CheckpointProgress& progress) {
  if (!account.valid() || progress.map_id.empty() ||
      progress.map_id.size() > core::map_id_bytes ||
      progress.checkpoint_id.empty() ||
      progress.checkpoint_id.size() > core::checkpoint_id_bytes || progress.tier < 0) {
    throw std::invalid_argument("Invalid checkpoint progress");
  }
  checkpoints_[account] = progress;
}

void WorldInstance::set_reentry_point(core::AccountId account, std::optional<core::Vec2> position) {
  if (position) {
    if (!account.valid() || !position->finite()) {
      throw std::invalid_argument("Invalid reentry point");
    }
    reentry_points_[account] = *position;
  } else {
    reentry_points_.erase(account);
  }
}

void WorldInstance::update_checkpoints() {
  for (const auto& [account, player] : players_.records()) {
    const auto* body = store_.find(player.body);
    if (player.phase != sim::PlayerPhase::alive || !body || !body->alive) {
      continue;
    }
    for (const auto& checkpoint : map_->checkpoints()) {
      if (!checkpoint.contains(body->position)) {
        continue;
      }
      const auto* previous = checkpoint_progress(account);
      if (previous && previous->map_id == map_->map_id() &&
          (previous->checkpoint_id == checkpoint.id || previous->tier > checkpoint.level)) {
        continue;
      }
      CheckpointProgress next{map_->map_id(),
                              checkpoint.id,
                              checkpoint.level,
                              tick_,
                              previous ? previous->death_count : 0,
                              true};
      bool committed = true;
      try {
        if (checkpoint_handler_) {
          committed = external_call([&] { return checkpoint_handler_(account, next); });
        }
      } catch (const std::exception&) {
        committed = false;
      }
      if (!committed) {
        record(event::CheckpointPending{checkpoint.level, checkpoint.id},
               player.body, player.life, body->position);
        continue;
      }
      checkpoints_[account] = next;
      record(event::Checkpoint{checkpoint.level, checkpoint.id},
             player.body, player.life, body->position);
    }
  }
}

std::optional<TransferPlayer> WorldInstance::transfer_snapshot(core::AccountId account) const {
  return transfer_snapshot_impl(account, {}, false);
}

std::optional<TransferPlayer> WorldInstance::mark_transfer_snapshot(
    core::AccountId account, core::LifeId expected_life) const {
  return transfer_snapshot_impl(account, expected_life, true);
}

std::optional<TransferPlayer> WorldInstance::transfer_snapshot_impl(
    core::AccountId account, core::LifeId expected_life, bool marked) const {
  const auto* player = players_.find_account(account);
  const auto* body = player ? store_.find(player->body) : nullptr;
  const auto* value = body ? profile(body->id) : nullptr;
  if (!player || !player->controller.valid() || !body || !value ||
      (marked ? player->life != expected_life || player->phase != sim::PlayerPhase::dead ||
                    !marked_lives_.contains(expected_life) || catalog_->rift_mode() ||
                    map_->map_id() == "rift"
              : player->phase != sim::PlayerPhase::alive || !body->alive || !(value->health > 0))) {
    return {};
  }
  TransferPlayer result;
  result.account = account;
  result.connection = player->controller;
  result.life = player->life;
  result.position = body->position;
  result.health = marked ? value->max_health : value->health;
  result.max_health = value->max_health;
  result.name = value->name;
  result.loadout = initial_loadout(account);
  result.talents = player_talents(account);
  result.level = player_level(account);
  result.rift_slots = talent_stats(account).slots;
  // A completed Mark starts a fresh life. Do not transport poison, Undead,
  // unrevivable timers, mana or Second Chance state from the corpse.
  if (marked) {
    return result;
  }
  result.hel_score_instance = id_;
  result.hel_score = value->hel_score;
  if (const auto mana = mana_.find(player->life); mana != mana_.end()) {
    result.mana = mana->second;
  }
  if (const auto ready = second_chance_ready_.find(account); ready != second_chance_ready_.end()) {
    result.second_chance_remaining = std::max(0.0, ready->second - elapsed_);
  }
  result.undead_remaining = std::max(0.0, value->status.undead_until - elapsed_);
  result.undead_duration = value->status.undead_duration;
  result.undead_unrevivable = value->status.undead_unrevivable;
  result.undead_slot = value->status.undead_slot;
  if (const auto until = unrevivable_until_.find(account); until != unrevivable_until_.end()) {
    result.unrevivable_remaining = std::max(0.0, until->second - elapsed_);
  }
  if (const auto duration = unrevivable_duration_.find(account);
      duration != unrevivable_duration_.end()) {
    result.unrevivable_duration = duration->second;
  }
  if (const auto* progress = checkpoint_progress(account)) {
    result.checkpoint = *progress;
  }
  return result;
}

bool WorldInstance::can_receive_transfer(core::AccountId account, core::Vec2 position) const {
  const auto* blockers = entity_query_index_ready_ ? &entity_query_index_ : nullptr;
  if (!account.valid() || !position_available(position, player_radius, {}, blockers) ||
      store_.size() + active_loadout_slots + 1 >= maximum_entities) {
    return false;
  }
  if (const auto* player = players_.find_account(account);
      player && player->phase != sim::PlayerPhase::departed) {
    return false;
  }
  return true;
}

std::optional<core::Vec2> WorldInstance::available_transfer_point(core::AccountId account,
                                                                 core::Vec2 position) {
  // All landing rings run on the router thread before requests can resume.
  // Rebuild once if needed instead of scanning the entire world at each probe.
  const auto point = free_near(position, player_radius, {}, &live_index());
  return point && can_receive_transfer(account, *point) ? point : std::nullopt;
}

std::optional<core::Vec2> WorldInstance::available_mark_spawn(core::AccountId account) {
  if ((map_->map_id() != "hel" && !catalog_->rift_mode()) || !account.valid() ||
      store_.size() + active_loadout_slots + 1 >= maximum_entities) {
    return {};
  }
  const auto* player = players_.find_account(account);
  if (player && player->phase != sim::PlayerPhase::departed &&
      player->phase != sim::PlayerPhase::dead) {
    return {};
  }
  const auto ignore = player ? player->body : core::EntityId{};
  const auto& bounds = map_->bounds();
  if (bounds.max_x - bounds.min_x <= player_radius * 2 ||
      bounds.max_y - bounds.min_y <= player_radius * 2) {
    return {};
  }
  // Rejection sampling respects map geometry; one local broad phase serves
  // every probe on a crowded Hel or Rift map.
  EntityQuery targets(*this);
  const auto& blockers = targets.index();
  const auto available = [&](core::Vec2 point) {
    return !map_->blocked(point, player_radius) &&
           position_available(point, player_radius, ignore, &blockers);
  };
  for (unsigned sample = 0; sample < 256; ++sample) {
    const core::Vec2 point{
        std::lerp(bounds.min_x + player_radius, bounds.max_x - player_radius,
                  rng_.unit(core::RngStream::effects)),
        std::lerp(bounds.min_y + player_radius, bounds.max_y - player_radius,
                  rng_.unit(core::RngStream::effects))};
    if (available(point)) return point;
  }
  for (const auto& area : map_->respawn_areas()) {
    if (available(area.center)) return area.center;
  }
  if (available(map_->spawn_point())) return map_->spawn_point();
  return {};
}

bool WorldInstance::detach_transfer(core::AccountId account, core::LifeId expected_life) {
  return detach_transfer_impl(account, expected_life, false);
}

bool WorldInstance::detach_mark_transfer(core::AccountId account, core::LifeId expected_life) {
  return detach_transfer_impl(account, expected_life, true);
}

bool WorldInstance::detach_transfer_impl(core::AccountId account, core::LifeId expected_life,
                                        bool marked) {
  const auto* player = players_.find_account(account);
  if (!player || player->life != expected_life ||
      (marked ? player->phase != sim::PlayerPhase::dead || !marked_lives_.contains(expected_life)
              : player->phase != sim::PlayerPhase::alive) ||
      !player->controller.valid()) {
    return false;
  }
  const auto connection = player->controller;
  input_queue_.erase(connection);
  respawn_queue_.erase(connection);
  std::erase_if(rescue_queue_, [&](const auto& request) {
    return request.rescuer_life == expected_life || request.target_life == expected_life;
  });
  const auto result = players_.leave(connection, sim::LeaveKind::transfer);
  if (!result.ok) {
    return false;
  }
  remove_owned_entities(expected_life);
  remove_orphans();
  unrevivable_until_.erase(account);
  unrevivable_duration_.erase(account);
  record(event::TransferDetached{}, {}, expected_life, map_->spawn_point());
  interest_index_state_ = InterestIndex::unavailable;
  return true;
}

bool WorldInstance::accept_transfer(const TransferPlayer& incoming, core::Vec2 position) {
  const auto valid_timer = [](double remaining, double duration) {
    return std::isfinite(remaining) && std::isfinite(duration) && remaining >= 0 &&
           duration >= remaining;
  };
  if (!incoming.connection.valid() || !incoming.life.valid() || !(incoming.health > 0) ||
      !std::isfinite(incoming.health) || !std::isfinite(incoming.max_health) ||
      !std::isfinite(incoming.mana) || incoming.mana < 0 ||
      !valid_timer(incoming.undead_remaining, incoming.undead_duration) ||
      !valid_timer(incoming.unrevivable_remaining, incoming.unrevivable_duration) ||
      !std::isfinite(incoming.undead_unrevivable) || incoming.undead_unrevivable < 0 ||
      (incoming.undead_slot && *incoming.undead_slot >= active_loadout_slots) ||
      !can_receive_transfer(incoming.account, position)) {
    return false;
  }
  if (const auto* controlled = players_.find_connection(incoming.connection);
      controlled && controlled->account != incoming.account) {
    return false;
  }
  if (catalog_->rift_mode()) {
    if (incoming.rift_slots < 5 || incoming.rift_slots > active_loadout_slots) return false;
    rift_slots_[incoming.account] = incoming.rift_slots;
  }
  talents_.insert_or_assign(incoming.account, ActiveTalents(incoming.talents));
  levels_[incoming.account] = incoming.level;
  second_chance_ready_[incoming.account] = elapsed_ + incoming.second_chance_remaining;
  start_hel_second_chance_cooldown(incoming.account);
  pending_talents_.erase(incoming.account);
  pending_levels_.erase(incoming.account);
  names_[incoming.account] = incoming.name;
  pending_names_.erase(incoming.account);
  loadouts_[incoming.account] = incoming.loadout;
  pending_loadouts_.erase(incoming.account);
  if (incoming.checkpoint && incoming.checkpoint->map_id == map_->map_id()) {
    const auto* previous = checkpoint_progress(incoming.account);
    if (!previous || previous->map_id != map_->map_id() ||
        incoming.checkpoint->tier >= previous->tier) {
      restore_checkpoint(incoming.account, *incoming.checkpoint);
    }
  }
  const auto result = players_.join(incoming.account, incoming.connection, position);
  if (!result.ok) {
    return false;
  }
  EntityProfile value;
  value.kind = EntityKind::player;
  value.name = incoming.name;
  value.radius = player_radius;
  value.health = incoming.health;
  value.max_health = std::max(incoming.health, incoming.max_health);
  value.damage =
      level_base_stats(player_level(incoming.account)).body_damage *
      talent_stats(incoming.account).body_damage;
  value.owner = incoming.account;
  value.owner_life = result.life;
  value.hel_score = incoming.hel_score_instance == id_ || catalog_->rift_mode()
                        ? incoming.hel_score : 0;
  value.status.invulnerable_until = elapsed_ + combat_rules_.respawn_protection;
  if (incoming.undead_remaining > 0) {
    value.status.undead_until = elapsed_ + incoming.undead_remaining;
    value.status.undead_duration = incoming.undead_duration;
    value.status.undead_unrevivable = incoming.undead_unrevivable;
    value.status.undead_slot = incoming.undead_slot;
  }
  if (incoming.unrevivable_remaining > 0) {
    unrevivable_until_[incoming.account] = elapsed_ + incoming.unrevivable_remaining;
    unrevivable_duration_[incoming.account] = incoming.unrevivable_duration;
  } else {
    unrevivable_until_.erase(incoming.account);
    unrevivable_duration_.erase(incoming.account);
  }
  profiles_[result.body] = std::move(value);
  refresh_entity_query(result.body);
  mana_[result.life] = incoming.mana;
  equip_initial_petals(result.life);
  recompute_player_stats(result.life);
  recharge_petals(result.life);
  mana_[result.life] = std::clamp(mana_[result.life], 0.0, player_stats(result.life).max_mana);
  input_queue_.erase(incoming.connection);
  record(event::TransferAccepted{map_->map_id()}, result.body, result.life, position);
  interest_index_state_ = InterestIndex::unavailable;
  return true;
}

}  // namespace florr::world
