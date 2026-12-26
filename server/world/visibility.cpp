#include "world/world_instance.hpp"


#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace florr::world {

core::Vec2 player_view_extents(double vision_delta, double camera_zoom) {
  // Native input zoom is capped at 1.2 / server zoom. Garden-3's entry
  // edges give the base half-extents (docs/protocol/evidence/squad-visibility-fixes.md).
  const double vision = 1 + vision_delta;
  const double zoom = std::clamp(camera_zoom, 1.0, std::max(1.0, 1.2 * vision));
  return {1100 * vision / zoom, 630 * vision / zoom};
}

std::optional<WorldEntityView> WorldInstance::view(core::EntityId id) const {
  const auto* body = store_.find(id);
  const auto* value = profile(id);
  if (!body || !value ||
      (value->kind == EntityKind::petal && petal_definition(value->petal).passive)) {
    return std::nullopt;
  }
  const auto* player = value->kind == EntityKind::player ? players_.find_life(body->life) : nullptr;
  const bool attached = value->projectile_attached && store_.find(value->projectile_source);
  std::uint8_t mob_state{};
  core::EntityId segment_leader;
  auto* brain = mob_brains_.find(id);
  const auto* npc = npc_states_.find(id);
  const bool underground = value->status.burrow_until > elapsed_ ||
                           (brain ? brain->underground : value->mob == Mob::worm);
  if (brain) {
    segment_leader = brain->attached.valid() ? brain->attached : brain->leader;
    mob_state = static_cast<std::uint8_t>(
        (brain->aggro ? 1 : 0) | (brain->lay_pause_until > elapsed_ || brain->defensive ? 2 : 0));
    if (brain->shooter_special != ShooterSpecial::none && elapsed_ + 1e-9 < brain->special_started) {
      mob_state |= brain->shooter_special == ShooterSpecial::summon ? 2 : 4;
    }
  }
  // Recorded bound wasps publish petal_owner even though they are free mobs.
  const auto source = brain && brain->summoner.valid() && value->kind == EntityKind::mob &&
                              has_shooter_specials(value->mob)
                          ? brain->summoner : value->projectile_source;
  const auto talent =
      value->kind == EntityKind::player ? talent_stats(value->owner) : TalentEffects{};
  auto rarity = value->rarity;
  if (player) {
    rarity = Rarity::common;
    if (const auto* equipped = loadout(player->account)) {
      for (std::size_t index = 0; index < talent.slots; ++index) {
        if ((*equipped)[index].kind != Petal::none) {
          rarity = std::max(rarity, (*equipped)[index].rarity);
        }
      }
    }
  }
  const auto ready = second_chance_ready_.find(value->owner);
  const bool invulnerable =
      value->kind == EntityKind::npc || elapsed_ + 1e-9 < value->status.invulnerable_until;
  const double second_chance_cooldown = value->kind == EntityKind::player &&
                                                ready != second_chance_ready_.end() &&
                                                talent.second_chance_seconds > 0
                                            ? std::max(0.0, ready->second - elapsed_)
                                            : 0;
  const auto unrevivable = unrevivable_until_.find(value->owner);
  const auto unrevivable_duration = unrevivable_duration_.find(value->owner);
  const bool bandage_effect = value->status.undead(elapsed_) ||
                              (!body->alive && value->status.undead_duration > 0);
  const bool dandelion_effect =
      value->status.heal_reduction_until > elapsed_ &&
      (!value->status.healing_debuffs.empty() || value->status.heal_reduction > 0);
  const auto pstats = player ? std::optional<PlayerStats>{player_stats(body->life)} : std::nullopt;
  PlayerStatusBars status_bars{};
  if (value->kind == EntityKind::player) {
    if (value->status.poisoned(elapsed_)) {
      status_bars.poison_remaining = std::max(0.0, value->status.poison_until - elapsed_);
      status_bars.poison_duration =
          std::max(value->status.poison_duration, status_bars.poison_remaining);
    }
    if (value->status.armor_debuff > 0 && value->status.armor_debuff_until > elapsed_) {
      status_bars.armor_debuff = value->status.armor_debuff;
      status_bars.armor_debuff_remaining =
          std::max(0.0, value->status.armor_debuff_until - elapsed_);
      status_bars.armor_debuff_duration =
          std::max(value->status.armor_debuff_duration, status_bars.armor_debuff_remaining);
    }
    if (dandelion_effect) {
      status_bars.dandelion_stacks = static_cast<std::uint32_t>(
          !value->status.healing_debuffs.empty() ? value->status.healing_debuffs.size() : 1);
      status_bars.dandelion_remaining =
          std::max(0.0, value->status.heal_reduction_until - elapsed_);
      status_bars.dandelion_duration =
          std::max(value->status.heal_reduction_duration, status_bars.dandelion_remaining);
    }
    if (value->status.slow_until > elapsed_ && value->status.slow_factor < 1.0) {
      status_bars.slow_remaining = std::max(0.0, value->status.slow_until - elapsed_);
      status_bars.slow_duration = std::max(value->status.slow_duration, status_bars.slow_remaining);
    }
    if (value->status.burrow_until > elapsed_) {
      status_bars.burrow_remaining = std::max(0.0, value->status.burrow_until - elapsed_);
      status_bars.burrow_duration =
          std::max(value->status.burrow_duration, status_bars.burrow_remaining);
    }
    if (value->status.corrupted_until > elapsed_) {
      status_bars.corrupted_remaining = std::max(0.0, value->status.corrupted_until - elapsed_);
      status_bars.corrupted_duration =
          std::max(value->status.corrupted_duration, status_bars.corrupted_remaining);
    }
    status_bars.web_slowed = value->status.web_slow_factor < 1.0;
    status_bars.uranium_radiated = value->status.uranium_radiation_until > elapsed_;
    status_bars.barrel_radiated = value->status.barrel_radiation_until > elapsed_;
    status_bars.monstera_healing = value->status.monstera_heal_until > elapsed_;
    status_bars.lucky_drop_buff = pstats && pstats->extra_drop_chance > 0;
    if (!body->alive) {
      const auto summoned = sacrifice_mobs_.find(body->life);
      const auto* mob = summoned == sacrifice_mobs_.end() ? nullptr : profile(summoned->second);
      status_bars.sacrifice_unrevivable = mob && mob->health > 0;
    }
  }
  return WorldEntityView{
      body->id,
      body->life,
      value->kind,
      value->name,
      body->position,
      attached ? value->native_projectile_type == 3
                     ? core::Vec2{1, 0}
                     : core::normalized_or(value->projectile_offset, {1, 0}, 1e-9)
               : body->facing,
      value->display_radius,
      value->health,
      value->max_health,
      body->alive,
      value->owner,
      value->petal,
      value->mob,
      rarity,
      value->owner_life,
      value->radius,
      (player && player->attack) || value->map_object == MapObjectKind::titan,
      player && player->defend,
      value->map_object,
      invulnerable,
      player ? flower_appearance(body->life) | (value->portal_charging ? 32u : 0u) : 0,
      value->native_projectile_type,
      source,
      value->status.shield,
      value->native_web,
      static_cast<std::uint16_t>((value->status.poisoned(elapsed_) ? 1 : 0) |
                                 (dandelion_effect ? 2 : 0) |
                                 (bandage_effect ? 20 : 0) |
                                 (underground ? 8 : 0) | (invulnerable ? 32 : 0)),
      attached,
      value->projectile_offset,
      mob_state,
      segment_leader,
      value->kind == EntityKind::mob &&
          (value->segment ||
           catalog_->mob_behavior(value->mob).segment_body != Mob::none),
      talent.second_chance_seconds > 0 ? std::max(0.0, value->status.second_chance_until - elapsed_)
                                       : 0,
      talent.second_chance_seconds,
      second_chance_cooldown,
      talent.second_chance_cooldown,
      value->drop_count,
      player ? player_level(player->account) : 1,
      player && body->alive && mana_.contains(body->life) ? mana_.at(body->life) : 0,
      pstats && body->alive ? pstats->max_mana : 0,
      static_cast<std::uint8_t>(
          value->petal == Petal::coral
              ? value->coral_depth
              : value->kind == EntityKind::projectile &&
                        value->petal == Petal::mecha_missile && value->homing
                    ? 1
                    : 0),
      player ? petal_rotation_speed(body->life) : npc ? npc->rotation_speed : 0,
      static_cast<std::uint8_t>((value->owner.valid() ? 1 : 0) |
                                (value->mob == Mob::barrel && brain && brain->aura_open ? 2 : 0)),
      std::max(0.0, value->status.undead_until - elapsed_),
      value->status.undead_duration,
      unrevivable != unrevivable_until_.end() ? std::max(0.0, unrevivable->second - elapsed_) : 0,
      unrevivable_duration != unrevivable_duration_.end() ? unrevivable_duration->second : 0,
      value->map_pickup,
      value->assembler_recipe,
      value->npc_equipment,
      pstats ? static_cast<float>(pstats->reload_multiplier / talent.reload) : 1,
      value->card_suit,
      value->domino_tile,
      value->teleport_revision,
      value->hel_score,
      status_bars};
}

