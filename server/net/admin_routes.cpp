#include "net/admin_routes.hpp"

#include "app/world_router.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/npc_rules.hpp"
#include "world/rarity_radius.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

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

std::string percent_decode(std::string_view raw) {
  std::string out;
  out.reserve(raw.size());
  auto hex = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
  };
  for (std::size_t i = 0; i < raw.size(); ++i) {
    if (raw[i] == '+') {
      out.push_back(' ');
    } else if (raw[i] == '%' && i + 2 < raw.size()) {
      const int hi = hex(raw[i + 1]);
      const int lo = hex(raw[i + 2]);
      if (hi >= 0 && lo >= 0) {
        out.push_back(static_cast<char>((hi << 4) | lo));
        i += 2;
        continue;
      }
      out.push_back('%');
    } else {
      out.push_back(raw[i]);
    }
  }
  return out;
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

std::string cached_public_account_id(const std::string& account) {
  static std::mutex mutex;
  static std::unordered_map<std::string, std::string> cache;
  {
    std::lock_guard lock(mutex);
    if (const auto it = cache.find(account); it != cache.end()) {
      return it->second;
    }
  }
  auto hashed = store::public_account_id(account);
  std::lock_guard lock(mutex);
  if (cache.size() >= 200000) cache.clear();
  cache.emplace(account, hashed);
  return hashed;
}

