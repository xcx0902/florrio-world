#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "app/world_projection.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"
#include "core/npc_rules.hpp"
#include "wire/combat_projection.hpp"
#include "wire/shop.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace florr::app {

namespace {
bool selectable_main_map(const WorldRouter* router, const world::WorldInstance* world,
                         std::string_view map) {
  return router ? router->maps().contains(std::string(map)) || router->find_world(map)
                : world && world->map().map_id() == map;
}

wire::Equipment stored_equipment(store::Guests& guests, const std::string& identity) {
  wire::Equipment equipment{};
  for (const auto& item : guests.equipment(identity)) {
    if (item.slot < equipment.size()) {
      equipment[item.slot] = {item.type, static_cast<std::uint8_t>(item.rarity)};
    }
  }
  return equipment;
}

void refresh_loadout(LogicalSession& state, store::Guests& guests) {
  state.last_equipment.erase(state.body);
  state.last_talents.erase(state.body);
  const auto persisted = stored_equipment(guests, state.identity);
  if (state.is_split()) {
    auto& primary = state.split_parts[0];
    primary.equipment = persisted;
    primary.talents = guests.talents(state.identity);
    state.last_equipment.erase(primary.body);
    state.last_talents.erase(primary.body);
    if (state.active_split_part == 0) {
      state.equipment = persisted;
    }
    if (state.world) {
      state.world->enqueue_loadout(state.account, world_loadout(persisted));
    }
    return;
  }
  state.equipment = persisted;
  state.deferred_equipment_resize =
      !guests.transient() &&
      guests.equipment_slots(state.identity) !=
          core::talent_effects(guests.talents(state.identity)).slots;
  if (state.world) {
    state.world->enqueue_loadout(state.account, world_loadout(state.equipment));
  }
}
}  // namespace

void enqueue_progression(const LogicalSession& state, store::Guests& guests) {
  if (guests.transient()) {
    state.world->set_rift_slots(state.account, guests.equipment_slots(state.identity));
    state.world->enqueue_level(state.account, 1);
    return;
  }
  state.world->enqueue_talents(state.account, guests.talents(state.identity));
  state.world->enqueue_level(state.account, guests.level(state.identity));
}

core::AccountId account_from_token(std::string_view token) {
  // Visitor tokens are opaque credentials; the account identity is a stable
  // non-reversible projection so the world never stores the credential itself.
  const auto digest = core::sha256_hex(token);
  std::uint64_t value{};
  for (std::size_t i = 0; i < 16; ++i) {
    const char digit = digest[i];
    value =
        (value << 4) | static_cast<std::uint64_t>(digit <= '9' ? digit - '0' : digit - 'a' + 10);
  }
  return core::AccountId(value == 0 ? 1 : value);
}

world::Loadout world_loadout(const wire::Equipment& equipment) {
  world::Loadout result{};
  for (std::size_t i = 0; i < equipment.size(); ++i) {
    if (!equipment[i].type) {
      continue;
    }
    const auto kind = world::petal_from_client(equipment[i].type);
    const auto rarity = world::rarity_from_client(equipment[i].rarity);
    if (!kind || !rarity) {
      throw std::runtime_error("Unknown equipped item");
    }
    result[i] = {*kind, *rarity};
  }
  return result;
}

struct CachedProfile {
  std::string identity;
  std::uint64_t version{};
  wire::GuestProfile profile;
  std::vector<std::string> visited;
};

namespace {
wire::GuestProfile load_profile(store::Guests& guests, const LogicalSession& state,
                                const world::WorldCatalog& catalog, double now) {
  wire::GuestProfile result;
  // The native Passkey flow uses this public account ID as its credential user.id.
  // Keep the secret guest/session bearer in command identity only.
  result.token = store::public_account_id(state.identity);
  result.has_passkey = guests.has_passkey(state.identity);
  result.experience = guests.transient() ? 0 : guests.experience(state.identity);
  result.stars = guests.stars(state.identity);
  {
    const core::SystemWallClock shop_clock;
    const auto cached_settings = guests.cached_world_settings();
    const auto shop_rules = catalog.cached_effective_shop_rules(
        cached_settings.cache_id, cached_settings.value->gameplay_tuning);
    const auto shop = guests.shop(state.identity, *shop_rules, now >= 0 ? now :
        static_cast<double>(shop_clock.unix_milliseconds()) / 1000);
    if (shop.locked && shop.offers.size() == 10) {
      result.locked_shop.emplace();
      for (std::size_t i = 0; i < shop.offers.size(); ++i) {
        const auto& offer = shop.offers[i];
        result.locked_shop->at(i) = {offer.type, static_cast<std::uint8_t>(offer.rarity), offer.discount};
      }
    }
  }
  const auto bonus = guests.bonus(state.identity);
  result.bonus_activated_at = bonus.activated_at;
  result.bonus_streak = bonus.streak;
  const auto hel_until = guests.hel_until(state.identity);
  if (hel_until > 0) result.hel_until = hel_until;
  const core::SystemWallClock clock;
  const auto npc = guests.npc_status(
      state.identity, static_cast<double>(clock.unix_milliseconds()) / 1000);
  if (npc.trade_ready_at > 0) {
    result.trader_used_at = npc.trade_ready_at - core::trader_cooldown;
  }
  if (npc.oracle_ready_at > 0) {
    result.oracle_used_at = npc.oracle_ready_at - core::oracle_cooldown;
  }
  if (npc.crystal_updated_at > 0) {
    const auto max_debt = std::max<std::int64_t>(0, result.experience / 21);
    if (npc.crystal_debt > max_debt) {
      result.crystal_energy_at = static_cast<double>(clock.unix_milliseconds()) / 1000;
      result.crystal_energy_spent = std::min(npc.crystal_decayed_debt, max_debt);
    } else {
      result.crystal_energy_at = npc.crystal_updated_at;
      result.crystal_energy_spent = npc.crystal_debt;
    }
  }
  for (const auto id : guests.talents(state.identity)) {
    result.talents.at(id / 8) |= static_cast<std::uint8_t>(1u << (id % 8));
  }
  for (const auto& entry : guests.inventory(state.identity)) {
    if (entry.count < 0 ||
        static_cast<std::uint64_t>(entry.count) > std::numeric_limits<std::uint32_t>::max()) {
      throw std::runtime_error("Inventory count exceeds the current client profile limit");
    }
    result.inventory[wire::inventory_slot_index(entry.type, entry.rarity)] =
        static_cast<std::uint32_t>(entry.count);
  }
  for (const auto& entry : guests.mob_defeats(state.identity)) {
    constexpr auto rarities = wire::GuestProfile::gallery_rarities;
    if (entry.type < wire::GuestProfile::gallery_species && entry.rarity < rarities) {
      result.mob_defeats[entry.type * rarities + entry.rarity] = entry.count;
    }
  }
  return result;
}

void apply_change(wire::GuestProfile& profile, const store::ProfileChange& change) {
  using Kind = store::ProfileChange::Kind;
  if (change.kind == Kind::pickup) {
    auto& count = profile.inventory[wire::inventory_slot_index(change.type, change.rarity)];
    if (change.quantity > std::numeric_limits<std::uint32_t>::max() - count) {
      throw std::runtime_error("Inventory count exceeds the current client profile limit");
    }
    count += static_cast<std::uint32_t>(change.quantity);
  } else if (change.kind == Kind::defeat) {
    profile.experience = change.experience;
    constexpr auto rarities = wire::GuestProfile::gallery_rarities;
    if (change.type < wire::GuestProfile::gallery_species &&
        static_cast<unsigned>(change.rarity) < rarities) {
      profile.mob_defeats[change.type * rarities + change.rarity] +=
          static_cast<std::uint32_t>(change.quantity);
    }
  }
  // Equipment changes leave owned counts intact. Slots use their own projection.
}
}  // namespace

