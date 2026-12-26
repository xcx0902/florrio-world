#include "net/admin_routes.hpp"

#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/npc_rules.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>

namespace florr::net {
namespace {
std::map<std::string, const world::GardenMap*> spawn_setting_maps(const app::Sessions& sessions) {
  std::map<std::string, const world::GardenMap*> maps;
  if (const auto* router = sessions.router()) {
    for (const auto& [id, map] : router->maps()) maps.emplace(id, map.get());
  }
  if (const auto* instance = sessions.world()) maps.emplace(instance->map().map_id(), &instance->map());
  return maps;
}

std::string spawn_areas_json(const store::WorldSettings& settings) {
  std::string result = "[";
  for (const auto& [map, area] : settings.area_per_mob_overrides) {
    if (result.size() > 1) result += ',';
    result += "{\"map\":" + core::quote_json(map) + ",\"areaPerMob\":" + std::to_string(area) + "}";
  }
  return result + "]";
}

std::string shop_counts_json(const store::ShopSettings& settings) {
  std::string result = "[";
  for (const auto count : settings.rarity_counts) {
    if (result.size() > 1) {
      result += ',';
    }
    result += std::to_string(count);
  }
  return result + ']';
}

std::string spawn_setting_maps_json(const app::Sessions& sessions) {
  std::string result = "[";
  for (const auto& [id, map] : spawn_setting_maps(sessions)) {
    (void)map;
    if (result.size() > 1) result += ',';
    result += core::quote_json(id);
  }
  return result + "]";
}

std::string cooldowns_json(const std::map<std::uint32_t, std::uint32_t>& cooldowns) {
  std::string result = "[";
  for (const auto& [type, seconds] : cooldowns) {
    if (result.size() > 1) result += ',';
    result += "{\"type\":" + std::to_string(type) + ",\"seconds\":" + std::to_string(seconds) + "}";
  }
  return result + "]";
}

std::string inventory_json(const std::vector<store::InventoryEntry>& inventory) {
  std::string result = "[";
  for (const auto& item : inventory) {
    if (result.size() > 1) {
      result += ',';
    }
    result += "{\"type\":" + std::to_string(item.type) +
              ",\"rarity\":" + std::to_string(item.rarity) +
              ",\"count\":" + std::to_string(item.count) + "}";
  }
  return result + ']';
}

std::string forged_uniques_json(const std::vector<store::UserForgedUnique>& uniques) {
  std::string result = "[";
  for (const auto& item : uniques) {
    if (result.size() > 1) result += ',';
    result += "{\"type\":" + std::to_string(item.type) +
              ",\"forgedAtMs\":" + std::to_string(item.forged_at_ms) +
              ",\"readyAtMs\":" + std::to_string(item.ready_at_ms) + "}";
  }
  return result + ']';
}

std::string audit_entries_json(const std::vector<store::AdminAuditEntry>& entries) {
  std::string result = "{\"entries\":[";
  for (const auto& entry : entries) {
    if (result.back() != '[') result += ',';
    result += "{\"id\":" + std::to_string(entry.id) +
              ",\"createdAt\":" + core::quote_json(entry.created_at) +
              ",\"actorId\":" + core::quote_json(entry.actor_id) +
              ",\"actorName\":" + core::quote_json(entry.actor_name) +
              ",\"action\":" + core::quote_json(entry.action) +
              ",\"summary\":" + core::quote_json(entry.summary) +
              ",\"targetId\":" + core::quote_json(entry.target_id) +
              ",\"targetName\":" + core::quote_json(entry.target_name) +
              ",\"undoable\":" + (entry.undoable ? "true" : "false") +
              ",\"undoneAt\":" +
              (entry.undone_at.empty() ? "null" : core::quote_json(entry.undone_at)) +
              ",\"undoneById\":" +
              (entry.undone_by_id.empty() ? "null" : core::quote_json(entry.undone_by_id)) +
              ",\"undoneByName\":" +
              (entry.undone_by_name.empty() ? "null" : core::quote_json(entry.undone_by_name)) +
              "}";
  }
  return result + "]}";
}

std::optional<std::string_view> query_param(std::string_view target, std::string_view key) {
  const auto q = target.find('?');
  if (q == std::string_view::npos) return std::nullopt;
  auto rest = target.substr(q + 1);
  while (!rest.empty()) {
    const auto amp = rest.find('&');
    const auto pair = amp == std::string_view::npos ? rest : rest.substr(0, amp);
    const auto eq = pair.find('=');
    if (eq != std::string_view::npos && pair.substr(0, eq) == key) {
      return pair.substr(eq + 1);
    }
    if (amp == std::string_view::npos) break;
    rest.remove_prefix(amp + 1);
  }
  return std::nullopt;
}

std::string_view rarity_label(int rarity) {
  static constexpr std::string_view names[] = {
      "Common", "Unusual", "Rare", "Epic", "Legendary",
      "Mythic", "Ultra",   "Super", "Eternal", "Unique",
  };
  return rarity >= 0 && rarity < 10 ? names[rarity] : "?";
}

bool valid_audit_note(const std::string& text) {
  if (text.size() > 160) return false;
  for (const unsigned char c : text) {
    if (c < 32 || c == 127) return false;
  }
  return true;
}

std::string truncate_utf8(std::string_view text, std::size_t max_bytes) {
  if (text.size() <= max_bytes) return std::string(text);
  std::size_t end = max_bytes;
  while (end > 0 && (static_cast<unsigned char>(text[end]) & 0xC0U) == 0x80U) {
    --end;
  }
  return std::string(text.substr(0, end)) + "…";
}

std::string user_json(const store::AdminUser& user, const app::Sessions& sessions) {
  const auto now = sessions.unix_seconds();
  const auto map = sessions.online_map(user.account);
  const bool banned = user.ban_until > now;
  const bool permanent = user.ban_until == std::numeric_limits<std::int64_t>::max();
  const bool hel_confined = user.hel_until > now;
  return "{\"id\":" + core::quote_json(store::public_account_id(user.account)) +
         ",\"name\":" + core::quote_json(user.name) +
         ",\"createdAt\":" + core::quote_json(user.created_at) +
         ",\"isAdmin\":" + (user.administrator ? "true" : "false") +
         ",\"ban\":" + (banned ? std::string("{\"permanent\":") +
             (permanent ? "true" : "false") + ",\"expiresAt\":" +
             (permanent ? "null" : std::to_string(user.ban_until)) + "}" : "null") +
         ",\"banVersion\":" + core::quote_json(std::to_string(user.ban_version)) +
         ",\"helUntil\":" +
         (hel_confined ? std::to_string(static_cast<std::int64_t>(std::ceil(user.hel_until)))
                       : "null") +
         ",\"online\":" + (map ? "true" : "false") +
         ",\"map\":" + core::quote_json(map ? *map : user.map_id) + ",\"guild\":" +
         (user.guild_id.empty() ? "null"
                                : "{\"id\":" + core::quote_json(user.guild_id) +
                                      ",\"name\":" + core::quote_json(user.guild_name) +
                                      ",\"tag\":" + core::quote_json(user.guild_tag) + "}") +
         ",\"level\":" + std::to_string(core::level_from_experience(user.experience)) +
         ",\"experience\":" + std::to_string(user.experience) +
         ",\"stars\":" + std::to_string(user.stars) +
         ",\"version\":" + core::quote_json(std::to_string(user.version)) + "}";
}

std::uint64_t version_of(const core::JsonValue& input) {
  const auto& value = input.at("version").as_string();
  std::uint64_t result{};
  const auto [end, ec] = std::from_chars(value.data(), value.data() + value.size(), result);
  if (ec != std::errc{} || end != value.data() + value.size() || value.empty() ||
      result >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
    throw core::JsonError("Invalid version");
  }
  return result;
}

std::vector<store::InventoryEntry> inventory_of(const core::JsonValue& value,
                                                const world::WorldCatalog& catalog) {
  if (!value.is_array() || value.size() > 1180) {
    throw core::JsonError("Invalid inventory");
  }
  std::vector<store::InventoryEntry> result;
  for (const auto& item : value.items()) {
    const auto type = item.at("type").as_integer();
    const auto rarity = item.at("rarity").as_integer();
    const auto count = item.at("count").as_integer();
    const auto petal = world::petal_from_client(type);
    if (!petal || rarity < 0 || rarity > 9 || count < 0 ||
        count > std::numeric_limits<std::uint32_t>::max()) {
      throw core::JsonError("Invalid inventory item");
    }
    const auto* definition = catalog.find_petal(*petal);
    if (count && (!definition || !definition->rarities[static_cast<world::Rarity>(rarity)])) {
      throw core::JsonError("Unavailable petal rarity");
    }
    result.push_back({static_cast<std::uint32_t>(type), static_cast<int>(rarity), count});
  }
  return result;
}

std::vector<store::InventoryDelta> inventory_deltas_of(const core::JsonValue& value,
                                                       const world::WorldCatalog& catalog) {
  if (!value.is_array() || value.size() > 1180) {
    throw core::JsonError("Invalid inventory deltas");
  }
  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  std::vector<store::InventoryDelta> result;
  for (const auto& item : value.items()) {
    const auto type = item.at("type").as_integer();
    const auto rarity = item.at("rarity").as_integer();
    const auto delta = item.at("delta").as_integer();
    const auto petal = world::petal_from_client(type);
    if (!petal || rarity < 0 || rarity > 9 || delta == 0 || delta < -max_u32 || delta > max_u32) {
      throw core::JsonError("Invalid inventory delta");
    }
    const auto* definition = catalog.find_petal(*petal);
    if (delta > 0 && (!definition || !definition->rarities[static_cast<world::Rarity>(rarity)])) {
      throw core::JsonError("Unavailable petal rarity");
    }
    result.push_back({static_cast<std::uint32_t>(type), static_cast<int>(rarity), delta});
  }
  return result;
}

void append_coordinate(std::string& result, double value) {
  char buffer[64];
  const auto [end, error] = std::to_chars(buffer, buffer + sizeof(buffer), value);
  if (error != std::errc{}) throw std::logic_error("Cannot serialize map coordinate");
  result.append(buffer, static_cast<std::size_t>(end - buffer));
}

std::string point_json(core::Vec2 point) {
  std::string result = "{\"x\":";
  append_coordinate(result, point.x);
  result += ",\"y\":";
  append_coordinate(result, point.y);
  result += '}';
  return result;
}

std::string map_players_json(const world::WorldInstance& instance, const app::Sessions& sessions) {
  std::string result = "[";
  for (const auto& player : sessions.online_players_in(instance)) {
    if (result.size() > 1) result += ',';
    result += "{\"id\":" + core::quote_json(player.id) +
              ",\"name\":" + core::quote_json(player.name) +
              ",\"x\":";
    append_coordinate(result, player.position.x);
    result += ",\"y\":";
    append_coordinate(result, player.position.y);
    result += ",\"level\":" + std::to_string(player.level) +
              ",\"playing\":" + (player.playing ? "true" : "false") +
              ",\"alive\":" + (player.alive ? "true" : "false") + "}";
  }
  return result + ']';
}

bool supports_super_cooldown(const world::MobDefinition& mob) {
  return mob.role != world::MobRole::segment && mob.rarities[world::Rarity::super] &&
         !world::map_object_from_sid(world::mob_sid(mob.kind));
}

std::string mobs_json(const world::WorldCatalog& catalog) {
  std::string result = "[";
  for (const auto& mob : catalog.mobs()) {
    if (mob.role == world::MobRole::segment ||
        std::none_of(world::rarity_registry.begin(), world::rarity_registry.end(),
                     [&](const auto& rarity) { return mob.rarities[rarity.kind].has_value(); })) {
      continue;
    }
    if (result.back() != '[') result += ',';
    result += "{\"type\":" + std::to_string(world::client_mob(mob.kind)) +
              ",\"sid\":" + core::quote_json(world::mob_sid(mob.kind)) +
              ",\"naturalSuper\":" + (supports_super_cooldown(mob) ? "true" : "false") +
              ",\"name\":" + core::quote_json(mob.name) + ",\"rarities\":[";
    for (const auto& rarity : world::rarity_registry) {
      if (!mob.rarities[rarity.kind]) continue;
      if (result.back() != '[') result += ',';
      result += std::to_string(rarity.client_id);
    }
    result += "]}";
  }
  return result + "]";
}

std::string map_revision(const world::WorldInstance& instance) {
  return std::to_string(instance.id().value()) + ":" + std::to_string(instance.map_revision());
}

world::WorldInstance* admin_world(app::Sessions& sessions, const std::string& id) {
  if (auto* router = sessions.router()) return router->admin_world(id);
  auto* instance = sessions.world();
  return instance && instance->map().map_id() == id ? instance : nullptr;
}

std::string map_summary(std::string_view id, const world::WorldInstance* instance) {
  return "{\"id\":" + core::quote_json(id) + ",\"name\":" + core::quote_json(id) +
         ",\"instance\":" + (instance ? std::to_string(instance->id().value()) : "null") +
         ",\"revision\":" +
         (instance ? core::quote_json(map_revision(*instance)) : "null") + "}";
}

std::string maps_json(const app::Sessions& sessions, bool admin) {
  std::map<std::string, const world::WorldInstance*> maps;
  if (const auto* router = sessions.router()) {
    for (const auto& [id, resource] : router->maps()) maps.emplace(id, nullptr);
    for (const auto& [id, instance] : router->worlds()) {
      if (!id.starts_with("mound-") && !id.starts_with("crystal_room:")) maps[id] = instance;
    }
  } else if (const auto* instance = sessions.world()) {
    maps.emplace(instance->map().map_id(), instance);
  }
  std::string result = admin ? "{\"maxSpawnCount\":100,\"maps\":[" : "{\"maps\":[";
  for (const auto& [id, instance] : maps) {
    if (id == "crystal_room") continue;
    if (result.back() != '[') result += ',';
    result += map_summary(id, instance);
  }
  return result + "]}";
}

std::string map_background(std::string_view id, const world::WorldInstance* instance,
                           const world::GardenMap& map) {
  auto result = map_summary(id, instance);
  result.pop_back();
  const auto& bounds = map.bounds();
  result += ",\"pyramidSeed\":" + std::to_string(map.pyramid_seed()) +
            ",\"width\":" + std::to_string(map.width()) +
            ",\"height\":" + std::to_string(map.height()) +
            ",\"tileSize\":" + std::to_string(map.tile_size()) +
            ",\"bounds\":{\"minX\":" + std::to_string(bounds.min_x) +
            ",\"minY\":" + std::to_string(bounds.min_y) +
            ",\"maxX\":" + std::to_string(bounds.max_x) +
            ",\"maxY\":" + std::to_string(bounds.max_y) + "}";
  if (map.pyramid_layers().empty()) {
    return result + ",\"resource\":" + core::quote_json("/static/maps/" + map.map_id() + ".tmj") + "}";
  }
  result += ",\"layers\":[";
  for (const auto& layer : map.pyramid_layers()) {
    if (result.back() != '[') result += ',';
    result += '[';
    for (const auto tile : layer) {
      if (result.back() != '[') result += ',';
      result += std::to_string(tile);
    }
    result += ']';
  }
  return result + "]}";
}

std::string map_json(std::string_view id, const world::WorldInstance& instance,
                     const app::Sessions& sessions) {
  const auto& map = instance.map();
  auto result = map_background(id, &instance, map);
  result.pop_back();
  std::size_t vertex_count = 0;
  for (const auto& shape : map.collision_shapes()) vertex_count += shape.points.size();
  result.reserve(result.size() + vertex_count * 32 + 4096);
  result += ",\"spawn\":" + point_json(map.spawn_point()) + ",\"walls\":[";
  for (const auto& shape : map.collision_shapes()) {
    if (result.back() != '[') result += ',';
    result += '[';
    for (const auto point : shape.points) {
      if (result.back() != '[') result += ',';
      result += '[';
      append_coordinate(result, point.x);
      result += ',';
      append_coordinate(result, point.y);
      result += ']';
    }
    result += ']';
  }
  result += "],\"checkpoints\":[";
  for (const auto& checkpoint : map.checkpoints()) {
    if (result.back() != '[') result += ',';
    auto value = point_json(checkpoint.center);
    value.pop_back();
    result += value + ",\"level\":" + std::to_string(checkpoint.level) + "}";
  }
  result += "],\"warps\":[";
  for (const auto& warp : map.warps()) {
    if (result.back() != '[') result += ',';
    auto value = point_json(warp.position);
    value.pop_back();
    result += value + ",\"map\":" + core::quote_json(warp.map) +
              ",\"name\":" + core::quote_json(warp.name) + "}";
  }
  return result + "],\"players\":" + map_players_json(instance, sessions) + "}";
}

}  // namespace

AccountResponse public_mobs(std::string_view path, const app::Sessions& sessions,
                            const world::WorldCatalog& catalog) {
  if (path == "/world/mobs") return {200, maps_json(sessions, false)};
  constexpr std::string_view prefix = "/world/mobs/";
  if (!path.starts_with(prefix)) return error(404, "unknown-route");
  path.remove_prefix(prefix.size());
  const bool background = path.ends_with("/map");
  if (background) path.remove_suffix(4);
  if (path.empty() || path.starts_with("crystal_room")) return error(404, "unknown-map");
  const auto* router = sessions.router();
  const auto* instance = router ? router->find_world(path) : sessions.world();
  const world::GardenMap* map = nullptr;
  if (instance && (router || instance->map().map_id() == path)) {
    map = &instance->map();
  } else if (router) {
    // Viewing a dormant map must not start a simulation.
    const auto resource = router->maps().find(std::string(path));
    if (resource != router->maps().end()) map = resource->second.get();
  }
  if (!map) return error(404, "unknown-map");
  if (background) return {200, map_background(path, instance, *map)};

  auto result = map_summary(path, instance);
  result.pop_back();
  result += ",\"mobs\":[";
  const auto append_mob = [&](world::Mob kind, world::Rarity rarity) {
    if (result.back() != '[') result += ',';
    result += "{\"type\":" + std::to_string(world::client_mob(kind)) +
              ",\"name\":" + core::quote_json(catalog.mob(kind).name) +
              ",\"rarity\":" + std::to_string(world::client_rarity(rarity));
  };
  if (instance) {
    for (const auto& mob : instance->rare_mobs()) {
      append_mob(mob.kind, mob.rarity);
      result += ",\"id\":\"" + std::to_string(mob.id.slot) + ":" +
                std::to_string(mob.id.generation) + "\",\"position\":" + point_json(mob.position) + "}";
    }
  }
  result += "],\"cooldowns\":[";
  if (instance) {
    for (const auto& [kind, remaining] : instance->super_cooldowns()) {
      append_mob(kind, world::Rarity::super);
      result += ",\"remainingMs\":" + std::to_string(std::llround(remaining * 1000)) + "}";
    }
  }
  return {200, result + "]}"};
}

AccountResponse unique_list(std::string_view authorization, store::Guests& guests,
                            const app::Sessions& sessions, const world::WorldCatalog& catalog) {
  const auto actor = authenticated_account(authorization, guests);
  const bool admin = !actor.empty() && guests.is_admin(actor);
  std::string result = std::string("{\"isAdmin\":") + (admin ? "true" : "false") +
                       ",\"nowMs\":" + std::to_string(std::llround(sessions.unix_seconds() * 1000)) +
                       ",\"uniques\":[";
  for (const auto& item : guests.public_uniques()) {
    const auto kind = world::petal_from_client(item.type);
    const auto* petal = kind ? catalog.find_petal(*kind) : nullptr;
    if (result.back() != '[') result += ',';
    result += "{\"type\":" + std::to_string(item.type) +
              ",\"name\":" + core::quote_json(petal ? petal->name : "") +
              ",\"ownerName\":" + core::quote_json(item.owner_name) +
              ",\"ownerId\":" + core::quote_json(item.owner_id) +
              ",\"forgedAtMs\":" + std::to_string(item.forged_at_ms) +
              ",\"readyAtMs\":" + std::to_string(item.ready_at_ms);
    if (admin) result += ",\"version\":" + core::quote_json(std::to_string(item.forge_count));
    result += '}';
  }
  return {200, result + "]}"};
}

bool is_admin_route(std::string_view target) {
  const auto path = route_path(target);
  return path == "/world/admin" || path.starts_with("/world/admin/");
}

AccountResponse handle_admin_request(std::string_view method, std::string_view target,
                                     std::string_view authorization, std::string_view content_type,
                                     std::string_view body, store::Guests& guests,
                                     app::Sessions& sessions, const world::WorldCatalog& catalog,
                                     const std::function<std::string()>& performance) {
  if (!is_admin_route(target)) {
    return error(404, "unknown-route");
  }
  const auto actor = authenticated_account(authorization, guests);
  if (actor.empty()) {
    return error(401, "invalid-token");
  }
  if (!guests.is_admin(actor)) {
    return error(403, "admin-required");
  }
  const auto route = route_path(target);
  if (route == "/world/admin/performance") {
    return method == "GET" ? AccountResponse{200, performance()} : error(405, "method-not-allowed");
  }
  if (method == "GET") {
    if (route == "/world/admin/maps") {
      return {200, maps_json(sessions, true)};
    }
    constexpr std::string_view map_prefix = "/world/admin/maps/";
    if (route.starts_with(map_prefix)) {
      auto tail = route.substr(map_prefix.size());
      constexpr std::string_view players_suffix = "/players";
      const bool players_only = tail.ends_with(players_suffix);
      if (players_only) tail.remove_suffix(players_suffix.size());
      const std::string id(tail);
      auto* instance = admin_world(sessions, id);
      if (!instance) return error(404, "unknown-map");
      if (players_only) {
        return {200, "{\"map\":" + core::quote_json(id) + ",\"revision\":" +
                         core::quote_json(map_revision(*instance)) + ",\"players\":" +
                         map_players_json(*instance, sessions) + "}"};
      }
      return {200, map_json(id, *instance, sessions)};
    }
    if (route == "/world/admin/settings") {
      const auto settings = guests.world_settings(true);
      return {200,
              "{\"version\":" + core::quote_json(std::to_string(settings.version)) +
                  ",\"allowGuests\":" + (settings.allow_guests ? "true" : "false") +
                  ",\"cancelMarkConfinement\":" +
                  (settings.cancel_mark_confinement ? "true" : "false") +
                  ",\"baseDropMultiplier\":" + std::to_string(settings.base_drop_multiplier) +
                  ",\"superSpawnCooldownSeconds\":" +
                  std::to_string(settings.super_spawn_cooldown_seconds) +
                  ",\"superSpawnCooldowns\":" + cooldowns_json(settings.super_spawn_cooldowns) +
                  ",\"areaPerMob\":" + std::to_string(settings.area_per_mob) +
                  ",\"areaPerMobOverrides\":" + spawn_areas_json(settings) +
                  ",\"areaPerMobMaps\":" + spawn_setting_maps_json(sessions) +
                  ",\"squadLevelLimit\":" + std::to_string(settings.squad_level_limit) +
                  ",\"initialLevel\":" + std::to_string(settings.initial_level) +
                  ",\"dailyLoginStars\":" + std::to_string(settings.daily_login_stars) +
                  ",\"shopRarityCounts\":" + shop_counts_json(settings.shop) +
                  ",\"shopRefreshSeconds\":" + std::to_string(settings.shop.refresh_seconds) +
                  ",\"forgeMinSeconds\":" + std::to_string(settings.forge_cooldown.min_seconds) +
                  ",\"forgeMaxSeconds\":" + std::to_string(settings.forge_cooldown.max_seconds) +
                  ",\"uniqueFixedCooldowns\":" + cooldowns_json(settings.unique_fixed_cooldowns) +
                  ",\"bugRewardPool\":" + inventory_json(settings.bug_reward_pool) + "}"};
    }
    if (route == "/world/admin/users") {
      std::string result = "{\"users\":[";
      for (const auto& user : guests.admin_users()) {
        if (result.back() != '[') {
          result += ',';
        }
        result += user_json(user, sessions);
      }
      return {200, result + "]}"};
    }
    if (route == "/world/admin/audit") {
      std::size_t limit = 100;
      if (const auto raw = query_param(target, "limit")) {
        std::size_t parsed{};
        const auto [end, ec] = std::from_chars(raw->data(), raw->data() + raw->size(), parsed);
        if (ec == std::errc{} && end == raw->data() + raw->size() && parsed >= 1) {
          limit = std::min<std::size_t>(parsed, 200);
        }
      }
      std::string action_filter;
      if (const auto raw = query_param(target, "action")) {
        if (raw->size() <= 32) action_filter = std::string(*raw);
      }
      return {200, audit_entries_json(guests.admin_audit_logs(limit, action_filter))};
    }
    if (route == "/world/admin/starter-grant") {
      const auto grant = guests.starter_grant();
      return {200, "{\"version\":" + core::quote_json(std::to_string(grant.version)) +
                       ",\"inventory\":" + inventory_json(grant.inventory) + "}"};
    }
    if (route == "/world/admin/catalog") {
      std::string result =
          "{\"maxLevel\":" + std::to_string(core::level_experience_thresholds.size()) +
          ",\"petals\":[";
      for (const auto& petal : catalog.petals()) {
        if (result.back() != '[') {
          result += ',';
        }
        result += "{\"type\":" + std::to_string(world::client_petal(petal.kind)) +
                  ",\"name\":" + core::quote_json(petal.name) +
                  ",\"forgeableUnique\":" +
                  (core::forgeable_petal(world::client_petal(petal.kind)) &&
                           petal.rarities[world::Rarity::unique]
                       ? "true"
                       : "false") +
                  ",\"rarities\":[";
        for (const auto& rarity : world::rarity_registry) {
          if (!petal.rarities[rarity.kind]) {
            continue;
          }
          if (result.back() != '[') {
            result += ',';
          }
          result += std::to_string(rarity.client_id);
        }
        result += "]}";
      }
      return {200, result + "],\"mobs\":" + mobs_json(catalog) + "}"};
    }
    constexpr std::string_view prefix = "/world/admin/users/";
    if (route.starts_with(prefix)) {
      const auto id = route.substr(prefix.size());
      for (const auto& user : guests.admin_users()) {
        if (store::public_account_id(user.account) == id) {
          auto result = user_json(user, sessions);
          result.pop_back();
          return {200, result + ",\"inventory\":" +
                           inventory_json(guests.administrative_inventory(user.account)) +
                           ",\"forgedUniques\":" +
                           forged_uniques_json(guests.user_forged_uniques(user.account)) + "}"};
        }
      }
      return error(404, "unknown-user");
    }
    return error(404, "unknown-route");
  }
  const bool notice = route == "/world/admin/notices" && method == "POST";
  const bool spawn = route == "/world/admin/spawn" && method == "POST";
  const bool refresh_shop = route == "/world/admin/shop/refresh" && method == "POST";
  const bool broadcast_grant = route == "/world/admin/broadcast-grant" && method == "POST";
  constexpr std::string_view audit_prefix = "/world/admin/audit/";
  constexpr std::string_view undo_suffix = "/undo";
  const bool audit_undo =
      method == "POST" && route.starts_with(audit_prefix) && route.ends_with(undo_suffix) &&
      route.size() > audit_prefix.size() + undo_suffix.size();
  constexpr std::string_view user_prefix = "/world/admin/users/";
  constexpr std::string_view bulk_suffix = "/bulk-grant";
  const bool bulk_grant =
      method == "POST" && route.starts_with(user_prefix) && route.ends_with(bulk_suffix) &&
      route.size() > user_prefix.size() + bulk_suffix.size();
  constexpr std::string_view release_hel_suffix = "/release-hel";
  const bool release_hel =
      method == "POST" && route.starts_with(user_prefix) && route.ends_with(release_hel_suffix) &&
      route.size() > user_prefix.size() + release_hel_suffix.size();
  if (method != "PATCH" && method != "PUT" && !notice && !spawn && !bulk_grant && !release_hel &&
      !broadcast_grant && !audit_undo && !refresh_shop) {
    return error(405, "method-not-allowed");
  }
  if (audit_undo) {
    auto id_view = route.substr(audit_prefix.size());
    id_view.remove_suffix(undo_suffix.size());
    std::int64_t audit_id{};
    const auto [end, ec] =
        std::from_chars(id_view.data(), id_view.data() + id_view.size(), audit_id);
    if (ec != std::errc{} || end != id_view.data() + id_view.size() || audit_id <= 0) {
      return error(400, "invalid-request");
    }
    const auto record = guests.admin_audit_record(audit_id);
    if (!record) return error(404, "unknown-audit");
    if (!record->undoable) return error(400, "not-undoable");
    if (!record->undone_at.empty()) return error(409, "already-undone");
    if (record->action == "spawn") {
      try {
        const auto payload = core::parse_json(record->undo_payload);
        const auto& map_id = payload.at("map").as_string();
        const auto& revision = payload.at("revision").as_string();
        auto* instance = admin_world(sessions, map_id);
        if (!instance) return error(404, "unknown-map");
        if (map_revision(*instance) != revision || instance->pyramid_changing()) {
          return error(409, "map-changed");
        }
        std::vector<core::EntityId> entities;
        const auto& list = payload.at("entities").items();
        entities.reserve(list.size());
        for (const auto& entry : list) {
          entities.push_back(core::EntityId{instance->id(),
                                            static_cast<std::uint32_t>(entry.at(0).as_integer()),
                                            static_cast<std::uint32_t>(entry.at(1).as_integer())});
        }
        const auto marked = guests.admin_mark_audit_undone(actor, audit_id);
        if (!marked.committed) {
          if (marked.error == "admin-required") return error(403, marked.error);
          if (marked.error == "unknown-audit") return error(404, marked.error);
          if (marked.error == "already-undone") return error(409, marked.error);
          return error(400, marked.error);
        }
        const auto despawned = instance->despawn_mobs(entities);
        return {200, "{\"undone\":true,\"action\":\"spawn\",\"despawned\":" +
                         std::to_string(despawned) + ",\"requested\":" +
                         std::to_string(entities.size()) + "}"};
      } catch (const core::JsonError&) {
        return error(400, "not-undoable");
      }
    }
    const auto undone = guests.admin_undo_audit(actor, audit_id, sessions.unix_seconds());
    if (!undone.committed) {
      if (undone.error == "admin-required") return error(403, undone.error);
      if (undone.error == "unknown-audit" || undone.error == "unknown-user") {
        return error(404, undone.error);
      }
      if (undone.error == "already-undone") return error(409, undone.error);
      return error(400, undone.error);
    }
    for (const auto& token : undone.affected_tokens) {
      if (undone.ban_changed) {
        sessions.refresh_admin_ban(token);
      } else if (undone.hel_changed) {
        sessions.refresh_admin_hel(token);
      } else {
        sessions.refresh_admin_profile(token);
      }
    }
    return {200, "{\"undone\":true,\"action\":" + core::quote_json(undone.action) +
                     ",\"restoredAccounts\":" + std::to_string(undone.restored_accounts) + "}"};
  }
  if (auto failure = validate_json_body(body, content_type, 131072)) {
    return *failure;
  }
  try {
    const auto input = core::parse_json(body);
    if (refresh_shop) {
      const auto result =
          guests.admin_refresh_shop(actor, catalog.shop_rules(), sessions.unix_seconds());
      if (result.committed) {
        sessions.invalidate_shop_projection();
        sessions.refresh_shop_projection(catalog);
      }
      return mutation_result(result);
    }
    if (broadcast_grant) {
      const auto& scope = input.at("scope").as_string();
      if (scope != "all" && scope != "online") {
        return error(400, "invalid-request");
      }
      std::optional<std::size_t> random_count;
      if (const auto* raw_random = input.find("randomCount")) {
        if (!raw_random->is_null()) {
          const auto value = raw_random->as_integer();
          if (value < 1 || value > 100000) {
            return error(400, "invalid-random-count");
          }
          random_count = static_cast<std::size_t>(value);
        }
      }
      bool exclude_banned = false;
      if (const auto* raw_exclude = input.find("excludeBanned")) {
        exclude_banned = raw_exclude->as_bool();
      }
      std::vector<store::InventoryEntry> items;
      if (const auto* raw_items = input.find("items")) {
        items = inventory_of(*raw_items, catalog);
        if (items.size() > 100 ||
            std::any_of(items.begin(), items.end(), [](const auto& item) { return item.count <= 0; })) {
          return error(400, "invalid-profile");
        }
      }
      std::uint32_t add_stars = 0;
      if (const auto* raw_stars = input.find("stars")) {
        const auto value = raw_stars->as_integer();
        if (value < 0 || value > std::numeric_limits<std::uint32_t>::max()) {
          return error(400, "invalid-stars");
        }
        add_stars = static_cast<std::uint32_t>(value);
      }
      std::string note;
      if (const auto* raw_note = input.find("note")) {
        note = raw_note->as_string();
        if (!valid_audit_note(note)) return error(400, "invalid-request");
      }
      if (items.empty() && add_stars == 0) {
        return error(400, "empty-update");
      }
      std::optional<std::vector<std::string>> targets;
      if (scope == "online") {
        targets = sessions.online_identities();
      }
      const std::string scope_label =
          random_count
              ? ((scope == "online" ? "在线随机 " : "全服随机 ") + std::to_string(*random_count) + " 人")
              : (scope == "online" ? "在线玩家" : "全部玩家");
      std::string reward_text;
      std::vector<std::string> parts;
      for (std::size_t i = 0; i < std::min<std::size_t>(items.size(), 3); ++i) {
        const auto kind = world::petal_from_client(items[i].type);
        const auto* def = kind ? catalog.find_petal(*kind) : nullptr;
        parts.push_back(std::string(rarity_label(items[i].rarity)) + " " +
                        (def ? def->name : "#" + std::to_string(items[i].type)) + " ×" +
                        std::to_string(items[i].count));
      }
      if (items.size() > 3) {
        parts.push_back("等共 " + std::to_string(items.size()) + " 项花瓣");
      }
      if (add_stars > 0) {
        parts.push_back("+" + std::to_string(add_stars) + " Stars");
      }
      for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i) reward_text += "、";
        reward_text += parts[i];
      }
      std::string summary =
          (random_count ? "随机发放（" : "全服发放（") + scope_label +
          (exclude_banned ? "·不含封禁" : "") + "）：" + reward_text;
      if (!note.empty()) {
        summary += " · " + note;
      }
      const auto result = guests.admin_broadcast_grant(
          actor, items, add_stars, targets, summary, scope_label, random_count, exclude_banned,
          sessions.unix_seconds());
      if (!result.committed) {
        return mutation_result({false, result.error});
      }
      const std::string winner_notice =
          random_count ? "[ADMIN] 恭喜你被随机抽中，获得 " + reward_text + "！" : std::string{};
      for (const auto& token : result.affected_tokens) {
        sessions.refresh_admin_profile(token);
        if (random_count) {
          sessions.notify_admin_message(token, winner_notice);
        }
      }
      std::string response = "{\"saved\":true,\"scope\":" + core::quote_json(scope) +
                             ",\"affectedAccounts\":" + std::to_string(result.affected_accounts) +
                             ",\"updatedEntries\":" + std::to_string(result.updated_entries) +
                             ",\"auditId\":" + std::to_string(result.audit_id);
      if (random_count) {
        response += ",\"randomCount\":" + std::to_string(*random_count) + ",\"recipients\":[";
        for (std::size_t i = 0; i < result.recipients.size(); ++i) {
          if (i) response += ',';
          response += "{\"id\":" + core::quote_json(result.recipients[i].id) +
                      ",\"name\":" + core::quote_json(result.recipients[i].name) + "}";
        }
        response += ']';
      }
      return {200, response + "}"};
    }
    if (spawn) {
      const auto& map_id = input.at("map").as_string();
      const auto& revision = input.at("revision").as_string();
      const auto kind = world::mob_from_client(input.at("type").as_integer());
      const auto rarity = world::rarity_from_client(input.at("rarity").as_integer());
      const auto count = input.at("count").as_integer();
      const core::Vec2 position{input.at("x").as_number(), input.at("y").as_number()};
      const auto* definition = kind ? catalog.find_mob(*kind) : nullptr;
      if (map_id.empty() || map_id.size() > 128 || !definition || !rarity ||
          definition->role == world::MobRole::segment || !definition->rarities[*rarity] ||
          count < 1 || count > 100 || !position.finite()) {
        return error(400, "invalid-spawn");
      }
      auto* instance = admin_world(sessions, map_id);
      if (!instance) return error(404, "unknown-map");
      if (revision != map_revision(*instance) || instance->pyramid_changing()) {
        return error(409, "map-changed");
      }
      const double clearance =
          world::radius_for_rarity(definition->simulation_radius_max, *rarity);
      if (instance->map().mob_blocked(position, clearance) ||
          !instance->map().reachable(position, world::GardenMap::mob_wall_radius(clearance))) {
        return error(400, "invalid-spawn-point");
      }
      const auto batch = instance->spawn_mobs_at_tracked(*kind, *rarity, position, count);
      if (batch.positions.empty()) return error(409, "spawn-capacity");
      const auto current_rev = map_revision(*instance);
      std::string undo_payload = "{\"kind\":\"spawn\",\"map\":" + core::quote_json(map_id) +
                                 ",\"revision\":" + core::quote_json(current_rev) +
                                 ",\"entities\":[";
      for (std::size_t i = 0; i < batch.entities.size(); ++i) {
        if (i) undo_payload += ',';
        undo_payload += '[' + std::to_string(batch.entities[i].slot) + ',' +
                        std::to_string(batch.entities[i].generation) + ']';
      }
      undo_payload += "]}";
      const std::string summary =
          "在 " + map_id + " 生成 " + std::to_string(batch.positions.size()) + " 只 " +
          std::string(rarity_label(world::client_rarity(*rarity))) + " " + definition->name +
          "（" + std::to_string(std::llround(position.x)) + ", " +
          std::to_string(std::llround(position.y)) + "）";
      const auto audit = guests.admin_record_audit(actor, "spawn", summary, map_id, map_id, true,
                                                   undo_payload);
      std::string result = "{\"spawned\":" + std::to_string(batch.positions.size()) +
                           ",\"requested\":" + std::to_string(count) +
                           ",\"map\":" + core::quote_json(map_id) +
                           ",\"revision\":" + core::quote_json(current_rev) +
                           ",\"auditId\":" + std::to_string(audit.audit_id) +
                           ",\"positions\":[";
      for (const auto point : batch.positions) {
        if (result.back() != '[') result += ',';
        result += point_json(point);
      }
      return {200, result + "]}"};
    }
    if (notice) {
      const auto& message = input.at("message").as_string();
      const auto& color = input.at("color").as_string();
      if (color.size() != 7 || color.front() != '#') {
        return error(400, "invalid-color");
      }
      std::uint32_t rgb{};
      const auto [end, ec] =
          std::from_chars(color.data() + 1, color.data() + color.size(), rgb, 16);
      if (ec != std::errc{} || end != color.data() + color.size()) {
        return error(400, "invalid-color");
      }
      try {
        const auto recipients = sessions.broadcast_notice(
            message, {static_cast<std::uint8_t>(rgb >> 16), static_cast<std::uint8_t>(rgb >> 8),
                      static_cast<std::uint8_t>(rgb)});
        const std::string preview = truncate_utf8(message, 80);
        const std::string summary =
            "发送系统通知（" + std::to_string(recipients) + " 人在线）：" + preview;
        guests.admin_record_audit(actor, "notice", summary, color, "系统通知", false, "");
        return {200, "{\"recipients\":" + std::to_string(recipients) + "}"};
      } catch (const std::invalid_argument&) {
        return error(400, "invalid-notice");
      }
    }
    if (release_hel) {
      auto id = route.substr(user_prefix.size());
      id.remove_suffix(release_hel_suffix.size());
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) {
        return error(404, "unknown-user");
      }
      bool move_to_garden = true;
      if (const auto* value = input.find("moveToGarden")) {
        move_to_garden = value->as_bool();
      }
      const auto current_map = sessions.online_map(*account);
      const bool in_hel = current_map && *current_map == "hel";
      const auto result = guests.admin_release_hel(actor, *account, move_to_garden,
                                                   sessions.unix_seconds(), in_hel);
      if (!result.committed) {
        return mutation_result(result);
      }
      const bool moved = sessions.release_admin_hel(*account, move_to_garden);
      return {200, "{\"saved\":true,\"auditId\":" + std::to_string(result.audit_id) +
                       ",\"movedToGarden\":" + (moved ? "true" : "false") + "}"};
    }
    if (bulk_grant) {
      const bool ignore_version =
          input.find("ignoreVersion") != nullptr && input.at("ignoreVersion").as_bool();
      std::optional<std::uint64_t> version;
      if (!ignore_version) version = version_of(input);
      auto id = route.substr(user_prefix.size());
      id.remove_suffix(bulk_suffix.size());
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) {
        return error(404, "unknown-user");
      }
      const auto& mode_name = input.at("mode").as_string();
      store::BulkGrantMode mode;
      if (mode_name == "set") {
        mode = store::BulkGrantMode::set;
      } else if (mode_name == "min") {
        mode = store::BulkGrantMode::min;
      } else if (mode_name == "add") {
        mode = store::BulkGrantMode::add;
      } else {
        return error(400, "invalid-request");
      }
      const auto rarity_min = input.at("rarityMin").as_integer();
      const auto rarity_max = input.at("rarityMax").as_integer();
      const auto count = input.at("count").as_integer();
      if (rarity_min < 0 || rarity_max > 9 || rarity_min > rarity_max || count < 0 ||
          count > std::numeric_limits<std::uint32_t>::max()) {
        return error(400, "invalid-profile");
      }
      std::vector<const world::PetalDefinition*> selected_petals;
      if (const auto* types = input.find("types")) {
        if (!types->is_array() || types->items().empty() ||
            types->size() > world::petal_registry.size()) {
          return error(400, "invalid-profile");
        }
        std::set<std::uint32_t> seen;
        for (const auto& entry : types->items()) {
          const auto raw_type = entry.as_integer();
          const auto kind = world::petal_from_client(raw_type);
          const auto* definition = kind ? catalog.find_petal(*kind) : nullptr;
          if (!definition || !seen.insert(static_cast<std::uint32_t>(raw_type)).second) {
            return error(400, "invalid-profile");
          }
          selected_petals.push_back(definition);
        }
      } else {
        selected_petals.reserve(catalog.petals().size());
        for (const auto& definition : catalog.petals()) {
          selected_petals.push_back(&definition);
        }
      }
      std::vector<store::InventoryEntry> items;
      items.reserve(selected_petals.size() * static_cast<std::size_t>(rarity_max - rarity_min + 1));
      const bool clearing = mode == store::BulkGrantMode::set && count == 0;
      for (const auto* definition : selected_petals) {
        const auto type_id = world::client_petal(definition->kind);
        for (int r = static_cast<int>(rarity_min); r <= static_cast<int>(rarity_max); ++r) {
          if (!clearing && !definition->rarities[static_cast<world::Rarity>(r)]) continue;
          items.push_back({type_id, r, count});
        }
      }
      std::optional<std::uint32_t> level;
      if (const auto* value = input.find("level")) {
        const auto number = value->as_integer();
        if (number < 1 ||
            number > static_cast<std::int64_t>(core::level_experience_thresholds.size())) {
          return error(400, "invalid-level");
        }
        level = static_cast<std::uint32_t>(number);
      }
      std::optional<std::uint32_t> stars;
      if (const auto* value = input.find("stars")) {
        const auto number = value->as_integer();
        if (number < 0 || number > std::numeric_limits<std::uint32_t>::max()) {
          return error(400, "invalid-stars");
        }
        stars = static_cast<std::uint32_t>(number);
      }
      if (items.empty() && !level && !stars) {
        return error(400, "empty-update");
      }
      const auto result =
          guests.admin_bulk_grant_user(actor, *account, version, items, mode, level, stars);
      if (!result.committed) {
        return mutation_result({false, result.error});
      }
      if (result.updated > 0 || level || stars) {
        sessions.refresh_admin_profile(*account);
      }
      return {200, "{\"saved\":true,\"updated\":" + std::to_string(result.updated) +
                       ",\"version\":" + core::quote_json(std::to_string(result.version)) +
                       ",\"auditId\":" + std::to_string(result.audit_id) + "}"};
    }
    if (route == "/world/admin/unique" && method == "PATCH") {
      const auto version = version_of(input);
      const auto result = guests.admin_update_unique(
          actor, input.at("type").as_integer(), version, input.at("readyAtMs").as_integer(),
          input.at("remainingSeconds").as_integer(), sessions.unix_seconds());
      if (result.committed) sessions.invalidate_forge_projection();
      return mutation_result(result);
    }
    if (route == "/world/admin/settings" && method == "PUT") {
      const auto version = version_of(input);
      const auto* pool = input.find("bugRewardPool");
      const auto* squad_limit = input.find("squadLevelLimit");
      const auto* initial_level = input.find("initialLevel");
      const auto* daily_login_stars = input.find("dailyLoginStars");
      std::optional<store::ShopSettings> shop;
      if (input.find("shopRarityCounts") || input.find("shopRefreshSeconds")) {
        const auto& counts = input.at("shopRarityCounts");
        if (!counts.is_array() || counts.size() != 4) {
          return error(400, "invalid-shop-settings");
        }
        shop.emplace();
        for (std::size_t i = 0; i < shop->rarity_counts.size(); ++i) {
          shop->rarity_counts[i] = counts.at(i).as_integer();
        }
        shop->refresh_seconds = input.at("shopRefreshSeconds").as_integer();
      }
      const auto* cancel_mark_confinement = input.find("cancelMarkConfinement");
      const auto* super_seconds = input.find("superSpawnCooldownSeconds");
      const auto* area_per_mob = input.find("areaPerMob");
      std::optional<std::map<std::string, std::uint32_t>> area_overrides;
      if (const auto* list = input.find("areaPerMobOverrides")) {
        const auto maps = spawn_setting_maps(sessions);
        if (!list->is_array() || list->size() > maps.size()) return error(400, "invalid-area-per-mob");
        area_overrides.emplace();
        for (const auto& item : list->items()) {
          const auto& map = item.at("map").as_string();
          const auto area = item.at("areaPerMob").as_integer();
          if (!maps.contains(map) || area < 1 || area > std::numeric_limits<std::uint32_t>::max() ||
              !area_overrides->emplace(map, static_cast<std::uint32_t>(area)).second) {
            return error(400, "invalid-area-per-mob");
          }
        }
      }
      std::optional<std::map<std::uint32_t, std::uint32_t>> overrides;
      if (const auto* list = input.find("superSpawnCooldowns")) {
        if (!list->is_array() || list->size() > world::mob_registry.size()) {
          return error(400, "invalid-super-spawn-cooldown");
        }
        overrides.emplace();
        for (const auto& item : list->items()) {
          const auto kind = world::mob_from_client(item.at("type").as_integer());
          const auto seconds = item.at("seconds").as_integer();
          const auto* mob = kind ? catalog.find_mob(*kind) : nullptr;
          if (!mob || !supports_super_cooldown(*mob) || seconds < 0 ||
              seconds > std::numeric_limits<std::uint32_t>::max() ||
              !overrides->emplace(world::client_mob(*kind), static_cast<std::uint32_t>(seconds)).second) {
            return error(400, "invalid-super-spawn-cooldown");
          }
        }
      }
      std::optional<store::ForgeCooldown> cooldown;
      std::optional<std::map<std::uint32_t, std::uint32_t>> fixed_cooldowns;
      if (const auto* list = input.find("uniqueFixedCooldowns")) {
        if (!list->is_array() || list->size() > world::petal_registry.size())
          return error(400, "invalid-forge-cooldown");
        fixed_cooldowns.emplace();
        for (const auto& item : list->items()) {
          const auto raw_type = item.at("type").as_integer();
          const auto seconds = item.at("seconds").as_integer();
          const auto kind = raw_type >= 1 && raw_type <= 118
                                ? world::petal_from_client(static_cast<std::uint32_t>(raw_type))
                                : std::nullopt;
          const auto* definition = kind ? catalog.find_petal(*kind) : nullptr;
          if (!definition || !definition->rarities[world::Rarity::unique] ||
              !core::forgeable_petal(static_cast<std::uint32_t>(raw_type)) || seconds < 0 ||
              seconds > std::numeric_limits<std::uint32_t>::max() ||
              !fixed_cooldowns->emplace(static_cast<std::uint32_t>(raw_type),
                                         static_cast<std::uint32_t>(seconds)).second)
            return error(400, "invalid-forge-cooldown");
        }
      }
      if (input.find("forgeMinSeconds") || input.find("forgeMaxSeconds")) {
        cooldown = {input.at("forgeMinSeconds").as_integer(), input.at("forgeMaxSeconds").as_integer()};
      }
      const auto result = guests.admin_update_settings(
          actor, version, input.at("allowGuests").as_bool(),
          input.at("baseDropMultiplier").as_integer(),
          pool ? std::optional(inventory_of(*pool, catalog)) : std::nullopt,
          squad_limit ? std::optional(squad_limit->as_integer()) : std::nullopt,
          initial_level ? std::optional(initial_level->as_integer()) : std::nullopt, cooldown,
          super_seconds ? std::optional(super_seconds->as_integer()) : std::nullopt, overrides,
          area_per_mob ? std::optional(area_per_mob->as_integer()) : std::nullopt, area_overrides,
          daily_login_stars ? std::optional(daily_login_stars->as_integer()) : std::nullopt,
          cancel_mark_confinement ? std::optional(cancel_mark_confinement->as_bool())
                                  : std::nullopt,
          fixed_cooldowns, shop);
      if (result.committed && (super_seconds || overrides)) sessions.reload_super_spawn_cooldowns();
      if (result.committed && (area_per_mob || area_overrides)) sessions.reload_spawn_area_settings();
      if (result.committed && cancel_mark_confinement) sessions.configure_marks();
      if (result.committed && shop) {
        sessions.invalidate_shop_projection();
      }
      return mutation_result(result);
    }
    if (route == "/world/admin/starter-grant" && method == "PUT") {
      const auto version = version_of(input);
      return mutation_result(guests.admin_update_starter(
          actor, version, inventory_of(input.at("inventory"), catalog)));
    }
    constexpr std::string_view prefix = "/world/admin/users/";
    if (route.starts_with(prefix) && method == "PATCH") {
      const bool ban = route.ends_with("/ban");
      auto id = route.substr(prefix.size());
      if (ban) id.remove_suffix(4);
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) {
        return error(404, "unknown-user");
      }
      if (ban) {
        const auto version = version_of(input);
        const auto& duration = input.at("durationSeconds");
        const auto result = guests.admin_ban_user(actor, *account, version,
            duration.is_null() ? std::nullopt : std::optional(duration.as_integer()),
            sessions.unix_seconds());
        if (result.committed) sessions.refresh_admin_ban(*account);
        return mutation_result(result);
      }
      std::optional<std::uint32_t> level;
      if (const auto* value = input.find("level")) {
        const auto number = value->as_integer();
        if (number < 1 ||
            number > static_cast<std::int64_t>(core::level_experience_thresholds.size())) {
          return error(400, "invalid-level");
        }
        level = static_cast<std::uint32_t>(number);
      }
      std::optional<std::uint32_t> stars;
      if (const auto* value = input.find("stars")) {
        const auto number = value->as_integer();
        if (number < 0 || number > std::numeric_limits<std::uint32_t>::max()) {
          return error(400, "invalid-stars");
        }
        stars = static_cast<std::uint32_t>(number);
      }
      const bool merge = input.find("merge") != nullptr && input.at("merge").as_bool();
      if (merge) {
        std::optional<std::int64_t> add_stars;
        if (const auto* value = input.find("addStars")) {
          constexpr auto max_u32 =
              static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
          const auto number = value->as_integer();
          if (stars || number == 0 || number < -max_u32 || number > max_u32) {
            return error(400, "invalid-stars");
          }
          add_stars = number;
        }
        std::vector<store::InventoryDelta> deltas;
        if (const auto* value = input.find("inventoryDeltas")) {
          deltas = inventory_deltas_of(*value, catalog);
        }
        if (!level && !stars && !add_stars && deltas.empty()) {
          return error(400, "empty-update");
        }
        const auto result =
            guests.admin_merge_user(actor, *account, deltas, level, stars, add_stars);
        if (!result.committed) {
          return mutation_result(result);
        }
        sessions.refresh_admin_profile(*account);
        if (add_stars && *add_stars > 0 && deltas.empty() && !level) {
          sessions.notify_admin_message(
              *account, "[ADMIN] 管理员向你发放了 " + std::to_string(*add_stars) + " Stars！");
        }
        return {200, "{\"saved\":true,\"auditId\":" + std::to_string(result.audit_id) + "}"};
      }
      const auto version = version_of(input);
      std::vector<store::InventoryEntry> inventory;
      if (const auto* value = input.find("inventory")) {
        inventory = inventory_of(*value, catalog);
      }
      if (!level && !stars && inventory.empty()) {
        return error(400, "empty-update");
      }
      const auto result = guests.admin_update_user(actor, *account, version, inventory, level, stars);
      if (result.committed) {
        sessions.refresh_admin_profile(*account);
      }
      return mutation_result(result);
    }
    return error(404, "unknown-route");
  } catch (const core::JsonError&) {
    return error(400, "invalid-request");
  }
}

}  // namespace florr::net