std::string user_json(const store::AdminUser& user, const app::Sessions& sessions,
                      const core::Progression& progression) {
  const auto now = sessions.unix_seconds();
  const auto map = sessions.online_map(user.account);
  const bool playing = map && sessions.online_playing(user.account);
  const auto ip = map ? sessions.online_ip(user.account) : std::string{};
  const auto spam = sessions.chat_spam_summary(user.account);
  const bool banned = user.ban_until > now;
  const bool permanent = user.ban_until == std::numeric_limits<std::int64_t>::max();
  const bool hel_confined = user.hel_until > now;
  return "{\"id\":" + core::quote_json(cached_public_account_id(user.account)) +
         ",\"name\":" + core::quote_json(user.name) +
         ",\"createdAt\":" + core::quote_json(user.created_at) +
         ",\"isAdmin\":" + (user.administrator ? "true" : "false") +
         ",\"hasGameplay\":" + (user.has_gameplay ? "true" : "false") +
         ",\"chatMessages\":" + std::to_string(spam.chat_messages) +
         ",\"chatSpamHits\":" + std::to_string(spam.chat_spam_hits) +
         ",\"peakSocialRate\":" + std::to_string(spam.peak_social_rate) +
         ",\"ban\":" + (banned ? std::string("{\"permanent\":") +
             (permanent ? "true" : "false") + ",\"expiresAt\":" +
             (permanent ? "null" : std::to_string(user.ban_until)) + "}" : "null") +
         ",\"banVersion\":" + core::quote_json(std::to_string(user.ban_version)) +
         ",\"helUntil\":" +
         (hel_confined ? std::to_string(static_cast<std::int64_t>(std::ceil(user.hel_until)))
                       : "null") +
         ",\"online\":" + (map ? "true" : "false") +
         ",\"playing\":" + (playing ? "true" : "false") +
         ",\"ip\":" + core::quote_json(ip) +
         ",\"map\":" + core::quote_json(map ? *map : user.map_id) + ",\"guild\":" +
         (user.guild_id.empty() ? "null"
                                : "{\"id\":" + core::quote_json(user.guild_id) +
                                      ",\"name\":" + core::quote_json(user.guild_name) +
                                      ",\"tag\":" + core::quote_json(user.guild_tag) + "}") +
         ",\"level\":" + std::to_string(progression.level(user.experience)) +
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

std::string map_rare_mobs_json(const world::WorldInstance& instance,
                               const world::WorldCatalog& catalog) {
  std::string result = "[";
  for (const auto& mob : instance.rare_mobs()) {
    if (result.back() != '[') result += ',';
    result += "{\"id\":\"" + std::to_string(mob.id.slot) + ":" +
              std::to_string(mob.id.generation) +
              "\",\"type\":" + std::to_string(world::client_mob(mob.kind)) +
              ",\"name\":" + core::quote_json(catalog.mob(mob.kind).name) +
              ",\"rarity\":" + std::to_string(world::client_rarity(mob.rarity)) +
              ",\"position\":" + point_json(mob.position) + "}";
  }
  return result + "]";
}

std::string map_json(std::string_view id, const world::WorldInstance& instance,
                     const app::Sessions& sessions, const world::WorldCatalog& catalog) {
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
  return result + "],\"players\":" + map_players_json(instance, sessions) +
         ",\"rareMobs\":" + map_rare_mobs_json(instance, catalog) + "}";
}

std::string map_spawn_areas_json(std::string_view id, const world::WorldInstance& instance,
                                 const store::WorldSettings& settings,
                                 const world::WorldCatalog& catalog) {
  const auto statuses = instance.spawn_area_status();
  const auto& overrides = settings.gameplay_tuning.spawn_zone_overrides;
  std::size_t total_cap = 0;
  std::size_t total_default_cap = 0;
  std::size_t total_pop = 0;
  std::size_t override_count = 0;
  std::string areas = "[";
  areas.reserve(statuses.size() * 256);
  for (std::size_t i = 0; i < statuses.size(); ++i) {
    const auto& st = statuses[i];
    const auto* area = instance.spawn_area_at(i);
    if (!area) continue;
    total_cap += st.capacity;
    total_default_cap += st.default_capacity;
    total_pop += st.population;
    const auto ov = overrides.find(st.id);
    const bool has_ov = ov != overrides.end() && !ov->second.empty();
    if (has_ov) ++override_count;
    if (areas.size() > 1) areas += ',';
    const double cx = (area->bounds.min_x + area->bounds.max_x) * 0.5;
    const double cy = (area->bounds.min_y + area->bounds.max_y) * 0.5;
    areas += "{\"id\":" + core::quote_json(st.id) + ",\"difficulty\":";
    append_coordinate(areas, area->difficulty);
    areas += ",\"effectiveDifficulty\":";
    append_coordinate(areas, st.effective_difficulty);
    areas += ",\"density\":";
    append_coordinate(areas, area->density);
    areas += ",\"area\":";
    append_coordinate(areas, area->area);
    areas += ",\"extraSpawnDelay\":";
    append_coordinate(areas, area->extra_spawn_delay);
    areas += ",\"effectiveExtraSpawnDelay\":";
    append_coordinate(areas, st.effective_extra_spawn_delay);
    areas += ",\"defaultCapacity\":" + std::to_string(st.default_capacity) +
             ",\"capacity\":" + std::to_string(st.capacity) +
             ",\"population\":" + std::to_string(st.population) +
             ",\"blockedAttempts\":" + std::to_string(st.blocked_attempts) +
             ",\"pointSpawn\":" + (area->point_spawn ? "true" : "false") +
             ",\"bounds\":{\"minX\":";
    append_coordinate(areas, area->bounds.min_x);
    areas += ",\"minY\":";
    append_coordinate(areas, area->bounds.min_y);
    areas += ",\"maxX\":";
    append_coordinate(areas, area->bounds.max_x);
    areas += ",\"maxY\":";
    append_coordinate(areas, area->bounds.max_y);
    areas += "},\"center\":[";
    append_coordinate(areas, cx);
    areas += ',';
    append_coordinate(areas, cy);
    areas += "],\"points\":[";
    const std::size_t step = area->points.size() > 64 ? (area->points.size() + 63) / 64 : 1;
    bool first_pt = true;
    for (std::size_t p = 0; p < area->points.size(); p += step) {
      if (!first_pt) areas += ',';
      first_pt = false;
      areas += '[';
      append_coordinate(areas, area->points[p].x);
      areas += ',';
      append_coordinate(areas, area->points[p].y);
      areas += ']';
    }
    areas += "],\"mobs\":[";
    bool first_mob = true;
    std::set<std::string> seen_sids;
    for (const auto& m : area->mobs) {
      seen_sids.insert(m.source_sid);
      if (!first_mob) areas += ',';
      first_mob = false;
      std::string display_name = m.source_sid;
      if (m.kind != world::Mob::none) {
        if (const auto* def = catalog.find_mob(m.kind)) display_name = def->name;
      } else if (m.map_object != world::MapObjectKind::none) {
        display_name = std::string(world::map_object_definition(m.map_object).name);
      }
      double eff_weight = m.weight;
      bool weight_overridden = false;
      if (has_ov) {
        if (const auto wit = ov->second.mob_weights.find(m.source_sid);
            wit != ov->second.mob_weights.end()) {
          eff_weight = wit->second;
          weight_overridden = true;
        }
      }
      areas += "{\"sid\":" + core::quote_json(m.source_sid) +
               ",\"name\":" + core::quote_json(display_name) + ",\"weight\":";
      append_coordinate(areas, eff_weight);
      areas += ",\"defaultWeight\":";
      append_coordinate(areas, m.weight);
      areas += ",\"overridden\":" + std::string(weight_overridden ? "true" : "false") +
               ",\"added\":false}";
    }
    if (has_ov) {
      for (const auto& [sid, weight] : ov->second.mob_weights) {
        if (seen_sids.contains(sid) || weight <= 0.0) continue;
        const auto kind = world::mob_from_sid(sid);
        if (!kind || *kind == world::Mob::none) continue;
        const auto* def = catalog.find_mob(*kind);
        if (!def) continue;
        if (!first_mob) areas += ',';
        first_mob = false;
        areas += "{\"sid\":" + core::quote_json(sid) +
                 ",\"name\":" + core::quote_json(def->name) + ",\"weight\":";
        append_coordinate(areas, weight);
        areas += ",\"defaultWeight\":0,\"overridden\":true,\"added\":true}";
      }
    }
    areas += "],\"override\":";
    areas += has_ov ? core::GameplayTuning::zone_override_json(ov->second) : "null";
    areas += '}';
  }
  areas += ']';
  return "{\"map\":" + core::quote_json(id) +
         ",\"revision\":" + core::quote_json(map_revision(instance)) +
         ",\"settingsVersion\":" + core::quote_json(std::to_string(settings.version)) +
         ",\"areaPerMob\":" + std::to_string(settings.area_per_mob) +
         ",\"mapAreaPerMob\":" + std::to_string(instance.effective_area_per_mob()) +
         ",\"totalCapacity\":" + std::to_string(total_cap) +
         ",\"totalDefaultCapacity\":" + std::to_string(total_default_cap) +
         ",\"totalPopulation\":" + std::to_string(total_pop) +
         ",\"overrideCount\":" + std::to_string(override_count) +
         ",\"areas\":" + areas + "}";
}

std::string server_status_json(const app::ServerRuntimeStatus& status) {
  const auto mode_name = [](app::ScheduledLifecycle::Mode mode) -> std::string_view {
    switch (mode) {
      case app::ScheduledLifecycle::Mode::restart: return "restart";
      case app::ScheduledLifecycle::Mode::shutdown: return "shutdown";
      case app::ScheduledLifecycle::Mode::none: return "none";
    }
    return "none";
  };
  std::string result =
      "{\"uptimeSeconds\":" + std::to_string(status.uptime_seconds) +
      ",\"activeConnections\":" + std::to_string(status.active_connections) +
      ",\"onlinePlayers\":" + std::to_string(status.online_players) +
      ",\"activeWorlds\":" + std::to_string(status.active_worlds) +
      ",\"totalMobs\":" + std::to_string(status.total_mobs) +
      ",\"totalDrops\":" + std::to_string(status.total_drops) + ",\"scheduled\":";
  if (status.scheduled.mode == app::ScheduledLifecycle::Mode::none) {
    result += "null";
  } else {
    result += "{\"mode\":" + core::quote_json(mode_name(status.scheduled.mode)) +
              ",\"executeAtUnix\":" + std::to_string(status.scheduled.execute_at_unix) +
              ",\"remainingSeconds\":" + std::to_string(status.scheduled.remaining_seconds) +
              ",\"reason\":" + core::quote_json(status.scheduled.reason) +
              ",\"requestedBy\":" + core::quote_json(status.scheduled.requested_by) + "}";
  }
  result += ",\"maps\":[";
  for (std::size_t i = 0; i < status.maps.size(); ++i) {
    if (i) result += ',';
    const auto& map = status.maps[i];
    result += "{\"id\":" + core::quote_json(map.id) +
              ",\"loaded\":" + (map.loaded ? "true" : "false") +
              ",\"tick\":" + std::to_string(map.tick) +
              ",\"players\":" + std::to_string(map.players) +
              ",\"mobs\":" + std::to_string(map.mobs) +
              ",\"rareMobs\":" + std::to_string(map.rare_mobs) +
              ",\"drops\":" + std::to_string(map.drops) +
              ",\"entities\":" + std::to_string(map.entities) +
              ",\"pyramidChanging\":" + (map.pyramid_changing ? "true" : "false") + "}";
  }
  return result + "]}";
}

std::string format_shop_number(double value) {
  std::ostringstream out;
  out << std::setprecision(9) << value;
  return out.str();
}

bool shop_rules_satisfy_counts(const core::ShopRules& rules, const store::ShopSettings& shop) {
  std::int64_t total = 0;
  for (const auto count : shop.rarity_counts) {
    if (count < 0) return true;  // Let admin_update_settings report invalid-shop-settings.
    total += count;
  }
  if (total != 10) return true;  // Let admin_update_settings report invalid-shop-settings.
  for (std::size_t tier = 0; tier < shop.rarity_counts.size(); ++tier) {
    const auto required = shop.rarity_counts[tier];
    if (required <= 0) continue;
    std::int64_t available = 0;
    for (const auto& [type, petal] : rules) {
      (void)type;
      if (petal.prices[tier + 4] > 0 && petal.random_eligible[tier]) ++available;
    }
    if (available < required) return false;
  }
  return true;
}

std::string admin_shop_json(store::Guests& guests, const app::Sessions& sessions,
                            const world::WorldCatalog& catalog) {
  const auto cached_settings = guests.cached_world_settings();
  const auto& settings = *cached_settings.value;
  const auto& tuning = settings.gameplay_tuning;
  const auto rules_ptr = catalog.cached_effective_shop_rules(cached_settings.cache_id, tuning);
  const auto& rules = *rules_ptr;
  const double now = sessions.unix_seconds();
  const auto shop = guests.shop({}, rules, now);
  std::string out = "{\"settingsVersion\":" + core::quote_json(std::to_string(settings.version)) +
                    ",\"rotation\":" + std::to_string(shop.rotation) +
                    ",\"nextRefreshAt\":" + format_shop_number(shop.next_refresh_at) +
                    ",\"now\":" + format_shop_number(now) +
                    ",\"rarityBasePrices\":[";
  for (std::size_t i = 0; i < 4; ++i) {
    if (i) out += ',';
    out += std::to_string(tuning.shop_rarity_base_prices[4 + i]);
  }
  out += "],\"allRarityBasePrices\":[";
  for (std::size_t i = 0; i < tuning.shop_rarity_base_prices.size(); ++i) {
    if (i) out += ',';
    out += std::to_string(tuning.shop_rarity_base_prices[i]);
  }
  out += "],\"customPricedPetalsInRandomShop\":" +
         std::string(tuning.custom_priced_petals_in_random_shop ? "true" : "false") +
         ",\"petalMultipliers\":{";
  bool first_mult = true;
  for (const auto& [type, mult] : tuning.shop_petal_multipliers) {
    if (!first_mult) out += ',';
    first_mult = false;
    out += core::quote_json(std::to_string(type)) + ":" + format_shop_number(mult);
  }
  out += "},\"petalRarityPrices\":{";
  bool first_rp = true;
  for (const auto& [type, arr] : tuning.shop_petal_rarity_prices) {
    if (!first_rp) out += ',';
    first_rp = false;
    out += core::quote_json(std::to_string(type)) + ":[";
    for (std::size_t s = 0; s < arr.size(); ++s) {
      if (s) out += ',';
      out += arr[s] ? std::to_string(*arr[s]) : std::string("null");
    }
    out += ']';
  }
  out += "},\"offers\":[";
  for (std::size_t i = 0; i < shop.offers.size(); ++i) {
    if (i) out += ',';
    const auto& offer = shop.offers[i];
    const auto kind = world::petal_from_client(offer.type);
    const auto* def = kind ? catalog.find_petal(*kind) : nullptr;
    const auto price = store::shop_price(offer, rules);
    const store::ShopOffer undiscounted{offer.type, offer.rarity, 0};
    const auto base_price = store::shop_price(undiscounted, rules);
    const auto disc_pct = store::limits::shop_discount_percent(offer.discount);
    out += "{\"slot\":" + std::to_string(i) +
           ",\"type\":" + std::to_string(offer.type) +
           ",\"name\":" + core::quote_json(def ? def->name : ("#" + std::to_string(offer.type))) +
           ",\"rarity\":" + std::to_string(offer.rarity) +
           ",\"discount\":" + std::to_string(offer.discount) +
           ",\"discountPercent\":" + std::to_string(disc_pct) +
           ",\"basePrice\":" + std::to_string(base_price) +
           ",\"price\":" + std::to_string(price) +
           ",\"magic\":" + std::string(def && def->magic ? "true" : "false") + "}";
  }
  out += "],\"petals\":[";
  for (std::size_t idx = 0; idx < catalog.petals().size(); ++idx) {
    if (idx) out += ',';
    const auto& petal = catalog.petals()[idx];
    const auto type = world::client_petal(petal.kind);
    const auto custom = tuning.shop_petal_multipliers.find(type);
    const auto rp_it = tuning.shop_petal_rarity_prices.find(type);
    const auto rule_it = rules.find(type);
    std::array<bool, 4> native_shoppable{};
    std::array<bool, core::shop_rarity_count> existing{};
    bool running_shoppable{};
    const bool has_default_price = petal.premium_price.has_value() && *petal.premium_price > 0.0;
    for (int tier = 0; tier < static_cast<int>(core::shop_rarity_count); ++tier) {
      const auto& row = petal.rarities[static_cast<world::Rarity>(tier)];
      if (row && row->has_shoppable) running_shoppable = row->shoppable;
      if (row) {
        existing[static_cast<std::size_t>(tier)] = true;
        if (tier >= 4 && tier <= 7) {
          native_shoppable[static_cast<std::size_t>(tier - 4)] =
              running_shoppable && has_default_price;
        }
      }
    }
    const double eff_mult =
        custom != tuning.shop_petal_multipliers.end()
            ? static_cast<double>(static_cast<float>(custom->second))
            : static_cast<double>(static_cast<float>(petal.premium_price.value_or(0.0)));
    out += "{\"type\":" + std::to_string(type) +
           ",\"name\":" + core::quote_json(petal.name) +
           ",\"magic\":" + std::string(petal.magic ? "true" : "false") +
           ",\"defaultMultiplier\":" +
           (petal.premium_price ? format_shop_number(*petal.premium_price) : std::string("null")) +
           ",\"customMultiplier\":" +
           (custom != tuning.shop_petal_multipliers.end() ? format_shop_number(custom->second)
                                                          : std::string("null")) +
           ",\"customRarityPrices\":[";
    for (std::size_t s = 0; s < 4; ++s) {
      if (s) out += ',';
      if (rp_it != tuning.shop_petal_rarity_prices.end() && rp_it->second[4 + s].has_value()) {
        out += std::to_string(*rp_it->second[4 + s]);
      } else {
        out += "null";
      }
    }
    out += "],\"allCustomRarityPrices\":[";
    for (std::size_t r = 0; r < core::shop_rarity_count; ++r) {
      if (r) out += ',';
      if (rp_it != tuning.shop_petal_rarity_prices.end() && rp_it->second[r].has_value()) {
        out += std::to_string(*rp_it->second[r]);
      } else {
        out += "null";
      }
    }
    out += "],\"effectiveMultiplier\":" + format_shop_number(eff_mult) +
           ",\"existingRarities\":[";
    for (std::size_t s = 0; s < 4; ++s) {
      if (s) out += ',';
      out += existing[4 + s] ? "true" : "false";
    }
    out += "],\"allExistingRarities\":[";
    for (std::size_t r = 0; r < core::shop_rarity_count; ++r) {
      if (r) out += ',';
      out += existing[r] ? "true" : "false";
    }
    out += "],\"nativeShoppable\":[";
    for (std::size_t s = 0; s < 4; ++s) {
      if (s) out += ',';
      out += native_shoppable[s] ? "true" : "false";
    }
    out += "],\"prices\":[";
    for (std::size_t s = 0; s < 4; ++s) {
      if (s) out += ',';
      out += std::to_string(rule_it != rules.end() ? rule_it->second.prices[4 + s] : 0u);
    }
    out += "],\"allPrices\":[";
    for (std::size_t r = 0; r < core::shop_rarity_count; ++r) {
      if (r) out += ',';
      out += std::to_string(rule_it != rules.end() ? rule_it->second.prices[r] : 0u);
    }
    out += "],\"randomEligible\":[";
    for (std::size_t s = 0; s < 4; ++s) {
      if (s) out += ',';
      out += (rule_it != rules.end() && rule_it->second.random_eligible[s]) ? "true" : "false";
    }
    out += "]}";
  }
  const auto locked_groups = guests.admin_locked_shop_groups();
  std::size_t total_locked_accounts = 0;
  for (const auto& group : locked_groups) total_locked_accounts += group.account_count;
  out += "],\"totalLockedAccounts\":" + std::to_string(total_locked_accounts) +
         ",\"lockedGroups\":[";
  for (std::size_t g = 0; g < locked_groups.size(); ++g) {
    if (g) out += ',';
    const auto& group = locked_groups[g];
    out += "{\"signature\":" + core::quote_json(group.signature) +
           ",\"rotation\":" + std::to_string(group.rotation) +
           ",\"accountCount\":" + std::to_string(group.account_count) +
           ",\"halfOffCount\":" + std::to_string(group.half_off_count) +
           ",\"offers\":[";
    for (std::size_t i = 0; i < group.offers.size(); ++i) {
      if (i) out += ',';
      const auto& offer = group.offers[i];
      const auto kind = world::petal_from_client(offer.type);
      const auto* def = kind ? catalog.find_petal(*kind) : nullptr;
      const auto price = store::shop_price(offer, rules);
      const store::ShopOffer undiscounted{offer.type, offer.rarity, 0};
      const auto base_price = store::shop_price(undiscounted, rules);
      const auto disc_pct = store::limits::shop_discount_percent(offer.discount);
      out += "{\"slot\":" + std::to_string(i) +
             ",\"type\":" + std::to_string(offer.type) +
             ",\"name\":" + core::quote_json(def ? def->name : ("#" + std::to_string(offer.type))) +
             ",\"rarity\":" + std::to_string(offer.rarity) +
             ",\"discount\":" + std::to_string(offer.discount) +
             ",\"discountPercent\":" + std::to_string(disc_pct) +
             ",\"basePrice\":" + std::to_string(base_price) +
             ",\"price\":" + std::to_string(price) +
             ",\"magic\":" + std::string(def && def->magic ? "true" : "false") + "}";
    }
    out += "],\"sampleNames\":[";
    for (std::size_t i = 0; i < group.sample_names.size(); ++i) {
      if (i) out += ',';
      out += core::quote_json(group.sample_names[i]);
    }
    out += "],\"sampleIds\":[";
    for (std::size_t i = 0; i < group.sample_ids.size(); ++i) {
      if (i) out += ',';
      out += core::quote_json(group.sample_ids[i]);
    }
    out += "]}";
  }
  return out + "]}";
}

std::string locked_shops_json(store::Guests& guests, const world::WorldCatalog& catalog) {
  const auto cached_settings = guests.cached_world_settings();
  const auto& settings = *cached_settings.value;
  const auto rules_ptr =
      catalog.cached_effective_shop_rules(cached_settings.cache_id, settings.gameplay_tuning);
  const auto& rules = *rules_ptr;
  const auto locked_groups = guests.admin_locked_shop_groups();
  std::size_t total_locked_accounts = 0;
  for (const auto& group : locked_groups) total_locked_accounts += group.account_count;
  std::string out = "{\"totalLockedAccounts\":" + std::to_string(total_locked_accounts) +
                    ",\"lockedGroups\":[";
  for (std::size_t g = 0; g < locked_groups.size(); ++g) {
    if (g) out += ',';
    const auto& group = locked_groups[g];
    out += "{\"signature\":" + core::quote_json(group.signature) +
           ",\"rotation\":" + std::to_string(group.rotation) +
           ",\"accountCount\":" + std::to_string(group.account_count) +
           ",\"halfOffCount\":" + std::to_string(group.half_off_count) +
           ",\"offers\":[";
    for (std::size_t i = 0; i < group.offers.size(); ++i) {
      if (i) out += ',';
      const auto& offer = group.offers[i];
      const auto kind = world::petal_from_client(offer.type);
      const auto* def = kind ? catalog.find_petal(*kind) : nullptr;
      const auto price = store::shop_price(offer, rules);
      const store::ShopOffer undiscounted{offer.type, offer.rarity, 0};
      const auto base_price = store::shop_price(undiscounted, rules);
      const auto disc_pct = store::limits::shop_discount_percent(offer.discount);
      out += "{\"slot\":" + std::to_string(i) +
             ",\"type\":" + std::to_string(offer.type) +
             ",\"name\":" + core::quote_json(def ? def->name : ("#" + std::to_string(offer.type))) +
             ",\"rarity\":" + std::to_string(offer.rarity) +
             ",\"discount\":" + std::to_string(offer.discount) +
             ",\"discountPercent\":" + std::to_string(disc_pct) +
             ",\"basePrice\":" + std::to_string(base_price) +
             ",\"price\":" + std::to_string(price) +
             ",\"magic\":" + std::string(def && def->magic ? "true" : "false") + "}";
    }
    out += "],\"sampleNames\":[";
    for (std::size_t i = 0; i < group.sample_names.size(); ++i) {
      if (i) out += ',';
      out += core::quote_json(group.sample_names[i]);
    }
    out += "],\"sampleIds\":[";
    for (std::size_t i = 0; i < group.sample_ids.size(); ++i) {
      if (i) out += ',';
      out += core::quote_json(group.sample_ids[i]);
    }
    out += "]}";
  }
  return out + "]}";
}

bool contains_icase(std::string_view haystack, std::string_view needle) {
  if (needle.empty()) return true;
  if (haystack.size() < needle.size()) return false;
  for (std::size_t i = 0; i + needle.size() <= haystack.size(); ++i) {
    bool ok = true;
    for (std::size_t j = 0; j < needle.size(); ++j) {
      unsigned char a = static_cast<unsigned char>(haystack[i + j]);
      unsigned char b = static_cast<unsigned char>(needle[j]);
      if (a >= 'A' && a <= 'Z') a = static_cast<unsigned char>(a - 'A' + 'a');
      if (b >= 'A' && b <= 'Z') b = static_cast<unsigned char>(b - 'A' + 'a');
      if (a != b) {
        ok = false;
        break;
      }
    }
    if (ok) return true;
  }
  return false;
}

std::optional<std::int64_t> extract_json_i64(std::string_view line, std::string_view key_prefix) {
  const auto pos = line.find(key_prefix);
  if (pos == std::string_view::npos) return std::nullopt;
  std::size_t idx = pos + key_prefix.size();
  while (idx < line.size() && (line[idx] == ' ' || line[idx] == '\t')) ++idx;
  std::int64_t value{};
  const auto [end, ec] = std::from_chars(line.data() + idx, line.data() + line.size(), value);
  if (ec != std::errc{} || end == line.data() + idx) return std::nullopt;
  return value;
}

std::string extract_json_string(std::string_view line, std::string_view key_prefix) {
  const auto pos = line.find(key_prefix);
  if (pos == std::string_view::npos) return {};
  std::size_t idx = pos + key_prefix.size();
  std::string out;
  while (idx < line.size()) {
    const char c = line[idx++];
    if (c == '"') break;
    if (c == '\\' && idx < line.size()) {
      const char esc = line[idx++];
      if (esc == '"' || esc == '\\' || esc == '/') out.push_back(esc);
      else if (esc == 'n') out.push_back('\n');
      else if (esc == 'r') out.push_back('\r');
      else if (esc == 't') out.push_back('\t');
      else out.push_back(esc);
    } else {
      out.push_back(c);
    }
  }
  return out;
}

std::string multi_accounts_json(store::Guests& guests, const app::Sessions& sessions,
                                std::uint32_t hours, std::size_t min_accounts,
                                std::string_view query_raw) {
  const double now_sec = sessions.unix_seconds();
  const auto now_ms = static_cast<std::int64_t>(std::llround(now_sec * 1000.0));
  const std::int64_t cutoff_ms =
      hours > 0 ? now_ms - static_cast<std::int64_t>(hours) * 3600LL * 1000LL : 0;

  struct SeenMeta {
    std::int64_t last_seen_ms{};
    std::string device;
  };
  // ip -> (public_id -> SeenMeta)
  std::unordered_map<std::string, std::unordered_map<std::string, SeenMeta>> by_ip;

  // 1. Live online sessions (always authoritative for current online state).
  for (const auto& entry : sessions.online_ip_snapshot()) {
    if (entry.ip.empty() || entry.public_id.empty()) continue;
    auto& meta = by_ip[entry.ip][entry.public_id];
    meta.last_seen_ms = now_ms;
    const auto parsed = core::parse_user_agent(entry.ua);
    if (!parsed.browser.empty() || !parsed.os.empty()) {
      meta.device = parsed.browser + " / " + parsed.os;
    }
  }

  // 2. Scan recent activity-logs JSONL files when hours > 0.
  std::size_t scanned_files = 0;
  std::size_t scanned_lines = 0;
  bool scan_truncated = false;
  if (hours > 0) {
    if (const auto* log = sessions.activity_log(); log && log->enabled()) {
      const auto st = log->stats();
      if (!st.directory.empty()) {
        std::error_code ec;
        std::vector<std::filesystem::path> files;
        const std::string min_date =
            core::format_utc8_date(cutoff_ms - 86400LL * 1000LL);
        for (const auto& dir_entry : std::filesystem::directory_iterator(st.directory, ec)) {
          if (ec || !dir_entry.is_regular_file()) continue;
          const auto fname = dir_entry.path().filename().string();
          if (fname.size() != 25 || !fname.starts_with("activity-") ||
              !fname.ends_with(".jsonl")) {
            continue;
          }
          const std::string file_date = fname.substr(9, 10);
          if (file_date < min_date) continue;
          files.push_back(dir_entry.path());
        }
        std::sort(files.begin(), files.end(), std::greater<>{});
        constexpr std::size_t kMaxBytes = 128u * 1024u * 1024u;
        constexpr std::size_t kMaxLines = 1500000u;
        std::size_t total_bytes = 0;
        std::string line;
        for (const auto& path : files) {
          std::ifstream in(path, std::ios::binary);
          if (!in.is_open()) continue;
          ++scanned_files;
          while (std::getline(in, line)) {
            total_bytes += line.size() + 1;
            ++scanned_lines;
            if (total_bytes > kMaxBytes || scanned_lines > kMaxLines) {
              scan_truncated = true;
              break;
            }
            const auto ts = extract_json_i64(line, "\"ts\":");
            if (!ts || *ts < cutoff_ms) continue;
            const auto ip = extract_json_string(line, "\"ip\":\"");
            if (ip.empty()) continue;
            const auto acc = extract_json_string(line, "\"account\":\"");
            if (acc.empty()) continue;
            auto& meta = by_ip[ip][acc];
            if (*ts >= meta.last_seen_ms) {
              meta.last_seen_ms = *ts;
              const auto browser = extract_json_string(line, "\"browser\":\"");
              const auto os = extract_json_string(line, "\"os\":\"");
              if (!browser.empty() || !os.empty()) {
                meta.device = browser + " / " + os;
              }
            }
          }
          if (scan_truncated) break;
        }
      }
    }
  }

  // 3. Load user metadata from store for enrichment.
  const auto all_users = guests.admin_users();
  const auto progression = guests.progression();
  std::unordered_map<std::string, const store::AdminUser*> users_by_id;
  users_by_id.reserve(all_users.size());
  for (const auto& u : all_users) {
    users_by_id.emplace(cached_public_account_id(u.account), &u);
  }

  const std::string query(query_raw);
  struct AccountView {
    std::string id;
    std::string name;
    std::uint32_t level{};
    std::uint32_t stars{};
    bool has_gameplay{};
    bool online{};
    bool playing{};
    std::string map;
    bool banned{};
    bool is_admin{};
    std::string created_at;
    std::string device;
    std::int64_t last_seen_ms{};
  };
  struct IpGroup {
    std::string ip;
    std::vector<AccountView> accounts;
    std::size_t online_count{};
    std::size_t playing_count{};
    std::size_t unbanned_count{};
    std::size_t zero_kill_count{};
    std::uint64_t total_stars{};
    std::uint32_t max_level{};
    std::int64_t last_seen_ms{};
  };

  std::vector<IpGroup> groups;
  groups.reserve(by_ip.size());
  for (const auto& [ip, seen_map] : by_ip) {
    const bool ip_matches = !query.empty() && contains_icase(ip, query);
    if (query.empty() && seen_map.size() < min_accounts) continue;
    IpGroup group;
    group.ip = ip;
    bool member_matches = false;
    group.accounts.reserve(seen_map.size());
    for (const auto& [pub_id, meta] : seen_map) {
      const auto it = users_by_id.find(pub_id);
      if (it == users_by_id.end()) continue;
      const auto& u = *it->second;
      AccountView av;
      av.id = pub_id;
      av.name = u.name;
      av.level = progression.level(u.experience);
      av.stars = u.stars;
      av.has_gameplay = u.has_gameplay;
      const auto omap = sessions.online_map(u.account);
      av.online = omap.has_value();
      av.playing = av.online && sessions.online_playing(u.account);
      av.map = omap ? *omap : u.map_id;
      av.banned = u.ban_until > now_sec;
      av.is_admin = u.administrator;
      av.created_at = u.created_at;
      av.device = meta.device;
      av.last_seen_ms = meta.last_seen_ms;
      if (!query.empty() && !ip_matches &&
          (contains_icase(av.name, query) || contains_icase(av.id, query))) {
        member_matches = true;
      }
      if (av.online) ++group.online_count;
      if (av.playing) ++group.playing_count;
      if (!av.banned) ++group.unbanned_count;
      if (!av.has_gameplay) ++group.zero_kill_count;
      group.total_stars += av.stars;
      group.max_level = std::max(group.max_level, av.level);
      group.last_seen_ms = std::max(group.last_seen_ms, av.last_seen_ms);
      group.accounts.push_back(std::move(av));
    }
    if (group.accounts.empty()) continue;
    if (!query.empty()) {
      if (!ip_matches && !member_matches) continue;
    } else if (group.accounts.size() < min_accounts) {
      continue;
    }
    std::sort(group.accounts.begin(), group.accounts.end(),
              [](const AccountView& a, const AccountView& b) {
                if (a.level != b.level) return a.level > b.level;
                if (a.stars != b.stars) return a.stars > b.stars;
                if (a.playing != b.playing) return a.playing > b.playing;
                if (a.online != b.online) return a.online > b.online;
                return a.id < b.id;
              });
    groups.push_back(std::move(group));
  }

  std::sort(groups.begin(), groups.end(), [](const IpGroup& a, const IpGroup& b) {
    if (a.accounts.size() != b.accounts.size()) return a.accounts.size() > b.accounts.size();
    if (a.playing_count != b.playing_count) return a.playing_count > b.playing_count;
    if (a.total_stars != b.total_stars) return a.total_stars > b.total_stars;
    return a.last_seen_ms > b.last_seen_ms;
  });

  const std::size_t total_groups = groups.size();
  constexpr std::size_t kMaxReturned = 200;
  if (groups.size() > kMaxReturned) groups.resize(kMaxReturned);

  std::string out = "{\"hours\":" + std::to_string(hours) +
                    ",\"minAccounts\":" + std::to_string(min_accounts) +
                    ",\"totalGroups\":" + std::to_string(total_groups) +
                    ",\"scannedFiles\":" + std::to_string(scanned_files) +
                    ",\"scannedLines\":" + std::to_string(scanned_lines) +
                    ",\"scanTruncated\":" + std::string(scan_truncated ? "true" : "false") +
                    ",\"groups\":[";
  for (std::size_t gi = 0; gi < groups.size(); ++gi) {
    if (gi) out += ',';
    const auto& g = groups[gi];
    out += "{\"ip\":" + core::quote_json(g.ip) +
           ",\"accountCount\":" + std::to_string(g.accounts.size()) +
           ",\"onlineCount\":" + std::to_string(g.online_count) +
           ",\"playingCount\":" + std::to_string(g.playing_count) +
           ",\"unbannedCount\":" + std::to_string(g.unbanned_count) +
           ",\"zeroKillCount\":" + std::to_string(g.zero_kill_count) +
           ",\"totalStars\":" + std::to_string(g.total_stars) +
           ",\"maxLevel\":" + std::to_string(g.max_level) +
           ",\"lastSeenMs\":" + std::to_string(g.last_seen_ms) +
           ",\"accounts\":[";
    for (std::size_t ai = 0; ai < g.accounts.size(); ++ai) {
      if (ai) out += ',';
      const auto& a = g.accounts[ai];
      out += "{\"id\":" + core::quote_json(a.id) +
             ",\"name\":" + core::quote_json(a.name) +
             ",\"level\":" + std::to_string(a.level) +
             ",\"stars\":" + std::to_string(a.stars) +
             ",\"hasGameplay\":" + std::string(a.has_gameplay ? "true" : "false") +
             ",\"online\":" + std::string(a.online ? "true" : "false") +
             ",\"playing\":" + std::string(a.playing ? "true" : "false") +
             ",\"map\":" + core::quote_json(a.map) +
             ",\"banned\":" + std::string(a.banned ? "true" : "false") +
             ",\"isAdmin\":" + std::string(a.is_admin ? "true" : "false") +
             ",\"createdAt\":" + core::quote_json(a.created_at) +
             ",\"device\":" + core::quote_json(a.device) +
             ",\"lastSeenMs\":" + std::to_string(a.last_seen_ms) + "}";
    }
    out += "]}";
  }
  return out + "]}";
}

}  // namespace