HelScoreboard WorldInstance::hel_scoreboard() const {
  HelScoreboard result;
  if (map_->map_id() != "hel" && !catalog_->rift_mode()) return result;
  const auto higher = [](const auto& a, const auto& b) {
    return a.score != b.score ? a.score > b.score : a.account < b.account;
  };
  result.leaders.reserve(10);
  players_.for_each_present([&](const auto& player) {
    const auto* body = store_.find(player.body);
    const auto* flower = profile(player.body);
    if (player.phase != sim::PlayerPhase::alive || !body || !body->alive || !flower) return;
    ++result.alive;
    HelScoreEntry entry{player.account, player.body, flower->name, flower->hel_score};
    const auto place = std::lower_bound(result.leaders.begin(), result.leaders.end(), entry, higher);
    if (place == result.leaders.end() && result.leaders.size() == 9) return;
    result.leaders.insert(place, std::move(entry));
    if (result.leaders.size() > 9) result.leaders.pop_back();
  });
  return result;
}

std::vector<PetalStateView> WorldInstance::petal_states() const {
  std::vector<PetalStateView> result;
  for (const auto& slot : petal_slots_) {
    result.push_back({slot.owner_life, slot.entity, slot.name, slot.kind, slot.phase,
                      slot.reload_remaining, slot.reload_seconds, slot.loadout_slot, slot.damage});
  }
  return result;
}

