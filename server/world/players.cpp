#include "world/world_instance.hpp"

#include "world/combat_math.hpp"
#include "world/interactions.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace florr::world {

void WorldInstance::expire_account(core::AccountId account) {
  // Home-map selection can be followed by Ready in the same request batch.
  // Release source authority now, including a not-yet-applied join.
  const auto clear_connection = [this](core::ConnectionId connection) {
    input_queue_.erase(connection);
    respawn_queue_.erase(connection);
    std::erase_if(leave_queue_,
                  [connection](const auto& entry) { return entry.connection == connection; });
  };
  std::erase_if(join_queue_, [account, &clear_connection](const auto& entry) {
    if (entry.account != account) {
      return false;
    }
    clear_connection(entry.connection);
    return true;
  });
  std::erase(expire_queue_, account);
  pending_loadouts_.erase(account);
  pending_names_.erase(account);
  pending_talents_.erase(account);
  pending_levels_.erase(account);
  loadouts_.erase(account);
  names_.erase(account);
  talents_.erase(account);
  levels_.erase(account);
  rift_slots_.erase(account);
  second_chance_ready_.erase(account);
  unrevivable_until_.erase(account);
  unrevivable_duration_.erase(account);
  if (const auto* player = players_.find_account(account)) {
    const auto life = player->life;
    const auto connection = player->controller;
    clear_connection(connection);
    if (life.valid()) {
      std::erase_if(rescue_queue_, [life](const auto& request) {
        return request.rescuer_life == life || request.target_life == life;
      });
    }
    (void)players_.expire(account);
    if (life.valid()) {
      remove_owned_entities(life);
    }
  }
  remove_orphans();
  interest_index_state_ = InterestIndex::unavailable;
}

EntityProfile WorldInstance::new_player_profile(core::AccountId account, core::LifeId life) const {
  EntityProfile profile_value;
  profile_value.kind = EntityKind::player;
  if (const auto found = names_.find(account); found != names_.end() && !found->second.empty()) {
    profile_value.name = found->second;
  } else {
    profile_value.name = "Local guest";
  }
  profile_value.radius = player_radius;
  const auto base = level_base_stats(player_level(account));
  const auto talent = talent_stats(account);
  profile_value.health = level_health(player_level(account), talent.health);
  profile_value.max_health = profile_value.health;
  profile_value.damage = base.body_damage * talent.body_damage;
  profile_value.owner = account;
  profile_value.owner_life = life;
  return profile_value;
}

void WorldInstance::start_hel_second_chance_cooldown(core::AccountId account) {
  if (map_->map_id() != "hel") return;
  const auto talent = talent_stats(account);
  if (talent.second_chance_seconds > 0) {
    second_chance_ready_[account] = std::max(
        second_chance_ready_[account], elapsed_ + talent.second_chance_cooldown);
  }
}

std::optional<core::Vec2> WorldInstance::available_spawn(core::AccountId account) {
  if (map_->map_id() == "hel" || map_->map_id() == "br/main" ||
      map_->map_id() == "br/hel") return available_mark_spawn(account);
  if (const auto entrance = reentry_points_.find(account); entrance != reentry_points_.end()) {
    return safe_near(entrance->second, 256);
  }
  if (const auto* progress = checkpoint_progress(account);
      progress && progress->eligible && progress->map_id == map_->map_id()) {
    for (const auto& checkpoint : map_->checkpoints()) {
      if (checkpoint.id == progress->checkpoint_id && checkpoint.level == progress->tier) {
        if (const auto point = safe_near(checkpoint.center, 256, &checkpoint.shape)) {
          return point;
        }
      }
    }
  }
  const auto available = [&](core::Vec2 point) { return position_available(point, player_radius); };
  for (unsigned attempt = 0; attempt < 128; ++attempt) {
    const auto point = map_->spawn_point() + core::Vec2{static_cast<double>(attempt % 16) * 64,
                                                        static_cast<double>(attempt / 16) * 64};
    if (available(point)) {
      return point;
    }
  }
  for (const auto& area : map_->respawn_areas()) {
    const core::Aabb interior{area.bounds.min_x + player_radius, area.bounds.min_y + player_radius,
                              area.bounds.max_x - player_radius, area.bounds.max_y - player_radius};
    if (!interior.valid()) {
      continue;
    }
    if (interior.contains(core::aabb_around(area.center, 0)) && available(area.center)) {
      return area.center;
    }
    for (unsigned sample = 0; sample < 25; ++sample) {
      const core::Vec2 point{std::lerp(interior.min_x, interior.max_x, (sample % 5) / 4.0),
                             std::lerp(interior.min_y, interior.max_y, (sample / 5) / 4.0)};
      if (available(point)) {
        return point;
      }
    }
  }
  return std::nullopt;
}