AccountResponse public_shop_pricing(store::Guests& guests, const world::WorldCatalog& catalog) {
  const auto cached_settings = guests.cached_world_settings();
  struct PublicShopPricingCache {
    std::mutex mutex;
    std::uint64_t cache_id{};
    const world::WorldCatalog* catalog{};
    std::string body;
  };
  static PublicShopPricingCache response_cache;
  if (cached_settings.cache_id != 0) {
    std::lock_guard lock(response_cache.mutex);
    if (response_cache.cache_id == cached_settings.cache_id &&
        response_cache.catalog == &catalog) {
      return {200, response_cache.body};
    }
  }
  const auto& settings = *cached_settings.value;
  const auto& tuning = settings.gameplay_tuning;
  std::string out = "{\"version\":" + core::quote_json(std::to_string(settings.version)) +
                    ",\"rarityBasePrices\":[";
  for (std::size_t i = 0; i < 4; ++i) {
    if (i) out += ',';
    out += std::to_string(tuning.shop_rarity_base_prices[4 + i]);
  }
  out += "],\"allRarityBasePrices\":[";
  for (std::size_t i = 0; i < tuning.shop_rarity_base_prices.size(); ++i) {
    if (i) out += ',';
    out += std::to_string(tuning.shop_rarity_base_prices[i]);
  }
  out += "],\"craftChances\":[";
  for (std::size_t i = 0; i < tuning.craft_chances.size(); ++i) {
    if (i) out += ',';
    out += format_shop_number(tuning.craft_chances[i]);
  }
  out += "],\"petalMultipliers\":{";
  bool first = true;
  for (const auto& petal : catalog.petals()) {
    const auto type = world::client_petal(petal.kind);
    const auto custom = tuning.shop_petal_multipliers.find(type);
    std::optional<double> emit;
    if (custom != tuning.shop_petal_multipliers.end()) {
      emit = static_cast<double>(static_cast<float>(custom->second));
    } else if (!petal.premium_price.has_value()) {
      emit = 0.0;
    }
    if (!emit) continue;
    if (!first) out += ',';
    first = false;
    out += core::quote_json(std::to_string(type)) + ":" + format_shop_number(*emit);
  }
  out += "},\"petalRarityPrices\":{";
  bool first_rp = true;
  for (const auto& [type, arr] : tuning.shop_petal_rarity_prices) {
    if (!first_rp) out += ',';
    first_rp = false;
    out += core::quote_json(std::to_string(type)) + ":[";
    for (std::size_t s = 0; s < arr.size(); ++s) {
      if (s) out += ',';
      out += arr[s] ? std::to_string(*arr[s]) : std::string("null");
    }
    out += ']';
  }
  out += "}}";
  if (cached_settings.cache_id != 0) {
    std::lock_guard lock(response_cache.mutex);
    response_cache.cache_id = cached_settings.cache_id;
    response_cache.catalog = &catalog;
    response_cache.body = out;
  }
  return {200, std::move(out)};
}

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

namespace {
std::string snapshot_meta_json(const store::Guests::ProfileSnapshotMeta& meta) {
  return "{\"id\":" + std::to_string(meta.id) +
         ",\"createdAtMs\":" + std::to_string(meta.created_at_ms) +
         ",\"reason\":" + core::quote_json(meta.reason) +
         ",\"summary\":" + core::quote_json(meta.summary) +
         ",\"experience\":" + std::to_string(meta.experience) +
         ",\"level\":" + std::to_string(meta.level) +
         ",\"stars\":" + std::to_string(meta.stars) +
         ",\"totalPetals\":" + std::to_string(meta.total_petals) +
         ",\"uniqueStacks\":" + std::to_string(meta.unique_stacks) +
         ",\"highRarityPetals\":" + std::to_string(meta.high_rarity_petals) +
         ",\"talentCount\":" + std::to_string(meta.talent_count) +
         ",\"isDelta\":" + std::string(meta.is_delta ? "true" : "false") +
         ",\"storedBytes\":" + std::to_string(meta.stored_bytes) + "}";
}

std::string current_snapshot_summary_json(const store::Guests& guests,
                                          const std::string& account) {
  const auto exp = guests.experience(account);
  const auto level = guests.progression().level(exp);
  const auto stars = guests.stars(account);
  const auto inv = guests.administrative_inventory(account);
  const auto talents = guests.talents(account);
  std::uint64_t total_petals{};
  std::uint32_t unique_stacks{};
  std::uint32_t high_rarity{};
  for (const auto& item : inv) {
    if (item.count <= 0) continue;
    ++unique_stacks;
    total_petals += static_cast<std::uint64_t>(item.count);
    if (item.rarity >= 7) {
      const auto cap = std::numeric_limits<std::uint32_t>::max() - high_rarity;
      high_rarity += static_cast<std::uint32_t>(
          std::min<std::uint64_t>(static_cast<std::uint64_t>(item.count), cap));
    }
  }
  return "{\"experience\":" + std::to_string(exp) +
         ",\"level\":" + std::to_string(level) +
         ",\"stars\":" + std::to_string(stars) +
         ",\"totalPetals\":" + std::to_string(total_petals) +
         ",\"uniqueStacks\":" + std::to_string(unique_stacks) +
         ",\"highRarityPetals\":" + std::to_string(high_rarity) +
         ",\"talentCount\":" + std::to_string(talents.size()) + "}";
}
}  // namespace

