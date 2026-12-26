#include "app/session.hpp"
#include "app/session_limits.hpp"
#include "app/world_projection.hpp"
#include "wire/combat_projection.hpp"
#include "wire/npc_projection.hpp"
#include "wire/projection.hpp"
#include "wire/pyramid_projection.hpp"
#include "wire/scoreboard_projection.hpp"
#include "world/level_stats.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>
#include <set>

namespace florr::app {

PublishEvents::PublishEvents(world::WorldRead world, std::uint64_t cursor) : floor(cursor) {
  for (auto next = world->events_after(floor); next != world->events().end(); ++next) {
    const auto& event = *next;
    if (event.is<world::event::HealthChange>() || event.is<world::event::DamageHit>() ||
        event.is<world::event::SpongeHit>() || event.is<world::event::ShieldAbsorb>() ||
        event.is<world::event::DamageBlocked>()) {
      feedback.push_back(&event);
    } else if (event.is<world::event::NpcChat>() || event.is<world::event::LightningArc>() ||
               event.is<world::event::DamageDodged>()) {
      effects.push_back(&event);
    } else if (event.is<world::event::Pickup>() || event.is<world::event::DropMerged>()) {
      drops.push_back(&event);
    }
  }
  std::sort(drops.begin(), drops.end(), [](const auto* a, const auto* b) {
    return a->entity != b->entity ? a->entity < b->entity : a->sequence < b->sequence;
  });
}

std::span<const world::WorldEvent* const> PublishEvents::after(
    const List& events, std::uint64_t cursor) const {
  if (cursor == floor) return events;
  const auto first = std::upper_bound(events.begin(), events.end(), cursor,
      [](auto sequence, const auto* event) { return sequence < event->sequence; });
  return {first, events.end()};
}

const world::WorldEvent* PublishEvents::drop_after(core::EntityId id, std::uint64_t cursor) const {
  const auto it = std::upper_bound(drops.begin(), drops.end(), std::pair{id, cursor},
      [](const auto& key, const auto* event) {
        return key < std::pair{event->entity, event->sequence};
      });
  return it != drops.end() && (*it)->entity == id ? *it : nullptr;
}

namespace {
bool pyramid_map(world::WorldRead world) {
  const auto& name = world->map().map_id();
  return name == "pyramid" || name == "br/pyramid";
}
std::uint32_t map_seed(world::WorldRead world) {
  return pyramid_map(world) ? world->map().pyramid_seed() : 1;
}
std::uint32_t rift_view_flags(const LogicalSession& state) {
  return state.rift && (state.rift_eliminated ||
      (!state.rift_revive_pending && (state.rift_revive_used || state.rift_seconds >= 600)))
      ? 8u : 0u;
}
}

std::uint16_t wire_angle(const world::WorldEntityView& entity) {
  // Player flowers stay upright; facing still drives authoritative movement
  // and aimed petals/projectiles, whose own transforms retain their rotation.
  if (entity.kind == world::EntityKind::player) {
    return 0;
  }
  if (entity.kind == world::EntityKind::npc) return 0;
  const double angle = std::atan2(entity.facing.y, entity.facing.x);
  const double turns = angle / (2.0 * std::numbers::pi);
  const double normalized = turns - std::floor(turns);
  return static_cast<std::uint16_t>(std::min(65535.0, std::floor(normalized * 65536.0)));
}

Bytes world_clock_record() {
  return wire::world_time_delta(
      region_handle,
      std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch())
          .count(),
      std::floor(std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch())
                     .count()));
}

void append_shop_projection(LogicalSession& state, std::vector<Bytes>& records, bool force) {
  if (state.shop_projection && (force || state.last_shop_projection != state.shop_projection)) {
    records.push_back(*state.shop_projection);
    state.last_shop_projection = state.shop_projection;
  }
}

void append_pyramid_map_command(LogicalSession& state, std::vector<Bytes>& commands, bool force) {
  if (!state.world || !pyramid_map(published_world(state))) {
    state.pyramid_map_key.reset();
    return;
  }
  // The minimap compares the key with the region's entity handle, not its seed.
  const auto key = published_world(state)->pyramid_has_map(state.account) ? region_handle : ~region_handle;
  if (force || state.pyramid_map_key != key) {
    commands.push_back(wire::pyramid_map_command(key));
    state.pyramid_map_key = key;
  }
}

void append_transfer_motion(LogicalSession& state, double seconds, std::vector<Bytes>& records) {
  auto position = state.transfer_source_position;
  if (state.transfer_source_portal && seconds > 0) {
    // Recording ticks41671337..43 settle near radius48 and -10.6 rad/s.
    // Preserve the entry point and ease its radius into that measured orbit.
    // This is a presentation trajectory, not a second authoritative body.
    const auto offset = position - *state.transfer_source_portal;
    const auto radius = 47.5 + (offset.length() - 47.5) * std::exp(-10 * seconds);
    position = *state.transfer_source_portal +
               core::rotate(core::normalized_or(offset, {1, 0}, 0), -10.6 * seconds) * radius;
  }
  records.push_back(wire::position_delta(
      {state.transfer_source_handle, static_cast<float>(position.x), static_cast<float>(position.y),
       static_cast<float>(state.transfer_source_radius), 0, "", 0}));
  for (const auto& petal : state.transfer_source_petals) {
    const auto angle = state.transfer_petal_speed * seconds;
    const auto point = position + core::rotate(petal.offset, angle);
    const auto turns = static_cast<double>(petal.angle) / 65536 + angle / (2 * std::numbers::pi);
    const auto facing = static_cast<std::uint16_t>(std::floor((turns - std::floor(turns)) * 65536));
    records.push_back(wire::position_delta({petal.handle, static_cast<float>(point.x),
                                            static_cast<float>(point.y),
                                            static_cast<float>(petal.radius), facing, "", 0}));
  }
  state.entity_x = static_cast<float>(position.x);
  state.entity_y = static_cast<float>(position.y);
  records.push_back(wire::camera_delta(view_handle, state.entity_x, state.entity_y));
}

std::vector<Bytes> start_page_records(LogicalSession& state) {
  state.social_projection.erase(13);
  std::vector<Bytes> records{
      wire::full_transform_entity({region_handle, 0, 0, 25, 0, "", 0}),
      wire::map_region_delta(
          region_handle, wire::map_resource_kind(published_world(state)->map().map_id()),
          map_seed(published_world(state))),
      world_clock_record(),
      wire::camera_delta(view_handle, state.entity_x, state.entity_y),
      wire::view_delta(view_handle, 0, ready_view_flags),
  };
  if (state.rift) records.push_back(wire::rift_mode_delta(region_handle, true));
  append_shop_projection(state, records, true);
  return records;
}