void WorldInstance::apply_join(const JoinQueueEntry& entry) {
  const auto* previous = players_.find_account(entry.account);
  const auto previous_life = previous ? previous->life : core::LifeId{};
  const bool new_life = !previous || previous->phase == sim::PlayerPhase::departed;
  const auto spawn = new_life ? available_spawn(entry.account) : std::optional{map_->spawn_point()};
  if (!spawn) {
    record(event::JoinRejected{event::SpawnRejection::no_safe_spawn}, {}, {}, map_->spawn_point());
    return;
  }
  const auto result = players_.join(entry.account, entry.connection, *spawn);
  if (!result.ok) {
    record(event::JoinRejected{event::SpawnRejection::player_state}, {}, {}, map_->spawn_point());
    return;
  }
  if (!profile(result.body)) {
    loadouts_.try_emplace(entry.account);
    profiles_[result.body] = new_player_profile(entry.account, result.life);
    start_hel_second_chance_cooldown(entry.account);
    equip_initial_petals(result.life);
    recompute_player_stats(result.life);
    profiles_.at(result.body).health = profiles_.at(result.body).max_health;
    profiles_.at(result.body).status.invulnerable_until =
        elapsed_ + combat_rules_.respawn_protection;
    recharge_petals(result.life);
  }
  const auto* body = store_.find(result.body);
  record(previous_life == result.life
         ? WorldEventPayload{event::Reattach{}}
         : WorldEventPayload{event::Join{}},
         result.body, result.life, body ? body->position : map_->spawn_point());
}

void WorldInstance::remove_owned_entities(core::LifeId life) {
  std::vector<core::EntityId> removed;
  for (const auto& [entity, value] : profiles_) {
    if (value.owner_life == life && value.kind != EntityKind::player &&
        value.kind != EntityKind::drop) {
      removed.push_back(entity);
    }
  }
  for (const auto& slot : petal_slots_) {
    if (slot.crown_source.valid() && slot.owner_life == life) removed.push_back(slot.entity);
  }
  for (const auto entity : removed) {
    erase_entity(entity);
  }
  erase_petal_slots([life](const PetalSlot& slot) {
    return slot.owner_life == life || slot.crown_life == life;
  });
  psionic_slots_.erase(life);
  const auto* player = players_.find_life(life);
  if (!player || player->phase != sim::PlayerPhase::dead) {
    sacrifice_mobs_.erase(life);
    marked_lives_.erase(life);
    stats_.erase(life);
  }
  mana_.erase(life);
}

void WorldInstance::remove_orphans() {
  std::vector<core::LifeId> removed_lives;
  for (const auto& slot : petal_slots_) {
    const auto* player = players_.find_life(slot.owner_life);
    if (!player || player->phase != sim::PlayerPhase::alive) {
      removed_lives.push_back(slot.owner_life);
    }
  }
  for (const auto life : removed_lives) {
    remove_owned_entities(life);
  }
  for (const auto& [id, value] : profiles_) {
    if (store_.find(id)) {
      continue;
    }
    if (value.mob == Mob::termite_mound) {
      termite_mound_ids_.erase(id);
    }
    if (value.kind == EntityKind::mob && value.rarity >= Rarity::super) remove_rare_mob(id, value);
    mob_brains_.erase(id);
    profiles_.erase(id);
  }
}

void WorldInstance::apply_leave(const LeaveQueueEntry& entry) {
  const auto* previous = players_.find_connection(entry.connection);
  const auto life = previous ? previous->life : core::LifeId{};
  const auto account = previous ? previous->account : core::AccountId{};
  const auto slots = talent_stats(account).slots;
  const auto result = players_.leave(entry.connection, entry.kind);
  if (!result.ok) {
    return;
  }
  if (result.bodyRemoved) {
    if (entry.kind != sim::LeaveKind::transfer) second_chance_ready_.erase(account);
    unrevivable_until_.erase(account);
    unrevivable_duration_.erase(account);
    resize_loadout(account, slots, talent_stats(account).slots);
    remove_owned_entities(life);
    remove_orphans();
  }
  record(event::Leave{entry.kind}, {}, life, map_->spawn_point());
}