AccountResponse handle_admin_activity_request(std::string_view target,
                                              std::string_view authorization,
                                              store::Guests& guests,
                                              const core::ActivityLog* activity_log) {
  const auto actor = authenticated_account(authorization, guests);
  if (actor.empty()) return error(401, "invalid-token");
  if (!guests.is_admin(actor)) return error(403, "admin-required");
  if (is_account_banned(actor, guests)) return error(403, "account-banned");

  if (!activity_log || !activity_log->enabled()) {
    return {200, "{\"enabled\":false,\"entries\":[],\"availableDates\":[],\"scannedFiles\":0,"
                 "\"scannedLines\":0,\"scannedBytes\":0,\"totalBytes\":0,\"nextCursor\":\"\","
                 "\"done\":true,\"truncated\":false,\"hasMore\":false}"};
  }

  const auto decode_param = [&](std::string_view key) -> std::string {
    const auto raw = query_param(target, key);
    return raw && !raw->empty() ? percent_decode(*raw) : std::string{};
  };

  const auto mode = decode_param("mode");
  const auto date_from = decode_param("from");
  const auto date_to = decode_param("to");
  const auto cursor = decode_param("cursor");
  std::vector<std::string> known_ips;
  if (const auto raw_ips = decode_param("knownIps"); !raw_ips.empty()) {
    std::size_t pos = 0;
    while (pos < raw_ips.size() && known_ips.size() < 64) {
      const auto comma = raw_ips.find(',', pos);
      const auto part = raw_ips.substr(
          pos, comma == std::string::npos ? raw_ips.size() - pos : comma - pos);
      if (!part.empty() && part.size() <= 64) known_ips.push_back(part);
      pos = comma == std::string::npos ? raw_ips.size() : comma + 1;
    }
  }
  const auto now_sec = static_cast<double>(
      std::chrono::duration_cast<std::chrono::seconds>(
          std::chrono::system_clock::now().time_since_epoch())
          .count());

  auto build_user_meta_map = [&]() {
    std::unordered_map<std::string, store::AdminUser> map;
    const auto users = guests.admin_users();
    map.reserve(users.size());
    for (const auto& u : users) {
      map.emplace(store::public_account_id(u.account), u);
    }
    return map;
  };
  const auto prog = guests.progression();

  if (mode == "suspects") {
    const auto suspects = activity_log->suspect_ips(date_from, date_to, cursor, known_ips);
    const auto user_map = build_user_meta_map();
    std::string out = "{\"enabled\":true,\"mode\":\"suspects\",\"availableDates\":[";
    for (std::size_t i = 0; i < suspects.available_dates.size(); ++i) {
      if (i) out += ',';
      out += core::quote_json(suspects.available_dates[i]);
    }
    out += "],\"scannedFiles\":" + std::to_string(suspects.scanned_files) +
           ",\"scannedLines\":" + std::to_string(suspects.scanned_lines) +
           ",\"scannedBytes\":" + std::to_string(suspects.scanned_bytes) +
           ",\"totalBytes\":" + std::to_string(suspects.total_bytes) +
           ",\"nextCursor\":" + core::quote_json(suspects.next_cursor) +
           ",\"done\":" + std::string(suspects.done ? "true" : "false") +
           ",\"truncated\":" + std::string(suspects.truncated ? "true" : "false") +
           ",\"ips\":[";
    for (std::size_t i = 0; i < suspects.ips.size(); ++i) {
      if (i) out += ',';
      const auto& entry = suspects.ips[i];
      out += "{\"ip\":" + core::quote_json(entry.ip) +
             ",\"failedLogins\":" + std::to_string(entry.failed_logins) +
             ",\"throttledLogins\":" + std::to_string(entry.throttled_logins) +
             ",\"passwordResets\":" + std::to_string(entry.password_resets) +
             ",\"accountLogins\":" + std::to_string(entry.account_logins) +
             ",\"lastTs\":" + std::to_string(entry.last_ts_ms) +
             ",\"targetNames\":[";
      for (std::size_t j = 0; j < entry.target_names.size(); ++j) {
        if (j) out += ',';
        out += core::quote_json(entry.target_names[j]);
      }
      out += "],\"linkedAccounts\":[";
      for (std::size_t j = 0; j < entry.linked_accounts.size(); ++j) {
        if (j) out += ',';
        const auto& [pub, nm] = entry.linked_accounts[j];
        const auto it = user_map.find(pub);
        const std::string display_name =
            it != user_map.end() && !it->second.name.empty() ? it->second.name : nm;
        const auto level = it != user_map.end() ? prog.level(it->second.experience) : 0u;
        const bool banned = it != user_map.end() && it->second.ban_until > now_sec;
        const bool is_admin = it != user_map.end() && it->second.administrator;
        out += "{\"id\":" + core::quote_json(pub) +
               ",\"name\":" + core::quote_json(display_name) +
               ",\"level\":" + std::to_string(level) +
               ",\"banned\":" + (banned ? "true" : "false") +
               ",\"isAdmin\":" + (is_admin ? "true" : "false") + "}";
      }
      out += "]}";
    }
    return {200, out + "]}"};
  }

  auto serialize_forensics = [&](const core::ActivityLog::ForensicResult& fore) {
    const auto user_map = build_user_meta_map();
    std::string resident_ip;
    std::uint64_t resident_count = 0;
    std::map<std::string, std::uint64_t> ip_totals;
    for (const auto& d : fore.ip_devices) {
      if (d.ip.empty()) continue;
      ip_totals[d.ip] += d.count;
    }
    for (const auto& [ip, cnt] : ip_totals) {
      if (cnt > resident_count) {
        resident_count = cnt;
        resident_ip = ip;
      }
    }
    std::string out = "{\"residentIp\":" + core::quote_json(resident_ip) +
                      ",\"scannedFiles\":" + std::to_string(fore.scanned_files) +
                      ",\"scannedLines\":" + std::to_string(fore.scanned_lines) +
                      ",\"scannedBytes\":" + std::to_string(fore.scanned_bytes) +
                      ",\"totalBytes\":" + std::to_string(fore.total_bytes) +
                      ",\"nextCursor\":" + core::quote_json(fore.next_cursor) +
                      ",\"done\":" + std::string(fore.done ? "true" : "false") +
                      ",\"truncated\":" + std::string(fore.truncated ? "true" : "false") +
                      ",\"ipDevices\":[";
    for (std::size_t i = 0; i < fore.ip_devices.size(); ++i) {
      if (i) out += ',';
      const auto& d = fore.ip_devices[i];
      const bool is_resident = !resident_ip.empty() && d.ip == resident_ip;
      const bool is_suspicious = !d.ip.empty() && !is_resident && d.has_sensitive;
      out += "{\"ip\":" + core::quote_json(d.ip) +
             ",\"browser\":" + core::quote_json(d.browser) +
             ",\"os\":" + core::quote_json(d.os) +
             ",\"firstTs\":" + std::to_string(d.first_ts_ms) +
             ",\"lastTs\":" + std::to_string(d.last_ts_ms) +
             ",\"count\":" + std::to_string(d.count) +
             ",\"isResident\":" + (is_resident ? "true" : "false") +
             ",\"isSuspicious\":" + (is_suspicious ? "true" : "false") +
             ",\"events\":{";
      std::vector<std::pair<std::string, std::uint64_t>> evs(d.events.begin(), d.events.end());
      std::sort(evs.begin(), evs.end(), [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
      });
      for (std::size_t j = 0; j < evs.size() && j < 8; ++j) {
        if (j) out += ',';
        out += core::quote_json(evs[j].first) + ":" + std::to_string(evs[j].second);
      }
      out += "},\"linkedAccounts\":[";
      if (const auto lit = fore.linked_accounts.find(d.ip); lit != fore.linked_accounts.end()) {
        for (std::size_t j = 0; j < lit->second.size(); ++j) {
          if (j) out += ',';
          const auto& [pub, nm] = lit->second[j];
          const auto uit = user_map.find(pub);
          const std::string display_name =
              uit != user_map.end() && !uit->second.name.empty() ? uit->second.name : nm;
          const auto level = uit != user_map.end() ? prog.level(uit->second.experience) : 0u;
          const bool banned = uit != user_map.end() && uit->second.ban_until > now_sec;
          const bool is_admin = uit != user_map.end() && uit->second.administrator;
          out += "{\"id\":" + core::quote_json(pub) +
                 ",\"name\":" + core::quote_json(display_name) +
                 ",\"level\":" + std::to_string(level) +
                 ",\"banned\":" + (banned ? "true" : "false") +
                 ",\"isAdmin\":" + (is_admin ? "true" : "false") + "}";
        }
      }
      out += "]}";
    }
    out += "],\"linkedByIp\":{";
    bool first_lip = true;
    for (const auto& [ip, accs] : fore.linked_accounts) {
      if (!first_lip) out += ',';
      first_lip = false;
      out += core::quote_json(ip) + ":[";
      for (std::size_t j = 0; j < accs.size(); ++j) {
        if (j) out += ',';
        const auto& [pub, nm] = accs[j];
        const auto uit = user_map.find(pub);
        const std::string display_name =
            uit != user_map.end() && !uit->second.name.empty() ? uit->second.name : nm;
        const auto level = uit != user_map.end() ? prog.level(uit->second.experience) : 0u;
        const bool banned = uit != user_map.end() && uit->second.ban_until > now_sec;
        const bool is_admin = uit != user_map.end() && uit->second.administrator;
        out += "{\"id\":" + core::quote_json(pub) +
               ",\"name\":" + core::quote_json(display_name) +
               ",\"level\":" + std::to_string(level) +
               ",\"banned\":" + (banned ? "true" : "false") +
               ",\"isAdmin\":" + (is_admin ? "true" : "false") + "}";
      }
      out += ']';
    }
    out += "},\"authEvents\":[";
    for (std::size_t i = 0; i < fore.auth_events.size(); ++i) {
      if (i) out += ',';
      out += fore.auth_events[i];
    }
    return out + "]}";
  };

  const auto user_query = decode_param("user");
  std::optional<std::string> resolved_account;
  std::string resolved_pub;
  std::string resolved_name;
  if (!user_query.empty()) {
    if (auto by_id = guests.account_by_public_id(user_query)) {
      resolved_account = std::move(by_id);
    } else if (auto by_name = guests.account_by_name(user_query)) {
      resolved_account = std::move(by_name);
    }
    if (resolved_account) {
      resolved_pub = store::public_account_id(*resolved_account);
      resolved_name = guests.name(*resolved_account);
    }
  }

  if (mode == "forensics") {
    if (!resolved_account) return error(404, "unknown-user");
    const auto fore =
        activity_log->forensic_account(resolved_pub, resolved_name, date_from, date_to, cursor,
                                       known_ips);
    return {200, "{\"enabled\":true,\"mode\":\"forensics\",\"forensics\":" +
                     serialize_forensics(fore) + "}"};
  }

  core::ActivityLog::Query filter;
  filter.ip = decode_param("ip");
  filter.query = decode_param("q");
  filter.date_from = date_from;
  filter.date_to = date_to;
  filter.cursor = cursor;

  if (const auto raw = query_param(target, "limit")) {
    std::size_t parsed{};
    const auto [end, ec] = std::from_chars(raw->data(), raw->data() + raw->size(), parsed);
    if (ec == std::errc{} && end == raw->data() + raw->size() && parsed > 0) {
      filter.limit = std::clamp<std::size_t>(parsed, 1, 500);
    }
  }
  if (const auto raw = query_param(target, "before")) {
    std::int64_t parsed{};
    const auto [end, ec] = std::from_chars(raw->data(), raw->data() + raw->size(), parsed);
    if (ec == std::errc{} && end == raw->data() + raw->size() && parsed > 0) {
      filter.before_ts_ms = parsed;
    }
  }
  if (const auto events_str = decode_param("events"); !events_str.empty()) {
    std::size_t pos = 0;
    while (pos < events_str.size()) {
      const auto comma = events_str.find(',', pos);
      const auto part = events_str.substr(
          pos, comma == std::string::npos ? events_str.size() - pos : comma - pos);
      if (!part.empty() && filter.events.size() < 32) filter.events.push_back(part);
      pos = comma == std::string::npos ? events_str.size() : comma + 1;
    }
  }

  if (resolved_account) {
    filter.account = resolved_pub;
  } else if (!user_query.empty() && filter.query.empty()) {
    filter.query = user_query;
  }

  const auto queried = activity_log->query(filter);
  const auto st = activity_log->stats();
  const bool want_forensics = resolved_account.has_value() && filter.before_ts_ms == 0 &&
                              cursor.empty() && decode_param("forensics") != "0";

  std::string out =
      "{\"enabled\":true,\"stats\":{\"writtenLines\":" + std::to_string(st.written_lines) +
      ",\"aggregatedEvents\":" + std::to_string(st.aggregated_events) +
      ",\"droppedEvents\":" + std::to_string(st.dropped_events) +
      ",\"queued\":" + std::to_string(st.queued) +
      ",\"retentionDays\":" + std::to_string(st.retention_days) +
      ",\"windowMs\":" + std::to_string(st.window_ms) +
      ",\"activeFile\":" + core::quote_json(st.active_file) + "},\"availableDates\":[";
  for (std::size_t i = 0; i < queried.available_dates.size(); ++i) {
    if (i) out += ',';
    out += core::quote_json(queried.available_dates[i]);
  }
  out += "],\"scannedFiles\":" + std::to_string(queried.scanned_files) +
         ",\"scannedLines\":" + std::to_string(queried.scanned_lines) +
         ",\"scannedBytes\":" + std::to_string(queried.scanned_bytes) +
         ",\"totalBytes\":" + std::to_string(queried.total_bytes) +
         ",\"nextCursor\":" + core::quote_json(queried.next_cursor) +
         ",\"done\":" + std::string(queried.done ? "true" : "false") +
         ",\"truncated\":" + std::string(queried.truncated ? "true" : "false") +
         ",\"hasMore\":" + std::string(queried.has_more ? "true" : "false") +
         ",\"resolvedUser\":";
  if (resolved_account) {
    const auto exp = guests.experience(*resolved_account);
    const auto stars = guests.stars(*resolved_account);
    const auto ban = guests.ban_until(*resolved_account, now_sec);
    out += "{\"id\":" + core::quote_json(resolved_pub) +
           ",\"name\":" + core::quote_json(resolved_name) +
           ",\"level\":" + std::to_string(prog.level(exp)) +
           ",\"stars\":" + std::to_string(stars) +
           ",\"hasPassword\":" + (guests.has_password(*resolved_account) ? "true" : "false") +
           ",\"tokenRotated\":" + (guests.has_rotated_token(*resolved_account) ? "true" : "false") +
           ",\"passkeyCount\":" + std::to_string(guests.passkey_count(*resolved_account)) +
           ",\"banned\":" + (ban && *ban > now_sec ? "true" : "false") + "}";
  } else {
    out += "null";
  }

  if (want_forensics) {
    const auto fore =
        activity_log->forensic_account(resolved_pub, resolved_name, date_from, date_to);
    out += ",\"forensics\":" + serialize_forensics(fore);
  }

  out += ",\"entries\":[";
  for (std::size_t i = 0; i < queried.entries.size(); ++i) {
    if (i) out += ',';
    out += queried.entries[i];
  }
  return {200, out + "]}"};
}