bool Session::append_profile_commands(std::vector<wire::ReliableCommand>& commands,
                                      std::uint32_t tick,
                                      std::optional<std::uint64_t> known_version) {
  // A reward can commit after the batch read or while a request is deferred.
  // Use the version actually encoded to bound both notices and their receipt.
  auto& state = *state_;
  const auto profile =
      stored_profile(sessions_.guests_, state, *sessions_.world_->catalog(), sessions_.router_,
                     sessions_.unix_seconds(), &state.profile_version, known_version);
  if (state.sent_profile_version < state.profile_version) {
    const auto pickups = sessions_.guests_.try_pickup_range(
        state.identity, state.sent_profile_version, state.profile_version);
    if (!pickups) return false;
    for (const auto& pickup : *pickups) {
      commands.push_back({++state.reliable_sequence,
                          wire::pickup_notice_command(pickup.type, pickup.rarity,
                                                      static_cast<std::uint32_t>(pickup.count))});
    }
  }
  commands.push_back({++state.reliable_sequence, wire::profile_command(profile)});
  state.sent_profile_version = state.profile_version;
  state.ban_profile_pending = false;
  state.profile_refresh_pending = false;
  state.last_profile_sent = std::chrono::steady_clock::now();
  state.track_profile(tick);
  return true;
}

wire::GuestProfile stored_profile(store::Guests& guests, const LogicalSession& state,
                                  const world::WorldCatalog& catalog,
                                  const WorldRouter* router, double now, std::uint64_t* read_version,
                                  std::optional<std::uint64_t> known_version) {
  auto cached = state.cached_profile;
  if (cached && cached->identity != state.identity) {
    cached.reset();
  }
  auto version = (known_version && (!cached || *known_version >= cached->version))
                     ? *known_version
                     : guests.profile_version(state.identity);
  if (!cached || cached->version != version) {
    std::vector<store::ProfileChange> changes;
    const bool complete = guests.profile_changes(
        state.identity, cached ? cached->version : version, version, changes);
    auto next = std::make_shared<CachedProfile>();
    bool stable = true;
    if (cached && complete) {
      *next = *cached;
      for (const auto& change : changes) apply_change(next->profile, change);
    } else {
      next->identity = state.identity;
      // A WAL writer may commit during the cold read. Retry against the
      // new version, but do not hold up publication under continuous writes.
      for (unsigned attempt = 1; ; ++attempt) {
        next->profile = load_profile(guests, state, catalog, now);
        next->visited = guests.visited_maps(state.identity);
        const auto after = guests.profile_version(state.identity);
        stable = after == version;
        if (stable || attempt == 3) break;
        version = after;
      }
    }
    next->version = version;
    if (stable) state.cached_profile = next;
    cached = std::move(next);
  }
  if (read_version) *read_version = cached->version;
  auto result = cached->profile;
  if (state.is_split()) {
    if (state.active_split_part > 0 && state.active_split_part < state.split_parts.size()) {
      result.talents.fill(0);
      for (const auto id : state.split_parts[state.active_split_part].talents) {
        result.talents.at(id / 8) |= static_cast<std::uint8_t>(1u << (id % 8));
      }
    }
    // Native client.wasm f721 displays bag count = profile.inventory - f581(type, rarity).
    // For every sibling split flower present in view field 48, native f581 ALREADY subtracts
    // each petal in that sibling's equipment component — with two quirks:
    //   1. It subtracts the sibling's shared primary Soul Splitter copy even though all clones
    //      share one copy (compensate with +1).
    //   2. For a primary-slot Mimic (s < p_slots), f581 resolves it to its left-neighbor petal
    //      type (if mimickable, i.e. anything other than Mimic or Soul Splitter), so f581
    //      subtracts 0 from Mimic and falsely subtracts 1 from (prev_type, mimic.rarity)
    //      (compensate with -1 on Mimic and +1 on the left neighbor at mimic's rarity).
    // Only siblings NOT yet projected in view field 48 need direct full subtraction.
    const auto splitter_type = world::client_petal(world::Petal::splitter);
    const auto mimic_type = world::client_petal(world::Petal::mimic);
    std::optional<std::uint8_t> shared_splitter_rarity;
    const auto p0_slots = core::talent_effects(state.split_parts[0].talents).slots;
    for (std::size_t s = 0; s < std::min(p0_slots, state.split_parts[0].equipment.size()); ++s) {
      const auto& item = state.split_parts[0].equipment[s];
      if (item.type == splitter_type &&
          (!shared_splitter_rarity || item.rarity > *shared_splitter_rarity)) {
        shared_splitter_rarity = item.rarity;
      }
    }
    const auto add_inventory = [&](std::uint32_t type, std::uint8_t rarity, std::uint32_t delta) {
      const auto slot_index = wire::inventory_slot_index(type, rarity);
      const auto max_val = std::numeric_limits<std::uint32_t>::max();
      result.inventory[slot_index] =
          result.inventory[slot_index] > max_val - delta ? max_val : result.inventory[slot_index] + delta;
    };
    const auto sub_inventory = [&](std::uint32_t type, std::uint8_t rarity) {
      const auto slot_index = wire::inventory_slot_index(type, rarity);
      if (result.inventory[slot_index] > 0) --result.inventory[slot_index];
    };
    for (std::size_t p = 0; p < state.split_parts.size(); ++p) {
      if (p == state.active_split_part) continue;
      const auto& part = state.split_parts[p];
      const auto p_slots = core::talent_effects(part.talents).slots;
      core::EntityId part_body = part.body;
      if (const auto* w = state.world) {
        if (const auto* rec = w->players().find_account(part.account); rec && rec->body.valid()) {
          part_body = rec->body;
        }
      }
      // Any sibling body already projected to the client (present in wire_handles and
      // last_entities) is either already in view field 48 or moving from view_follow into
      // view field 48 on this switch — in both cases native f581 subtracts its equipped petals.
      const bool in_field_48 =
          part_body.valid() && state.wire_handles.contains(part_body) &&
          state.last_entities.contains(part_body);
      bool shared_splitter_handled = false;
      if (in_field_48) {
        for (std::size_t s = 0; s < std::min(p_slots, part.equipment.size()); ++s) {
          const auto& item = part.equipment[s];
          if (!item.type) continue;
          if (shared_splitter_rarity && item.type == splitter_type &&
              item.rarity == *shared_splitter_rarity && !shared_splitter_handled) {
            shared_splitter_handled = true;
            add_inventory(item.type, item.rarity, 1);
            continue;
          }
          if (item.type == mimic_type) {
            sub_inventory(mimic_type, item.rarity);
            if (p_slots > 0) {
              const std::size_t prev_slot = s == 0 ? p_slots - 1 : s - 1;
              if (prev_slot < part.equipment.size()) {
                const auto prev_type = part.equipment[prev_slot].type;
                if (prev_type >= 1 && prev_type <= 118 &&
                    prev_type != mimic_type && prev_type != splitter_type) {
                  add_inventory(prev_type, item.rarity, 1);
                }
              }
            }
          }
        }
      } else {
        for (std::size_t s = 0; s < part.equipment.size(); ++s) {
          const auto& item = part.equipment[s];
          if (!item.type) continue;
          if (shared_splitter_rarity && item.type == splitter_type &&
              item.rarity == *shared_splitter_rarity && s < p_slots && !shared_splitter_handled) {
            shared_splitter_handled = true;
            continue;
          }
          sub_inventory(item.type, item.rarity);
        }
      }
    }
  }
  if (guests.transient()) result.experience = 0;
  result.nickname = state.name;
  result.ban_until = state.ban_until;
  const auto selected = router ? router->selected_map(state.account)
                               : state.world ? state.world->map().map_id() : std::string{};
  for (const auto& map : cached->visited) {
    if (!selectable_main_map(router, state.world, map)) {
      continue;
    }
    for (std::size_t index = 0; index < main_maps.size(); ++index) {
      if (map == main_maps[index]) {
        result.visited_main_maps |= std::uint16_t(1u << index);
        if (map == selected) {
          result.selected_main_map = static_cast<std::uint8_t>(index);
        }
      }
    }
  }
  return result;
}