void recycle_wire_handles(LogicalSession& state, std::span<const std::uint32_t> deleted) {
  for (const auto handle : deleted) {
    // Only dynamically allocated slots belong to this pool. A repeated or old
    // generation deletion must never release the current occupant twice.
    if (!state.allocated_handles.erase(handle)) {
      continue;
    }
    if (handle <= std::numeric_limits<std::uint32_t>::max() -
                       limits::player_handle_generation_stride) {
      state.reusable_handles.push_back(handle + limits::player_handle_generation_stride);
    }
  }
}

void clear_petal_slots(LogicalSession& state, std::vector<std::uint32_t>& deleted) {
  for (const auto& previous : state.petal_slots) {
    if (previous.handle) {
      deleted.push_back(previous.handle);
    }
  }
  state.petal_slots = {};
}

void clear_entity_cache(LogicalSession& state) {
  state.wire_handles.clear();
  state.last_entities.clear();
  state.visible_flowers.clear();
  state.guild_tag_projection.clear();
  state.last_equipment.clear();
  state.last_talents.clear();
  state.retiring_entities.clear();
  state.pyramid_map_key.reset();
  state.last_npc_interaction.clear();
  state.last_unique_cooldowns.reset();
  state.last_shop_projection.reset();
  state.last_hel_scoreboard.clear();
  state.last_rift_time_left.reset();
}

void clear_hel_scoreboard(LogicalSession& state, std::vector<std::uint32_t>& deleted) {
  if (state.hel_scoreboard_handle) deleted.push_back(state.hel_scoreboard_handle);
  for (const auto& [body, handle] : state.hel_score_handles) deleted.push_back(handle);
  state.hel_scoreboard_handle = 0;
  state.hel_score_handles.clear();
  state.last_hel_scoreboard.clear();
  state.last_rift_time_left.reset();
}

void collect_region_deletions(LogicalSession& state, std::vector<std::uint32_t>& deleted) {
  clear_hel_scoreboard(state, deleted);
  deleted.insert(deleted.end(), state.portal_handles.begin(), state.portal_handles.end());
  state.portal_handles.clear();
  for (const auto& [entity, handle] : state.wire_handles) {
    (void)entity;
    deleted.push_back(handle);
  }
  clear_petal_slots(state, deleted);
  clear_entity_cache(state);
}

std::uint32_t next_player_handle(std::uint32_t handle) {
  if (handle > std::numeric_limits<std::uint32_t>::max() -
                   limits::player_handle_generation_stride) {
    throw std::runtime_error("Player wire generation exhausted");
  }
  return handle + limits::player_handle_generation_stride;
}