AccountResponse handle_admin_bulk_snapshots_request(
    std::string_view authorization, std::string_view content_type, std::string_view body,
    store::Guests& guests, const std::vector<std::string>& online_identities) {
  const auto actor = authenticated_account(authorization, guests);
  if (actor.empty()) return error(401, "invalid-token");
  if (!guests.is_admin(actor)) return error(403, "admin-required");
  if (is_account_banned(actor, guests)) return error(403, "account-banned");
  if (auto failure = validate_json_body(body, content_type, 8192)) return *failure;
  try {
    const auto input = core::parse_json(body);
    std::string scope = "all";
    if (const auto* raw_scope = input.find("scope"); raw_scope && !raw_scope->is_null()) {
      scope = raw_scope->as_string();
    }
    std::string note;
    if (const auto* raw_note = input.find("note"); raw_note && !raw_note->is_null()) {
      note = raw_note->as_string();
      if (!valid_audit_note(note)) return error(400, "invalid-request");
    }
    std::vector<std::string> targets;
    bool only_missing = false;
    std::string scope_label;
    if (scope == "online") {
      targets = online_identities;
      scope_label = "仅在线";
    } else if (scope == "missing") {
      only_missing = true;
      scope_label = "补缺无备份账号";
    } else if (scope == "all") {
      scope_label = "全服";
    } else {
      return error(400, "invalid-request");
    }
    const auto res =
        guests.admin_bulk_capture_snapshots(actor, targets, only_missing, scope_label, note);
    if (!res.committed) {
      return error(res.error == "admin-required" ? 403 : 400,
                   res.error.empty() ? "invalid-request" : res.error);
    }
    return {200, "{\"saved\":true,\"scope\":" + core::quote_json(scope) +
                     ",\"scanned\":" + std::to_string(res.scanned) +
                     ",\"created\":" + std::to_string(res.created) +
                     ",\"skipped\":" + std::to_string(res.skipped) +
                     ",\"auditId\":" + std::to_string(res.audit_id) + "}"};
  } catch (const core::JsonError&) {
    return error(400, "invalid-request");
  }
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
  if (is_account_banned(actor, guests, sessions.unix_seconds())) {
    return error(403, "account-banned");
  }
  const auto route = route_path(target);
  if (route == "/world/admin/performance") {
    return method == "GET" ? AccountResponse{200, performance()} : error(405, "method-not-allowed");
  }
  if (method == "GET") {
    if (route == "/world/admin/activity") {
      return handle_admin_activity_request(target, authorization, guests, sessions.activity_log());
    }
    if (route == "/world/admin/server/status") {
      return {200, server_status_json(sessions.server_runtime_status())};
    }
    if (route == "/world/admin/shop") {
      return {200, admin_shop_json(guests, sessions, catalog)};
    }
    if (route == "/world/admin/shop/locked") {
      return {200, locked_shops_json(guests, catalog)};
    }
    if (route == "/world/admin/users/multi-accounts") {
      std::uint32_t hours = 24;
      if (const auto raw = query_param(target, "hours")) {
        std::uint32_t parsed{};
        const auto [end, ec] = std::from_chars(raw->data(), raw->data() + raw->size(), parsed);
        if (ec == std::errc{} && end == raw->data() + raw->size()) {
          hours = std::min<std::uint32_t>(parsed, 168);
        }
      }
      std::size_t min_accounts = 2;
      if (const auto raw = query_param(target, "minAccounts")) {
        std::size_t parsed{};
        const auto [end, ec] = std::from_chars(raw->data(), raw->data() + raw->size(), parsed);
        if (ec == std::errc{} && end == raw->data() + raw->size() && parsed >= 1) {
          min_accounts = std::min<std::size_t>(parsed, 50);
        }
      }
      const auto raw_query = query_param(target, "query").value_or(std::string_view{});
      const auto query = raw_query.empty() ? std::string{} : percent_decode(raw_query);
      return {200, multi_accounts_json(guests, sessions, hours, min_accounts, query)};
    }
    if (route == "/world/admin/maps") {
      return {200, maps_json(sessions, true)};
    }
    constexpr std::string_view map_prefix = "/world/admin/maps/";
    if (route.starts_with(map_prefix)) {
      auto tail = route.substr(map_prefix.size());
      constexpr std::string_view players_suffix = "/players";
      constexpr std::string_view spawn_areas_suffix = "/spawn-areas";
      const bool players_only = tail.ends_with(players_suffix);
      const bool spawn_areas_only = !players_only && tail.ends_with(spawn_areas_suffix);
      if (players_only) tail.remove_suffix(players_suffix.size());
      else if (spawn_areas_only) tail.remove_suffix(spawn_areas_suffix.size());
      const std::string id(tail);
      auto* instance = admin_world(sessions, id);
      if (!instance) return error(404, "unknown-map");
      if (players_only) {
        return {200, "{\"map\":" + core::quote_json(id) + ",\"revision\":" +
                         core::quote_json(map_revision(*instance)) + ",\"players\":" +
                         map_players_json(*instance, sessions) + ",\"rareMobs\":" +
                         map_rare_mobs_json(*instance, catalog) + "}"};
      }
      if (spawn_areas_only) {
        const auto settings = guests.world_settings(false);
        return {200, map_spawn_areas_json(id, *instance, settings, catalog)};
      }
      return {200, map_json(id, *instance, sessions, catalog)};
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
                  ",\"levelCap\":" + std::to_string(guests.progression().level_cap) +
                  ",\"tpMultiplier\":" + std::to_string(guests.progression().tp_multiplier) +
                  ",\"maxLevelCap\":" + std::to_string(core::Progression::max_level) +
                  ",\"gameplayTuning\":" + settings.gameplay_tuning.to_json() +
                  ",\"bugRewardPool\":" + inventory_json(settings.bug_reward_pool) + "}"};
    }
    if (route == "/world/admin/users") {
      const auto users = guests.admin_users();
      const auto progression = guests.progression();
      std::string result;
      result.reserve(users.size() * 340 + 32);
      result += "{\"users\":[";
      for (const auto& user : users) {
        if (result.back() != '[') {
          result += ',';
        }
        result += user_json(user, sessions, progression);
      }
      result += "]}";
      return {200, std::move(result)};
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
          "{\"maxLevel\":" + std::to_string(guests.progression().level_cap) +
          ",\"selfId\":" + core::quote_json(store::public_account_id(actor)) +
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
      const auto tail = route.substr(prefix.size());
      const auto snap_pos = tail.find("/snapshots");
      if (snap_pos != std::string_view::npos && snap_pos > 0) {
        const auto id = tail.substr(0, snap_pos);
        const auto rest = tail.substr(snap_pos + 10);
        const auto account = guests.account_by_public_id(std::string(id));
        if (!account) return error(404, "unknown-user");
        if (rest.empty()) {
          const auto list = guests.admin_profile_snapshots(*account, 40);
          std::string out = "{\"id\":" + core::quote_json(std::string(id)) +
                            ",\"name\":" + core::quote_json(guests.name(*account)) +
                            ",\"current\":" + current_snapshot_summary_json(guests, *account) +
                            ",\"snapshots\":[";
          for (std::size_t i = 0; i < list.size(); ++i) {
            if (i) out += ',';
            out += snapshot_meta_json(list[i]);
          }
          return {200, out + "]}"};
        }
        if (rest.size() > 1 && rest[0] == '/') {
          std::int64_t snap_id{};
          const auto id_sv = rest.substr(1);
          const auto [end, ec] =
              std::from_chars(id_sv.data(), id_sv.data() + id_sv.size(), snap_id);
          if (ec != std::errc{} || end != id_sv.data() + id_sv.size() || snap_id <= 0) {
            return error(400, "invalid-request");
          }
          const auto detail = guests.admin_profile_snapshot_detail(*account, snap_id);
          if (!detail) return error(404, "unknown-snapshot");
          const auto cur_exp = guests.experience(*account);
          const auto cur_level = guests.progression().level(cur_exp);
          const auto cur_stars = guests.stars(*account);
          const auto cur_inv = guests.administrative_inventory(*account);
          const auto cur_talents = guests.talents(*account);
          std::map<std::pair<std::uint32_t, int>, std::int64_t> cur_map, snap_map;
          for (const auto& it : cur_inv) {
            if (it.count > 0) cur_map[{it.type, it.rarity}] = it.count;
          }
          for (const auto& it : detail->inventory) {
            if (it.count > 0) snap_map[{it.type, it.rarity}] = it.count;
          }
          std::set<std::pair<std::uint32_t, int>> keys;
          for (const auto& [k, _] : cur_map) keys.insert(k);
          for (const auto& [k, _] : snap_map) keys.insert(k);
          std::string diff_inv = "[";
          for (const auto& k : keys) {
            const auto c = cur_map.contains(k) ? cur_map[k] : 0;
            const auto s = snap_map.contains(k) ? snap_map[k] : 0;
            if (c == s) continue;
            if (diff_inv.size() > 1) diff_inv += ',';
            diff_inv += "{\"type\":" + std::to_string(k.first) +
                        ",\"rarity\":" + std::to_string(k.second) +
                        ",\"currentCount\":" + std::to_string(c) +
                        ",\"snapshotCount\":" + std::to_string(s) +
                        ",\"delta\":" + std::to_string(s - c) + "}";
          }
          diff_inv += ']';
          std::size_t talents_added = 0, talents_removed = 0;
          for (const auto t : detail->talents) {
            if (!cur_talents.contains(t)) ++talents_added;
          }
          for (const auto t : cur_talents) {
            if (!detail->talents.contains(t)) ++talents_removed;
          }
          return {200, "{\"id\":" + core::quote_json(std::string(id)) +
                           ",\"name\":" + core::quote_json(guests.name(*account)) +
                           ",\"current\":" + current_snapshot_summary_json(guests, *account) +
                           ",\"snapshot\":" + snapshot_meta_json(detail->meta) +
                           ",\"diff\":{\"starsDelta\":" +
                           std::to_string(static_cast<std::int64_t>(detail->meta.stars) -
                                          static_cast<std::int64_t>(cur_stars)) +
                           ",\"expDelta\":" + std::to_string(detail->meta.experience - cur_exp) +
                           ",\"levelFrom\":" + std::to_string(cur_level) +
                           ",\"levelTo\":" + std::to_string(detail->meta.level) +
                           ",\"talentsAdded\":" + std::to_string(talents_added) +
                           ",\"talentsRemoved\":" + std::to_string(talents_removed) +
                           ",\"inventory\":" + diff_inv + "}}"};
        }
        return error(404, "unknown-route");
      }
      const auto id = tail;
      for (const auto& user : guests.admin_users()) {
        if (store::public_account_id(user.account) == id) {
          auto result = user_json(user, sessions, guests.progression());
          result.pop_back();
          return {200, result + ",\"hasPassword\":" +
                           (guests.has_password(user.account) ? "true" : "false") +
                           ",\"tokenRotated\":" +
                           (guests.has_rotated_token(user.account) ? "true" : "false") +
                           ",\"passkeyCount\":" +
                           std::to_string(guests.passkey_count(user.account)) +
                           ",\"inventory\":" +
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
  const bool unlock_locked_shop = route == "/world/admin/shop/unlock-locked" && method == "POST";
  const bool reset_skins = route == "/world/admin/skins/reset" && method == "POST";
  const bool bulk_snapshots = route == "/world/admin/snapshots/bulk" && method == "POST";
  const bool broadcast_grant = route == "/world/admin/broadcast-grant" && method == "POST";
  const bool broadcast_level = route == "/world/admin/broadcast-level" && method == "POST";
  const bool batch_ban = route == "/world/admin/batch-ban" && method == "POST";
  const bool server_restart = route == "/world/admin/server/restart" && method == "POST";
  const bool server_shutdown = route == "/world/admin/server/shutdown" && method == "POST";
  const bool server_cancel = route == "/world/admin/server/cancel-restart" && method == "POST";
  const bool server_kick_banned = route == "/world/admin/server/kick-banned" && method == "POST";
  constexpr std::string_view map_prefix = "/world/admin/maps/";
  constexpr std::string_view clear_mobs_suffix = "/clear-mobs";
  constexpr std::string_view clear_drops_suffix = "/clear-drops";
  constexpr std::string_view heal_all_suffix = "/heal-all";
  constexpr std::string_view shift_suffix = "/shift";
  constexpr std::string_view spawn_areas_suffix = "/spawn-areas";
  constexpr std::string_view trim_spawn_suffix = "/trim-spawn-areas";
  const bool map_clear_mobs =
      method == "POST" && route.starts_with(map_prefix) && route.ends_with(clear_mobs_suffix) &&
      route.size() > map_prefix.size() + clear_mobs_suffix.size();
  const bool map_clear_drops =
      method == "POST" && route.starts_with(map_prefix) && route.ends_with(clear_drops_suffix) &&
      route.size() > map_prefix.size() + clear_drops_suffix.size();
  const bool map_heal_all =
      method == "POST" && route.starts_with(map_prefix) && route.ends_with(heal_all_suffix) &&
      route.size() > map_prefix.size() + heal_all_suffix.size();
  const bool map_shift =
      method == "POST" && route.starts_with(map_prefix) && route.ends_with(shift_suffix) &&
      route.size() > map_prefix.size() + shift_suffix.size();
  const bool map_spawn_areas_put =
      method == "PUT" && route.starts_with(map_prefix) && route.ends_with(spawn_areas_suffix) &&
      route.size() > map_prefix.size() + spawn_areas_suffix.size();
  const bool map_trim_spawn =
      method == "POST" && route.starts_with(map_prefix) && route.ends_with(trim_spawn_suffix) &&
      route.size() > map_prefix.size() + trim_spawn_suffix.size();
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
  constexpr std::string_view kick_suffix = "/kick";
  const bool user_kick =
      method == "POST" && route.starts_with(user_prefix) && route.ends_with(kick_suffix) &&
      route.size() > user_prefix.size() + kick_suffix.size();
  constexpr std::string_view kill_suffix = "/kill";
  const bool user_kill =
      method == "POST" && route.starts_with(user_prefix) && route.ends_with(kill_suffix) &&
      route.size() > user_prefix.size() + kill_suffix.size();
  constexpr std::string_view heal_suffix = "/heal";
  const bool user_heal =
      method == "POST" && route.starts_with(user_prefix) && route.ends_with(heal_suffix) &&
      route.size() > user_prefix.size() + heal_suffix.size();
  constexpr std::string_view teleport_suffix = "/teleport";
  const bool user_teleport =
      method == "POST" && route.starts_with(user_prefix) && route.ends_with(teleport_suffix) &&
      route.size() > user_prefix.size() + teleport_suffix.size();
  constexpr std::string_view reset_talents_suffix = "/reset-talents";
  const bool user_reset_talents =
      method == "POST" && route.starts_with(user_prefix) &&
      route.ends_with(reset_talents_suffix) &&
      route.size() > user_prefix.size() + reset_talents_suffix.size();
  constexpr std::string_view reset_password_suffix = "/reset-password";
  const bool user_reset_password =
      method == "POST" && route.starts_with(user_prefix) &&
      route.ends_with(reset_password_suffix) &&
      route.size() > user_prefix.size() + reset_password_suffix.size();
  constexpr std::string_view snapshots_suffix = "/snapshots";
  const bool user_create_snapshot =
      method == "POST" && route.starts_with(user_prefix) &&
      route.ends_with(snapshots_suffix) &&
      route.size() > user_prefix.size() + snapshots_suffix.size();
  constexpr std::string_view snapshots_mid = "/snapshots/";
  constexpr std::string_view restore_suffix = "/restore";
  const bool user_restore_snapshot =
      method == "POST" && route.starts_with(user_prefix) &&
      route.ends_with(restore_suffix) &&
      route.find(snapshots_mid, user_prefix.size()) != std::string_view::npos;
  if (method != "PATCH" && method != "PUT" && !notice && !spawn && !bulk_grant && !release_hel &&
      !broadcast_grant && !broadcast_level && !batch_ban && !audit_undo && !refresh_shop &&
      !unlock_locked_shop && !reset_skins && !bulk_snapshots &&
      !server_restart && !server_shutdown && !server_cancel && !server_kick_banned &&
      !map_clear_mobs && !map_clear_drops && !map_heal_all && !map_shift && !map_trim_spawn &&
      !user_kick && !user_kill && !user_heal && !user_teleport && !user_reset_talents &&
      !user_reset_password && !user_create_snapshot && !user_restore_snapshot) {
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
    if (record->action == "spawn" || record->action == "spawn_mob" ||
        record->action == "spawn_sacrifice") {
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
  if (bulk_snapshots) {
    return handle_admin_bulk_snapshots_request(authorization, content_type, body, guests,
                                               sessions.online_identities());
  }
  if (auto failure = validate_json_body(body, content_type, 131072)) {
    return *failure;
  }
  try {
    const auto input = core::parse_json(body);
    if (refresh_shop) {
      const auto rules =
          catalog.effective_shop_rules(guests.world_settings(false).gameplay_tuning);
      const auto result = guests.admin_refresh_shop(actor, rules, sessions.unix_seconds());
      if (result.committed) {
        sessions.invalidate_shop_projection();
        sessions.refresh_shop_projection(catalog);
      }
      return mutation_result(result);
    }
    if (unlock_locked_shop) {
      const auto* raw_sigs = input.find("signatures");
      if (!raw_sigs || !raw_sigs->is_array() || raw_sigs->items().empty() ||
          raw_sigs->items().size() > 500) {
        return error(400, "invalid-request");
      }
      std::vector<std::string> signatures;
      signatures.reserve(raw_sigs->items().size());
      for (const auto& entry : raw_sigs->items()) {
        const auto& sig = entry.as_string();
        if (sig.empty() || sig.size() > 512) return error(400, "invalid-request");
        signatures.push_back(sig);
      }
      std::string note;
      if (const auto* raw_note = input.find("note"); raw_note && !raw_note->is_null()) {
        note = raw_note->as_string();
        if (!valid_audit_note(note)) return error(400, "invalid-request");
      }
      const auto result = guests.admin_unlock_locked_shops(actor, signatures, note);
      if (!result.committed) {
        if (result.error == "admin-required") return error(403, result.error);
        if (result.error == "empty-update") return error(409, result.error);
        return error(400, result.error);
      }
      for (const auto& token : result.affected_tokens) {
        sessions.refresh_admin_profile(token);
      }
      return {200, "{\"saved\":true,\"unlockedAccounts\":" +
                       std::to_string(result.unlocked_accounts) +
                       ",\"matchedGroups\":" + std::to_string(result.matched_groups) +
                       ",\"auditId\":" + std::to_string(result.audit_id) + "}"};
    }
    if (reset_skins) {
      std::string user_id;
      if (const auto* raw_id = input.find("userId"); raw_id && !raw_id->is_null()) {
        user_id = raw_id->as_string();
      }
      if (!user_id.empty()) {
        const auto account = guests.account_by_public_id(user_id);
        if (!account) return error(404, "unknown-user");
        const auto outcome = sessions.reset_custom_flower_skin(*account);
        const auto name = guests.name(*account);
        const std::string target_label = name.empty() ? user_id : name;
        const auto audit = guests.admin_record_audit(
            actor, "skin_reset",
            "重置玩家 " + target_label + " 的自定义皮肤（清除 " + std::to_string(outcome.cleared) +
                " 条地图记录，含离线）",
            user_id, target_label, false, "");
        return {200, "{\"saved\":true,\"scope\":\"user\",\"cleared\":" +
                         std::to_string(outcome.cleared) +
                         ",\"worlds\":" + std::to_string(outcome.worlds) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      const auto outcome = sessions.reset_all_custom_flower_skins();
      const auto audit = guests.admin_record_audit(
          actor, "skin_reset",
          "一键重置全服自定义皮肤（清除 " + std::to_string(outcome.cleared) + " 条记录，覆盖 " +
              std::to_string(outcome.worlds) + " 张地图，含离线玩家）",
          "all", "全服皮肤", false, "");
      return {200, "{\"saved\":true,\"scope\":\"all\",\"cleared\":" +
                       std::to_string(outcome.cleared) +
                       ",\"worlds\":" + std::to_string(outcome.worlds) +
                       ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
    }
    if (route == "/world/admin/shop" && method == "PUT") {
      const auto& raw_offers = input.at("offers");
      if (!raw_offers.is_array() || raw_offers.items().size() != 10) {
        return error(400, "invalid-shop-offers");
      }
      std::vector<store::ShopOffer> offers;
      offers.reserve(10);
      for (const auto& entry : raw_offers.items()) {
        if (!entry.is_object()) return error(400, "invalid-shop-offers");
        const auto raw_type = entry.at("type").as_integer();
        const auto raw_rarity = entry.at("rarity").as_integer();
        std::uint8_t discount_code{};
        if (const auto* raw_pct = entry.find("discountPercent")) {
          const auto pct = raw_pct->as_integer();
          if (pct < 0 || pct > 99) return error(400, "invalid-shop-offers");
          discount_code = store::limits::encode_shop_discount_percent(static_cast<std::uint8_t>(pct));
        } else {
          const auto raw_discount =
              entry.find("discount") ? entry.at("discount").as_integer() : std::int64_t{0};
          if (raw_discount < 0 || raw_discount > store::limits::maximum_shop_discount ||
              !store::limits::is_valid_shop_discount(static_cast<std::uint8_t>(raw_discount))) {
            return error(400, "invalid-shop-offers");
          }
          discount_code = static_cast<std::uint8_t>(raw_discount);
        }
        if (raw_type < 1 || raw_type > 118 || raw_rarity < 0 || raw_rarity > 9) {
          return error(400, "invalid-shop-offers");
        }
        offers.push_back({static_cast<std::uint32_t>(raw_type), static_cast<int>(raw_rarity),
                          discount_code});
      }
      bool reset_timer = false;
      if (const auto* raw_reset = input.find("resetTimer")) {
        reset_timer = raw_reset->as_bool();
      }
      const auto rules =
          catalog.effective_shop_rules(guests.world_settings(false).gameplay_tuning);
      const auto result = guests.admin_set_shop_offers(actor, offers, rules,
                                                       sessions.unix_seconds(), reset_timer);
      if (!result.committed) return mutation_result(result);
      sessions.invalidate_shop_projection();
      sessions.refresh_shop_projection(catalog);
      auto payload = admin_shop_json(guests, sessions, catalog);
      payload.pop_back();
      return {200, payload + ",\"saved\":true,\"auditId\":" +
                       std::to_string(result.audit_id) + "}"};
    }
    if (route == "/world/admin/shop/pricing" && method == "PUT") {
      const auto current = guests.world_settings(false);
      const auto version = input.find("version") ? version_of(input) : current.version;
      auto tuning = current.gameplay_tuning;
      if (const auto* raw_bases = input.find("rarityBasePrices")) {
        if (!raw_bases->is_array() ||
            (raw_bases->items().size() != 4 &&
             raw_bases->items().size() != tuning.shop_rarity_base_prices.size())) {
          return error(400, "invalid-shop-pricing");
        }
        const std::size_t offset = raw_bases->items().size() == 4 ? 4 : 0;
        for (std::size_t i = 0; i < raw_bases->items().size(); ++i) {
          const auto raw = raw_bases->items()[i].as_integer();
          if (raw < 1 || raw > 1000000000LL) return error(400, "invalid-shop-pricing");
          tuning.shop_rarity_base_prices[offset + i] = static_cast<std::uint32_t>(raw);
        }
      }
      if (const auto* raw_all_bases = input.find("allRarityBasePrices")) {
        if (!raw_all_bases->is_array() ||
            raw_all_bases->items().size() != tuning.shop_rarity_base_prices.size()) {
          return error(400, "invalid-shop-pricing");
        }
        for (std::size_t i = 0; i < raw_all_bases->items().size(); ++i) {
          const auto raw = raw_all_bases->items()[i].as_integer();
          if (raw < 1 || raw > 1000000000LL) return error(400, "invalid-shop-pricing");
          tuning.shop_rarity_base_prices[i] = static_cast<std::uint32_t>(raw);
        }
      }
      if (const auto* raw_mults = input.find("petalMultipliers")) {
        if (!raw_mults->is_object()) return error(400, "invalid-shop-pricing");
        std::map<std::uint32_t, double> parsed;
        for (const auto& [key, val] : raw_mults->members()) {
          if (key.empty() || key.size() > 8) return error(400, "invalid-shop-pricing");
          std::uint64_t type{};
          for (const char ch : key) {
            if (ch < '0' || ch > '9') return error(400, "invalid-shop-pricing");
            type = type * 10 + static_cast<std::uint64_t>(ch - '0');
          }
          if (type < 1 || type > 118) return error(400, "invalid-shop-pricing");
          if (val.is_null()) continue;
          const double raw = val.as_number();
          if (!std::isfinite(raw) || raw < 0.0 || raw > 100000.0) {
            return error(400, "invalid-shop-pricing");
          }
          parsed[static_cast<std::uint32_t>(type)] =
              static_cast<double>(static_cast<float>(raw));
        }
        tuning.shop_petal_multipliers = std::move(parsed);
      }
      if (const auto* raw_rp = input.find("petalRarityPrices")) {
        if (!raw_rp->is_object()) return error(400, "invalid-shop-pricing");
        std::map<std::uint32_t, std::array<std::optional<std::uint32_t>, core::shop_rarity_count>>
            parsed;
        for (const auto& [key, val] : raw_rp->members()) {
          if (key.empty() || key.size() > 8) return error(400, "invalid-shop-pricing");
          std::uint64_t type{};
          for (const char ch : key) {
            if (ch < '0' || ch > '9') return error(400, "invalid-shop-pricing");
            type = type * 10 + static_cast<std::uint64_t>(ch - '0');
          }
          if (type < 1 || type > 118) return error(400, "invalid-shop-pricing");
          if (val.is_null()) continue;
          if (!val.is_array() ||
              (val.items().size() != 4 && val.items().size() != core::shop_rarity_count)) {
            return error(400, "invalid-shop-pricing");
          }
          const std::size_t offset = val.items().size() == 4 ? 4 : 0;
          std::array<std::optional<std::uint32_t>, core::shop_rarity_count> arr{};
          bool any = false;
          for (std::size_t s = 0; s < val.items().size(); ++s) {
            const auto& item = val.items()[s];
            if (item.is_null()) continue;
            const auto raw = item.as_integer();
            if (raw < 0 || raw > 4294967294LL) return error(400, "invalid-shop-pricing");
            arr[offset + s] = static_cast<std::uint32_t>(raw);
            any = true;
          }
          if (any) parsed[static_cast<std::uint32_t>(type)] = arr;
        }
        tuning.shop_petal_rarity_prices = std::move(parsed);
      }
      if (const auto* raw_rand = input.find("customPricedPetalsInRandomShop")) {
        tuning.custom_priced_petals_in_random_shop = raw_rand->as_bool();
      }
      if (!tuning.valid()) return error(400, "invalid-shop-pricing");
      if (!shop_rules_satisfy_counts(catalog.effective_shop_rules(tuning), current.shop)) {
        return error(400, "insufficient-shoppable-petals");
      }
      const auto result = guests.admin_update_settings(
          actor, version, current.allow_guests, current.base_drop_multiplier, std::nullopt,
          std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
          std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, tuning);
      if (!result.committed) return mutation_result(result);
      sessions.reload_gameplay_tuning();
      sessions.invalidate_shop_projection();
      sessions.refresh_shop_projection(catalog);
      auto payload = admin_shop_json(guests, sessions, catalog);
      payload.pop_back();
      return {200, payload + ",\"saved\":true,\"auditId\":" +
                       std::to_string(result.audit_id) + "}"};
    }
    if (server_restart || server_shutdown) {
      std::int64_t delay = 10;
      if (const auto* raw_delay = input.find("delaySeconds")) {
        delay = raw_delay->as_integer();
      }
      if (delay < 0 || delay > 300) {
        return error(400, "invalid-delay");
      }
      std::string reason;
      if (const auto* raw_reason = input.find("reason")) {
        reason = raw_reason->as_string();
        if (!valid_audit_note(reason)) return error(400, "invalid-request");
      }
      const auto actor_name = guests.name(actor);
      const auto mode = server_restart ? app::ScheduledLifecycle::Mode::restart
                                       : app::ScheduledLifecycle::Mode::shutdown;
      if (!sessions.schedule_server_lifecycle(mode, static_cast<std::uint32_t>(delay), reason,
                                              actor_name.empty() ? store::public_account_id(actor)
                                                                 : actor_name)) {
        return error(503, "lifecycle-unavailable");
      }
      const std::string action_text = server_restart ? "重启服务器" : "关闭服务器";
      std::string summary =
          delay == 0 ? "计划立即" + action_text
                     : "计划 " + std::to_string(delay) + " 秒后" + action_text;
      if (!reason.empty()) summary += "（" + reason + "）";
      const auto audit = guests.admin_record_audit(
          actor, server_restart ? "server_restart" : "server_shutdown", summary, "server",
          "服务器", false, "");
      const auto status = sessions.server_runtime_status();
      return {200, std::string("{\"scheduled\":true,\"mode\":\"") +
                       (server_restart ? "restart" : "shutdown") +
                       "\",\"delaySeconds\":" + std::to_string(delay) +
                       ",\"executeAtUnix\":" + std::to_string(status.scheduled.execute_at_unix) +
                       ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
    }
    if (server_cancel) {
      const auto actor_name = guests.name(actor);
      if (!sessions.cancel_server_lifecycle(
              actor_name.empty() ? store::public_account_id(actor) : actor_name)) {
        return error(409, "no-scheduled-action");
      }
      const auto audit = guests.admin_record_audit(
          actor, "server_cancel", "取消计划中的服务器重启/关闭", "server", "服务器", false, "");
      return {200, "{\"cancelled\":true,\"auditId\":" + std::to_string(audit.audit_id) + "}"};
    }
    if (server_kick_banned) {
      const auto kicked = sessions.kick_banned_players();
      std::int64_t audit_id = 0;
      if (kicked > 0) {
        const auto audit = guests.admin_record_audit(
            actor, "kick",
            "一键踢出已封禁在线连接（共 " + std::to_string(kicked) + " 个账号）", "batch",
            std::to_string(kicked) + " 个已封禁账号", false, "");
        audit_id = audit.audit_id;
      }
      return {200, "{\"kicked\":" + std::to_string(kicked) +
                       ",\"auditId\":" + std::to_string(audit_id) + "}"};
    }
    if (map_clear_mobs || map_clear_drops || map_heal_all || map_shift || map_spawn_areas_put ||
        map_trim_spawn) {
      auto map_tail = route.substr(map_prefix.size());
      if (map_clear_mobs) map_tail.remove_suffix(clear_mobs_suffix.size());
      else if (map_clear_drops) map_tail.remove_suffix(clear_drops_suffix.size());
      else if (map_heal_all) map_tail.remove_suffix(heal_all_suffix.size());
      else if (map_spawn_areas_put) map_tail.remove_suffix(spawn_areas_suffix.size());
      else if (map_trim_spawn) map_tail.remove_suffix(trim_spawn_suffix.size());
      else map_tail.remove_suffix(shift_suffix.size());
      const std::string map_id(map_tail);
      if ((map_id == "all" || map_id == "mounds") &&
          (map_clear_mobs || map_clear_drops || map_heal_all)) {
        std::vector<world::WorldInstance*> targets;
        if (auto* router = sessions.router()) {
          for (const auto& [route_id, inst] : router->worlds()) {
            if (!inst) continue;
            if (map_id == "mounds" && !route_id.starts_with("mound-")) continue;
            targets.push_back(inst);
          }
        } else if (auto* inst = sessions.world()) {
          if (map_id == "all" || inst->map().map_id().starts_with("mound-")) {
            targets.push_back(inst);
          }
        }
        const std::string target_label = map_id == "all" ? "所有地图" : "全部白蚁丘";
        if (map_clear_mobs) {
          bool include_rare = false;
          if (const auto* raw = input.find("includeRare")) include_rare = raw->as_bool();
          std::size_t cleared = 0;
          for (auto* inst : targets) cleared += inst->clear_wild_mobs(include_rare);
          const std::string summary =
              "清理 " + target_label + " " +
              (include_rare ? "全部野生怪物（含稀有）" : "普通野生怪物") + "（共 " +
              std::to_string(cleared) + " 只，覆盖 " + std::to_string(targets.size()) + " 个实例）";
          const auto audit = guests.admin_record_audit(actor, "clear_mobs", summary, map_id,
                                                       target_label, false, "");
          return {200, "{\"cleared\":" + std::to_string(cleared) +
                           ",\"maps\":" + std::to_string(targets.size()) +
                           ",\"map\":" + core::quote_json(map_id) +
                           ",\"includeRare\":" + (include_rare ? "true" : "false") +
                           ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
        }
        if (map_clear_drops) {
          bool include_maps = false;
          if (const auto* raw = input.find("includeMapPickups")) include_maps = raw->as_bool();
          std::size_t cleared = 0;
          for (auto* inst : targets) cleared += inst->clear_drops(include_maps);
          const std::string summary =
              "清理 " + target_label + " 地面掉落物（共 " + std::to_string(cleared) +
              " 项，覆盖 " + std::to_string(targets.size()) + " 个实例）";
          const auto audit = guests.admin_record_audit(actor, "clear_drops", summary, map_id,
                                                       target_label, false, "");
          return {200, "{\"cleared\":" + std::to_string(cleared) +
                           ",\"maps\":" + std::to_string(targets.size()) +
                           ",\"map\":" + core::quote_json(map_id) +
                           ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
        }
        std::size_t healed = 0;
        for (auto* inst : targets) healed += inst->heal_all_players();
        const std::string summary =
            "对 " + target_label + " 全体玩家执行满血/复活（影响 " + std::to_string(healed) +
            " 人，覆盖 " + std::to_string(targets.size()) + " 个实例）";
        const auto audit = guests.admin_record_audit(actor, "heal_map", summary, map_id,
                                                     target_label, false, "");
        return {200, "{\"healed\":" + std::to_string(healed) +
                         ",\"maps\":" + std::to_string(targets.size()) +
                         ",\"map\":" + core::quote_json(map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      auto* instance = admin_world(sessions, map_id);
      if (!instance) return error(404, "unknown-map");
      if (map_spawn_areas_put) {
        const auto current = guests.world_settings(false);
        const auto version =
            input.find("version") ? version_of(input) : current.version;
        std::map<std::string, std::set<std::string>> valid_area_sids;
        const auto area_statuses = instance->spawn_area_status();
        for (std::size_t idx = 0; idx < area_statuses.size(); ++idx) {
          auto& sids = valid_area_sids[area_statuses[idx].id];
          if (const auto* area = instance->spawn_area_at(idx)) {
            for (const auto& m : area->mobs) sids.insert(m.source_sid);
          }
        }
        auto tuning = current.gameplay_tuning;
        if (const auto* raw_clear_map = input.find("clearMap");
            raw_clear_map && raw_clear_map->as_bool()) {
          for (const auto& [area_id, _] : valid_area_sids) {
            tuning.spawn_zone_overrides.erase(area_id);
          }
        }
        if (const auto* raw_clear_ids = input.find("clearIds")) {
          if (!raw_clear_ids->is_array()) return error(400, "invalid-spawn-zone");
          for (const auto& item : raw_clear_ids->items()) {
            const auto& area_id = item.as_string();
            if (!valid_area_sids.contains(area_id)) return error(400, "unknown-spawn-zone");
            tuning.spawn_zone_overrides.erase(area_id);
          }
        }
        if (const auto* raw_updates = input.find("updates")) {
          if (!raw_updates->is_array() || raw_updates->size() > 512) {
            return error(400, "invalid-spawn-zone");
          }
          for (const auto& item : raw_updates->items()) {
            if (!item.is_object()) return error(400, "invalid-spawn-zone");
            const auto& area_id = item.at("id").as_string();
            const auto area_it = valid_area_sids.find(area_id);
            if (area_it == valid_area_sids.end()) return error(400, "unknown-spawn-zone");
            const auto parsed = core::GameplayTuning::parse_zone_override(item);
            if (!parsed) return error(400, "invalid-spawn-zone");
            for (const auto& [sid, _] : parsed->mob_weights) {
              if (area_it->second.contains(sid)) continue;
              const auto kind = world::mob_from_sid(sid);
              if (!kind || *kind == world::Mob::none || !catalog.find_mob(*kind)) {
                return error(400, "invalid-spawn-zone");
              }
            }
            if (parsed->empty()) {
              tuning.spawn_zone_overrides.erase(area_id);
            } else {
              tuning.spawn_zone_overrides[area_id] = *parsed;
            }
          }
        }
        if (!tuning.valid()) return error(400, "invalid-spawn-zone");
        const auto result = guests.admin_update_settings(
            actor, version, current.allow_guests, current.base_drop_multiplier,
            std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
            std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
            std::nullopt, std::nullopt, tuning);
        if (!result.committed) return mutation_result(result);
        sessions.reload_gameplay_tuning();
        std::size_t trimmed = 0;
        const bool trim_excess =
            input.find("trimExcess") && input.at("trimExcess").as_bool();
        const bool include_rare =
            input.find("includeRare") && input.at("includeRare").as_bool();
        if (trim_excess) {
          trimmed = instance->trim_excess_spawn_mobs(std::nullopt, include_rare);
        }
        const auto refreshed = guests.world_settings(false);
        return {200, "{\"saved\":true,\"map\":" + core::quote_json(map_id) +
                         ",\"trimmed\":" + std::to_string(trimmed) +
                         ",\"settingsVersion\":" +
                         core::quote_json(std::to_string(refreshed.version)) +
                         ",\"auditId\":" + std::to_string(result.audit_id) + "}"};
      }
      if (map_trim_spawn) {
        std::optional<std::string> area_id;
        if (const auto* raw = input.find("areaId"); raw && !raw->is_null()) {
          area_id = raw->as_string();
        }
        bool include_rare = false;
        if (const auto* raw = input.find("includeRare")) include_rare = raw->as_bool();
        const auto trimmed = instance->trim_excess_spawn_mobs(
            area_id ? std::optional<std::string_view>(*area_id) : std::nullopt, include_rare);
        const std::string summary =
            "裁剪 " + map_id + (area_id ? (" 区域 " + *area_id) : " 全部区域") +
            " 超出上限的野生怪物（共 " + std::to_string(trimmed) + " 只）";
        const auto audit = guests.admin_record_audit(actor, "clear_mobs", summary, map_id, map_id,
                                                     false, "");
        return {200, "{\"trimmed\":" + std::to_string(trimmed) +
                         ",\"map\":" + core::quote_json(map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (map_clear_mobs) {
        bool include_rare = false;
        if (const auto* raw = input.find("includeRare")) include_rare = raw->as_bool();
        const auto cleared = instance->clear_wild_mobs(include_rare);
        const std::string summary =
            "清理 " + map_id + " " + (include_rare ? "全部野生怪物（含稀有）" : "普通野生怪物") +
            "（共 " + std::to_string(cleared) + " 只）";
        const auto audit =
            guests.admin_record_audit(actor, "clear_mobs", summary, map_id, map_id, false, "");
        return {200, "{\"cleared\":" + std::to_string(cleared) +
                         ",\"map\":" + core::quote_json(map_id) +
                         ",\"includeRare\":" + (include_rare ? "true" : "false") +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (map_clear_drops) {
        bool include_maps = false;
        if (const auto* raw = input.find("includeMapPickups")) include_maps = raw->as_bool();
        const auto cleared = instance->clear_drops(include_maps);
        const std::string summary =
            "清理 " + map_id + " 地面掉落物（共 " + std::to_string(cleared) + " 项）";
        const auto audit =
            guests.admin_record_audit(actor, "clear_drops", summary, map_id, map_id, false, "");
        return {200, "{\"cleared\":" + std::to_string(cleared) +
                         ",\"map\":" + core::quote_json(map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (map_heal_all) {
        const auto healed = instance->heal_all_players();
        const std::string summary =
            "对 " + map_id + " 全体玩家执行满血/复活（影响 " + std::to_string(healed) + " 人）";
        const auto audit =
            guests.admin_record_audit(actor, "heal_map", summary, map_id, map_id, false, "");
        return {200, "{\"healed\":" + std::to_string(healed) +
                         ",\"map\":" + core::quote_json(map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (map_id != "pyramid") return error(400, "unsupported-map-action");
      if (instance->pyramid_changing()) return error(409, "already-shifting");
      instance->begin_pyramid_shift();
      const auto audit = guests.admin_record_audit(
          actor, "pyramid_shift", "强制触发金字塔流沙换图", map_id, map_id, false, "");
      return {200, "{\"shifted\":true,\"map\":" + core::quote_json(map_id) +
                       ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
    }
    if (user_create_snapshot) {
      auto id = route.substr(user_prefix.size());
      id.remove_suffix(snapshots_suffix.size());
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) return error(404, "unknown-user");
      std::string note;
      if (const auto* raw_note = input.find("note"); raw_note && !raw_note->is_null()) {
        note = raw_note->as_string();
        if (!valid_audit_note(note)) return error(400, "invalid-request");
      }
      const auto now_ms = static_cast<std::int64_t>(sessions.unix_seconds() * 1000.0);
      const auto snap_id = guests.capture_profile_snapshot(
          *account, "manual", note.empty() ? std::string_view("管理员手动快照") : std::string_view(note),
          now_ms, 0, true);
      if (snap_id <= 0) return error(500, "admin-unavailable");
      return {200, "{\"saved\":true,\"snapshotId\":" + std::to_string(snap_id) + "}"};
    }
    if (user_restore_snapshot) {
      const auto tail = route.substr(user_prefix.size());
      const auto mid = tail.find(snapshots_mid);
      if (mid == std::string_view::npos || mid == 0) return error(400, "invalid-request");
      const auto id = tail.substr(0, mid);
      auto snap_sv = tail.substr(mid + snapshots_mid.size());
      if (snap_sv.size() <= restore_suffix.size()) return error(400, "invalid-request");
      snap_sv.remove_suffix(restore_suffix.size());
      std::int64_t snap_id{};
      const auto [end, ec] =
          std::from_chars(snap_sv.data(), snap_sv.data() + snap_sv.size(), snap_id);
      if (ec != std::errc{} || end != snap_sv.data() + snap_sv.size() || snap_id <= 0) {
        return error(400, "invalid-request");
      }
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) return error(404, "unknown-user");
      store::Guests::SnapshotRestoreOptions opts;
      if (const auto* v = input.find("restoreInventory"); v && !v->is_null()) {
        opts.restore_inventory = v->as_bool();
      }
      if (const auto* v = input.find("restoreStars"); v && !v->is_null()) {
        opts.restore_stars = v->as_bool();
      }
      if (const auto* v = input.find("restoreExperience"); v && !v->is_null()) {
        opts.restore_experience = v->as_bool();
      }
      if (const auto* v = input.find("restoreTalents"); v && !v->is_null()) {
        opts.restore_talents = v->as_bool();
      }
      std::string note;
      if (const auto* raw_note = input.find("note"); raw_note && !raw_note->is_null()) {
        note = raw_note->as_string();
        if (!valid_audit_note(note)) return error(400, "invalid-request");
      }
      const auto now_ms = static_cast<std::int64_t>(sessions.unix_seconds() * 1000.0);
      const auto result =
          guests.admin_restore_snapshot(actor, *account, snap_id, opts, now_ms, note);
      if (!result.committed) {
        if (result.error == "admin-required") return error(403, result.error);
        if (result.error == "unknown-user" || result.error == "unknown-snapshot") {
          return error(404, result.error);
        }
        if (result.error == "empty-update") return error(409, result.error);
        return error(400, result.error);
      }
      sessions.refresh_admin_profile(*account);
      return {200, "{\"saved\":true,\"auditId\":" + std::to_string(result.audit_id) +
                       ",\"preRollbackSnapshotId\":" +
                       std::to_string(result.pre_rollback_snapshot_id) +
                       ",\"changedStacks\":" + std::to_string(result.changed_stacks) +
                       ",\"starsDelta\":" + std::to_string(result.stars_delta) +
                       ",\"expDelta\":" + std::to_string(result.exp_delta) + "}"};
    }
    if (user_kick || user_kill || user_heal || user_teleport || user_reset_talents ||
        user_reset_password) {
      auto id = route.substr(user_prefix.size());
      if (user_kick) id.remove_suffix(kick_suffix.size());
      else if (user_kill) id.remove_suffix(kill_suffix.size());
      else if (user_heal) id.remove_suffix(heal_suffix.size());
      else if (user_teleport) id.remove_suffix(teleport_suffix.size());
      else if (user_reset_talents) id.remove_suffix(reset_talents_suffix.size());
      else id.remove_suffix(reset_password_suffix.size());
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) return error(404, "unknown-user");
      const auto target_name = guests.name(*account);
      if (user_reset_password) {
        if (*account == actor) return error(400, "cannot-reset-self-password");
        const auto* raw_password = input.find("password");
        if (!raw_password || !raw_password->is_string()) return error(400, "invalid-password");
        bool clear_passkeys = true;
        if (const auto* raw_clear = input.find("clearPasskeys");
            raw_clear && !raw_clear->is_null()) {
          clear_passkeys = raw_clear->as_bool();
        }
        std::string note;
        if (const auto* raw_note = input.find("note"); raw_note && !raw_note->is_null()) {
          note = raw_note->as_string();
          if (!valid_audit_note(note)) return error(400, "invalid-request");
        }
        const auto result = guests.admin_reset_password(
            actor, *account, raw_password->as_string(), clear_passkeys, note);
        if (!result.committed) {
          if (result.error == "admin-required") return error(403, result.error);
          if (result.error == "unknown-user") return error(404, result.error);
          return error(400, result.error);
        }
        const auto kick_outcome = sessions.kick_admin_player(
            *account, "Password reset by administrator", wire::disconnect_reason::invalid_token);
        return {200, "{\"saved\":true,\"id\":" + core::quote_json(std::string(id)) +
                         ",\"name\":" + core::quote_json(result.target_name) +
                         ",\"clearedPasskeys\":" + std::to_string(result.cleared_passkeys) +
                         ",\"kicked\":" + std::to_string(kick_outcome.count) +
                         ",\"auditId\":" + std::to_string(result.audit_id) + "}"};
      }
      if (user_kick) {
        if (*account == actor) return error(400, "cannot-kick-self");
        std::string reason;
        if (const auto* raw = input.find("reason")) {
          reason = raw->as_string();
          if (!valid_audit_note(reason)) return error(400, "invalid-request");
        }
        const auto outcome = sessions.kick_admin_player(*account, reason);
        if (!outcome.ok) return error(409, outcome.error);
        std::string summary = "踢出在线玩家";
        if (!reason.empty()) summary += "（" + reason + "）";
        const auto audit = guests.admin_record_audit(
            actor, "kick", summary, std::string(id), target_name, false, "");
        return {200, "{\"kicked\":" + std::to_string(outcome.count) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (user_kill) {
        const auto outcome = sessions.kill_admin_player(*account);
        if (!outcome.ok) return error(409, outcome.error);
        const auto audit = guests.admin_record_audit(
            actor, "kill_player", "强制击杀在线玩家（" + outcome.map_id + "）",
            std::string(id), target_name, false, "");
        return {200, "{\"killed\":true,\"map\":" + core::quote_json(outcome.map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (user_heal) {
        const auto outcome = sessions.heal_admin_player(*account);
        if (!outcome.ok) return error(409, outcome.error);
        const auto audit = guests.admin_record_audit(
            actor, "heal_player", "为在线玩家恢复满血 / 复活（" + outcome.map_id + "）",
            std::string(id), target_name, false, "");
        return {200, "{\"healed\":true,\"map\":" + core::quote_json(outcome.map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      if (user_teleport) {
        const auto& map_id = input.at("map").as_string();
        std::optional<core::Vec2> pos;
        if (input.find("x") || input.find("y")) {
          const core::Vec2 parsed{input.at("x").as_number(), input.at("y").as_number()};
          if (!parsed.finite()) return error(400, "invalid-destination");
          pos = parsed;
        }
        const auto outcome = sessions.teleport_admin_player(*account, map_id, pos);
        if (!outcome.ok) {
          if (outcome.error == "unknown-map") return error(404, outcome.error);
          if (outcome.error == "invalid-destination") return error(400, outcome.error);
          return error(409, outcome.error);
        }
        const auto audit = guests.admin_record_audit(
            actor, "teleport", "将玩家传送至地图 " + map_id, std::string(id), target_name,
            false, "");
        return {200, "{\"teleported\":true,\"map\":" + core::quote_json(map_id) +
                         ",\"auditId\":" + std::to_string(audit.audit_id) + "}"};
      }
      const auto result = guests.admin_reset_talents(actor, *account);
      if (!result.committed) return mutation_result(result);
      sessions.refresh_admin_profile(*account);
      sessions.notify_admin_message(*account, "[ADMIN] 管理员已重置你的全部天赋点。");
      return {200, "{\"saved\":true,\"auditId\":" + std::to_string(result.audit_id) + "}"};
    }
      if (batch_ban) {
        const auto* raw_users = input.find("userIds");
        if (!raw_users || !raw_users->is_array() || raw_users->items().empty() ||
            raw_users->size() > 1000) {
          return error(400, "invalid-request");
        }
        std::optional<std::int64_t> duration_seconds;
        if (const auto* raw_dur = input.find("durationSeconds")) {
          if (!raw_dur->is_null()) {
            const auto dur = raw_dur->as_integer();
            if (dur < 0 || dur > std::numeric_limits<std::uint32_t>::max()) {
              return error(400, "invalid-ban-duration");
            }
            duration_seconds = dur;
          }
        }
        std::string note;
        if (const auto* raw_note = input.find("note")) {
          note = raw_note->as_string();
          if (!valid_audit_note(note)) return error(400, "invalid-request");
        }
        std::vector<std::string> resolved;
        std::set<std::string> seen;
        std::size_t missing_count{};
        std::optional<std::vector<store::AdminUser>> all_users_cache;
        for (const auto& entry : raw_users->items()) {
          const auto& query = entry.as_string();
          if (query.empty() || query.size() > 128) {
            ++missing_count;
            continue;
          }
          if (const auto by_id = guests.account_by_public_id(query)) {
            if (seen.insert(*by_id).second) resolved.push_back(*by_id);
            continue;
          }
          if (!all_users_cache) all_users_cache = guests.admin_users();
          bool matched = false;
          for (const auto& u : *all_users_cache) {
            if (u.name == query || store::public_account_id(u.account) == query) {
              if (seen.insert(u.account).second) resolved.push_back(u.account);
              matched = true;
            }
          }
          if (!matched) ++missing_count;
        }
        if (resolved.empty()) return error(404, "unknown-user");
        std::string summary;
        if (!duration_seconds) {
          summary = "批量永久封禁";
        } else if (*duration_seconds == 0) {
          summary = "批量解除封禁";
        } else {
          summary = "批量限时封禁 " + std::to_string(*duration_seconds) + " 秒";
        }
        if (!note.empty()) summary += " · " + note;
        const auto result = guests.admin_batch_ban(
            actor, resolved, duration_seconds, summary, sessions.unix_seconds());
        if (!result.committed) {
          if (result.error == "admin-required") return error(403, result.error);
          if (result.error == "empty-update") return error(409, result.error);
          return error(400, result.error);
        }
        const bool is_ban_action = !duration_seconds || *duration_seconds > 0;
        for (const auto& token : result.affected_tokens) {
          sessions.refresh_admin_ban(token);
          if (is_ban_action) {
            sessions.kick_admin_player(token, "Banned by administrator");
          }
        }
        return {200, "{\"saved\":true,\"affectedAccounts\":" +
                         std::to_string(result.affected_accounts) +
                         ",\"skippedAdmins\":" + std::to_string(result.skipped_admins) +
                         ",\"missingCount\":" + std::to_string(missing_count) +
                         ",\"auditId\":" + std::to_string(result.audit_id) +
                         ",\"summary\":" + core::quote_json(summary) + "}"};
      }
      if (broadcast_level) {
        const auto& scope = input.at("scope").as_string();
        if (scope != "all" && scope != "online" && scope != "users") {
          return error(400, "invalid-request");
        }
        const auto& mode_name = input.at("mode").as_string();
        store::LevelAdjustMode mode;
        if (mode_name == "set") {
          mode = store::LevelAdjustMode::set;
        } else if (mode_name == "cap") {
          mode = store::LevelAdjustMode::cap;
        } else if (mode_name == "delta") {
          mode = store::LevelAdjustMode::delta;
        } else if (mode_name == "scale") {
          mode = store::LevelAdjustMode::scale;
        } else {
          return error(400, "invalid-request");
        }
        const double value = input.at("value").as_number();
        bool reset_talents = false;
        if (const auto* raw = input.find("resetTalents")) reset_talents = raw->as_bool();
        bool exclude_banned = false;
        if (const auto* raw = input.find("excludeBanned")) exclude_banned = raw->as_bool();
        std::string note;
        if (const auto* raw_note = input.find("note")) {
          note = raw_note->as_string();
          if (!valid_audit_note(note)) return error(400, "invalid-request");
        }
        std::optional<std::vector<std::string>> targets;
        if (scope == "online") {
          targets = sessions.online_identities();
        } else if (scope == "users") {
          const auto* raw_users = input.find("userIds");
          if (!raw_users || !raw_users->is_array() || raw_users->items().empty() ||
              raw_users->size() > 1000) {
            return error(400, "invalid-request");
          }
          std::vector<std::string> resolved;
          std::set<std::string> seen;
          std::optional<std::vector<store::AdminUser>> all_users_cache;
          for (const auto& entry : raw_users->items()) {
            const auto& query = entry.as_string();
            if (query.empty() || query.size() > 128) continue;
            if (const auto by_id = guests.account_by_public_id(query)) {
              if (seen.insert(*by_id).second) resolved.push_back(*by_id);
              continue;
            }
            if (!all_users_cache) all_users_cache = guests.admin_users();
            for (const auto& u : *all_users_cache) {
              if (u.name == query || store::public_account_id(u.account) == query) {
                if (seen.insert(u.account).second) resolved.push_back(u.account);
              }
            }
          }
          if (resolved.empty()) return error(404, "unknown-user");
          targets = std::move(resolved);
        }
        const std::string scope_label =
            scope == "online" ? "在线玩家" : scope == "users" ? "指定玩家" : "全部玩家";
        const auto fmt_num = [](double v) {
          if (std::floor(v) == v) return std::to_string(static_cast<long long>(v));
          std::string s = std::to_string(v);
          while (s.size() > 2 && s.back() == '0') s.pop_back();
          if (s.back() == '.') s.pop_back();
          return s;
        };
        std::string action_desc;
        if (mode == store::LevelAdjustMode::set) {
          action_desc = "统一设为 " + fmt_num(value) + " 级";
        } else if (mode == store::LevelAdjustMode::cap) {
          action_desc = "封顶降至 " + fmt_num(value) + " 级";
        } else if (mode == store::LevelAdjustMode::delta) {
          action_desc = std::string(value >= 0 ? "增加 " : "降低 ") + fmt_num(std::abs(value)) + " 级";
        } else {
          action_desc = "按 ×" + fmt_num(value) + " 缩放等级";
        }
        std::string summary =
            "批量调级（" + scope_label + (exclude_banned ? "·不含封禁" : "") + "）：" + action_desc;
        if (reset_talents) summary += "（同时重置天赋）";
        if (!note.empty()) summary += " · " + note;
        const auto result = guests.admin_broadcast_level(
            actor, mode, value, targets, summary, scope_label, reset_talents, exclude_banned,
            sessions.unix_seconds());
        if (!result.committed) {
          if (result.error == "admin-required") return error(403, result.error);
          if (result.error == "no-recipients" || result.error == "empty-update") {
            return error(409, result.error);
          }
          return error(400, result.error);
        }
        for (const auto& token : result.affected_tokens) {
          sessions.refresh_admin_profile(token);
        }
        return {200, "{\"saved\":true,\"affectedAccounts\":" +
                         std::to_string(result.affected_accounts) +
                         ",\"talentsReset\":" + std::to_string(result.talents_reset) +
                         ",\"auditId\":" + std::to_string(result.audit_id) +
                         ",\"summary\":" + core::quote_json(summary) + "}"};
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
      std::size_t wrap_columns = 46;
      if (const auto* raw_wrap = input.find("wrapColumns"); raw_wrap && !raw_wrap->is_null()) {
        const auto value = raw_wrap->as_integer();
        if (value < 16 || value > 100) return error(400, "invalid-notice");
        wrap_columns = static_cast<std::size_t>(value);
      }
      try {
        const auto outcome = sessions.broadcast_notice_lines(
            message,
            {static_cast<std::uint8_t>(rgb >> 16), static_cast<std::uint8_t>(rgb >> 8),
             static_cast<std::uint8_t>(rgb)},
            wrap_columns);
        const std::string preview = truncate_utf8(message, 80);
        const std::string summary =
            "发送系统通知（" + std::to_string(outcome.recipients) + " 人在线" +
            (outcome.lines > 1 ? " · " + std::to_string(outcome.lines) + " 行" : "") +
            "）：" + preview;
        guests.admin_record_audit(actor, "notice", summary, color, "系统通知", false, "");
        return {200, "{\"recipients\":" + std::to_string(outcome.recipients) +
                         ",\"lines\":" + std::to_string(outcome.lines) + "}"};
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
            number > guests.progression().level_cap) {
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
      std::optional<std::uint32_t> level_cap;
      if (const auto* raw_cap = input.find("levelCap")) {
        const auto parsed = raw_cap->as_integer();
        if (parsed < 1 || parsed > static_cast<std::int64_t>(core::Progression::max_level)) {
          return error(400, "invalid-progression");
        }
        level_cap = static_cast<std::uint32_t>(parsed);
      }
      std::optional<std::uint32_t> tp_multiplier;
      if (const auto* raw_mult = input.find("tpMultiplier")) {
        const auto parsed = raw_mult->as_integer();
        if (parsed < 1 || parsed > 1000) {
          return error(400, "invalid-progression");
        }
        tp_multiplier = static_cast<std::uint32_t>(parsed);
      }
      std::optional<core::GameplayTuning> gameplay_tuning;
      const auto current_settings = (shop || input.find("gameplayTuning"))
                                        ? std::optional<store::WorldSettings>(
                                              guests.world_settings(false))
                                        : std::nullopt;
      if (const auto* raw_tuning = input.find("gameplayTuning")) {
        gameplay_tuning = core::GameplayTuning::from_json_object(
            *raw_tuning, current_settings->gameplay_tuning);
        if (!gameplay_tuning) {
          return error(400, "invalid-gameplay-tuning");
        }
      }
      if (current_settings) {
        const auto& effective_tuning =
            gameplay_tuning ? *gameplay_tuning : current_settings->gameplay_tuning;
        const auto& effective_shop = shop ? *shop : current_settings->shop;
        if (!shop_rules_satisfy_counts(catalog.effective_shop_rules(effective_tuning),
                                       effective_shop)) {
          return error(400, "insufficient-shoppable-petals");
        }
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
          fixed_cooldowns, shop, gameplay_tuning, level_cap, tp_multiplier);
      if (result.committed && (super_seconds || overrides)) sessions.reload_super_spawn_cooldowns();
      if (result.committed && (area_per_mob || area_overrides)) sessions.reload_spawn_area_settings();
      if (result.committed && gameplay_tuning) sessions.reload_gameplay_tuning();
      if (result.committed && (level_cap || tp_multiplier)) {
        for (const auto& token : sessions.online_identities()) {
          sessions.refresh_admin_profile(token);
        }
      }
      if (result.committed && cancel_mark_confinement) sessions.configure_marks();
      if (result.committed && (shop || gameplay_tuning)) {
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
      const bool admin_role = route.ends_with("/admin");
      auto id = route.substr(prefix.size());
      if (ban) id.remove_suffix(4);
      else if (admin_role) id.remove_suffix(6);
      const auto account = guests.account_by_public_id(std::string(id));
      if (!account) {
        return error(404, "unknown-user");
      }
      if (admin_role) {
        const bool is_admin = input.at("isAdmin").as_bool();
        const auto result = guests.admin_set_admin(actor, *account, is_admin);
        if (!result.committed) return mutation_result(result);
        sessions.notify_admin_message(
            *account, is_admin ? "[ADMIN] 你已被授予管理员权限。" : "[ADMIN] 你的管理员权限已被撤销。");
        return {200, "{\"saved\":true,\"isAdmin\":" + std::string(is_admin ? "true" : "false") +
                         ",\"auditId\":" + std::to_string(result.audit_id) + "}"};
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
            number > guests.progression().level_cap) {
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