wire::PlayerSettings stored_settings(store::Guests& guests, const LogicalSession& state) {
  const auto saved = guests.settings(state.identity);
  wire::PlayerSettings result;
  result.auto_save = saved.auto_save;
  result.auto_activate_bonus = saved.auto_activate_bonus;
  result.hide_other_petals = saved.hide_other_petals;
  result.extra_fields = saved.extra_fields;
  const auto social = guests.social_settings(state.identity);
  result.auto_join_squads = social.auto_join_squads;
  result.receive_squad_invites = social.receive_squad_invites;
  result.local_chat = social.local_chat;
  result.whispers = social.whispers;
  result.squad_chat = social.squad_chat;
  result.guild_chat = social.guild_chat;
  for (const auto& preset : saved.loadouts) {
    wire::SavedLoadout loadout;
    loadout.index = preset.index;
    loadout.zoom = preset.zoom;
    for (const auto& item : preset.equipment) {
      loadout.equipment.at(item.slot) = {item.type, static_cast<std::uint8_t>(item.rarity)};
    }
    result.loadouts.push_back(loadout);
  }
  return result;
}

void Sessions::bind_identity(LogicalSession& state, const std::string& identity) {
  if (!state.identity.empty() && state.identity != identity) {
    leave_squad(state.identity);
    if (router_) {
      router_->reset_document(state.account, router_->persistent_map(state.account));
    }
    state.profile_deliveries.clear();
    // The first absolute profile for a different account establishes a new
    // baseline. Its version cannot be compared to the previous account's.
    state.sent_profile_version = guests_.profile_version(identity);
    state.social_outbox.clear();
    state.social_projection.clear();
    state.projected_guild_value.reset();
    state.guild_tag_projection.clear();
    state.pending_forge.reset();
  }
  state.identity = identity;
  state.administrator = guests_.is_admin(identity);
  state.access = guests_.account_access(identity);
  state.public_id = store::public_account_id(identity);
  try_claim_daily_stars(state, unix_seconds());
  state.ban_until = guests_.ban_until(identity, unix_seconds());
  state.ban_applied = false;
  state.social_settings = guests_.social_settings(identity);
  state.ui_preferences = guests_.ui_preferences(identity);
  const auto settings = guests_.settings(identity);
  state.hide_other_petals = settings.hide_other_petals;
  state.selected_loadout = static_cast<std::uint8_t>(settings.selected_loadout.value_or(0));
  state.name = guests_.name(identity);
  state.account = account_from_token(identity);
  guests_.settle_equipment_slots(identity);
  state.equipment = stored_equipment(guests_, identity);
  state.deferred_equipment_resize = false;
  state.split_parts.clear();
  state.active_split_part = 0;
  state.last_split_handles.clear();
  state.base_player_handle = limits::first_player_entity_handle;
  state.entity_handle = state.base_player_handle;
  const auto saved_world = guests_.world_progress(identity);
  if (router_) {
    router_->restore_hel_until(state.account, guests_.hel_until(identity));
    router_->reset_document(state.account, saved_world ? saved_world->selected_map : "");
  } else {
    world_->expire_account(state.account);
    world_->clear_checkpoint(state.account);
    world_->set_reentry_point(state.account, std::nullopt);
  }
  const auto* previous_world = state.world;
  state.world = router_ ? router_->world_for(state.account) : world_;
  refresh_shop_projection(*world_->catalog());
  state.shop_projection = shop_projection_;
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (const auto replaced = found->second.lock(); replaced && replaced.get() != &state) {
      // A new document may retire a private room before the old sockets close.
      leave_squad(identity);
      replaced->world = nullptr;
      replaced->pending_forge.reset();
    }
  }
  if (previous_world && previous_world != state.world) {
    state.start_page_pending = true;
    state.start_page_map_pending = true;
    state.last_confirmed_tick = 0;
  }
  state.world_progress_pending = true;
  state.restart_recovery_pending = false;
  state.restart_recovery_squad_key = 0;
  enqueue_progression(state, guests_);
  auto spawn = state.world->map().spawn_point();
  if (!rift_mode()) {
    const double now_unix = unix_seconds();
    prune_restart_recovery(now_unix);
    if (const auto rec_it = pending_restart_players_.find(identity);
        rec_it != pending_restart_players_.end()) {
      const auto& rec = rec_it->second;
      bool routed = true;
      if (router_) {
        const std::string target_map =
            router_->hel_locked(state.account) ? std::string("hel") : rec.map_id;
        routed = router_->restore_restart_map(state.account, target_map);
        if (routed) {
          state.world = router_->world_for(state.account);
          enqueue_progression(state, guests_);
        }
      } else {
        routed = state.world && state.world->map().map_id() == rec.map_id;
      }
      if (routed && state.world && rec.position.finite()) {
        state.world->set_restart_spawn_point(state.account, rec.position);
        spawn = rec.position;
        state.restart_recovery_pending = true;
        state.restart_recovery_squad_key = rec.squad_key;
      }
    }
  }
  state.entity_x = static_cast<float>(spawn.x);
  state.entity_y = static_cast<float>(spawn.y);
  if (!state.name.empty()) {
    state.world->enqueue_name(state.account, state.name);
  }
  state.world->enqueue_loadout(state.account, world_loadout(state.equipment));
}