void WorldInstance::try_sacrifice(const sim::PlayerRecord& player, const PetalSlot& slot,
                                  std::size_t slots, core::Vec2 position) {
  const auto& areas = map_->spawn_areas();
  if (areas.empty()) return;
  const auto summon_area = [](const auto& area) {
    return std::ranges::any_of(area.mobs, [](const auto& entry) {
      return entry.kind != Mob::none && entry.map_object == MapObjectKind::none && entry.weight > 0;
    });
  };
  // NPC regions can cover the entire map ahead of its ordinary mob regions.
  const auto local = std::ranges::find_if(areas, [&](const auto& area) {
    return summon_area(area) && area.contains(position);
  });
  const auto fallback = local == areas.end() ? std::ranges::find_if(areas, summon_area) : local;
  if (fallback == areas.end()) return;
  const auto& pool = fallback->mobs;
  double total = 0;
  for (const auto& entry : pool) total += entry.weight;
  if (total <= 0) return;
  double roll = rng_.unit(core::RngStream::effects) * total;
  const auto picked = std::ranges::find_if(pool, [&](const auto& entry) {
    roll -= entry.weight;
    return roll <= 0;
  });
  if (picked == pool.end() || picked->kind == Mob::none) return;
  const Mob kind = picked->kind;
  const auto& definition = mob_definition(kind);
  const auto rarity = definition.rarities[slot.rarity] ? slot.rarity : Rarity::common;
  // Reserve a valid position and capacity for the entire mob before committing
  // inventory. The world is paused during the synchronous store callback.
  const auto required = static_cast<std::size_t>(std::max(1, behavior(kind).segment_count));
  if (store_.size() + required > maximum_entities) return;
  const auto placement = plan_mob_spawn(kind, rarity, position + core::Vec2{40, 0}, 1, nullptr);
  if (!placement) return;

  if (slot.loadout_slot < active_loadout_slots) {
    auto saved = loadouts_.find(player.account);
    if (saved == loadouts_.end()) return;
    // A higher-rarity Mimic can supply the effect. Consume its Sacrifice source.
    const auto index = slot.mimic ? (slot.loadout_slot + slots - 1) % slots : slot.loadout_slot;
    auto& item = saved->second[index];
    if (item.kind != Petal::sacrifice) return;
    if (sacrifice_handler_) {
      const auto key = sacrifice_key(player.life);
      try {
        if (!external_call([&] {
              return sacrifice_handler_(player.account, key, index, item.rarity);
            })) {
          return;
        }
      } catch (const std::exception&) {
        return;
      }
    }
    item = {};
  }
  const auto summoned = spawn_mob_with_radius(kind, rarity, placement->position, placement->radius);
  sacrifice_mobs_[player.life] = summoned;
  queue_chat(MobSacrificeAnnouncement{{kind, rarity}});
  record(event::Sacrifice{kind}, summoned, player.life, position);
  break_petal(slot.entity, PetalBreakCause::sacrifice);
}