std::array<PetalSlotStatus, active_loadout_slots>
WorldInstance::petal_slot_status(core::LifeId life) const {
  std::array<PetalSlotStatus, active_loadout_slots> status{};
  if (const auto* player = players_.find_life(life)) {
    if (const auto locked = locked_bandage_slot(player->account)) {
      status[*locked].locked = true;
    }
  }
  if (const auto blocked = psionic_slots_.find(life); blocked != psionic_slots_.end()) {
    status[blocked->second.index].disabled = true;
  }
  std::array<unsigned, active_loadout_slots> egg_copies{};
  const auto* root = active_root(life);
  for (const auto i : petal_indices(life)) {
    const auto& slot = petal_slots_[i];
    if (slot.loadout_slot >= status.size()) {
      continue;
    }
    auto& current = status[slot.loadout_slot];
    const bool suppressed = petals_disabled(life, slot.kind);
    const auto active_entity =
        (slot.kind == Petal::wax || slot.kind == Petal::honey || slot.kind == Petal::ankh) &&
                slot.placed.valid()
            ? slot.placed
            : slot.entity;
    if (slot.copy_index < current.petals.size()) {
      current.petals[slot.copy_index] = active_entity;
    }
    if (slot.kind == Petal::coral && !slot.summons.empty()) {
      current.petals.fill({});
      current.health_fraction = 0;
      std::size_t index{};
      for (const auto entity : slot.summons) {
        const auto* piece = profile(entity);
        if (!piece || piece->health <= 0) continue;
        if (index < current.petals.size()) current.petals[index++] = entity;
        current.health_fraction += std::ldexp(
            std::clamp(piece->health / piece->max_health, 0.0, 1.0), -piece->coral_depth);
      }
      current.recharge_progress = petal_enabled(slot) && !suppressed ? 1 : 0;
      continue;
    }
    if (slot.behavior && slot.behavior->ability == PetalAbility::summon &&
        slot.behavior->activation == PetalActivation::on_break) {
      if (egg_copies[slot.loadout_slot]++ == 0) {
        current.health_fraction = 0;
        current.recharge_progress = 0;
      }
      const auto* active = profile(slot.summons.empty() ? slot.entity : slot.summons.front());
      if (active && active->max_health > 0) {
        current.health_fraction += std::clamp(active->health / active->max_health, 0.0, 1.0);
      }
      if (petal_enabled(slot) && !suppressed) {
        current.recharge_progress += active ? 1
                                     : slot.reload_duration > 0 && slot.reload_remaining > 0
                                         ? 1 - slot.reload_remaining / slot.reload_duration
                                         : 0;
      }
      continue;
    }
    if (&slot == root) {
      current.counter = static_cast<std::uint32_t>(std::max(0, slot.charges));
    }
    if (const auto* petal = profile(active_entity)) {
      current.health_fraction = petal->health / petal->max_health;
      if (slot.kind == Petal::battery || slot.kind == Petal::nazar) {
        const auto* rules = definition_for_rarity(slot.kind, slot.rarity);
        const auto maximum = rarity_attribute(rules, "charges", 3);
        current.health_fraction = std::clamp(slot.charges / std::max(1.0, maximum), 0.0, 1.0);
      }
      if ((slot.kind == Petal::totem || slot.kind == Petal::sponge) && petal_enabled(slot) &&
          !suppressed) {
        current.counter = static_cast<std::uint32_t>(
            std::clamp(std::round(petal->petal_counter), 0.0,
                       static_cast<double>(std::numeric_limits<std::uint32_t>::max() - 1)));
      }
    } else {
      current.recharge_progress = slot.reload_duration > 0 && slot.reload_remaining > 0
                                      ? 1 - slot.reload_remaining / slot.reload_duration
                                      : 0;
      if (slot.kind == Petal::battery || slot.kind == Petal::nazar) {
        current.health_fraction = 0;
      }
    }
    // Both redundant Unstackable copies and ordinary suppression stay fully
    // dark. The native cross is reserved for Super+ mob special attacks.
    if (!petal_enabled(slot) || suppressed) {
      current.recharge_progress = 0;
    }
  }
  for (std::size_t index = 0; index < status.size(); ++index) {
    if (egg_copies[index] == 0) {
      continue;
    }
    status[index].health_fraction /= egg_copies[index];
    status[index].recharge_progress /= egg_copies[index];
  }
  return status;
}