void Sessions::prune_restart_recovery(double now_unix) {
  std::erase_if(pending_restart_players_, [&](const auto& entry) {
    return now_unix - entry.second.saved_at_unix > restart_recovery_ttl_seconds ||
           entry.second.saved_at_unix > now_unix + 60.0;
  });
  std::erase_if(pending_restart_squads_, [&](const auto& entry) {
    const bool expired = now_unix - entry.second.saved_at_unix > restart_recovery_ttl_seconds ||
                         entry.second.saved_at_unix > now_unix + 60.0 ||
                         entry.second.members.size() < 2;
    if (expired) {
      restored_squad_ids_.erase(entry.first);
      restored_squad_waiting_.erase(entry.first);
    }
    return expired;
  });
}

void Sessions::consume_restart_player_recovery(const std::string& identity) {
  pending_restart_players_.erase(identity);
}

void Sessions::clear_restart_recovery(const std::string& identity) {
  pending_restart_players_.erase(identity);
  cancel_restart_squad_member(identity);
}

void Sessions::save_restart_snapshot(const std::filesystem::path& path) {
  if (rift_mode() || path.empty()) return;
  const double now_unix = unix_seconds();
  prune_restart_recovery(now_unix);

  std::map<std::string, RestartPlayerRecovery> saved_players = pending_restart_players_;
  std::vector<RestartSquadRecovery> saved_squads;
  std::map<std::string, std::uint64_t> member_to_key;
  std::uint64_t next_key = 1;

  // 1. Capture currently active squads (>= 2 members) first so live squads take precedence.
  for (const auto& [id, squad] : squads_) {
    (void)id;
    if (squad.members.size() < 2 || !squad.scope) continue;
    const auto scope_id = squad.scope->map().map_id();
    if (scope_id.empty()) continue;
    RestartSquadRecovery rec;
    rec.key = next_key++;
    rec.scope = scope_id;
    rec.members = squad.members;
    rec.saved_at_unix = now_unix;
    for (const auto& member : rec.members) {
      member_to_key[member] = rec.key;
    }
    saved_squads.push_back(std::move(rec));
  }

  // 2. Preserve still-unexpired pending squads from a prior quick restart for members
  //    who have not yet joined another live squad.
  for (const auto& [old_key, old_squad] : pending_restart_squads_) {
    (void)old_key;
    std::vector<std::string> remaining;
    for (const auto& member : old_squad.members) {
      if (!member_to_key.contains(member)) remaining.push_back(member);
    }
    if (remaining.size() < 2) continue;
    RestartSquadRecovery rec;
    rec.key = next_key++;
    rec.scope = old_squad.scope;
    rec.members = std::move(remaining);
    rec.saved_at_unix = old_squad.saved_at_unix;
    for (const auto& member : rec.members) {
      member_to_key[member] = rec.key;
    }
    saved_squads.push_back(std::move(rec));
  }

  // Update squad keys on carried-over pending players.
  for (auto& [identity, rec] : saved_players) {
    const auto found = member_to_key.find(identity);
    rec.squad_key = found != member_to_key.end() ? found->second : 0;
  }

  // 3. Capture all currently playing, alive players' exact map & coordinates.
  for (const auto& [identity, weak] : by_identity_) {
    const auto state = weak.lock();
    if (!state || !state->playing || !state->world || state->rift) continue;
    auto* world = state->world;
    std::optional<core::Vec2> live_pos;
    if (state->is_split()) {
      const auto try_part = [&](std::size_t idx) -> bool {
        if (idx >= state->split_parts.size()) return false;
        const auto* rec = world->players().find_account(state->split_parts[idx].account);
        if (!rec || rec->phase != sim::PlayerPhase::alive) return false;
        const auto* body = std::as_const(*world).bodies().find(rec->body);
        if (!body || !body->alive || !body->position.finite()) return false;
        live_pos = body->position;
        return true;
      };
      if (!try_part(state->active_split_part)) {
        for (std::size_t i = 0; i < state->split_parts.size(); ++i) {
          if (try_part(i)) break;
        }
      }
    } else {
      const auto* rec = world->players().find_account(state->account);
      if (rec && rec->phase == sim::PlayerPhase::alive) {
        if (const auto* body = std::as_const(*world).bodies().find(rec->body);
            body && body->alive && body->position.finite()) {
          live_pos = body->position;
        }
      }
    }
    if (!live_pos) {
      // Dead player: do not preserve stale pre-death restart point.
      saved_players.erase(identity);
      continue;
    }
    std::string map_id = world->map().map_id();
    core::Vec2 save_pos = *live_pos;
    if (router_) {
      if (auto* exterior = router_->exterior_world(world); exterior && exterior != world) {
        map_id = exterior->map().map_id();
        save_pos = router_->mound_exterior_position(world).value_or(exterior->map().spawn_point());
      } else if (router_->hel_locked(state->account)) {
        map_id = "hel";
      }
    }
    if (map_id.empty() || map_id == "br/main" || map_id == "br/hel" || map_id == "br/victory") {
      continue;
    }
    const auto sq_it = member_to_key.find(identity);
    saved_players[identity] = RestartPlayerRecovery{
        std::move(map_id), save_pos, sq_it != member_to_key.end() ? sq_it->second : 0, now_unix};
  }

  std::error_code ec;
  if (saved_players.empty() && saved_squads.empty()) {
    std::filesystem::remove(path, ec);
    return;
  }

  std::ostringstream out;
  out << std::fixed << std::setprecision(3);
  out << "{\"version\":1,\"savedAtUnix\":" << now_unix << ",\"players\":[";
  bool first = true;
  for (const auto& [identity, rec] : saved_players) {
    if (!first) out << ',';
    first = false;
    out << "{\"identity\":" << core::quote_json(identity)
        << ",\"map\":" << core::quote_json(rec.map_id)
        << ",\"x\":" << rec.position.x
        << ",\"y\":" << rec.position.y
        << ",\"squadKey\":" << rec.squad_key
        << ",\"savedAtUnix\":" << rec.saved_at_unix << '}';
  }
  out << "],\"squads\":[";
  first = true;
  for (const auto& squad : saved_squads) {
    if (!first) out << ',';
    first = false;
    out << "{\"key\":" << squad.key
        << ",\"scope\":" << core::quote_json(squad.scope)
        << ",\"savedAtUnix\":" << squad.saved_at_unix
        << ",\"members\":[";
    for (std::size_t i = 0; i < squad.members.size(); ++i) {
      if (i > 0) out << ',';
      out << core::quote_json(squad.members[i]);
    }
    out << "]}";
  }
  out << "]}\n";

  const auto tmp_path = path.string() + ".tmp";
  if (path.has_parent_path()) {
    std::filesystem::create_directories(path.parent_path(), ec);
  }
  {
    std::ofstream file(tmp_path, std::ios::binary | std::ios::trunc);
    if (!file) return;
    const auto text = out.str();
    file.write(text.data(), static_cast<std::streamsize>(text.size()));
    file.flush();
    if (!file.good()) return;
  }
  std::filesystem::rename(tmp_path, path, ec);
  if (ec) {
    std::filesystem::remove(path, ec);
    ec.clear();
    std::filesystem::rename(tmp_path, path, ec);
  }
}