void WorldInstance::apply_death(core::LifeId life) {
  const auto* player = players_.find_life(life);
  if (!player || player->phase != sim::PlayerPhase::alive) return;
  const auto slots = talent_stats(player->account).slots;
  const auto retained_appearance = flower_appearance(life);
  const auto sacrifice = std::ranges::find_if(petal_slots_, [&](const auto& slot) {
    return slot.owner_life == life && slot.kind == Petal::sacrifice && store_.find(slot.entity) &&
           petal_enabled(slot) && !petals_disabled(life, slot.kind);
  });
  const auto result = players_.kill(life);
  if (!result.ok) {
    return;
  }
  if (sacrifice != petal_slots_.end()) {
    try_sacrifice(*player, *sacrifice, slots, store_.find(result.body)->position);
  }
  if (auto found = checkpoints_.find(player->account); found != checkpoints_.end()) {
    auto next = found->second;
    ++next.death_count;
    bool committed = true;
    try {
      if (checkpoint_handler_) {
        committed = external_call([&] { return checkpoint_handler_(player->account, next); });
      }
    } catch (const std::exception&) {
      committed = false;
    }
    if (committed) {
      found->second = next;
    }
  }
  if (player->controller.valid()) {
    input_queue_.erase(player->controller);
  }
  if (auto* value = profile(result.body)) {
    if (value->status.undead_until > 0) {
      prevent_revival(player->account, value->status.undead_unrevivable);
      value->status.undead_until = 0;
    }
    value->death_appearance_flags = retained_appearance;
    if (value->health > 0) {
      value->killer_mob.reset();
      value->poison_death = false;
    }
    value->health = 0;
    if (!catalog_->rift_mode()) value->hel_score = 0;
  }
  const auto damage = last_damage_.find(result.body);
  const auto detail = damage == last_damage_.end() ? DamageEvent{} : damage->second;
  const auto* body = store_.find(result.body);
  using Cause = decltype(event::Death::cause);
  const auto cause = detail.cause == DamageCause::unspecified
                         ? Cause{event::Death::OtherCause::development_kill}
                         : Cause{detail.cause};
  record(event::Death{cause, {detail.attacker, detail.owner, detail.attacker_life}},
         result.body, life, body ? body->position : map_->spawn_point());
  remove_owned_entities(life);
  resize_loadout(player->account, slots, talent_stats(player->account).slots);
}

void WorldInstance::apply_respawn(const RespawnQueueEntry& entry) {
  const auto* previous = players_.find_connection(entry.connection);
  if (!previous || previous->life != entry.life || previous->phase != sim::PlayerPhase::dead) {
    record(event::RespawnRejected{event::SpawnRejection::player_state},
           {}, entry.life, map_->spawn_point());
    return;
  }
  std::optional<core::Vec2> spawn;
  if (catalog_->rift_mode()) {
    if (const auto* corpse = store_.find(previous->body)) spawn = corpse->position;
  } else {
    spawn = available_spawn(previous->account);
  }
  if (!spawn) {
    record(event::RespawnRejected{event::SpawnRejection::no_safe_spawn},
           {}, entry.life, map_->spawn_point());
    return;
  }
  const auto previous_body = previous->body;
  const auto account = previous->account;
  const auto result = players_.respawn(entry.connection, entry.life, *spawn);
  if (!result.ok) {
    record(event::RespawnRejected{event::SpawnRejection::player_state},
           {}, entry.life, map_->spawn_point());
    return;
  }
  remove_owned_entities(entry.life);
  second_chance_ready_.erase(account);
  start_hel_second_chance_cooldown(account);
  profiles_.erase(previous_body);
  auto profile_value = new_player_profile(account, result.life);
  profile_value.status.invulnerable_until = elapsed_ + combat_rules_.respawn_protection;
  profiles_[result.body] = std::move(profile_value);
  equip_initial_petals(result.life);
  recompute_player_stats(result.life);
  profiles_.at(result.body).health = profiles_.at(result.body).max_health;
  recharge_petals(result.life);
  unrevivable_until_.erase(account);
  unrevivable_duration_.erase(account);
  input_queue_.erase(entry.connection);
  if (const auto* body = store_.find(result.body)) {
    record(event::Respawn{}, result.body, result.life, body->position);
  }
}

void WorldInstance::prevent_revival(core::AccountId account, double duration) {
  if (duration > 0 && elapsed_ + duration > unrevivable_until_[account]) {
    unrevivable_until_[account] = elapsed_ + duration;
    unrevivable_duration_[account] = duration;
  }
}

bool WorldInstance::mark_respawn(core::LifeId life, std::optional<core::Vec2> reserved) {
  const auto* previous = players_.find_life(life);
  if (map_->map_id() != "hel" || !previous || previous->phase != sim::PlayerPhase::dead ||
      !previous->controller.valid() || !marked_lives_.contains(life)) {
    return false;
  }
  const auto account = previous->account;
  const auto connection = previous->controller;
  const auto previous_body = previous->body;
  const auto spawn = reserved ? reserved : available_mark_spawn(account);
  if (!spawn || !spawn->finite() || map_->blocked(*spawn, player_radius) ||
      !position_available(*spawn, player_radius, previous_body) ||
      store_.size() + active_loadout_slots + 1 >= maximum_entities) {
    return false;
  }
  const auto result = players_.respawn(connection, life, *spawn);
  if (!result.ok) return false;
  remove_owned_entities(life);
  profiles_.erase(previous_body);
  second_chance_ready_.erase(account);
  start_hel_second_chance_cooldown(account);
  auto value = new_player_profile(account, result.life);
  value.previous_position = *spawn;
  value.status.invulnerable_until = elapsed_ + combat_rules_.respawn_protection;
  profiles_[result.body] = std::move(value);
  equip_initial_petals(result.life);
  recompute_player_stats(result.life);
  profiles_.at(result.body).health = profiles_.at(result.body).max_health;
  unrevivable_until_.erase(account);
  unrevivable_duration_.erase(account);
  input_queue_.erase(connection);
  respawn_queue_.erase(connection);
  std::erase_if(rescue_queue_, [&](const auto& request) {
    return request.rescuer_life == life || request.target_life == life;
  });
  record(event::Respawn{event::Respawn::Method::dark_mark}, result.body, result.life, *spawn);
  interest_index_state_ = InterestIndex::unavailable;
  return true;
}