std::vector<WorldEntityView> WorldInstance::visible_entities() const {
  std::vector<WorldEntityView> result;
  for (const auto& body : store_.snapshot()) {
    const auto value = view(body.id);
    if (value) {
      result.push_back(*value);
    }
  }
  std::sort(result.begin(), result.end(),
            [](const auto& left, const auto& right) { return left.id < right.id; });
  return result;
}

std::size_t WorldInstance::InterestGrid::cell(double value, double low, double high) {
  if (high <= low) {
    return 0;
  }
  return static_cast<std::size_t>(
      std::clamp((value - low) * width / (high - low), 0.0, static_cast<double>(width - 1)));
}

void WorldInstance::InterestGrid::rebuild(const WorldInstance& world) {
  const auto& bounds = world.map().bounds();
  for (auto& bucket : cells) {
    bucket.clear();
  }
  padding = 0;
  for (const auto& [id, value] : world.profiles_) {
    const auto* body = world.store_.find(id);
    if (!body) {
      continue;
    }
    const auto x = cell(body->position.x, bounds.min_x, bounds.max_x);
    const auto y = cell(body->position.y, bounds.min_y, bounds.max_y);
    cells[y * width + x].push_back(
        {id, &value, value.kind == EntityKind::drop ? value.owner : core::AccountId{}});
    padding = std::max(padding, value.display_radius);
  }
}

void WorldInstance::prepare_visibility() const {
  if (interest_index_state_ == InterestIndex::pending) {
    if (!interest_grid_) interest_grid_.emplace();
    interest_grid_->rebuild(*this);
    interest_index_state_ = InterestIndex::current;
  }
  rebuild_pyramid_lights();
}

std::vector<core::EntityId> WorldInstance::interest_ids(core::Vec2 center, double radius) const {
  return interest_ids_impl(center, {radius, radius}, radius);
}

std::vector<core::EntityId> WorldInstance::interest_ids(
    core::Vec2 center, core::Vec2 half_extents, core::AccountId observer) const {
  return interest_ids_impl(center, half_extents, std::nullopt, observer);
}