std::size_t Sessions::load_restart_snapshot(const std::filesystem::path& path) {
  if (rift_mode() || path.empty()) return 0;
  std::error_code ec;
  if (!std::filesystem::exists(path, ec)) return 0;
  core::JsonValue doc;
  try {
    doc = core::load_json(path, 8 * 1024 * 1024);
  } catch (const std::exception&) {
    std::filesystem::remove(path, ec);
    return 0;
  }
  std::filesystem::remove(path, ec);
  if (!doc.is_object()) return 0;
  const auto* ver = doc.find("version");
  const auto* saved_at = doc.find("savedAtUnix");
  if (!ver || !ver->is_number() || ver->as_integer() != 1 || !saved_at || !saved_at->is_number()) {
    return 0;
  }
  const double now_unix = unix_seconds();
  const double file_saved_at = saved_at->as_number();
  if (!std::isfinite(file_saved_at) || now_unix - file_saved_at > restart_recovery_ttl_seconds) {
    return 0;
  }

  pending_restart_players_.clear();
  pending_restart_squads_.clear();
  restored_squad_ids_.clear();
  restored_squad_waiting_.clear();

  if (const auto* squads = doc.find("squads"); squads && squads->is_array()) {
    for (const auto& item : squads->items()) {
      if (!item.is_object()) continue;
      const auto* key_val = item.find("key");
      const auto* scope_val = item.find("scope");
      const auto* members_val = item.find("members");
      if (!key_val || !key_val->is_number() || !scope_val || !scope_val->is_string() ||
          !members_val || !members_val->is_array()) {
        continue;
      }
      const auto key_int = key_val->as_integer();
      if (key_int <= 0) continue;
      const double sq_saved =
          (item.find("savedAtUnix") && item.find("savedAtUnix")->is_number())
              ? item.find("savedAtUnix")->as_number()
              : file_saved_at;
      if (!std::isfinite(sq_saved) || now_unix - sq_saved > restart_recovery_ttl_seconds) continue;
      RestartSquadRecovery rec;
      rec.key = static_cast<std::uint64_t>(key_int);
      rec.scope = scope_val->as_string();
      rec.saved_at_unix = sq_saved;
      for (const auto& m : members_val->items()) {
        if (m.is_string() && !m.as_string().empty()) rec.members.push_back(m.as_string());
      }
      if (!rec.scope.empty() && rec.members.size() >= 2) {
        pending_restart_squads_[rec.key] = std::move(rec);
      }
    }
  }

  if (const auto* players = doc.find("players"); players && players->is_array()) {
    for (const auto& item : players->items()) {
      if (!item.is_object()) continue;
      const auto* id_val = item.find("identity");
      const auto* map_val = item.find("map");
      const auto* x_val = item.find("x");
      const auto* y_val = item.find("y");
      if (!id_val || !id_val->is_string() || !map_val || !map_val->is_string() ||
          !x_val || !x_val->is_number() || !y_val || !y_val->is_number()) {
        continue;
      }
      const core::Vec2 pos{x_val->as_number(), y_val->as_number()};
      if (id_val->as_string().empty() || map_val->as_string().empty() || !pos.finite()) continue;
      const double pl_saved =
          (item.find("savedAtUnix") && item.find("savedAtUnix")->is_number())
              ? item.find("savedAtUnix")->as_number()
              : file_saved_at;
      if (!std::isfinite(pl_saved) || now_unix - pl_saved > restart_recovery_ttl_seconds) continue;
      std::uint64_t sq_key = 0;
      if (const auto* sq = item.find("squadKey"); sq && sq->is_number() && sq->as_integer() > 0) {
        const auto candidate = static_cast<std::uint64_t>(sq->as_integer());
        if (pending_restart_squads_.contains(candidate)) sq_key = candidate;
      }
      pending_restart_players_[id_val->as_string()] =
          RestartPlayerRecovery{map_val->as_string(), pos, sq_key, pl_saved};
    }
  }
  return pending_restart_players_.size();
}