bool WorldInstance::rescue_player(core::LifeId rescuer_life, core::LifeId target_life,
                                  double protection, double cooldown, bool attached) {
  const InteractionRules interactions(*this);
  if (!interactions.allows_revival() || rescuer_life == target_life) {
    return false;
  }
  const auto* rescuer = players_.find_life(rescuer_life);
  const sim::Body* npc_rescuer{};
  if (!rescuer) {
    for (const auto entity : npc_ids_) {
      const auto* candidate = store_.find(entity);
      if (candidate && candidate->alive && candidate->life == rescuer_life) {
        npc_rescuer = candidate;
        break;
      }
    }
  }
  const auto* target = players_.find_life(target_life);
  const auto* source_body = rescuer ? store_.find(rescuer->body) : npc_rescuer;
  const auto* target_body = target ? store_.find(target->body) : nullptr;
  const auto* target_profile = target_body ? profile(target_body->id) : nullptr;
  if ((!npc_rescuer && (!rescuer || rescuer->phase != sim::PlayerPhase::alive)) || !source_body ||
      !source_body->alive || !target || target->phase != sim::PlayerPhase::dead ||
      !target->controller.valid() || !target_body || !target_profile ||
      interactions.corrupted(target_life) ||
      (!attached && (source_body->position - target_body->position).length() > 250) ||
      unrevivable_until_[target->account] > elapsed_) {
    return false;
  }
  // Find a walkable revival position near the corpse. Friendly Moon petals and
  // friendly player summons do not collide with friendly flowers, so they must
  // not block revival; enlarged NPCs (e.g. Titan) and solid wild mobs expand
  // the clear-ground search radius so the revived flower clears their body.
  const auto revival_spawn = [&]() -> std::optional<core::Vec2> {
    if (!target_body->position.finite()) {
      return {};
    }
    const bool target_corrupted = interactions.corrupted(target_life);
    const auto is_immovable_blocker = [&](const EntityProfile& other) {
      return other.kind == EntityKind::npc ||
             (other.kind == EntityKind::mob &&
              (other.mob == Mob::rock || other.mob == Mob::cactus || other.mob == Mob::sponge ||
               behavior(other.mob).mechanic("immovable", 0) != 0));
    };
    const auto blocks_revival = [&](const sim::Body& body) {
      if (body.id == target->body || !body.alive) {
        return false;
      }
      const auto* other = profile(body.id);
      if (!other || !InteractionRules::blocks_placement(*other) || mob_underground(body.id)) {
        return false;
      }
      if (other->kind == EntityKind::petal && other->petal == Petal::moon &&
          !interactions.pvp_target(other->owner, *target_profile)) {
        return false;
      }
      if (other->kind == EntityKind::mob && other->owner.valid() && !target_corrupted) {
        return false;
      }
      return true;
    };
    double max_blocker_radius = npc_rescuer ? profile(npc_rescuer->id)->radius : 0;
    std::vector<std::pair<core::Vec2, double>> blockers;
    std::vector<std::pair<core::Vec2, double>> immovable_blockers;
    store_.for_each([&](const sim::Body& body) {
      if (!blocks_revival(body)) {
        return;
      }
      const auto* other = profile(body.id);
      blockers.emplace_back(body.position, other->radius);
      if (is_immovable_blocker(*other)) {
        immovable_blockers.emplace_back(body.position, other->radius);
      }
      if (core::overlaps(target_body->position, player_radius + 0.01, body.position,
                         other->radius)) {
        max_blocker_radius = std::max(max_blocker_radius, other->radius);
      }
    });
    const double search_range =
        max_blocker_radius > 0 ? std::max(128.0, max_blocker_radius + player_radius + 128.0)
                               : 128.0;
    const unsigned rings =
        std::max<unsigned>(8, static_cast<unsigned>(std::ceil(search_range / 32.0)));
    const auto search = [&](const std::vector<std::pair<core::Vec2, double>>& obstacles)
        -> std::optional<core::Vec2> {
      const auto clear = [&](core::Vec2 point) {
        if (!map_->reachable(point, player_radius) || map_->blocked(point, player_radius)) {
          return false;
        }
        for (const auto& [center, radius] : obstacles) {
          if (core::overlaps(point, player_radius + 0.01, center, radius)) {
            return false;
          }
        }
        return true;
      };
      if (clear(target_body->position)) {
        return target_body->position;
      }
      for (unsigned ring = 1; ring <= rings; ++ring) {
        const double distance = search_range * static_cast<double>(ring) / rings;
        for (unsigned sample = 0; sample < 16; ++sample) {
          const double angle = static_cast<double>(sample) * tau / 16;
          const auto point =
              target_body->position + core::Vec2{std::cos(angle), std::sin(angle)} * distance;
          if (clear(point)) {
            return point;
          }
        }
      }
      return {};
    };
    if (const auto clear = search(blockers)) {
      return clear;
    }
    if (const auto fallback = search(immovable_blockers)) {
      return fallback;
    }
    if (!map_->blocked(target_body->position, player_radius)) {
      return target_body->position;
    }
    return {};
  };
  const auto spawn = revival_spawn();
  if (!spawn) {
    return false;
  }
  const auto old_body = target->body;
  const auto target_account = target->account;
  const auto target_connection = target->controller;
  const auto source_id = source_body->id;
  const auto source_account = rescuer ? rescuer->account : core::AccountId{};
  const auto source_mob = npc_rescuer ? profile(source_id)->mob : Mob::none;
  auto next_profile = *target_profile;
  const auto revived = players_.respawn(target_connection, target_life, *spawn);
  if (!revived.ok) {
    return false;
  }
  remove_owned_entities(target_life);
  profiles_.erase(old_body);
  next_profile.owner_life = revived.life;
  next_profile.health = next_profile.max_health;
  next_profile.status = {};
  next_profile.status.invulnerable_until = elapsed_ + protection;
  next_profile.killer_mob.reset();
  next_profile.poison_death = false;
  next_profile.knockback = {};
  profiles_[revived.body] = std::move(next_profile);
  equip_initial_petals(revived.life);
  prevent_revival(target_account, cooldown);
  input_queue_.erase(target_connection);
  respawn_queue_.erase(target_connection);
  record(event::Rescue{protection, {source_id, source_account, rescuer_life}},
         revived.body, revived.life, *spawn);
  queue_chat(PlayerRevivedAnnouncement{target_account, source_account, source_mob});
  return true;
}