std::vector<core::EntityId> WorldInstance::interest_ids_impl(
    core::Vec2 center, core::Vec2 half_extents, std::optional<double> circular_radius,
    core::AccountId observer) const {
  const core::Aabb bounds{center.x - half_extents.x, center.y - half_extents.y,
                          center.x + half_extents.x, center.y + half_extents.y};
  if (!bounds.valid()) {
    throw std::invalid_argument("Invalid interest region");
  }
  // A live generation occupies a unique slot. Marking slots deduplicates
  // flowers referenced by many petals and yields EntityId order without a sort.
  constexpr std::size_t word_bits = 64;
  std::vector<std::uint64_t> selected((profiles_.slot_count() + word_bits - 1) / word_bits);
  const auto select = [&](core::EntityId id) {
    const auto word = id.slot / word_bits;
    if (word >= selected.size()) selected.resize(word + 1);
    selected[word] |= std::uint64_t{1} << (id.slot % word_bits);
  };
  // Segment chains are short (a body plus a handful of leaders), so a small
  // linear buffer beats the per-query node allocations of std::set.
  std::vector<core::EntityId> walked_segments;
  const auto walked = [&walked_segments](core::EntityId id) {
    for (const auto seen : walked_segments) {
      if (seen == id) {
        return true;
      }
    }
    walked_segments.push_back(id);
    return false;
  };
  const auto consider = [&](const sim::Body& body, const EntityProfile* value) {
    if (!value) {
      return;
    }
    const auto offset = body.position - center;
    const core::Vec2 gap{std::max(0.0, std::abs(offset.x) - half_extents.x),
                         std::max(0.0, std::abs(offset.y) - half_extents.y)};
    if (circular_radius ? offset.length() > *circular_radius + value->display_radius
                        : gap.squared_length() > value->display_radius * value->display_radius) {
      return;
    }
    select(body.id);
    // A visible tail can cross the view boundary while its previous segment
    // is outside it. Retain the whole reference path for the native renderer.
    if (value->segment || value->mob == Mob::leech) {
      auto segment = body.id;
      while (!walked(segment)) {
        auto* brain = mob_brains_.find(segment);
        const auto leader = brain ? brain->attached.valid() ? brain->attached : brain->leader
                                  : core::EntityId{};
        if (!store_.find(leader)) {
          break;
        }
        segment = leader;
        select(segment);
      }
    }
    if ((value->projectile_attached ||
         (value->kind == EntityKind::petal && value->petal == Petal::cog)) &&
        store_.find(value->projectile_source)) {
      select(value->projectile_source);
    }
    if (value->kind == EntityKind::petal || value->kind == EntityKind::projectile) {
      if (const auto* owner = players_.find_life(value->owner_life);
          owner && store_.find(owner->body)) {
        select(owner->body);
      } else if (const auto* source = profile(value->projectile_source);
                 source && source->kind == EntityKind::npc &&
                 store_.find(value->projectile_source)) {
        select(value->projectile_source);
      }
    }
  };
  if (interest_index_state_ == InterestIndex::pending) {
    prepare_visibility();
  }
  if (interest_index_state_ == InterestIndex::current) {
    const auto& grid = *interest_grid_;
    const auto& map_bounds = map_->bounds();
    const auto left = grid.cell(bounds.min_x - grid.padding, map_bounds.min_x, map_bounds.max_x);
    const auto right = grid.cell(bounds.max_x + grid.padding, map_bounds.min_x, map_bounds.max_x);
    const auto top = grid.cell(bounds.min_y - grid.padding, map_bounds.min_y, map_bounds.max_y);
    const auto bottom = grid.cell(bounds.max_y + grid.padding, map_bounds.min_y, map_bounds.max_y);
    for (auto y = top; y <= bottom; ++y) {
      for (auto x = left; x <= right; ++x) {
        // Profile addresses stay stable for live bodies. Check the generation before
        // following the profile pointer, including after a transfer.
        for (const auto& entry : grid.cells[y * grid.width + x]) {
          if (observer.valid() && entry.private_owner.valid() && entry.private_owner != observer)
            continue;
          if (const auto* body = store_.find(entry.id)) {
            consider(*body, entry.profile);
          }
        }
      }
    }
  } else {
    store_.for_each([&](const sim::Body& body) {
      const auto* value = profile(body.id);
      if (observer.valid() && value && value->kind == EntityKind::drop &&
          value->owner.valid() && value->owner != observer) return;
      consider(body, value);
    });
  }
  std::size_t count{};
  for (auto word : selected) count += static_cast<std::size_t>(std::popcount(word));
  std::vector<core::EntityId> result;
  result.reserve(count);
  for (std::size_t i = 0; i < selected.size(); ++i) {
    for (auto word = selected[i]; word; word &= word - 1) {
      const auto slot = i * word_bits + static_cast<std::size_t>(std::countr_zero(word));
      result.push_back(store_.find_slot(slot)->id);
    }
  }
  return result;
}

std::vector<WorldEntityView> WorldInstance::entities_in_interest(core::Vec2 center,
                                                                 double radius) const {
  const auto selected = interest_ids(center, radius);
  std::vector<WorldEntityView> result;
  result.reserve(selected.size());
  for (const auto id : selected) {
    if (auto entity = view(id)) {
      result.push_back(std::move(*entity));
    }
  }
  return result;
}

}  // namespace florr::world