void Sessions::refresh_shop_projection(const world::WorldCatalog& catalog) {
  if (rift_mode()) {
    shop_projection_.reset();
    return;
  }
  const auto now = unix_seconds();
  if (shop_projection_ && now < shop_next_refresh_) {
    return;
  }
  const auto cached_settings = guests_.cached_world_settings();
  const auto shop_rules = catalog.cached_effective_shop_rules(
      cached_settings.cache_id, cached_settings.value->gameplay_tuning);
  const auto shop = guests_.shop({}, *shop_rules, now);
  wire::ShopOffers offers{};
  for (std::size_t i = 0; i < shop.offers.size(); ++i) {
    const auto& offer = shop.offers[i];
    offers.at(i) = {offer.type, static_cast<std::uint8_t>(offer.rarity), offer.discount};
  }
  shop_projection_ = std::make_shared<const Bytes>(
      wire::world_shop_delta(region_handle, offers, shop.next_refresh_at));
  shop_next_refresh_ = shop.next_refresh_at;
}

void Session::refresh_equipment() {
  refresh_loadout(*state_, sessions_.guests_);
}

void Session::settle_equipment_slots() {
  if (!state_->deferred_equipment_resize ||
      (state_->playing && state_->world &&
       !state_->world->locked_equipment_slots(state_->account).empty())) {
    return;
  }
  sessions_.guests_.settle_equipment_slots(state_->identity);
  clear_petal_slots(*state_, state_->pending_deletions);
  refresh_equipment();
}

void Sessions::refresh_admin_profile(const std::string& identity) {
  const auto found = by_identity_.find(identity);
  const auto state = found == by_identity_.end() ? nullptr : found->second.lock();
  if (!state) {
    return;
  }
  if (state->world) {
    enqueue_progression(*state, guests_);
  }
  refresh_loadout(*state, guests_);
}

store::PlayerUiPreferences Sessions::ui_preferences(const std::string& identity) const {
  return guests_.ui_preferences(identity);
}

bool Sessions::set_ui_preferences(const std::string& identity,
                                  std::optional<bool> auto_switch_talents,
                                  std::optional<bool> hide_low_rarity_drops) {
  auto prefs = guests_.ui_preferences(identity);
  if (auto_switch_talents) prefs.auto_switch_talents = *auto_switch_talents;
  if (hide_low_rarity_drops) prefs.hide_low_rarity_drops = *hide_low_rarity_drops;
  if (!guests_.save_ui_preferences(identity, prefs)) {
    return false;
  }
  for (const auto& [token, state] : sessions_) {
    if (state->identity == identity) {
      state->ui_preferences = prefs;
    }
  }
  return true;
}

std::string Sessions::normalize_client_language(std::string_view raw) {
  std::string lower;
  lower.reserve(raw.size());
  for (unsigned char ch : raw) {
    if (ch == '-') lower.push_back('_');
    else if (ch >= 'A' && ch <= 'Z') lower.push_back(static_cast<char>(ch - 'A' + 'a'));
    else lower.push_back(static_cast<char>(ch));
  }
  if (lower.starts_with("zh_tw") || lower.starts_with("zh_hk") || lower.starts_with("zh_mo") ||
      lower.starts_with("zh_hant")) {
    return "zh_TW";
  }
  if (lower.starts_with("zh")) return "zh_CN";
  if (lower.starts_with("ja")) return "ja_JP";
  if (lower.starts_with("pt")) return "pt_BR";
  if (lower.starts_with("ru")) return "ru_RU";
  if (lower.starts_with("vi")) return "vi_VN";
  return "en_US";
}

bool Sessions::set_session_language(const std::string& identity, std::string_view language) {
  const auto normalized = normalize_client_language(language);
  if (!identity.empty()) {
    if (last_client_language_.size() >= 50000 && !last_client_language_.contains(identity)) {
      last_client_language_.clear();
    }
    last_client_language_[identity] = normalized;
  }
  bool matched = false;
  for (const auto& [token, state] : sessions_) {
    (void)token;
    if (state->identity == identity) {
      state->language = normalized;
      state->language_authoritative = true;
      matched = true;
    }
  }
  return matched || !identity.empty();
}

Sessions::TalentPresetsState Sessions::talent_presets_state(const std::string& identity) const {
  TalentPresetsState state;
  const auto prefs = guests_.ui_preferences(identity);
  state.active_slot = prefs.active_talent_preset;
  state.presets = guests_.talent_presets(identity);
  return state;
}