bool WorldInstance::apply_input(const InputQueueEntry& entry, double dt, bool continuing) {
  const auto* current = players_.find_life(entry.life);
  const auto* current_profile = current ? profile(current->body) : nullptr;
  double speed_scale = player_stats(entry.life).speed_multiplier;
  if (current_profile) {
    speed_scale *= current_profile->status.movement_scale(elapsed_);
    // The wiki establishes slower underground movement but not its exact rate.
    if (current_profile->status.burrow_until > elapsed_) {
      speed_scale *= 0.5;
    }
  }
  const double speed = 312.5 * std::max(0.01, speed_scale);
  const auto status =
      continuing
          ? players_.continue_input(entry.connection, entry.life, dt, speed, 100.0, 1e-3)
          : players_.apply_input(entry.connection, entry.life, entry.input, dt, speed, 100.0, 1e-3);
  if (status == sim::InputApplyStatus::rejected) {
    record(event::InputRejected{entry.input.sequence}, {}, entry.life, map_->spawn_point());
    return false;
  }
  const auto* player = players_.find_connection(entry.connection);
  const auto* body = player ? store_.find(player->body) : nullptr;
  if (body) {
    record(status == sim::InputApplyStatus::applied
           ? WorldEventPayload{event::Move{entry.input.distance}}
           : WorldEventPayload{event::Stop{entry.input.distance}},
           body->id, entry.life, body->position);
  }
  return true;
}