namespace {
void append_hel_scoreboard(LogicalSession& state, std::vector<Bytes>& records,
                          std::vector<std::uint32_t>& deleted, bool force = false) {
  const auto world = published_world(state);
  if (!state.rift && world->map().map_id() != "hel") {
    clear_hel_scoreboard(state, deleted);
    return;
  }
  const auto board = state.rift && state.rift_scoreboard ? *state.rift_scoreboard
                                                       : world->hel_scoreboard();
  if (!state.hel_scoreboard_handle) state.hel_scoreboard_handle = state.allocate_handle();
  std::vector<wire::ScoreboardEntry> rows;
  rows.reserve(wire::limits::scoreboard_capacity);
  for (const auto& entry : board.leaders) {
    std::uint32_t handle = state.entity_handle;
    if (entry.account != state.account) {
      auto [alias, added] = state.hel_score_handles.try_emplace(entry.account, 0);
      if (added) alias->second = state.allocate_handle();
      handle = alias->second;
    }
    rows.push_back({handle, wire::native_score(entry.score), entry.name});
  }
  // Supply the viewer as the tenth row when outside the leaders. The native
  // fallback can also append it, but its f32 score loses integer precision.
  const auto self = world->view(state.body);
  if (self && self->alive && board.alive > board.leaders.size() &&
      std::ranges::none_of(board.leaders, [&](const auto& entry) {
        return entry.account == state.account;
      })) {
    rows.push_back({state.entity_handle, wire::native_score(self->hel_score), self->name});
  }
  // These are table identities, not extra world entities outside the AOI.
  std::erase_if(state.hel_score_handles, [&](const auto& alias) {
    if (std::ranges::any_of(board.leaders, [&](const auto& entry) {
          return entry.account == alias.first && entry.account != state.account;
        })) return false;
    deleted.push_back(alias.second);
    return true;
  });
  auto update = wire::scoreboard_delta(state.hel_scoreboard_handle, rows, board.alive);
  if (force || update != state.last_hel_scoreboard) {
    records.push_back(update);
    state.last_hel_scoreboard = std::move(update);
  }
  if (state.rift && (force || state.last_rift_time_left != state.rift_time_left)) {
    records.push_back(wire::scoreboard_timer_delta(state.hel_scoreboard_handle,
        state.rift_time_left, limits::rift_duration_seconds));
    state.last_rift_time_left = state.rift_time_left;
  }
}

wire::Equipment projected_equipment(const LogicalSession& state,
                                    const world::WorldEntityView& entity) {
  if (entity.npc_equipment) {
    wire::Equipment result{};
    for (std::size_t i = 0; i < entity.npc_equipment->size(); ++i) {
      const auto& petal = (*entity.npc_equipment)[i];
      result[i] = {world::client_petal(petal.kind),
                   static_cast<std::uint8_t>(world::client_rarity(petal.rarity))};
    }
    return result;
  }
  if (entity.owner == state.account) {
    return state.equipment;
  }
  wire::Equipment result{};
  if (const auto* saved = published_world(state)->loadout(entity.owner)) {
    for (std::size_t i = 0; i < result.size(); ++i) {
      result[i] = {world::client_petal((*saved)[i].kind),
                   static_cast<std::uint8_t>(world::client_rarity((*saved)[i].rarity))};
    }
  }
  return result;
}

wire::TalentBits projected_talents(const LogicalSession& state,
                                   const world::WorldEntityView& entity) {
  wire::TalentBits result{};
  for (const auto id : published_world(state)->player_talents(entity.owner)) {
    result.at(id / 8) |= static_cast<std::uint8_t>(1u << (id % 8));
  }
  // Refunded slots remain usable through the triggered Bandage's position.
  for (std::size_t slot = 5; slot < published_world(state)->talent_stats(entity.owner).slots; ++slot) {
    const auto id = slot + 2;
    result.at(id / 8) |= static_cast<std::uint8_t>(1u << (id % 8));
  }
  return result;
}

std::optional<wire::TalentStatusLabel>
projected_second_chance(const world::WorldEntityView& entity) {
  return wire::second_chance_status_label(
      entity.second_chance_active_remaining, entity.second_chance_active_duration,
      entity.second_chance_cooldown_remaining, entity.second_chance_cooldown_duration);
}

std::optional<wire::PetalStatusLabel> projected_bandage(const world::WorldEntityView& entity) {
  return wire::petal_status_label(world::client_petal(world::Petal::bandage),
                                  entity.undead_remaining, entity.undead_duration, false);
}

std::optional<wire::PetalStatusLabel> projected_unrevivable(const world::WorldEntityView& entity) {
  return wire::petal_status_label(world::client_petal(world::Petal::yggdrasil),
                                  entity.unrevivable_remaining, entity.unrevivable_duration, true);
}

struct PlayerStatusLabel {
  std::optional<wire::TalentStatusLabel> talent;
  std::optional<wire::PetalStatusLabel> petal;
  std::optional<wire::SpecialStatusLabel> special;
  bool operator==(const PlayerStatusLabel&) const = default;
};

using PlayerStatusLabels = std::array<PlayerStatusLabel, 16>;

PlayerStatusLabels projected_status_labels(const world::WorldEntityView& entity) {
  PlayerStatusLabels labels{};
  std::size_t index{};
  const auto push_talent = [&](std::optional<wire::TalentStatusLabel> status) {
    if (status && index < labels.size()) labels[index++].talent = status;
  };
  const auto push_petal = [&](std::optional<wire::PetalStatusLabel> status) {
    if (status && index < labels.size()) labels[index++].petal = status;
  };
  const auto push_special = [&](std::optional<wire::SpecialStatusLabel> status) {
    if (status && index < labels.size()) labels[index++].special = status;
  };
  const auto& bars = entity.status_bars;
  // Pyramid keeps labels compact, with Unrevivable before Second Chance.
  push_petal(projected_unrevivable(entity));
  push_talent(projected_second_chance(entity));
  push_petal(projected_bandage(entity));
  if (!entity.alive && bars.sacrifice_unrevivable) {
    push_petal(wire::petal_status_label(world::client_petal(world::Petal::sacrifice), 1, 1, true));
  }
  push_petal(wire::petal_status_label(world::client_petal(world::Petal::corruption),
                                      bars.corrupted_remaining, bars.corrupted_duration, true));
  if (entity.alive) {
    if (bars.dandelion_stacks > 0 && bars.dandelion_remaining > 0) {
      push_petal(wire::petal_status_label(
          world::client_petal(world::Petal::dandelion), bars.dandelion_remaining,
          bars.dandelion_duration, true, static_cast<std::int32_t>(bars.dandelion_stacks)));
    }
    if (bars.armor_debuff > 0 && bars.armor_debuff_remaining > 0) {
      const auto display = -std::max<std::int32_t>(
          1, static_cast<std::int32_t>(std::lround(bars.armor_debuff)));
      push_petal(wire::petal_status_label(
          world::client_petal(world::Petal::bur), bars.armor_debuff_remaining,
          bars.armor_debuff_duration, true, display));
    }
    push_special(wire::special_status_label(wire::special_status::poison,
                                            bars.poison_remaining, bars.poison_duration, true));
    if (bars.uranium_radiated) {
      push_petal(wire::petal_status_label(world::client_petal(world::Petal::uranium), 1, 1, true));
    }
    if (bars.barrel_radiated) {
      push_special(wire::special_status_label(wire::special_status::barrel_radiation, 1, 1, true));
    }
    push_special(wire::special_status_label(wire::special_status::pincer_slow,
                                            bars.slow_remaining, bars.slow_duration, true));
    if (bars.web_slowed) {
      push_special(wire::special_status_label(wire::special_status::web_slow, 1, 1, true));
    }
    push_petal(wire::petal_status_label(world::client_petal(world::Petal::shovel),
                                        bars.burrow_remaining, bars.burrow_duration, false));
    if (bars.monstera_healing) {
      push_petal(wire::petal_status_label(world::client_petal(world::Petal::monstera), 1, 1, false));
    }
    if (bars.lucky_drop_buff) {
      push_petal(wire::petal_status_label(
          world::client_petal(world::Petal::clover), 1, 1, false, 0,
          static_cast<std::uint8_t>(world::client_rarity(world::Rarity::legendary))));
    }
  }
  return labels;
}

void append_player_status_labels(std::vector<Bytes>& records, std::uint32_t handle,
                                 const world::WorldEntityView& entity,
                                 const world::WorldEntityView* previous = nullptr) {
  if (previous &&
      previous->alive == entity.alive &&
      previous->second_chance_active_remaining == entity.second_chance_active_remaining &&
      previous->second_chance_cooldown_remaining == entity.second_chance_cooldown_remaining &&
      previous->undead_remaining == entity.undead_remaining &&
      previous->unrevivable_remaining == entity.unrevivable_remaining &&
      previous->second_chance_active_duration == entity.second_chance_active_duration &&
      previous->second_chance_cooldown_duration == entity.second_chance_cooldown_duration &&
      previous->undead_duration == entity.undead_duration &&
      previous->unrevivable_duration == entity.unrevivable_duration &&
      previous->status_bars == entity.status_bars) {
    return;
  }
  const auto labels = projected_status_labels(entity);
  const auto before = previous ? projected_status_labels(*previous) : PlayerStatusLabels{};
  for (std::size_t index = 0; index < labels.size(); ++index) {
    if (labels[index] == before[index]) {
      continue;
    }
    const auto slot = static_cast<std::uint8_t>(index + 1);
    if (labels[index].talent) {
      records.push_back(wire::talent_status_delta(handle, slot, labels[index].talent));
    } else if (labels[index].special) {
      records.push_back(wire::special_status_delta(handle, slot, labels[index].special));
    } else {
      records.push_back(wire::petal_status_delta(handle, slot, labels[index].petal));
    }
  }
}

constexpr std::uint8_t flower_layer = 16;
constexpr std::uint8_t petal_layer = 15;
std::uint8_t mob_render_layer(world::Mob kind) {
  switch (kind) {
    case world::Mob::ant_hole:
      return 4;
    case world::Mob::garbage:
    case world::Mob::rock:
    case world::Mob::dandelion:
      return 9;
    default:
      return 12;
  }
}

std::vector<Bytes> world_region_records(LogicalSession& state) {
  std::vector<Bytes> records{
      wire::full_transform_entity({region_handle, 0, 0, 25, 0, "", 0}),
      wire::map_region_delta(region_handle, wire::map_resource_kind(published_world(state)->map().map_id()),
                             map_seed(published_world(state))),
      world_clock_record(),
  };
  if (state.rift) records.push_back(wire::rift_mode_delta(region_handle, true));
  append_shop_projection(state, records, true);
  return records;
}

void append_map_portals(LogicalSession& state, std::vector<Bytes>& records) {
  if (!state.portal_handles.empty()) {
    return;
  }
  for (const auto& warp : published_world(state)->map().warps()) {
    if (warp.kind != world::MapWarp::Kind::portal || warp.map.empty()) {
      continue;
    }
    try {
      (void)wire::map_resource_kind(warp.map);
    } catch (const std::invalid_argument&) {
      continue;  // Only the enabled static destinations have a working route.
    }
    const auto handle = state.allocate_handle();
    state.portal_handles.push_back(handle);
    // Recording seq331: radius100, layer7, white, parent=map region.
    records.push_back(
        wire::full_transform_entity({handle, static_cast<float>(warp.position.x),
                                     static_cast<float>(warp.position.y), 100, 0, "", 0},
                                    region_handle));
    records.push_back(wire::entity_style_delta(handle, "", 7));
    records.push_back(wire::portal_appearance_delta(handle));
  }
}

std::uint32_t handle_for(LogicalSession& state, const world::WorldEntityView& entity) {
  const auto id = entity.id;
  if (id == state.body) {
    state.wire_handles[id] = state.entity_handle;
    return state.entity_handle;
  }
  const auto found = state.wire_handles.find(id);
  if (found != state.wire_handles.end()) {
    return found->second;
  }
  const auto handle = state.allocate_handle(
      entity.kind == world::EntityKind::petal && entity.petal == world::Petal::card
          ? std::optional{entity.card_suit} : std::nullopt,
      entity.kind == world::EntityKind::petal && entity.petal == world::Petal::domino
          ? entity.domino_tile : std::nullopt);
  state.wire_handles.emplace(id, handle);
  return handle;
}

// References may point outside the observer's current visibility set.
std::uint32_t visible_handle(const LogicalSession& state, core::EntityId id) {
  const auto found = state.wire_handles.find(id);
  return found == state.wire_handles.end() ? 0 : found->second;
}

void append_petal_slots(LogicalSession& state, std::vector<Bytes>& records) {
  constexpr auto full_health = std::numeric_limits<std::uint8_t>::max();
  constexpr auto ready = std::numeric_limits<std::uint16_t>::max();
  const auto slots = published_world(state)->petal_slot_status(state.life);
  const auto count = published_world(state)->talent_stats(state.account).slots;
  for (std::size_t slot = 0; slot < std::min(count, slots.size()); ++slot) {
    // Recorded exhausted charge petals send zero alongside their recharge.
    // Preserve a positive byte for a living petal whose tiny HP floors to zero:
    // the original renderer treats a zero health byte as the default full mask.
    const auto health =
        slots[slot].health_fraction <= 0
            ? std::uint8_t{0}
            : static_cast<std::uint8_t>(
                  std::clamp(std::floor(slots[slot].health_fraction * full_health), 1.0, 255.0));
    const auto recharge =
        static_cast<std::uint16_t>(std::clamp(slots[slot].recharge_progress, 0.0, 1.0) * ready);
    const auto counter = slots[slot].counter;
    auto& previous = state.petal_slots[slot];
    const auto disabled = slots[slot].disabled;
    const auto locked = slots[slot].locked;
    wire::SlotPetals petals{};
    for (std::size_t copy = 0; copy < petals.size(); ++copy) {
      const auto id = slots[slot].petals[copy];
      if (id.valid()) {
        petals[copy] = visible_handle(state, id);
      }
    }
    if (!previous.handle && health == full_health && recharge == ready && !counter && !disabled &&
        !locked &&
        petals == previous.petals) {
      continue;
    }
    if (!previous.handle || previous.health != health || previous.recharge != recharge ||
        previous.disabled != disabled || previous.locked != locked) {
      if (!previous.handle) {
        previous.handle = state.allocate_handle();
      }
      records.push_back(wire::petal_slot_delta(previous.handle, static_cast<std::uint8_t>(slot),
                                               health, recharge, disabled, locked));
      previous.health = health;
      previous.recharge = recharge;
      previous.disabled = disabled;
      previous.locked = locked;
    }
    if (previous.counter != counter) {
      records.push_back(wire::petal_slot_counter_delta(previous.handle, counter));
      previous.counter = counter;
    }
    if (previous.petals != petals) {
      records.push_back(wire::petal_slot_links_delta(previous.handle, previous.petals, petals));
      previous.petals = petals;
    }
  }
}

void append_npc_interaction(LogicalSession& state, std::vector<Bytes>& records, bool force) {
  const auto flower = state.last_entities.find(state.body);
  if (flower == state.last_entities.end()) return;
  std::uint16_t flags = flower->second.effect_flags;
  std::optional<wire::AssemblerOffer> offer;
  if (state.playing &&
      state.transfer_animation == LogicalSession::TransferAnimation::none) {
    if (const auto npc = published_world(state)->nearby_npc(state.account)) {
      switch (npc->map_object) {
        case world::MapObjectKind::trader: flags |= wire::npc_interaction::trader; break;
        case world::MapObjectKind::oracle: flags |= wire::npc_interaction::oracle; break;
        case world::MapObjectKind::titan: flags |= wire::npc_interaction::titan; break;
        case world::MapObjectKind::crystal: flags |= wire::npc_interaction::crystal; break;
        case world::MapObjectKind::assembler:
          offer = wire::AssemblerOffer{static_cast<std::uint8_t>(npc->assembler_recipe),
                                      static_cast<std::uint8_t>(world::client_rarity(npc->rarity))};
          break;
        default: break;
      }
    }
  }
  auto update = wire::npc_interaction_delta(state.entity_handle, flags, offer);
  if (force || update != state.last_npc_interaction) {
    records.push_back(update);
    state.last_npc_interaction = std::move(update);
  }
  if (state.unique_cooldowns &&
      (force || state.last_unique_cooldowns != state.unique_cooldowns)) {
    records.push_back(*state.unique_cooldowns);
    state.last_unique_cooldowns = state.unique_cooldowns;
  }
}

Bytes death_source_record(const LogicalSession& state) {
  const auto* player = published_world(state)->profile(state.body);
  if (player && player->poison_death) {
    return wire::death_source_delta(view_handle, 0, 0, true);
  }
  if (player && player->killer_mob) {
    const auto [mob, rarity] = *player->killer_mob;
    return wire::death_source_delta(view_handle, world::client_mob(mob),
                                    world::client_rarity(rarity));
  }
  return wire::death_source_delta(view_handle);
}

std::uint8_t projected_health_flags(const world::WorldEntityView& entity) {
  if (entity.kind == world::EntityKind::player) {
    return entity.alive ? 3 : 2;
  }
  if (entity.kind != world::EntityKind::mob && entity.kind != world::EntityKind::npc) {
    return 0;
  }
  // Ocean-2 seq6524: head flags2, bodies flags4. Native mask2 enables bars/labels.
  return entity.mob == world::Mob::leech_body ? 4 : 2;
}

wire::BasicEntity project_transform(std::uint32_t handle, const world::WorldEntityView& entity) {
  // Attached native Dandelion seeds / Wasp missiles use field44 and local coordinates.
  const auto position = entity.projectile_attached ? entity.projectile_offset : entity.position;
  return {handle,
          static_cast<float>(position.x),
          static_cast<float>(position.y),
          static_cast<float>(entity.radius),
          wire_angle(entity),
          entity.name,
          0};
}

std::uint8_t render_layer(const world::WorldEntityView& entity) {
  if (entity.native_web) {
    return 2;
  }
  if (entity.native_projectile_type) {
    if (entity.native_projectile_type == 10) return 7;
    return entity.native_projectile_type == 5 || entity.native_projectile_type == 8 ? 11 : 14;
  }
  using Kind = world::EntityKind;
  switch (entity.kind) {
    case Kind::player:
      return entity.alive ? flower_layer : 6;
    case Kind::petal:
      return petal_layer;
    case Kind::mob:
      return mob_render_layer(entity.mob);
    case Kind::npc:
      return entity.map_object == world::MapObjectKind::crystal ? 9 : 12;
    case Kind::drop:
      return 10;
    case Kind::projectile:
      return 14;
  }
  return 0;
}

std::uint8_t render_flags(const world::WorldEntityView& entity) {
  if (entity.native_web) {
    return 8;
  }
  // Pyramid HP0 Tombs use bit 0 to open the lid and bit 2 to delay the native fade.
  return entity.kind == world::EntityKind::mob && entity.mob == world::Mob::tomb &&
                 entity.health <= 0
             ? 5
             : 0;
}

Bytes projectile_appearance(const LogicalSession& state, std::uint32_t handle,
                            const world::WorldEntityView& entity) {
  const auto source = visible_handle(state, entity.projectile_source);
  if (entity.native_web) {
    const auto type =
        (entity.petal == world::Petal::electric_web ? 2 : 0) | (entity.owner_life.valid() ? 1 : 0);
    return wire::mob_web_appearance_delta(handle, source, static_cast<std::uint8_t>(type));
  }
  return wire::mob_projectile_appearance_delta(handle, entity.native_projectile_type, source,
                                               entity.projectile_attached);
}

void append_petal_owner(const LogicalSession& state, std::uint32_t handle,
                        const world::WorldEntityView& entity, std::vector<Bytes>& records) {
  auto source = entity.projectile_source;
  if (entity.owner_life.valid()) {
    if (const auto* owner = published_world(state)->players().find_life(entity.owner_life)) {
      source = owner->body;
    }
  }
  if (source.valid()) {
    if (const auto parent = visible_handle(state, source)) {
      records.push_back(wire::petal_owner_delta(handle, parent));
    }
  }
}

std::vector<Bytes> world_entity_records(LogicalSession& state, const world::WorldEntityView& entity,
                                        bool appearance = true) {
  const auto handle = handle_for(state, entity);
  // Simulation positions are absolute for every kind, including orbiting petals.
  const auto projected = project_transform(handle, entity);
  // The native Web renderer uses the arrival bit to unfold a newly placed net.
  const auto arriving = entity.kind == world::EntityKind::drop || entity.native_web;
  std::vector<Bytes> records{wire::full_transform_entity(projected, region_handle, arriving)};
  if (appearance) {
    using Kind = world::EntityKind;
    const auto layer = render_layer(entity);
    records.push_back(entity.kind == Kind::player
                          ? wire::basic_appearance_delta(projected, layer)
                          // Mob and NPC descriptors supply their native localized labels.
                          // Installing component 15 (name) on flower-shaped mobs/NPCs that
                          // also carry player state triggers the Alt player pointer chevron.
                          : entity.kind == Kind::mob || entity.kind == Kind::npc
                                ? wire::entity_render_style_delta(handle, layer)
                                : wire::entity_style_delta(handle, entity.name, layer));
    if (const auto flags = render_flags(entity)) {
      records.push_back(wire::entity_render_flags_delta(handle, flags));
    }
    if (entity.native_web || entity.native_projectile_type) {
      records.push_back(projectile_appearance(state, handle, entity));
    } else if (entity.kind == Kind::petal || entity.kind == Kind::projectile) {
      records.push_back(wire::petal_appearance_delta(handle, world::client_petal(entity.petal),
                                                     world::client_rarity(entity.rarity),
                                                     entity.petal_flags));
      append_petal_owner(state, handle, entity, records);
    } else if (entity.kind == Kind::mob || entity.kind == Kind::npc) {
      const auto type = entity.map_object != world::MapObjectKind::none
                            ? world::client_map_object(entity.map_object)
                            : world::client_mob(entity.mob);
      records.push_back(wire::mob_appearance_delta(
          handle, type, world::client_rarity(entity.rarity), entity.mob_flags));
      if (entity.kind == Kind::mob && world::has_shooter_specials(entity.mob)) {
        append_petal_owner(state, handle, entity, records);
      }
      if (entity.mob != world::Mob::leech_body && entity.mob_state) {
        records.push_back(wire::mob_state_delta(handle, entity.mob_state));
      }
      if (entity.projectile_attached) {
        records.push_back(
            wire::entity_attachment_delta(handle, visible_handle(state, entity.projectile_source)));
      }
      if (entity.segmented) {
        records.push_back(
            wire::segment_leader_delta(handle, visible_handle(state, entity.segment_leader)));
      }
    } else if (entity.kind == Kind::drop) {
      records.push_back(entity.map_pickup
                            ? wire::map_pickup_appearance_delta(handle)
                            : wire::drop_appearance_delta(handle, world::client_petal(entity.petal),
                                                          world::client_rarity(entity.rarity)));
      records.push_back(wire::drop_state_delta(handle, false, entity.drop_count));
    }
    records.push_back(wire::health_delta(handle, entity.health, entity.max_health,
                                         projected_health_flags(entity), entity.shield));
    if (entity.effect_flags && entity.id != state.body) {
      records.push_back(wire::entity_effect_flags_delta(handle, entity.effect_flags));
    }
    if (entity.id == state.body && !entity.alive) {
      records.push_back(death_source_record(state));
    }
    if (entity.kind == Kind::player) {
      if (state.rift || published_world(state)->map().map_id() == "hel") {
        records.push_back(wire::player_score_delta(handle, entity.hel_score));
      }
      records.push_back(wire::mana_delta(handle, entity.mana, entity.max_mana));
      records.push_back(wire::player_orbit_speed_delta(handle, entity.orbit_speed));
      records.push_back(
          wire::player_reload_multiplier_delta(handle, entity.petal_reload_multiplier));
      records.push_back(wire::player_level_delta(handle, entity.level));
      records.push_back(wire::player_rarity_delta(handle, world::client_rarity(entity.rarity)));
      append_player_status_labels(records, handle, entity);
      records.push_back(wire::player_face_delta(handle, entity.attack, entity.defend, entity.facing,
                                                entity.appearance_flags));
      const auto talents = projected_talents(state, entity);
      records.push_back(wire::player_talents_delta(handle, talents));
      state.last_talents[entity.id] = talents;
      const auto equipment = projected_equipment(state, entity);
      records.push_back(wire::equipment_delta(handle, equipment, entity.owner == state.account
          ? std::optional{state.selected_loadout} : std::nullopt));
      state.last_equipment[entity.id] = equipment;
    } else if (entity.npc_equipment) {
      records.push_back(wire::player_orbit_speed_delta(handle, entity.orbit_speed));
      records.push_back(wire::player_face_delta(handle, entity.attack, entity.defend, entity.facing,
                                                entity.appearance_flags));
      const auto equipment = projected_equipment(state, entity);
      records.push_back(wire::equipment_delta(handle, equipment));
      state.last_equipment[entity.id] = equipment;
    }
  }
  state.last_entities[entity.id] = entity;
  return records;
}

bool always_visible_other_petal(world::Petal kind) {
  switch (kind) {
    case world::Petal::bulb:
    case world::Petal::mark:
    case world::Petal::yggdrasil:
    case world::Petal::moon:
    case world::Petal::wax:
    case world::Petal::monstera:
    case world::Petal::honey:
    case world::Petal::web:
    case world::Petal::electric_web:
    case world::Petal::ankh:
      return true;
    default:
      return false;
  }
}

bool hidden_other_petal(const LogicalSession& state, const world::WorldEntityView& entity) {
  return state.hide_other_petals && entity.owner.valid() && entity.owner != state.account &&
         (entity.kind == world::EntityKind::petal || entity.kind == world::EntityKind::projectile) &&
         !always_visible_other_petal(entity.petal);
}

std::vector<const world::WorldEntityView*> world_interest_entities(const LogicalSession& state,
                                                                   core::Vec2 center,
                                                                   PhaseDurations& phases,
                                                                   PublishViews& views) {
  PhaseTimer timer{phases.aoi};
  auto ids = published_world(state)->observer_interest(state.account, center, world_interest_extents(state));
  const auto interest_count = ids.size();
  // Native squad/guild minimap references need flower transforms beyond vision.
  for (const auto* accounts : {&state.squad_accounts, &state.guild_accounts}) {
    for (const auto account : *accounts) {
      const auto* player = published_world(state)->players().find_account(account);
      if (player && player->body.valid()) {
        ids.push_back(player->body);
      }
    }
  }
  if (ids.size() != interest_count) {
    std::sort(ids.begin() + interest_count, ids.end());
    std::inplace_merge(ids.begin(), ids.begin() + interest_count, ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
  }
  std::vector<const world::WorldEntityView*> entities;
  entities.reserve(ids.size());
  for (auto id : ids) {
    const auto* entity = views.find(id);
    if (!entity) {
      continue;
    }
    if (hidden_other_petal(state, *entity)) {
      continue;
    }
    if (entity->kind == world::EntityKind::drop && entity->owner.valid() &&
        entity->owner != state.account) {
      continue;
    }
    entities.push_back(entity);
  }
  return entities;
}
}  // namespace
std::vector<Bytes> world_baseline_records(LogicalSession& state, PhaseDurations& phases,
                                          bool include_region, PublishViews& views) {
  state.visible_flowers.clear();
  state.guild_tag_projection.clear();
  std::vector<Bytes> records;
  if (include_region) {
    state.social_projection.erase(13);  // Invitation fields live on the recreated view.
    records = world_region_records(state);
  } else {
    records.push_back(wire::map_region_delta(
        region_handle, wire::map_resource_kind(published_world(state)->map().map_id()), map_seed(published_world(state))));
    if (state.rift) records.push_back(wire::rift_mode_delta(region_handle, true));
  }
  state.map_revision = published_world(state)->map_revision();
  state.map_changing = published_world(state)->pyramid_changing();
  if (pyramid_map(published_world(state))) {
    records.push_back(wire::map_changing_delta(region_handle, state.map_changing));
  }
  const auto world = published_world(state);
  const auto* player = world->players().find_life(state.life);
  if (player == nullptr || !player->body.valid()) {
    return records;
  }
  append_map_portals(state, records);
  const auto* player_body = player->body.valid() ? world->bodies().find(player->body) : nullptr;
  const auto center = player_body != nullptr ? player_body->position : world->spawn_point();
  const auto entities = world_interest_entities(state, center, phases, views);
  // Allocate only entities actually selected for this view, before resolving
  // owner/source links. Reused lower slots can precede their spawning mob.
  for (const auto* entity : entities) {
    const auto handle = handle_for(state, *entity);
    if (entity->kind == world::EntityKind::player) {
      state.visible_flowers.push_back({entity->owner, handle});
    }
  }
  for (const auto* entity : entities) {
    auto entity_records = world_entity_records(state, *entity);
    records.insert(records.end(), std::make_move_iterator(entity_records.begin()),
                   std::make_move_iterator(entity_records.end()));
  }
  append_petal_slots(state, records);
  append_npc_interaction(state, records, true);
  append_hel_scoreboard(state, records, state.pending_deletions, true);
  if (const auto* body = world->bodies().find(player->body)) {
    state.entity_x = static_cast<float>(body->position.x);
    state.entity_y = static_cast<float>(body->position.y);
    records.push_back(wire::camera_delta(32770, state.entity_x, state.entity_y));
    state.view_zoom = static_cast<float>(1 / (1 + world->player_stats(state.life).vision_delta));
    state.view_flags = rift_view_flags(state);
    records.push_back(wire::view_delta(32770, state.entity_handle, state.view_flags, state.view_zoom));
    state.follow_pending = false;
    state.world_baseline = true;
  }
  return records;
}

std::vector<Bytes> world_delta_records(LogicalSession& state, PhaseDurations& phases,
                                       PublishViews& views, std::vector<Bytes>& commands) {
  const auto world = published_world(state);
  std::vector<Bytes> records;
  std::vector<std::uint32_t> deleted;
  if (state.map_revision != world->map_revision()) {
    records.push_back(wire::map_region_delta(
        region_handle, wire::map_resource_kind(world->map().map_id()), map_seed(world)));
    state.map_revision = world->map_revision();
  }
  if (state.map_changing != world->pyramid_changing()) {
    state.map_changing = world->pyramid_changing();
    records.push_back(wire::map_changing_delta(region_handle, state.map_changing));
  }
  const auto* player = world->players().find_life(state.life);
  const auto* player_body =
      player != nullptr && player->body.valid() ? world->bodies().find(player->body) : nullptr;
  const auto player_position =
      player_body != nullptr ? player_body->position : world->spawn_point();
  const auto entities = world_interest_entities(state, player_position, phases, views);
  records.reserve(entities.size() + 4);
  // Allocate handles for the entire view before emitting references between
  // entities. The interest query supplies unique entities in identity order.
  struct Projection {
    std::uint32_t handle;
    world::WorldEntityView* last;
  };
  std::vector<Projection> projections;
  projections.reserve(entities.size());
  std::vector<core::EntityId> newly_visible;
  auto previous_entity = state.last_entities.begin();
  auto wire_handle = state.wire_handles.begin();
  state.visible_flowers.clear();
  for (const auto* entity : entities) {
    const auto id = entity->id;
    while (previous_entity != state.last_entities.end() && previous_entity->first < id) {
      ++previous_entity;
    }
    while (wire_handle != state.wire_handles.end() && wire_handle->first < id) {
      ++wire_handle;
    }
    const bool known = previous_entity != state.last_entities.end() && previous_entity->first == id;
    auto* last = known ? &previous_entity->second : nullptr;
    if (!last) {
      newly_visible.push_back(id);
    }
    const bool reuse =
        wire_handle != state.wire_handles.end() && wire_handle->first == id && id != state.body;
    const auto handle = reuse ? wire_handle->second : handle_for(state, *entity);
    if (entity->kind == world::EntityKind::player) {
      state.visible_flowers.push_back({entity->owner, handle});
    }
    projections.push_back({handle, last});
  }
  const auto entered_view = [&](core::EntityId id) {
    return std::binary_search(newly_visible.begin(), newly_visible.end(), id);
  };
  for (std::size_t i = 0; i < entities.size(); ++i) {
    const auto& entity = *entities[i];
    const auto [handle, last] = projections[i];
    if (!last) {
      auto added = world_entity_records(state, entity);
      records.insert(records.end(), std::make_move_iterator(added.begin()),
                     std::make_move_iterator(added.end()));
      continue;
    }
    if (entity.kind == world::EntityKind::player || entity.npc_equipment) {
      if (last->orbit_speed != entity.orbit_speed) {
        records.push_back(wire::player_orbit_speed_delta(handle, entity.orbit_speed));
      }
    }
    if (entity.kind == world::EntityKind::player) {
      if (last->hel_score != entity.hel_score && (state.rift || world->map().map_id() == "hel")) {
        records.push_back(wire::player_score_delta(handle, entity.hel_score));
      }
      if (last->petal_reload_multiplier != entity.petal_reload_multiplier) {
        records.push_back(
            wire::player_reload_multiplier_delta(handle, entity.petal_reload_multiplier));
      }
      if (last->level != entity.level) {
        records.push_back(wire::player_level_delta(handle, entity.level));
      }
      if (last->rarity != entity.rarity) {
        records.push_back(wire::player_rarity_delta(handle, world::client_rarity(entity.rarity)));
      }
      const auto talents = projected_talents(state, entity);
      if (const auto prior = state.last_talents.find(entity.id);
          prior == state.last_talents.end() || prior->second != talents) {
        records.push_back(wire::player_talents_delta(handle, talents));
        state.last_talents[entity.id] = talents;
      }
    }
    if (entity.kind == world::EntityKind::player ||
        (entity.npc_equipment && entity.npc_equipment != last->npc_equipment)) {
      const auto equipment = projected_equipment(state, entity);
      if (const auto prior = state.last_equipment.find(entity.id);
          prior == state.last_equipment.end() || prior->second != equipment) {
        records.push_back(wire::equipment_delta(handle, equipment, entity.owner == state.account
            ? std::optional{state.selected_loadout} : std::nullopt));
        state.last_equipment[entity.id] = equipment;
      }
    }
    if (entity.segmented &&
        (last->segment_leader != entity.segment_leader || entered_view(entity.segment_leader))) {
      records.push_back(
          wire::segment_leader_delta(handle, visible_handle(state, entity.segment_leader)));
    }
    if ((entity.native_web || entity.native_projectile_type) &&
        (entered_view(entity.projectile_source) ||
         last->projectile_attached != entity.projectile_attached)) {
      records.push_back(projectile_appearance(state, handle, entity));
    }
    if ((entity.kind == world::EntityKind::petal ||
         (entity.kind == world::EntityKind::mob && world::has_shooter_specials(entity.mob))) &&
        !entity.native_web &&
        entity.projectile_source.valid() &&
        (last->projectile_source != entity.projectile_source ||
         entered_view(entity.projectile_source))) {
      append_petal_owner(state, handle, entity, records);
    }
    if (entity.id != state.body && last->effect_flags != entity.effect_flags) {
      records.push_back(wire::entity_effect_flags_delta(handle, entity.effect_flags));
    }
    if (last->petal_flags != entity.petal_flags) {
      records.push_back(wire::petal_flags_delta(handle, entity.petal_flags));
    }
    if (render_flags(*last) != render_flags(entity)) {
      records.push_back(wire::entity_render_flags_delta(handle, render_flags(entity)));
    }
    if (entity.kind == world::EntityKind::player) {
      append_player_status_labels(records, handle, entity, last);
    }
    if (entity.kind == world::EntityKind::mob && entity.mob != world::Mob::leech_body &&
        last->mob_state != entity.mob_state) {
      records.push_back(wire::mob_state_delta(handle, entity.mob_state));
    }
    if (entity.kind == world::EntityKind::mob && last->mob_flags != entity.mob_flags) {
      records.push_back(wire::mob_flags_delta(handle, entity.mob_flags));
    }
    if (entity.kind == world::EntityKind::mob &&
        (last->projectile_attached != entity.projectile_attached ||
         last->projectile_source != entity.projectile_source ||
         (entity.projectile_attached && entered_view(entity.projectile_source)))) {
      records.push_back(wire::entity_attachment_delta(
          handle,
          entity.projectile_attached ? visible_handle(state, entity.projectile_source) : 0));
    }
    if (entity.kind == world::EntityKind::player && last->alive != entity.alive) {
      records.push_back(wire::entity_layer_delta(handle, render_layer(entity)));
    }
    if (last->kind == world::EntityKind::petal && entity.kind == world::EntityKind::projectile) {
      records.push_back(wire::entity_layer_delta(handle, 14));
    }
    if ((entity.kind == world::EntityKind::player || entity.npc_equipment) &&
        (last->attack != entity.attack || last->defend != entity.defend ||
         last->appearance_flags != entity.appearance_flags || !(last->facing == entity.facing))) {
      records.push_back(wire::player_face_delta(handle, entity.attack, entity.defend, entity.facing,
                                                entity.appearance_flags));
    }
    if (last->radius != entity.radius) {
      records.push_back(wire::radius_delta(handle, static_cast<float>(entity.radius)));
    }
    const bool teleported = last->teleport_revision != entity.teleport_revision;
    if (teleported || last->position != entity.position ||
        last->projectile_attached != entity.projectile_attached ||
        !(last->projectile_offset == entity.projectile_offset) ||
        ((last->facing != entity.facing || last->kind != entity.kind) &&
         wire_angle(*last) != wire_angle(entity))) {
      records.push_back(wire::position_delta(project_transform(handle, entity)));
    }
    if (teleported && entity.id != state.body) {
      // Native command83 consumes these pending coordinates and collapses the
      // 120 ms transform interpolation. The snapshot writes commands after records.
      // Omit it for the viewer's own flower so it stays in phase with the
      // 120 ms camera_x/camera_y lerp on view_handle (which has no snap command).
      commands.push_back(wire::snap_transform_command(handle));
    }
    if (entity.kind == world::EntityKind::player &&
        (last->mana != entity.mana || last->max_mana != entity.max_mana)) {
      records.push_back(wire::mana_delta(handle, entity.mana, entity.max_mana));
    }
    if (last->health != entity.health || last->max_health != entity.max_health ||
        last->shield != entity.shield || last->invulnerable != entity.invulnerable) {
      records.push_back(wire::health_delta(handle, entity.health, entity.max_health,
                                           projected_health_flags(entity), entity.shield));
      if (entity.id == state.body && !entity.alive) {
        records.push_back(death_source_record(state));
      }
    }
    if (entity.kind == world::EntityKind::drop && last->drop_count != entity.drop_count) {
      records.push_back(wire::drop_state_delta(handle, false, entity.drop_count));
    }
    *last = entity;
  }
  // Every selected entity has a handle, so the sorted view and handle map can
  // be walked together even while handles outside the view are retired.
  auto visible = entities.begin();
  for (auto it = state.wire_handles.begin(); it != state.wire_handles.end();) {
    if (visible == entities.end() || (*visible)->id != it->first) {
      const auto cached = state.last_entities.find(it->first);
      auto retiring = state.retiring_entities.find(it->first);
      const bool hidden =
          cached != state.last_entities.end() && hidden_other_petal(state, cached->second);
      if (hidden && retiring != state.retiring_entities.end()) {
        state.retiring_entities.erase(retiring);
        retiring = state.retiring_entities.end();
      }
      if (!hidden && retiring == state.retiring_entities.end() &&
          cached != state.last_entities.end() && cached->second.kind != world::EntityKind::player &&
          !views.find(it->first)) {
        core::EntityId pickup_target;
        std::optional<core::Vec2> pickup_position;
        auto pickup_count = cached->second.drop_count;
        const auto& events = views.events(state.event_cursor);
        if (const auto* event = events.drop_after(it->first, state.event_cursor)) {
          if (const auto* pickup = event->get<world::event::Pickup>()) {
            pickup_target = pickup->collector.entity;
            pickup_count = static_cast<std::uint32_t>(pickup->count());
          } else if (const auto* merge = event->get<world::event::DropMerged>()) {
            pickup_target = merge->destination;
            pickup_count = static_cast<std::uint32_t>(merge->count);
            pickup_position = event->position;
          }
        }
        retiring =
            state.retiring_entities
                .emplace(it->first, LogicalSession::RetiringEntity{world->elapsed() + 0.4,
                                                                   pickup_target, pickup_position})
                .first;
        // Health rendering has an independent native pass. Clear it in the
        // death update instead of leaving the last living bar during the fade.
        records.push_back(wire::health_delta(it->second, 0, cached->second.max_health));
        if (pickup_target.valid()) {
          const auto target = state.wire_handles.find(pickup_target);
          if (target != state.wire_handles.end() || pickup_position) {
            records.push_back(wire::drop_state_delta(it->second, true, pickup_count));
          } else {
            records.push_back(wire::entity_render_flags_delta(it->second, 1));
          }
        } else {
          records.push_back(wire::entity_render_flags_delta(it->second, 1));
        }
      }
      if (retiring != state.retiring_entities.end() &&
          world->elapsed() < retiring->second.expires) {
        if (retiring->second.pickup_target.valid()) {
          auto position = retiring->second.pickup_position;
          if (!position) {
            if (const auto* target = views.find(retiring->second.pickup_target)) {
              position = target->position;
            }
          }
          if (position) {
            // Recorded collected drops keep receiving coordinates as they fly.
            // Retain the real native transform and let its interpolation move
            // toward the flower or retained card while the native loot renderer shrinks it.
            records.push_back(
                wire::position_delta({it->second, static_cast<float>(position->x),
                                      static_cast<float>(position->y), 35, 0, "", 0}));
          }
        }
        ++it;
        continue;
      }
      deleted.push_back(it->second);
      state.guild_tag_projection.erase(it->second);
      state.last_entities.erase(it->first);
      state.last_equipment.erase(it->first);
      state.last_talents.erase(it->first);
      state.retiring_entities.erase(it->first);
      it = state.wire_handles.erase(it);
    } else {
      ++visible;
      ++it;
    }
  }
  if (player != nullptr && player_body != nullptr) {
    append_petal_slots(state, records);
    append_npc_interaction(state, records, false);
    if (const auto* body = player_body) {
      const auto next_x = static_cast<float>(body->position.x);
      const auto next_y = static_cast<float>(body->position.y);
      const bool x_changed = state.entity_x != next_x;
      const bool y_changed = state.entity_y != next_y;
      if (x_changed || y_changed) {
        state.entity_x = next_x;
        state.entity_y = next_y;
        records.push_back(wire::camera_delta(
            view_handle, x_changed ? std::optional<float>{next_x} : std::nullopt,
            y_changed ? std::optional<float>{next_y} : std::nullopt));
      }
    }
    const auto zoom = static_cast<float>(1 / (1 + world->player_stats(state.life).vision_delta));
    const auto flags = rift_view_flags(state);
    if (state.follow_pending || state.view_zoom != zoom || state.view_flags != flags) {
      state.view_zoom = zoom;
      state.view_flags = flags;
      records.push_back(wire::view_delta(view_handle, state.entity_handle, flags, zoom));
      state.follow_pending = false;
    }
  }
  append_hel_scoreboard(state, records, deleted);
  if (deleted.empty() && records.empty()) {
    return {};
  }
  state.pending_deletions = std::move(deleted);
  return records;
}

}  // namespace florr::app