Sessions::TalentPresetsState Sessions::mutate_talent_preset(const std::string& identity,
                                                            std::string_view action,
                                                            std::uint32_t slot) {
  TalentPresetsState response;
  const auto found = by_identity_.find(identity);
  const auto live = found == by_identity_.end() ? nullptr : found->second.lock();
  constexpr std::uint32_t kMaxTalentPresetSlots = 20;
  if (action == "save-current") {
    const std::uint8_t current_loadout =
        live ? (live->is_split() ? live->split_parts[0].selected_loadout : live->selected_loadout)
             : static_cast<std::uint8_t>(guests_.settings(identity).selected_loadout.value_or(0));
    if (current_loadout >= kMaxTalentPresetSlots) {
      return talent_presets_state(identity);
    }
    slot = current_loadout;
    action = "save";
  }
  if (slot >= kMaxTalentPresetSlots) {
    response.ok = false;
    response.error = "invalid-talent-preset";
    return response;
  }
  if (action == "save") {
    if (!guests_.save_talent_preset(identity, slot, std::nullopt, true)) {
      response.ok = false;
      response.error = guests_.transient() ? "unavailable-in-rift" : "unknown-account";
      return response;
    }
    if (live) {
      live->ui_preferences.active_talent_preset = static_cast<int>(slot);
      live->last_auto_saved_loadout.reset();
    }
  } else if (action == "delete") {
    if (!guests_.delete_talent_preset(identity, slot)) {
      response.ok = false;
      response.error = guests_.transient() ? "unavailable-in-rift" : "unknown-account";
      return response;
    }
    if (live) {
      if (live->ui_preferences.active_talent_preset == static_cast<int>(slot)) {
        live->ui_preferences.active_talent_preset = -1;
      }
      live->last_auto_saved_loadout.reset();
    }
  } else if (action == "load") {
    const auto prefs = guests_.ui_preferences(identity);
    const auto existing = guests_.talent_presets(identity);
    if (prefs.active_talent_preset >= 0 &&
        prefs.active_talent_preset < static_cast<int>(kMaxTalentPresetSlots) &&
        static_cast<std::uint32_t>(prefs.active_talent_preset) != slot) {
      const bool active_saved = std::any_of(existing.begin(), existing.end(), [&](const auto& p) {
        return p.slot == static_cast<std::uint32_t>(prefs.active_talent_preset);
      });
      if (active_saved) {
        guests_.save_talent_preset(identity, static_cast<std::uint32_t>(prefs.active_talent_preset),
                                   std::nullopt, false);
      }
    }
    const auto locked = live && live->playing && live->world
                            ? live->world->locked_equipment_slots(live->account)
                            : std::vector<std::size_t>{};
    const auto min_slots = locked.empty() ? 0u : static_cast<std::uint32_t>(locked.back() + 1);
    const auto outcome = guests_.apply_talent_preset(identity, slot, min_slots);
    if (!outcome.committed) {
      response.ok = false;
      response.error = outcome.error.empty() ? "talent-preset-failed" : outcome.error;
      return response;
    }
    if (live) {
      live->ui_preferences.active_talent_preset = static_cast<int>(slot);
      live->last_auto_saved_loadout.reset();
      live->profile_version = std::max(live->profile_version, outcome.version);
      if (live->world) {
        enqueue_progression(*live, guests_);
      }
      clear_petal_slots(*live, live->pending_deletions);
      refresh_loadout(*live, guests_);
    }
  } else {
    response.ok = false;
    response.error = "invalid-request";
    return response;
  }
  return talent_presets_state(identity);
}

void Sessions::refresh_admin_ban(const std::string& identity) {
  const auto until = guests_.ban_until(identity, unix_seconds());
  // Include replaced documents and every socket in a pooled logical session.
  for (const auto& [token, state] : sessions_) {
    if (state->identity != identity) continue;
    state->ban_until = until;
    state->ban_profile_pending = true;
    state->ban_applied = false;
    state->banned_request_strikes = 0;
  }
}

bool Sessions::release_admin_hel(const std::string& identity, bool move_to_garden) {
  const auto account = account_from_token(identity);
  const auto found = by_identity_.find(identity);
  const auto state = found == by_identity_.end() ? nullptr : found->second.lock();
  bool moved = false;
  if (router_) {
    if (state) {
      const bool was_playing = state->playing;
      moved = router_->release_from_hel(state->account, move_to_garden,
                                        core::ConnectionId(state->control_connection), state->life,
                                        was_playing);
      auto* destination = router_->world_for(state->account);
      if (moved && was_playing && destination && destination != state->world &&
          !destination->players().find_account(state->account)) {
        // A corpse in Hel returned via select_start_map resumes on the Garden home screen.
        state->playing = false;
        state->spawn_pending = false;
      }
    } else {
      moved = router_->release_from_hel(account, move_to_garden);
    }
  }
  if (state) {
    state->cached_profile.reset();
    refresh_admin_profile(identity);
    social_notice(*state, moved ? "[ADMIN] 管理员已解除你的地狱禁足并将你送回花园。"
                                : "[ADMIN] 管理员已解除你的地狱禁足。");
  }
  return moved;
}

void Sessions::refresh_admin_hel(const std::string& identity) {
  const auto account = account_from_token(identity);
  if (router_) {
    router_->restore_hel_until(account, guests_.hel_until(identity));
  }
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (const auto state = found->second.lock()) {
      state->cached_profile.reset();
    }
  }
  refresh_admin_profile(identity);
}

void Sessions::notify_admin_message(const std::string& identity, std::string_view message) {
  if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
    if (const auto state = found->second.lock()) {
      social_notice(*state, message);
    }
  }
}

ServerRuntimeStatus Sessions::server_runtime_status() const {
  ServerRuntimeStatus status;
  if (lifecycle_hooks_.uptime_seconds) {
    status.uptime_seconds = lifecycle_hooks_.uptime_seconds();
  }
  if (lifecycle_hooks_.active_connections) {
    status.active_connections = lifecycle_hooks_.active_connections();
  }
  if (lifecycle_hooks_.scheduled_lifecycle) {
    status.scheduled = lifecycle_hooks_.scheduled_lifecycle();
  }
  status.online_players = online_identities().size();
  std::map<std::string, const world::WorldInstance*> maps;
  if (router_) {
    for (const auto& [id, resource] : router_->maps()) {
      (void)resource;
      if (id == "crystal_room") continue;
      maps.emplace(id, nullptr);
    }
    for (const auto& [id, instance] : router_->worlds()) {
      if (id == "crystal_room" || id.starts_with("crystal_room:")) continue;
      maps[id] = instance;
    }
  } else if (world_) {
    maps.emplace(world_->map().map_id(), world_);
  }
  for (const auto& [id, instance] : maps) {
    ServerRuntimeStatus::MapStats entry;
    entry.id = id;
    entry.loaded = instance != nullptr;
    if (instance) {
      ++status.active_worlds;
      const auto counts = instance->admin_entity_counts();
      entry.tick = instance->tick();
      entry.players = counts.players;
      entry.mobs = counts.mobs;
      entry.rare_mobs = counts.rare_mobs;
      entry.drops = counts.drops;
      entry.entities = counts.entities;
      entry.pyramid_changing = instance->pyramid_changing();
      status.total_mobs += counts.mobs;
      status.total_drops += counts.drops;
    }
    status.maps.push_back(std::move(entry));
  }
  return status;
}

bool Sessions::schedule_server_lifecycle(ScheduledLifecycle::Mode mode, std::uint32_t delay_seconds,
                                         std::string reason, std::string requested_by) {
  if (!lifecycle_hooks_.schedule_lifecycle) return false;
  return lifecycle_hooks_.schedule_lifecycle(mode, delay_seconds, std::move(reason),
                                             std::move(requested_by));
}