void WorldInstance::update_knockback(double dt) {
  // Sewers Bubble bursts and isolated collision tails fit 0.992/ms damping.
  // Profiles use units/second; the recording's integral scale is 125 ms.
  constexpr double drag_scale = limits::spring_drag_scale;
  constexpr double velocity_epsilon_seconds = 2.220446049250313e-13;
  const double retention = std::pow(limits::spring_damping_per_ms, dt * 1000);
  for (auto& [entity, value] : profiles_) {
    value.knockback_displacement = {};
    const bool ground_uranium = value.kind == EntityKind::petal &&
                                value.petal == Petal::uranium && !value.orbit;
    if (value.kind != EntityKind::player && value.kind != EntityKind::mob &&
        value.kind != EntityKind::npc &&
        value.petal != Petal::moon && value.petal != Petal::wax && !ground_uranium) {
      continue;
    }
    const bool charging = value.kind == EntityKind::player && value.portal_charging &&
                          value.portal_center.has_value();
    if (!charging && value.knockback == core::Vec2{}) {
      continue;
    }
    auto* body = store_.find(entity);
    if (!body || !body->alive) {
      continue;
    }
    const auto* player = charging ? players_.find_life(body->life) : nullptr;
    const bool portal_pull =
        player && player->phase == sim::PlayerPhase::alive && player->controller.valid();
    if (charging && !portal_pull && value.knockback == core::Vec2{}) {
      continue;
    }
    auto* brain = mob_brains_.find(entity);
    if (value.status.burrow_until > elapsed_ ||
        (brain && (brain->underground || value.mob == Mob::worm)) || value.mob == Mob::sponge ||
        (value.kind == EntityKind::npc && value.map_object != MapObjectKind::trader) ||
        (value.kind == EntityKind::mob &&
         behavior(value.mob).mechanic("immovable", 0) != 0)) {
      value.knockback = {};
      continue;
    }
    const auto before = body->position;
    if (portal_pull) {
      // Sewers-Battery t4055092..5110: an inward kick, rotated +pi/5,
      // is 300*(1-r^2/100^2) units/s per source tick. It shares the usual
      // .992/ms inertia; a fixed-radius presentation orbit loses the overshoot.
      // Preserve recorded 25..32ms updates. Outside that cadence, substep and
      // scale by a local 30ms reference rather than making a 50ms host slower.
      const bool resample = dt > .045 || dt < .015;
      const int steps = resample ? std::max(1, static_cast<int>(std::ceil(dt / .03))) : 1;
      const double seconds = dt / steps;
      const double weight = resample ? seconds / .03 : 1;
      const double damping = std::pow(.992, seconds * 1000);
      auto force_position = value.previous_position;
      for (int step = 0; step < steps; ++step) {
        const auto inward = *value.portal_center - force_position;
        const double distance = inward.length();
        const auto direction = core::normalized_or(inward, {1, 0}, 1e-9);
        constexpr double cosine = 0.8090169943749474241;  // cos(pi/5)
        constexpr double sine = 0.5877852522924731292;    // sin(pi/5)
        const auto pull = core::rotate(direction, cosine, sine);
        value.knockback += pull * (300 * weight * std::max(0.0, 1 - distance * distance / 10000));
        const auto travel = value.knockback * (drag_scale * (1 - damping) / 1000);
        body->position = map_->resolve_move(body->position, travel, value.radius);
        value.knockback = value.knockback * damping;
        force_position = body->position;
      }
    } else {
      const auto travel = value.knockback * ((drag_scale - retention * drag_scale) / 1000);
      body->position = ground_uranium
                           ? before + travel
                       : value.kind == EntityKind::mob || value.petal == Petal::moon ||
                                 value.petal == Petal::wax
                           ? map_->resolve_mob_move(before, travel, value.radius)
                           : map_->resolve_move(before, travel, value.radius);
      value.knockback = value.knockback * retention;
    }
    value.knockback_displacement = body->position - before;
    if (std::abs(value.knockback.x) < velocity_epsilon_seconds) {
      value.knockback.x = 0;
    }
    if (std::abs(value.knockback.y) < velocity_epsilon_seconds) {
      value.knockback.y = 0;
    }
  }
}

}  // namespace florr::world