bool Sessions::cancel_server_lifecycle(std::string cancelled_by) {
  if (!lifecycle_hooks_.cancel_lifecycle) return false;
  return lifecycle_hooks_.cancel_lifecycle(std::move(cancelled_by));
}

Sessions::AdminActionOutcome Sessions::kick_admin_player(const std::string& identity,
                                                         std::string_view reason,
                                                         std::uint32_t disconnect_code) {
  const auto account = account_from_token(identity);
  const auto found = by_identity_.find(identity);
  const auto state = found == by_identity_.end() ? nullptr : found->second.lock();
  std::size_t closed = 0;
  if (lifecycle_hooks_.kick_account) {
    closed = lifecycle_hooks_.kick_account(
        account, reason.empty() ? "Kicked by administrator" : reason, disconnect_code);
  }
  bool was_online = closed > 0;
  if (state) {
    was_online = was_online || !state->connections.empty() || state->playing;
    leave_squad(identity);
    if (state->world) {
      state->world->expire_account(state->account);
    }
    state->playing = false;
    state->spawn_pending = false;
    state->transfer_pending = false;
  }
  if (!was_online) return {false, "player-offline", 0, {}};
  return {true, {}, closed, state && state->world ? state->world->map().map_id() : std::string{}};
}

std::size_t Sessions::kick_banned_players() {
  const auto now = unix_seconds();
  const auto online_ids = online_identities();
  std::size_t kicked = 0;
  for (const auto& identity : online_ids) {
    const auto until = guests_.ban_until(identity, now);
    if (!until || *until <= now) continue;
    if (const auto found = by_identity_.find(identity); found != by_identity_.end()) {
      if (const auto state = found->second.lock()) {
        if (!lifecycle_hooks_.kick_account) {
          state->connections.clear();
        }
      }
    }
    const auto outcome = kick_admin_player(identity, "Banned account disconnected");
    if (outcome.ok) ++kicked;
  }
  return kicked;
}

Sessions::AdminActionOutcome Sessions::kill_admin_player(const std::string& identity) {
  const auto state = online(identity);
  if (!state || !state->world || !state->playing) {
    return {false, "player-not-playing", 0, {}};
  }
  if (!state->world->kill_player(state->account)) {
    return {false, "player-not-alive", 0, state->world->map().map_id()};
  }
  return {true, {}, 1, state->world->map().map_id()};
}

Sessions::AdminActionOutcome Sessions::heal_admin_player(const std::string& identity) {
  const auto state = online(identity);
  if (!state || !state->world || !state->playing) {
    return {false, "player-not-playing", 0, {}};
  }
  if (!state->world->heal_or_revive_player(state->account)) {
    return {false, "player-not-playing", 0, state->world->map().map_id()};
  }
  social_notice(*state, "[ADMIN] 管理员为你恢复了满血 / 复活。");
  return {true, {}, 1, state->world->map().map_id()};
}

Sessions::AdminActionOutcome Sessions::teleport_admin_player(const std::string& identity,
                                                             const std::string& map_id,
                                                             std::optional<core::Vec2> position) {
  if (map_id.empty() || map_id == "crystal_room" || map_id.starts_with("crystal_room:") ||
      map_id.starts_with("mound-")) {
    return {false, "unknown-map", 0, {}};
  }
  const auto state = online(identity);
  if (!state || !state->world) {
    return {false, "player-offline", 0, {}};
  }
  if (!selectable_main_map(router_, world_, map_id)) {
    return {false, "unknown-map", 0, {}};
  }
  if (state->world->map().map_id() == map_id) {
    if (!state->playing) {
      return {true, {}, 1, map_id};
    }
    const core::Vec2 dest = position ? *position : state->world->spawn_point();
    const auto landed = state->world->teleport_player(state->account, dest);
    if (!landed) {
      return {false, "invalid-destination", 0, map_id};
    }
    state->entity_x = static_cast<float>(landed->x);
    state->entity_y = static_cast<float>(landed->y);
    social_notice(*state, "[ADMIN] 管理员已将你传送至 " + map_id + "。");
    return {true, {}, 1, map_id};
  }
  if (!router_) {
    return {false, "unknown-map", 0, {}};
  }
  if (state->playing) {
    const auto op = router_->admin_teleport(
        state->account, core::ConnectionId(state->control_connection), state->life, map_id,
        position);
    if (!op.committed()) {
      return {false, std::string(transfer_reason_name(op.reason)), 0, map_id};
    }
  } else if (!router_->restore_map(state->account, map_id)) {
    return {false, "unknown-map", 0, map_id};
  }
  social_notice(*state, "[ADMIN] 管理员已将你传送至地图 " + map_id + "。");
  return {true, {}, 1, map_id};
}

bool Session::update_ban() {
  if (!state_->ban_until) return false;
  if (*state_->ban_until <= sessions_.unix_seconds()) {
    state_->ban_until.reset();
    state_->ban_profile_pending = true;
    state_->banned_request_strikes = 0;
    return false;
  }
  if (!state_->ban_applied) {
    if (sessions_.current(state_)) {
      if (state_->playing || state_->transfer_pending) leave_world();
      sessions_.leave_squad(state_->identity);
    }
    state_->pending_input.reset();
    state_->pending_forge.reset();
    state_->ban_applied = true;
  }
  return true;
}

std::string Session::select_start_map(std::uint32_t selector) {
  if (state_->playing) {
    return "map-selection-requires-home";
  }
  if (!sessions_.router_ || selector >= main_maps.size()) {
    return "map-unavailable";
  }
  const std::string map(main_maps[selector]);
  if (map != "hel" && sessions_.router_->hel_locked(state_->account)) return "hel-locked";
  const auto visited = sessions_.guests_.visited_maps(state_->identity);
  if (std::find(visited.begin(), visited.end(), map) == visited.end()) {
    return "map-not-visited";
  }
  if (!selectable_main_map(sessions_.router_, state_->world, map) ||
      !sessions_.router_->select_start_map(state_->account, map)) {
    return "map-unavailable";
  }
  if (state_->restart_recovery_pending || state_->restart_recovery_squad_key != 0) {
    sessions_.clear_restart_recovery(state_->identity);
    state_->restart_recovery_pending = false;
    state_->restart_recovery_squad_key = 0;
  }
  state_->world_progress_pending = true;
  sync_world(true);
  return {};
}

}  // namespace florr::app
