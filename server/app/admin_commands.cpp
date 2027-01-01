#include "app/session.hpp"
#include "app/session_profile.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "world/rarity_radius.hpp"
#include "world/world_catalog.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace florr::app {
namespace {

std::string to_lower_ascii(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const unsigned char c : text) {
    out.push_back(static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c));
  }
  return out;
}

std::string normalize_key(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const unsigned char c : text) {
    if (c == ' ' || c == '_' || c == '-' || c == '\t') continue;
    out.push_back(static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c));
  }
  return out;
}

std::vector<std::string> tokenize_args(std::string_view input) {
  std::vector<std::string> tokens;
  std::size_t i = 0;
  while (i < input.size()) {
    while (i < input.size() && (input[i] == ' ' || input[i] == '\t')) ++i;
    if (i >= input.size()) break;
    std::string token;
    if (input[i] == '"' || input[i] == '\'') {
      const char quote = input[i++];
      while (i < input.size() && input[i] != quote) {
        if (input[i] == '\\' && i + 1 < input.size()) ++i;
        token.push_back(input[i++]);
      }
      if (i < input.size() && input[i] == quote) ++i;
    } else {
      while (i < input.size() && input[i] != ' ' && input[i] != '\t') {
        token.push_back(input[i++]);
      }
    }
    if (!token.empty()) tokens.push_back(std::move(token));
  }
  return tokens;
}

std::optional<std::int64_t> parse_i64(std::string_view text) {
  if (text.empty()) return std::nullopt;
  std::int64_t value{};
  const auto [end, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
  if (ec != std::errc{} || end != text.data() + text.size()) return std::nullopt;
  return value;
}

std::optional<double> parse_number(std::string_view text) {
  if (text.empty()) return std::nullopt;
  try {
    std::size_t consumed{};
    const double value = std::stod(std::string(text), &consumed);
    if (consumed != text.size() || !std::isfinite(value)) return std::nullopt;
    return value;
  } catch (...) {
    return std::nullopt;
  }
}

std::string_view rarity_display(int rarity) {
  static constexpr std::array<std::string_view, 10> names{
      "Common", "Unusual", "Rare", "Epic", "Legendary",
      "Mythic", "Ultra",   "Super", "Eternal", "Unique",
  };
  return rarity >= 0 && rarity < static_cast<int>(names.size()) ? names[rarity] : "?";
}

std::optional<world::Rarity> parse_rarity(std::string_view raw) {
  if (const auto id = parse_i64(raw)) {
    return world::rarity_from_client(*id);
  }
  const auto key = normalize_key(raw);
  if (key == "common" || key == "c" || raw == "普通") return world::Rarity::common;
  if (key == "unusual" || key == "un" || raw == "罕见") return world::Rarity::unusual;
  if (key == "rare" || key == "r" || raw == "稀有") return world::Rarity::rare;
  if (key == "epic" || key == "e" || raw == "史诗") return world::Rarity::epic;
  if (key == "legendary" || key == "leg" || key == "l" || raw == "传奇") {
    return world::Rarity::legendary;
  }
  if (key == "mythic" || key == "myth" || key == "m" || raw == "神话") {
    return world::Rarity::mythic;
  }
  if (key == "ultra" || key == "ult" || key == "u" || raw == "究极") {
    return world::Rarity::ultra;
  }
  if (key == "super" || key == "sup" || key == "s" || raw == "超级") {
    return world::Rarity::super;
  }
  if (key == "eternal" || key == "ete" || key == "et" || raw == "永恒") {
    return world::Rarity::eternal;
  }
  if (key == "unique" || key == "uni" || key == "uq" || raw == "唯一") {
    return world::Rarity::unique;
  }
  return std::nullopt;
}

template <typename T>
struct LookupResult {
  const T* match{};
  std::vector<std::string> ambiguous;
};

LookupResult<world::MobDefinition> find_mob_definition(const world::WorldCatalog& catalog,
                                                       std::string_view query) {
  if (query.empty()) return {};
  auto id_view = query;
  if (id_view.front() == '#') id_view.remove_prefix(1);
  if (const auto id = parse_i64(id_view)) {
    if (const auto kind = world::mob_from_client(*id)) {
      if (const auto* def = catalog.find_mob(*kind); def && def->role != world::MobRole::segment) {
        return {def, {}};
      }
    }
    return {};
  }
  const auto needle = normalize_key(query);
  if (needle.empty()) return {};
  std::vector<const world::MobDefinition*> prefixes;
  for (const auto& def : catalog.mobs()) {
    if (def.role == world::MobRole::segment) continue;
    const auto sid = normalize_key(world::mob_sid(def.kind));
    const auto name = normalize_key(def.name);
    if (sid == needle || name == needle) {
      return {&def, {}};
    }
    if (sid.starts_with(needle) || name.starts_with(needle)) {
      prefixes.push_back(&def);
    }
  }
  if (prefixes.size() == 1) return {prefixes.front(), {}};
  LookupResult<world::MobDefinition> res;
  for (std::size_t i = 0; i < std::min<std::size_t>(prefixes.size(), 5); ++i) {
    res.ambiguous.push_back(prefixes[i]->name);
  }
  return res;
}

LookupResult<world::PetalDefinition> find_petal_definition(const world::WorldCatalog& catalog,
                                                           std::string_view query) {
  if (query.empty()) return {};
  auto id_view = query;
  if (id_view.front() == '#') id_view.remove_prefix(1);
  if (const auto id = parse_i64(id_view)) {
    if (const auto kind = world::petal_from_client(*id)) {
      if (const auto* def = catalog.find_petal(*kind)) return {def, {}};
    }
    return {};
  }
  const auto needle = normalize_key(query);
  if (needle.empty()) return {};
  std::vector<const world::PetalDefinition*> prefixes;
  for (const auto& def : catalog.petals()) {
    const auto sid = normalize_key(world::petal_sid(def.kind));
    const auto name = normalize_key(def.name);
    if (sid == needle || name == needle) {
      return {&def, {}};
    }
    if (sid.starts_with(needle) || name.starts_with(needle)) {
      prefixes.push_back(&def);
    }
  }
  if (prefixes.size() == 1) return {prefixes.front(), {}};
  LookupResult<world::PetalDefinition> res;
  for (std::size_t i = 0; i < std::min<std::size_t>(prefixes.size(), 5); ++i) {
    res.ambiguous.push_back(prefixes[i]->name);
  }
  return res;
}

struct ParsedDuration {
  bool valid{};
  std::optional<std::int64_t> seconds;  // nullopt = permanent
  std::string label;
};

ParsedDuration parse_ban_duration(std::string_view raw) {
  const auto low = to_lower_ascii(raw);
  if (low == "perm" || low == "permanent" || low == "forever" || raw == "永久") {
    return {true, std::nullopt, "永久"};
  }
  if (raw.empty()) return {};
  std::int64_t multiplier = 1;
  std::string_view number = low;
  if (low.ends_with('s')) {
    number.remove_suffix(1);
  } else if (low.ends_with('m')) {
    multiplier = 60;
    number.remove_suffix(1);
  } else if (low.ends_with('h')) {
    multiplier = 3600;
    number.remove_suffix(1);
  } else if (low.ends_with('d')) {
    multiplier = 86400;
    number.remove_suffix(1);
  } else if (low.ends_with('w')) {
    multiplier = 7 * 86400;
    number.remove_suffix(1);
  } else if (raw.ends_with("秒")) {
    number = raw.substr(0, raw.size() - 3);
  } else if (raw.ends_with("分")) {
    multiplier = 60;
    number = raw.substr(0, raw.size() - 3);
  } else if (raw.ends_with("时")) {
    multiplier = 3600;
    number = raw.substr(0, raw.size() - 3);
  } else if (raw.ends_with("天")) {
    multiplier = 86400;
    number = raw.substr(0, raw.size() - 3);
  }
  const auto amount = parse_i64(number);
  if (!amount || *amount <= 0) return {};
  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  if (*amount > max_u32 / multiplier) return {};
  const std::int64_t total = *amount * multiplier;
  return {true, total, std::string(raw)};
}

std::optional<std::int64_t> parse_star_amount(std::string_view raw) {
  if (raw.empty()) return std::nullopt;
  const auto low = to_lower_ascii(raw);
  std::int64_t multiplier = 1;
  std::string_view number = low;
  if (low.ends_with('k')) {
    multiplier = 1000;
    number.remove_suffix(1);
  } else if (low.ends_with('w')) {
    multiplier = 10000;
    number.remove_suffix(1);
  } else if (low.ends_with('m')) {
    multiplier = 1000000;
    number.remove_suffix(1);
  } else if (raw.ends_with("万")) {
    multiplier = 10000;
    number = raw.substr(0, raw.size() - 3);
  }
  const auto base = parse_i64(number);
  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  if (!base || *base < 1 || *base > max_u32 / multiplier) return std::nullopt;
  return *base * multiplier;
}

std::string join_tokens(const std::vector<std::string>& tokens, std::size_t begin, std::size_t end) {
  std::string out;
  for (std::size_t i = begin; i < end; ++i) {
    if (i > begin) out += ' ';
    out += tokens[i];
  }
  return out;
}

std::string map_revision_string(const world::WorldInstance& instance) {
  return std::to_string(instance.id().value()) + ":" + std::to_string(instance.map_revision());
}

std::optional<std::string> resolve_map_name(std::string_view raw, const WorldRouter* router,
                                            const world::WorldInstance* fallback_world) {
  static constexpr std::array<std::pair<std::string_view, std::string_view>, 12> aliases{{
      {"花园", "garden"},
      {"沙漠", "desert"},
      {"海洋", "ocean"},
      {"丛林", "jungle"},
      {"地狱", "hel"},
      {"蚂蚁地狱", "ant_hell"},
      {"蚁穴", "ant_hell"},
      {"下水道", "sewers"},
      {"金字塔", "pyramid"},
      {"工厂", "factory"},
      {"训练场", "training_grounds"},
      {"新手场", "training_grounds"},
  }};
  std::string candidate(raw);
  for (const auto& [alias, id] : aliases) {
    if (raw == alias) {
      candidate = std::string(id);
      break;
    }
  }
  const auto needle = normalize_key(candidate);
  if (needle.empty() || needle == "crystalroom") return std::nullopt;
  if (router) {
    for (const auto& [id, instance] : router->worlds()) {
      (void)instance;
      if (id == "crystal_room" || id.starts_with("crystal_room:") || id.starts_with("mound-")) {
        continue;
      }
      if (id == candidate || normalize_key(id) == needle) return id;
    }
    for (const auto& [id, map] : router->maps()) {
      (void)map;
      if (id == "crystal_room") continue;
      if (id == candidate || normalize_key(id) == needle) return id;
    }
  } else if (fallback_world) {
    const auto& id = fallback_world->map().map_id();
    if (id == candidate || normalize_key(id) == needle) return id;
  }
  return std::nullopt;
}

std::optional<core::Vec2> find_spawn_point(const world::GardenMap& map, core::Vec2 origin,
                                           double clearance) {
  const double wall_radius = world::GardenMap::mob_wall_radius(clearance);
  auto valid = [&](core::Vec2 point) {
    return point.finite() && !map.mob_blocked(point, clearance) &&
           map.reachable(point, wall_radius);
  };
  if (valid(origin)) return origin;
  const std::array<double, 9> radii{
      16.0,
      32.0,
      48.0,
      std::max(64.0, clearance * 0.5),
      std::max(80.0, clearance + 8.0),
      std::max(110.0, clearance + 36.0),
      std::max(140.0, clearance + 72.0),
      std::max(180.0, clearance + 120.0),
      std::max(240.0, clearance + 180.0),
  };
  constexpr double kPi = 3.14159265358979323846;
  for (const double r : radii) {
    for (int step = 0; step < 24; ++step) {
      const double angle = (2.0 * kPi * step) / 24.0;
      const core::Vec2 candidate{origin.x + std::cos(angle) * r, origin.y + std::sin(angle) * r};
      // Require clear line of sight from the admin's position so !spawn never
      // jumps across a wall into a neighboring room or tunnel.
      if (valid(candidate) && map.has_line_of_sight(origin, candidate)) {
        return candidate;
      }
    }
  }
  return std::nullopt;
}

}  // namespace

bool Sessions::handle_admin_chat_command(LogicalSession& state, std::string_view message) {
  if (!guests_.is_admin(state.identity)) return false;
  const auto tokens = tokenize_args(message);
  if (tokens.empty()) return false;
  const auto verb = to_lower_ascii(tokens[0]);
  if (verb != "!help" && verb != "!spawn" && verb != "!give" && verb != "!giveall" &&
      verb != "!giverandom" && verb != "!givestar" && verb != "!star" && verb != "!stars" &&
      verb != "!giveallstar" && verb != "!starall" && verb != "!starsall" &&
      verb != "!giverandomstar" && verb != "!starrandom" && verb != "!undo" && verb != "!ban" &&
      verb != "!unban" && verb != "!unhel" && verb != "!release" && verb != "!tp" &&
      verb != "!tphere" && verb != "!restart" && verb != "!shutdown" && verb != "!cancelrestart" &&
      verb != "!status" && verb != "!kick" && verb != "!kill" && verb != "!heal" &&
      verb != "!clearmobs" && verb != "!cleardrops" && verb != "!shift") {
    return false;
  }

  auto reply = [&](std::string_view text) {
    social_notice(state, text);
  };
  log_activity(state, "admin_cmd", "{\"cmd\":" + core::quote_json(message) + "}");

  if (verb == "!help") {
    reply("[ADMIN 指令帮助]");
    reply("/global <内容> / /map <内容> — 通过原生频道发送全服/地图聊天");
    reply("!spawn <怪物> <稀有度> [数量] — 在当前位置刷怪（支持 !undo）");
    reply("!give <玩家> <花瓣> <稀有度> [数量] — 给玩家发花瓣（支持 !undo）");
    reply("!giveall <all|online> <花瓣> <稀有度> [数量] — 全服/在线发花瓣（支持 !undo）");
    reply("!giverandom <人数N> [all|online] <花瓣> <稀有度> [数量] — 随机抽 N 人发花瓣（支持 !undo）");
    reply("!givestar <玩家> <数量如 10000/10k/5w> — 给单人发 Stars（支持 !undo）");
    reply("!giveallstar <all|online|random N> <数量> / !giverandomstar <人数N> [all|online] <数量> — 群体/随机发 Stars");
    reply("!undo [记录ID] — 撤销最近一次或指定 ID 的可撤销操作");
    reply("!ban <玩家> <1h/7d/perm> / !unban <玩家> — 封禁或解封（支持 !undo）");
    reply("!unhel <玩家> [stay] — 解除地狱禁足并送回花园（加 stay 仅解除禁足，支持 !undo）");
    reply("!tp <玩家|地图|x y> / !tphere <玩家> — 传送或拉取玩家到身边");
    reply("!kick <玩家> [原因] / !kill <玩家> / !heal [玩家|self|all] — 踢出、击杀或治疗/复活");
    reply("!clearmobs [all] / !cleardrops / !shift — 清怪、清掉落或触发金字塔换图");
    reply("!status / !restart [秒=10] [原因] / !shutdown [秒=10] [原因] / !cancelrestart — 状态与启停控制");
    return true;
  }

  const auto resolve_account = [&](std::string_view name) -> std::optional<std::string> {
    const auto low = to_lower_ascii(name);
    if (low == "self" || low == "@me" || low == "me") return state.identity;
    return social_target(name);
  };

  if (verb == "!spawn") {
    if (tokens.size() < 3) {
      reply("[ADMIN] 用法：!spawn <怪物> <稀有度> [数量]");
      return true;
    }
    auto* instance = state.world;
    if (!state.playing || !instance || !instance->catalog()) {
      reply("[ADMIN] 请先进入地图存活后再使用 !spawn。");
      return true;
    }
    std::size_t end = tokens.size();
    std::int64_t count = 1;
    if (tokens.size() >= 4) {
      if (const auto parsed = parse_i64(tokens.back())) {
        if (*parsed < 1 || *parsed > 100) {
          reply("[ADMIN] 刷怪数量须为 1 ~ 100 的整数。");
          return true;
        }
        count = *parsed;
        --end;
      }
    }
    const auto rarity = parse_rarity(tokens[end - 1]);
    if (!rarity) {
      reply("[ADMIN] 未知稀有度：" + tokens[end - 1]);
      return true;
    }
    const auto mob_query = join_tokens(tokens, 1, end - 1);
    const auto found = find_mob_definition(*instance->catalog(), mob_query);
    if (!found.match) {
      if (!found.ambiguous.empty()) {
        reply("[ADMIN] 怪物名不唯一，请精确输入：" + join_tokens(found.ambiguous, 0, found.ambiguous.size()));
      } else {
        reply("[ADMIN] 未找到怪物：" + mob_query);
      }
      return true;
    }
    if (!found.match->rarities[*rarity]) {
      reply("[ADMIN] 怪物 " + found.match->name + " 不支持稀有度 " +
            std::string(rarity_display(world::client_rarity(*rarity))) + "。");
      return true;
    }
    core::Vec2 origin{state.entity_x, state.entity_y};
    if (const auto* active_body = state.body.valid() ? instance->bodies().find(state.body) : nullptr) {
      origin = active_body->position;
    } else if (const auto* player = instance->players().find_account(state.account)) {
      if (const auto* body = instance->bodies().find(player->body)) {
        origin = body->position;
      }
    }
    const double clearance =
        world::radius_for_rarity(found.match->simulation_radius_max, *rarity);
    const auto point = find_spawn_point(instance->map(), origin, clearance);
    if (!point) {
      reply("[ADMIN] 当前位置空间不足，无法容纳所选怪物，请移至空旷处。");
      return true;
    }
    const auto batch =
        instance->spawn_mobs_at_tracked(found.match->kind, *rarity, *point, static_cast<std::size_t>(count));
    if (batch.positions.empty()) {
      reply("[ADMIN] 当前地图怪物数量已达上限。");
      return true;
    }
    const auto map_id = instance->map().map_id();
    const auto rev = map_revision_string(*instance);
    std::string undo_payload = "{\"kind\":\"spawn\",\"map\":" + core::quote_json(map_id) +
                               ",\"revision\":" + core::quote_json(rev) + ",\"entities\":[";
    for (std::size_t i = 0; i < batch.entities.size(); ++i) {
      if (i) undo_payload += ',';
      undo_payload += '[' + std::to_string(batch.entities[i].slot) + ',' +
                      std::to_string(batch.entities[i].generation) + ']';
    }
    undo_payload += "]}";
    const std::string summary =
        "在 " + map_id + " 生成 " + std::to_string(batch.positions.size()) + " 只 " +
        std::string(rarity_display(world::client_rarity(*rarity))) + " " + found.match->name +
        "（" + std::to_string(std::llround(point->x)) + ", " +
        std::to_string(std::llround(point->y)) + "）";
    const auto audit = guests_.admin_record_audit(state.identity, "spawn", summary, map_id, map_id,
                                                  true, undo_payload);
    reply("[ADMIN] 已生成 " + std::to_string(batch.positions.size()) + " 只 " +
          std::string(rarity_display(world::client_rarity(*rarity))) + " " + found.match->name +
          "（#" + std::to_string(audit.audit_id) + "，可用 !undo 撤回）");
    return true;
  }

  if (verb == "!give") {
    if (tokens.size() < 4) {
      reply("[ADMIN] 用法：!give <玩家名> <花瓣> <稀有度> [数量]");
      return true;
    }
    const auto* catalog = world_ ? world_->catalog() : nullptr;
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    const auto target_account = resolve_account(tokens[1]);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    std::size_t end = tokens.size();
    std::int64_t count = 1;
    if (tokens.size() >= 5) {
      if (const auto parsed = parse_i64(tokens.back())) {
        if (*parsed < 1 || *parsed > std::numeric_limits<std::uint32_t>::max()) {
          reply("[ADMIN] 数量须为 1 ~ 4294967295 的整数。");
          return true;
        }
        count = *parsed;
        --end;
      }
    }
    const auto rarity = parse_rarity(tokens[end - 1]);
    if (!rarity) {
      reply("[ADMIN] 未知稀有度：" + tokens[end - 1]);
      return true;
    }
    const auto petal_query = join_tokens(tokens, 2, end - 1);
    const auto found = find_petal_definition(*catalog, petal_query);
    if (!found.match) {
      if (!found.ambiguous.empty()) {
        reply("[ADMIN] 花瓣名不唯一，请精确输入：" + join_tokens(found.ambiguous, 0, found.ambiguous.size()));
      } else {
        reply("[ADMIN] 未找到花瓣：" + petal_query);
      }
      return true;
    }
    if (!found.match->rarities[*rarity]) {
      reply("[ADMIN] 花瓣 " + found.match->name + " 不支持稀有度 " +
            std::string(rarity_display(world::client_rarity(*rarity))) + "。");
      return true;
    }
    const std::vector<store::InventoryEntry> items{
        {world::client_petal(found.match->kind),
         static_cast<int>(world::client_rarity(*rarity)), count}};
    const auto result = guests_.admin_bulk_grant_user(state.identity, *target_account, std::nullopt,
                                                      items, store::BulkGrantMode::add);
    if (!result.committed) {
      reply("[ADMIN] 发放失败：" + result.error);
      return true;
    }
    refresh_admin_profile(*target_account);
    const auto target_name = guests_.name(*target_account);
    reply("[ADMIN] 已向 " + (target_name.empty() ? tokens[1] : target_name) + " 发放 " +
          std::string(rarity_display(world::client_rarity(*rarity))) + " " + found.match->name +
          " ×" + std::to_string(count) + "（#" + std::to_string(result.audit_id) +
          "，可用 !undo 撤回）");
    return true;
  }

  if (verb == "!giveall" || verb == "!giverandom") {
    const auto* catalog = world_ ? world_->catalog() : nullptr;
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    std::optional<std::size_t> random_count;
    bool online_only = false;
    std::size_t petal_start = 2;
    if (verb == "!giverandom") {
      if (tokens.size() < 4) {
        reply("[ADMIN] 用法：!giverandom <人数N> [all|online] <花瓣> <稀有度> [数量]");
        return true;
      }
      const auto n = parse_i64(tokens[1]);
      if (!n || *n < 1 || *n > 100000) {
        reply("[ADMIN] 随机抽取人数须为 1 ~ 100000 的整数。");
        return true;
      }
      random_count = static_cast<std::size_t>(*n);
      const auto maybe_scope = to_lower_ascii(tokens[2]);
      if (maybe_scope == "all" || tokens[2] == "全部") {
        petal_start = 3;
      } else if (maybe_scope == "online" || tokens[2] == "在线") {
        online_only = true;
        petal_start = 3;
      }
    } else {
      if (tokens.size() < 4) {
        reply("[ADMIN] 用法：!giveall <all|online|random N> <花瓣> <稀有度> [数量]");
        return true;
      }
      const auto scope_arg = to_lower_ascii(tokens[1]);
      if (scope_arg == "all" || tokens[1] == "全部") {
        petal_start = 2;
      } else if (scope_arg == "online" || tokens[1] == "在线") {
        online_only = true;
        petal_start = 2;
      } else if (scope_arg == "random" || scope_arg == "onlinerandom" || tokens[1] == "随机") {
        if (tokens.size() < 5) {
          reply("[ADMIN] 用法：!giveall random <人数N> <花瓣> <稀有度> [数量]");
          return true;
        }
        const auto n = parse_i64(tokens[2]);
        if (!n || *n < 1 || *n > 100000) {
          reply("[ADMIN] 随机抽取人数须为 1 ~ 100000 的整数。");
          return true;
        }
        random_count = static_cast<std::size_t>(*n);
        online_only = scope_arg == "onlinerandom";
        petal_start = 3;
      } else {
        reply("[ADMIN] 范围请填 all（全部）、online（在线）或 random <人数>。");
        return true;
      }
    }
    if (tokens.size() < petal_start + 2) {
      reply(random_count ? "[ADMIN] 用法：!giverandom <人数N> [all|online] <花瓣> <稀有度> [数量]"
                         : "[ADMIN] 用法：!giveall <all|online> <花瓣> <稀有度> [数量]");
      return true;
    }
    std::optional<std::vector<std::string>> targets;
    if (online_only) {
      targets = online_identities();
    }
    const std::string scope_label =
        random_count
            ? ((online_only ? "在线随机 " : "全服随机 ") + std::to_string(*random_count) + " 人")
            : (online_only ? "在线玩家" : "全部玩家");
    std::size_t end = tokens.size();
    std::int64_t count = 1;
    if (tokens.size() >= petal_start + 3) {
      if (const auto parsed = parse_i64(tokens.back())) {
        if (*parsed < 1 || *parsed > std::numeric_limits<std::uint32_t>::max()) {
          reply("[ADMIN] 数量须为 1 ~ 4294967295 的整数。");
          return true;
        }
        count = *parsed;
        --end;
      }
    }
    const auto rarity = parse_rarity(tokens[end - 1]);
    if (!rarity) {
      reply("[ADMIN] 未知稀有度：" + tokens[end - 1]);
      return true;
    }
    const auto petal_query = join_tokens(tokens, petal_start, end - 1);
    const auto found = find_petal_definition(*catalog, petal_query);
    if (!found.match) {
      if (!found.ambiguous.empty()) {
        reply("[ADMIN] 花瓣名不唯一，请精确输入：" + join_tokens(found.ambiguous, 0, found.ambiguous.size()));
      } else {
        reply("[ADMIN] 未找到花瓣：" + petal_query);
      }
      return true;
    }
    if (!found.match->rarities[*rarity]) {
      reply("[ADMIN] 花瓣 " + found.match->name + " 不支持稀有度 " +
            std::string(rarity_display(world::client_rarity(*rarity))) + "。");
      return true;
    }
    const std::vector<store::InventoryEntry> items{
        {world::client_petal(found.match->kind),
         static_cast<int>(world::client_rarity(*rarity)), count}};
    const std::string item_desc =
        std::string(rarity_display(world::client_rarity(*rarity))) + " " + found.match->name +
        " ×" + std::to_string(count);
    const bool exclude_banned = random_count.has_value();
    const std::string summary =
        (random_count ? "随机发放（" : "全服发放（") + scope_label +
        (exclude_banned ? "·不含封禁" : "") + "）：" + item_desc;
    const auto result = guests_.admin_broadcast_grant(state.identity, items, 0, targets, summary,
                                                      scope_label, random_count, exclude_banned,
                                                      unix_seconds());
    if (!result.committed) {
      reply(result.error == "no-recipients" ? "[ADMIN] 当前范围内没有符合条件的目标玩家。"
                                            : "[ADMIN] 发放失败：" + result.error);
      return true;
    }
    const std::string winner_notice =
        random_count ? "[ADMIN] 恭喜你被随机抽中，获得 " + item_desc + "！" : std::string{};
    for (const auto& token : result.affected_tokens) {
      refresh_admin_profile(token);
      if (random_count) {
        notify_admin_message(token, winner_notice);
      }
    }
    std::string winners_text;
    if (random_count && !result.recipients.empty()) {
      winners_text = "；中奖：";
      const std::size_t preview = std::min<std::size_t>(result.recipients.size(), 8);
      for (std::size_t i = 0; i < preview; ++i) {
        if (i) winners_text += "、";
        const auto& rec = result.recipients[i];
        winners_text += rec.name.empty() ? rec.id.substr(0, std::min<std::size_t>(rec.id.size(), 8))
                                         : rec.name;
      }
      if (result.affected_accounts > preview) {
        winners_text += " 等";
      }
    }
    reply("[ADMIN] 已向" + scope_label + "发放 " + item_desc + "（影响 " +
          std::to_string(result.affected_accounts) + " 人" + winners_text + "，#" +
          std::to_string(result.audit_id) + "，可用 !undo 撤回）");
    return true;
  }

  if (verb == "!givestar" || verb == "!star" || verb == "!stars") {
    if (tokens.size() != 3) {
      reply("[ADMIN] 用法：!givestar <玩家名|self> <数量如 10000/10k/5w>");
      return true;
    }
    const auto target_account = resolve_account(tokens[1]);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    const auto amount = parse_star_amount(tokens[2]);
    if (!amount) {
      reply("[ADMIN] Stars 数量须为 1 ~ 4294967295（支持 k / w / 万 / m 简写）。");
      return true;
    }
    const auto result = guests_.admin_merge_user(state.identity, *target_account, {}, std::nullopt,
                                                 std::nullopt, *amount);
    if (!result.committed) {
      reply("[ADMIN] 发放失败：" + result.error);
      return true;
    }
    if (result.audit_id == 0) {
      reply("[ADMIN] 该玩家 Stars 已达上限，未产生变动。");
      return true;
    }
    refresh_admin_profile(*target_account);
    if (*target_account != state.identity) {
      notify_admin_message(*target_account,
                           "[ADMIN] 管理员向你发放了 " + std::to_string(*amount) + " Stars！");
    }
    const auto target_name = guests_.name(*target_account);
    reply("[ADMIN] 已向 " + (target_name.empty() ? tokens[1] : target_name) + " 发放 +" +
          std::to_string(*amount) + " Stars（#" + std::to_string(result.audit_id) +
          "，可用 !undo 撤回）");
    return true;
  }

  if (verb == "!giveallstar" || verb == "!starall" || verb == "!starsall" ||
      verb == "!giverandomstar" || verb == "!starrandom") {
    const bool is_random_verb = verb == "!giverandomstar" || verb == "!starrandom";
    std::optional<std::size_t> random_count;
    bool online_only = false;
    std::size_t amount_idx = 2;
    if (is_random_verb) {
      if (tokens.size() < 3 || tokens.size() > 4) {
        reply("[ADMIN] 用法：!giverandomstar <人数N> [all|online] <数量如 10000/10k/5w>");
        return true;
      }
      const auto n = parse_i64(tokens[1]);
      if (!n || *n < 1 || *n > 100000) {
        reply("[ADMIN] 随机抽取人数须为 1 ~ 100000 的整数。");
        return true;
      }
      random_count = static_cast<std::size_t>(*n);
      if (tokens.size() == 4) {
        const auto scope_arg = to_lower_ascii(tokens[2]);
        if (scope_arg == "all" || tokens[2] == "全部") {
          online_only = false;
        } else if (scope_arg == "online" || tokens[2] == "在线") {
          online_only = true;
        } else {
          reply("[ADMIN] 范围请填 all（全部）或 online（在线）。");
          return true;
        }
        amount_idx = 3;
      } else {
        amount_idx = 2;
      }
    } else {
      if (tokens.size() < 3 || tokens.size() > 4) {
        reply("[ADMIN] 用法：!giveallstar <all|online|random N> <数量如 10000/10k/5w>");
        return true;
      }
      const auto scope_arg = to_lower_ascii(tokens[1]);
      if (scope_arg == "all" || tokens[1] == "全部") {
        if (tokens.size() != 3) {
          reply("[ADMIN] 用法：!giveallstar all <数量>");
          return true;
        }
        amount_idx = 2;
      } else if (scope_arg == "online" || tokens[1] == "在线") {
        if (tokens.size() != 3) {
          reply("[ADMIN] 用法：!giveallstar online <数量>");
          return true;
        }
        online_only = true;
        amount_idx = 2;
      } else if (scope_arg == "random" || scope_arg == "onlinerandom" || tokens[1] == "随机") {
        if (tokens.size() != 4) {
          reply("[ADMIN] 用法：!giveallstar random <人数N> <数量>");
          return true;
        }
        const auto n = parse_i64(tokens[2]);
        if (!n || *n < 1 || *n > 100000) {
          reply("[ADMIN] 随机抽取人数须为 1 ~ 100000 的整数。");
          return true;
        }
        random_count = static_cast<std::size_t>(*n);
        online_only = scope_arg == "onlinerandom";
        amount_idx = 3;
      } else {
        reply("[ADMIN] 范围请填 all（全部）、online（在线）或 random <人数>。");
        return true;
      }
    }
    const auto amount = parse_star_amount(tokens[amount_idx]);
    if (!amount) {
      reply("[ADMIN] Stars 数量须为 1 ~ 4294967295（支持 k / w / 万 / m 简写）。");
      return true;
    }
    std::optional<std::vector<std::string>> targets;
    if (online_only) {
      targets = online_identities();
    }
    const std::string scope_label =
        random_count
            ? ((online_only ? "在线随机 " : "全服随机 ") + std::to_string(*random_count) + " 人")
            : (online_only ? "在线玩家" : "全部玩家");
    const std::string reward_desc = "+" + std::to_string(*amount) + " Stars";
    const bool exclude_banned = random_count.has_value();
    const std::string summary =
        (random_count ? "随机发放（" : "全服发放（") + scope_label +
        (exclude_banned ? "·不含封禁" : "") + "）：" + reward_desc;
    const auto result = guests_.admin_broadcast_grant(
        state.identity, {}, static_cast<std::uint32_t>(*amount), targets, summary, scope_label,
        random_count, exclude_banned, unix_seconds());
    if (!result.committed) {
      reply(result.error == "no-recipients" ? "[ADMIN] 当前范围内没有符合条件的目标玩家。"
                                            : "[ADMIN] 发放失败：" + result.error);
      return true;
    }
    const std::string winner_notice =
        random_count ? "[ADMIN] 恭喜你被随机抽中，获得 " + reward_desc + "！" : std::string{};
    for (const auto& token : result.affected_tokens) {
      refresh_admin_profile(token);
      if (random_count) {
        notify_admin_message(token, winner_notice);
      }
    }
    std::string winners_text;
    if (random_count && !result.recipients.empty()) {
      winners_text = "；中奖：";
      const std::size_t preview = std::min<std::size_t>(result.recipients.size(), 8);
      for (std::size_t i = 0; i < preview; ++i) {
        if (i) winners_text += "、";
        const auto& rec = result.recipients[i];
        winners_text += rec.name.empty() ? rec.id.substr(0, std::min<std::size_t>(rec.id.size(), 8))
                                         : rec.name;
      }
      if (result.affected_accounts > preview) {
        winners_text += " 等";
      }
    }
    reply("[ADMIN] 已向" + scope_label + "发放 " + reward_desc + "（影响 " +
          std::to_string(result.affected_accounts) + " 人" + winners_text + "，#" +
          std::to_string(result.audit_id) + "，可用 !undo 撤回）");
    return true;
  }

  if (verb == "!undo") {
    std::int64_t audit_id = 0;
    if (tokens.size() == 1) {
      const auto self_public_id = store::public_account_id(state.identity);
      for (const auto& entry : guests_.admin_audit_logs(50)) {
        if (entry.undoable && entry.undone_at.empty() && entry.actor_id == self_public_id) {
          audit_id = entry.id;
          break;
        }
      }
      if (audit_id <= 0) {
        reply("[ADMIN] 你最近没有可撤销的操作；如需撤销指定记录请用 !undo <记录ID>。");
        return true;
      }
    } else if (tokens.size() == 2) {
      std::string_view raw_id = tokens[1];
      if (!raw_id.empty() && raw_id.front() == '#') raw_id.remove_prefix(1);
      const auto parsed = parse_i64(raw_id);
      if (!parsed || *parsed <= 0) {
        reply("[ADMIN] 无效的记录 ID：" + tokens[1]);
        return true;
      }
      audit_id = *parsed;
    } else {
      reply("[ADMIN] 用法：!undo [记录ID]");
      return true;
    }
    const auto record = guests_.admin_audit_record(audit_id);
    if (!record) {
      reply("[ADMIN] 未找到操作记录 #" + std::to_string(audit_id) + "。");
      return true;
    }
    if (!record->undoable) {
      reply("[ADMIN] 记录 #" + std::to_string(audit_id) + " 不支持撤销。");
      return true;
    }
    if (!record->undone_at.empty()) {
      reply("[ADMIN] 记录 #" + std::to_string(audit_id) + " 已被撤销过。");
      return true;
    }
    if (record->action == "spawn" || record->action == "spawn_mob" ||
        record->action == "spawn_sacrifice") {
      try {
        const auto payload = core::parse_json(record->undo_payload);
        const auto& map_id = payload.at("map").as_string();
        const auto& revision = payload.at("revision").as_string();
        world::WorldInstance* instance =
            router_ ? router_->admin_world(map_id)
                    : (world_ && world_->map().map_id() == map_id ? world_ : nullptr);
        if (!instance) {
          reply("[ADMIN] 撤销失败：地图 " + map_id + " 当前不可用。");
          return true;
        }
        if (map_revision_string(*instance) != revision || instance->pyramid_changing()) {
          reply("[ADMIN] 撤销失败：地图已重建，原刷怪实体已不存在。");
          return true;
        }
        std::vector<core::EntityId> entities;
        const auto& list = payload.at("entities").items();
        entities.reserve(list.size());
        for (const auto& entry : list) {
          entities.push_back(core::EntityId{instance->id(),
                                            static_cast<std::uint32_t>(entry.at(0).as_integer()),
                                            static_cast<std::uint32_t>(entry.at(1).as_integer())});
        }
        const auto marked = guests_.admin_mark_audit_undone(state.identity, audit_id);
        if (!marked.committed) {
          reply("[ADMIN] 撤销失败：" + marked.error);
          return true;
        }
        const auto despawned = instance->despawn_mobs(entities);
        reply("[ADMIN] 已撤销刷怪 #" + std::to_string(audit_id) + "，共清除 " +
              std::to_string(despawned) + " 只存活怪物。");
      } catch (const core::JsonError&) {
        reply("[ADMIN] 撤销失败：记录数据损坏。");
      }
      return true;
    }
    const auto undone = guests_.admin_undo_audit(state.identity, audit_id, unix_seconds());
    if (!undone.committed) {
      reply("[ADMIN] 撤销失败：" + undone.error);
      return true;
    }
    for (const auto& token : undone.affected_tokens) {
      if (undone.ban_changed) {
        refresh_admin_ban(token);
      } else if (undone.hel_changed) {
        refresh_admin_hel(token);
      } else {
        refresh_admin_profile(token);
      }
    }
    reply("[ADMIN] 已撤销 #" + std::to_string(audit_id) + "（" + undone.action + "），共回滚 " +
          std::to_string(undone.restored_accounts) + " 个账号。");
    return true;
  }

  if (verb == "!ban" || verb == "!unban") {
    const bool is_ban = verb == "!ban";
    if ((is_ban && tokens.size() != 3) || (!is_ban && tokens.size() != 2)) {
      reply(is_ban ? "[ADMIN] 用法：!ban <玩家名> <时长如 30m/1h/7d/perm>"
                   : "[ADMIN] 用法：!unban <玩家名>");
      return true;
    }
    const auto target_account = resolve_account(tokens[1]);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    if (is_ban && *target_account == state.identity) {
      reply("[ADMIN] 不能封禁自己。");
      return true;
    }
    const auto ban_ver = guests_.ban_version(*target_account);
    if (!ban_ver) {
      reply("[ADMIN] 玩家档案不存在。");
      return true;
    }
    std::optional<std::int64_t> duration = 0;
    std::string duration_label = "解封";
    if (is_ban) {
      const auto parsed = parse_ban_duration(tokens[2]);
      if (!parsed.valid) {
        reply("[ADMIN] 无效时长：" + tokens[2] + "（示例：30m、1h、7d、perm）");
        return true;
      }
      duration = parsed.seconds;
      duration_label = parsed.label;
    }
    const auto result =
        guests_.admin_ban_user(state.identity, *target_account, *ban_ver, duration, unix_seconds());
    if (!result.committed) {
      reply("[ADMIN] 操作失败：" + result.error);
      return true;
    }
    refresh_admin_ban(*target_account);
    const auto target_name = guests_.name(*target_account);
    reply(std::string("[ADMIN] 已") + (is_ban ? "封禁 " : "解封 ") +
          (target_name.empty() ? tokens[1] : target_name) +
          (is_ban ? "（时长：" + duration_label + "）" : "") + "（#" +
          std::to_string(result.audit_id) + "，可用 !undo 撤回）");
    return true;
  }

  if (verb == "!unhel" || verb == "!release") {
    if (tokens.size() < 2 || tokens.size() > 3) {
      reply("[ADMIN] 用法：!unhel <玩家名|self> [stay]");
      return true;
    }
    bool move_to_garden = true;
    if (tokens.size() == 3) {
      const auto flag = to_lower_ascii(tokens[2]);
      if (flag == "stay" || flag == "keep" || tokens[2] == "留守" || tokens[2] == "不传送") {
        move_to_garden = false;
      } else if (flag != "garden" && flag != "move" && tokens[2] != "花园") {
        reply("[ADMIN] 无效选项：" + tokens[2] + "（留空默认送回花园，填 stay 仅解除禁足）");
        return true;
      }
    }
    const auto target_account = resolve_account(tokens[1]);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    const auto now = unix_seconds();
    const bool was_confined = guests_.hel_until(*target_account) > now;
    const auto current_map = online_map(*target_account);
    const bool in_hel = current_map && *current_map == "hel";
    const auto result =
        guests_.admin_release_hel(state.identity, *target_account, move_to_garden, now, in_hel);
    if (!result.committed) {
      reply(result.error == "not-confined"
                ? "[ADMIN] 该玩家当前未被禁足，也不在地狱中。"
                : "[ADMIN] 操作失败：" + result.error);
      return true;
    }
    const bool moved = release_admin_hel(*target_account, move_to_garden);
    const auto target_name = guests_.name(*target_account);
    const std::string who = target_name.empty() ? tokens[1] : target_name;
    const std::string undo_hint =
        was_confined ? "（#" + std::to_string(result.audit_id) + "，可用 !undo 恢复禁足）"
                     : "（#" + std::to_string(result.audit_id) + "）";
    if (move_to_garden) {
      reply("[ADMIN] 已解除 " + who + " 的地狱禁足" +
            (moved ? "并将其送回花园" : "并重置目标地图为花园") + undo_hint);
    } else {
      reply("[ADMIN] 已解除 " + who + " 的地狱禁足（保留当前位置）" + undo_hint);
    }
    return true;
  }

  if (verb == "!tp") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：!tp <玩家名|地图名|x y>");
      return true;
    }
    if (!state.world) {
      reply("[ADMIN] 当前未绑定世界实例。");
      return true;
    }
    // 1. Direct coordinates: !tp <x> <y>
    if (tokens.size() == 3) {
      const auto x = parse_number(tokens[1]);
      const auto y = parse_number(tokens[2]);
      if (x && y) {
        if (!state.playing) {
          reply("[ADMIN] 请先进入地图后再传送到指定坐标。");
          return true;
        }
        const auto landed = state.world->teleport_player(state.account, {*x, *y});
        if (!landed) {
          reply("[ADMIN] 目标坐标不可达或位于墙体内部。");
          return true;
        }
        state.entity_x = static_cast<float>(landed->x);
        state.entity_y = static_cast<float>(landed->y);
        reply("[ADMIN] 已传送至坐标（" + std::to_string(std::llround(landed->x)) + ", " +
              std::to_string(std::llround(landed->y)) + "）。");
        return true;
      }
    }

    const auto dest = join_tokens(tokens, 1, tokens.size());

    // 2. Online player target
    if (const auto target_identity = social_target(dest)) {
      if (auto target_session = online(*target_identity)) {
        if (target_session.get() == &state) {
          reply("[ADMIN] 你已经在自己当前位置。");
          return true;
        }
        auto* target_world = target_session->world;
        if (!target_world) {
          reply("[ADMIN] 目标玩家当前不在任何地图中。");
          return true;
        }
        core::Vec2 target_pos = target_world->spawn_point();
        if (target_session->playing) {
          if (const auto* tp = target_world->players().find_account(target_session->account)) {
            if (const auto* body = target_world->bodies().find(tp->body)) {
              target_pos = body->position;
            }
          }
        }
        const std::string target_name =
            target_session->name.empty() ? "Guest" : target_session->name;
        if (target_world == state.world) {
          if (!state.playing) {
            reply("[ADMIN] 请先进入地图后再传送到同图玩家。");
            return true;
          }
          const auto landed = state.world->teleport_player(state.account, target_pos);
          if (!landed) {
            reply("[ADMIN] 无法传送到玩家 " + target_name + " 当前位置。");
            return true;
          }
          state.entity_x = static_cast<float>(landed->x);
          state.entity_y = static_cast<float>(landed->y);
          reply("[ADMIN] 已传送至玩家 " + target_name + " 身边。");
          return true;
        }
        const auto target_map = target_world->map().map_id();
        if (!router_ || target_map == "crystal_room" || target_map.starts_with("mound-")) {
          reply("[ADMIN] 目标玩家所在地图（" + target_map + "）不支持直接跨图传送。");
          return true;
        }
        if (state.playing) {
          const auto op = router_->admin_teleport(
              state.account, core::ConnectionId(state.control_connection), state.life, target_map,
              target_pos);
          if (!op.committed()) {
            reply("[ADMIN] 跨图传送失败：" + std::string(transfer_reason_name(op.reason)));
            return true;
          }
        } else if (!router_->restore_map(state.account, target_map)) {
          reply("[ADMIN] 无法切换至地图 " + target_map + "。");
          return true;
        }
        reply("[ADMIN] 已跨图传送至 " + target_name + "（" + target_map + "）。");
        return true;
      }
      // Account exists in DB, check whether a map shares the same name before reporting offline.
      if (!resolve_map_name(dest, router_, world_)) {
        reply("[ADMIN] 玩家 " + dest + " 当前不在线。");
        return true;
      }
    }

    // 3. Map target (English ID or Chinese alias)
    if (const auto map_id = resolve_map_name(dest, router_, world_)) {
      if (state.world->map().map_id() == *map_id) {
        if (!state.playing) {
          reply("[ADMIN] 你当前已在地图 " + *map_id + "。");
          return true;
        }
        const auto landed = state.world->teleport_player(state.account, state.world->spawn_point());
        if (!landed) {
          reply("[ADMIN] 无法传送到当前地图出生点。");
          return true;
        }
        reply("[ADMIN] 已传送至 " + *map_id + " 出生点。");
        return true;
      }
      if (!router_) {
        reply("[ADMIN] 当前服务未启用多地图路由。");
        return true;
      }
      if (state.playing) {
        const auto op = router_->admin_teleport(
            state.account, core::ConnectionId(state.control_connection), state.life, *map_id,
            std::nullopt);
        if (!op.committed()) {
          reply("[ADMIN] 跨图传送失败：" + std::string(transfer_reason_name(op.reason)));
          return true;
        }
      } else if (!router_->restore_map(state.account, *map_id)) {
        reply("[ADMIN] 无法切换至地图 " + *map_id + "。");
        return true;
      }
      reply("[ADMIN] 已传送至地图 " + *map_id + "。");
      return true;
    }

    reply("[ADMIN] 未找到在线玩家或地图：" + dest);
    return true;
  }

  if (verb == "!status") {
    const auto st = server_runtime_status();
    std::string line = "[ADMIN] 运行 " + std::to_string(st.uptime_seconds) + "s · 在线 " +
                       std::to_string(st.online_players) + " 人 · 连接 " +
                       std::to_string(st.active_connections) + " · 活跃地图 " +
                       std::to_string(st.active_worlds) + " · 怪物 " +
                       std::to_string(st.total_mobs) + " · 掉落 " +
                       std::to_string(st.total_drops);
    if (st.scheduled.mode != ScheduledLifecycle::Mode::none) {
      line += std::string(" · 计划") +
              (st.scheduled.mode == ScheduledLifecycle::Mode::restart ? "重启(" : "关服(") +
              std::to_string(st.scheduled.remaining_seconds) + "s)";
    }
    reply(line);
    return true;
  }

  if (verb == "!restart" || verb == "!shutdown") {
    std::int64_t delay = 10;
    std::size_t reason_start = 1;
    if (tokens.size() >= 2) {
      if (const auto parsed = parse_i64(tokens[1])) {
        if (*parsed < 0 || *parsed > 300) {
          reply("[ADMIN] 倒计时须为 0 ~ 300 秒。");
          return true;
        }
        delay = *parsed;
        reason_start = 2;
      }
    }
    const auto reason =
        reason_start < tokens.size() ? join_tokens(tokens, reason_start, tokens.size()) : std::string{};
    const auto mode = verb == "!restart" ? ScheduledLifecycle::Mode::restart
                                         : ScheduledLifecycle::Mode::shutdown;
    const auto who = state.name.empty() ? store::public_account_id(state.identity) : state.name;
    if (!schedule_server_lifecycle(mode, static_cast<std::uint32_t>(delay), reason, who)) {
      reply("[ADMIN] 当前运行模式不支持进程启停控制。");
      return true;
    }
    const std::string action_text = verb == "!restart" ? "重启服务器" : "关闭服务器";
    std::string summary =
        delay == 0 ? "计划立即" + action_text
                   : "计划 " + std::to_string(delay) + " 秒后" + action_text;
    if (!reason.empty()) summary += "（" + reason + "）";
    const auto audit = guests_.admin_record_audit(
        state.identity, verb == "!restart" ? "server_restart" : "server_shutdown", summary,
        "server", "服务器", false, "");
    reply("[ADMIN] 已" + summary + "（#" + std::to_string(audit.audit_id) +
          "，可用 !cancelrestart 取消）。");
    return true;
  }

  if (verb == "!cancelrestart") {
    const auto who = state.name.empty() ? store::public_account_id(state.identity) : state.name;
    if (!cancel_server_lifecycle(who)) {
      reply("[ADMIN] 当前没有计划中的重启或关服任务。");
      return true;
    }
    const auto audit = guests_.admin_record_audit(
        state.identity, "server_cancel", "取消计划中的服务器重启/关闭", "server", "服务器", false, "");
    reply("[ADMIN] 已取消计划中的服务器重启/关闭（#" + std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!kick") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：!kick <玩家名> [原因]");
      return true;
    }
    const auto target_account = resolve_account(tokens[1]);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    if (*target_account == state.identity) {
      reply("[ADMIN] 不能踢出自己。");
      return true;
    }
    const auto reason = tokens.size() > 2 ? join_tokens(tokens, 2, tokens.size()) : std::string{};
    const auto outcome = kick_admin_player(*target_account, reason);
    if (!outcome.ok) {
      reply("[ADMIN] 玩家 " + tokens[1] + " 当前不在线。");
      return true;
    }
    const auto target_name = guests_.name(*target_account);
    std::string summary = "踢出在线玩家";
    if (!reason.empty()) summary += "（" + reason + "）";
    const auto audit = guests_.admin_record_audit(
        state.identity, "kick", summary, store::public_account_id(*target_account), target_name,
        false, "");
    reply("[ADMIN] 已踢出 " + (target_name.empty() ? tokens[1] : target_name) + "（断开 " +
          std::to_string(outcome.count) + " 个连接，#" + std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!kill") {
    if (tokens.size() != 2) {
      reply("[ADMIN] 用法：!kill <玩家名|self>");
      return true;
    }
    const auto target_account = resolve_account(tokens[1]);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    const auto outcome = kill_admin_player(*target_account);
    if (!outcome.ok) {
      reply("[ADMIN] 目标玩家当前不在地图中或已死亡。");
      return true;
    }
    const auto target_name = guests_.name(*target_account);
    const auto audit = guests_.admin_record_audit(
        state.identity, "kill_player", "强制击杀在线玩家（" + outcome.map_id + "）",
        store::public_account_id(*target_account), target_name, false, "");
    reply("[ADMIN] 已击杀 " + (target_name.empty() ? tokens[1] : target_name) + "（#" +
          std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!heal") {
    if (tokens.size() == 2 && to_lower_ascii(tokens[1]) == "all") {
      if (!state.world) {
        reply("[ADMIN] 当前未绑定世界实例。");
        return true;
      }
      const auto map_id = state.world->map().map_id();
      const auto healed = state.world->heal_all_players();
      const auto audit = guests_.admin_record_audit(
          state.identity, "heal_map",
          "对 " + map_id + " 全体玩家执行满血/复活（影响 " + std::to_string(healed) + " 人）",
          map_id, map_id, false, "");
      reply("[ADMIN] 已为 " + map_id + " 共 " + std::to_string(healed) + " 名玩家满血/复活（#" +
            std::to_string(audit.audit_id) + "）。");
      return true;
    }
    const std::string target_query = tokens.size() >= 2 ? join_tokens(tokens, 1, tokens.size()) : "self";
    const auto target_account = resolve_account(target_query);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + target_query);
      return true;
    }
    const auto outcome = heal_admin_player(*target_account);
    if (!outcome.ok) {
      reply("[ADMIN] 目标玩家当前未进入地图。");
      return true;
    }
    const auto target_name = guests_.name(*target_account);
    const auto audit = guests_.admin_record_audit(
        state.identity, "heal_player", "为在线玩家恢复满血 / 复活（" + outcome.map_id + "）",
        store::public_account_id(*target_account), target_name, false, "");
    reply("[ADMIN] 已为 " + (target_name.empty() ? target_query : target_name) + " 恢复满血/复活（#" +
          std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!tphere") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：!tphere <玩家名>");
      return true;
    }
    if (!state.world) {
      reply("[ADMIN] 当前未绑定世界实例。");
      return true;
    }
    const auto target_query = join_tokens(tokens, 1, tokens.size());
    const auto target_account = resolve_account(target_query);
    if (!target_account) {
      reply("[ADMIN] 未找到玩家：" + target_query);
      return true;
    }
    if (*target_account == state.identity) {
      reply("[ADMIN] 不能把自己拉到自己身边。");
      return true;
    }
    core::Vec2 dest = state.world->spawn_point();
    if (state.playing) {
      if (const auto* self_player = state.world->players().find_account(state.account)) {
        if (const auto* body = state.world->bodies().find(self_player->body)) {
          dest = body->position;
        }
      }
    }
    const auto map_id = state.world->map().map_id();
    const auto outcome = teleport_admin_player(*target_account, map_id, dest);
    if (!outcome.ok) {
      reply("[ADMIN] 拉取玩家失败：" + outcome.error);
      return true;
    }
    const auto target_name = guests_.name(*target_account);
    const auto audit = guests_.admin_record_audit(
        state.identity, "teleport", "将玩家拉取至 " + map_id,
        store::public_account_id(*target_account), target_name, false, "");
    reply("[ADMIN] 已将 " + (target_name.empty() ? target_query : target_name) + " 传送至你身边（#" +
          std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!clearmobs") {
    if (!state.world) {
      reply("[ADMIN] 当前未绑定世界实例。");
      return true;
    }
    const bool include_rare =
        tokens.size() >= 2 &&
        (to_lower_ascii(tokens[1]) == "all" || to_lower_ascii(tokens[1]) == "rare" ||
         tokens[1] == "全部");
    const auto map_id = state.world->map().map_id();
    const auto cleared = state.world->clear_wild_mobs(include_rare);
    const auto audit = guests_.admin_record_audit(
        state.identity, "clear_mobs",
        "清理 " + map_id + " " + (include_rare ? "全部野生怪物（含稀有）" : "普通野生怪物") +
            "（共 " + std::to_string(cleared) + " 只）",
        map_id, map_id, false, "");
    reply("[ADMIN] 已清理 " + map_id + " 共 " + std::to_string(cleared) + " 只" +
          (include_rare ? "野生怪物（含稀有）" : "普通野生怪物") + "（#" +
          std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!cleardrops") {
    if (!state.world) {
      reply("[ADMIN] 当前未绑定世界实例。");
      return true;
    }
    const auto map_id = state.world->map().map_id();
    const auto cleared = state.world->clear_drops(false);
    const auto audit = guests_.admin_record_audit(
        state.identity, "clear_drops",
        "清理 " + map_id + " 地面掉落物（共 " + std::to_string(cleared) + " 项）",
        map_id, map_id, false, "");
    reply("[ADMIN] 已清理 " + map_id + " 共 " + std::to_string(cleared) + " 项地面掉落物（#" +
          std::to_string(audit.audit_id) + "）。");
    return true;
  }

  if (verb == "!shift") {
    world::WorldInstance* pyramid =
        router_ ? router_->admin_world("pyramid")
                : (world_ && world_->map().map_id() == "pyramid" ? world_ : nullptr);
    if (!pyramid) {
      reply("[ADMIN] 金字塔地图当前不可用。");
      return true;
    }
    if (pyramid->pyramid_changing()) {
      reply("[ADMIN] 金字塔正在流沙换图中，请稍候。");
      return true;
    }
    pyramid->begin_pyramid_shift();
    const auto audit = guests_.admin_record_audit(
        state.identity, "pyramid_shift", "强制触发金字塔流沙换图", "pyramid", "pyramid", false, "");
    reply("[ADMIN] 已强制触发金字塔流沙换图（#" + std::to_string(audit.audit_id) + "）。");
    return true;
  }

  return false;
}

namespace {

std::optional<std::uint32_t> parse_disconnect_code(std::string_view raw) {
  if (const auto n = parse_i64(raw)) {
    if (*n >= 2 && *n <= 10) return static_cast<std::uint32_t>(*n);
    return std::nullopt;
  }
  const auto key = normalize_key(raw);
  if (key == "serverfull" || key == "full") return wire::disconnect_reason::server_full;
  if (key == "invalidtoken" || key == "token") return wire::disconnect_reason::invalid_token;
  if (key == "protocolerror" || key == "protocol") return wire::disconnect_reason::protocol_error;
  if (key == "shuttingdown" || key == "shutdown") return wire::disconnect_reason::shutting_down;
  if (key == "toomanyconnections" || key == "toomany") {
    return wire::disconnect_reason::too_many_connections;
  }
  if (key == "idle") return wire::disconnect_reason::idle;
  if (key == "banned" || key == "ban") return wire::disconnect_reason::banned;
  if (key == "kicked" || key == "kick") return wire::disconnect_reason::kicked;
  if (key == "servererror" || key == "error") return wire::disconnect_reason::server_error;
  return std::nullopt;
}

std::pair<std::string_view, std::optional<std::string_view>> split_colon_spec(std::string_view s) {
  const auto pos = s.find(':');
  if (pos == std::string_view::npos) return {s, std::nullopt};
  return {s.substr(0, pos), s.substr(pos + 1)};
}

bool is_known_native_admin_command(std::string_view verb) {
  static constexpr std::array<std::string_view, 46> commands{{
      "/create-drop",     "/refresh-map",      "/spawn-sacrifice",
      "/force-shop",      "/calculate-next-shop", "/dispell",
      "/invulnerable",    "/uncollidable",     "/skin",
      "/view-ghosts",     "/complete-gallery", "/reset-crystal",
      "/reset-coin-delay","/force-open-rift",  "/tap",
      "/make-extra-slot", "/disconnect",       "/spawn-mob",
      "/warp",            "/goto",             "/bring",
      "/kill",            "/kill-mobs",        "/revive",
      "/levelup",         "/set-level",        "/reset-talents",
      "/one-of-everything","/set-loadout",     "/lock-loadout",
      "/lock-in-hel",     "/unlock-from-hel",  "/change-name",
      "/flush",           "/wipe",             "/wipe-achievements",
      "/disable-save",    "/force-team",       "/isolate",
      "/unisolate",       "/afk-check",        "/bot-finder",
      "/contagious-corruption", "/purge-contagious-corruption",
      "/dev-boss",        "/fill-chat",
  }};
  return std::ranges::find(commands, verb) != commands.end() || verb == "/fake-achievements" ||
         verb == "/admin-help";
}

}  // namespace

void Sessions::receive_chat_command(LogicalSession& state, std::string_view raw) {
  while (!raw.empty() && (raw.front() == ' ' || raw.front() == '\t')) raw.remove_prefix(1);
  while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\t')) raw.remove_suffix(1);
  if (raw.empty()) return;
  std::string normalized(raw);
  if (normalized.front() != '/' && normalized.front() != '!') {
    normalized.insert(normalized.begin(), '/');
  }
  if (normalized.front() == '!') {
    if (!handle_admin_chat_command(state, normalized)) {
      social_notice(state, guests_.is_admin(state.identity)
                               ? "[ADMIN] 未知管理员指令。"
                               : "Only administrators can use this command.");
    }
    return;
  }
  if (handle_guild_chat_command(state, normalized)) {
    return;
  }
  if (!handle_native_admin_slash_command(state, normalized)) {
    social_notice(state, guests_.is_admin(state.identity)
                             ? "[ADMIN] 未知指令：" + normalized
                             : "Only administrators can use this command.");
  }
}

bool Sessions::handle_native_admin_slash_command(LogicalSession& state, std::string_view message) {
  const auto tokens = tokenize_args(message);
  if (tokens.empty()) return false;
  const auto verb = to_lower_ascii(tokens[0]);
  if (!is_known_native_admin_command(verb)) {
    return false;
  }
  auto reply = [&](std::string_view text) {
    social_notice(state, text);
  };
  if (!guests_.is_admin(state.identity)) {
    reply("仅管理员可使用该指令。 / Admin permission required.");
    return true;
  }
  log_activity(state, "admin_cmd", "{\"cmd\":" + core::quote_json(message) + "}");

  const auto* catalog = state.world && state.world->catalog()
                            ? state.world->catalog()
                            : (world_ ? world_->catalog() : nullptr);

  const auto self_position = [&]() -> core::Vec2 {
    core::Vec2 origin{state.entity_x, state.entity_y};
    if (state.world) {
      if (const auto* active_body =
              state.body.valid() ? state.world->bodies().find(state.body) : nullptr) {
        origin = active_body->position;
      } else if (const auto* player = state.world->players().find_account(state.account)) {
        if (const auto* body = state.world->bodies().find(player->body)) {
          origin = body->position;
        }
      }
    }
    return origin;
  };

  const auto resolve_account = [&](std::string_view query) -> std::optional<std::string> {
    const auto low = to_lower_ascii(query);
    if (low.empty() || low == "self" || low == "@me" || low == "me") return state.identity;
    return social_target(query);
  };

  const auto resolve_targets = [&](std::size_t start_index,
                                   bool default_self) -> std::vector<std::string> {
    std::vector<std::string> result;
    if (start_index >= tokens.size()) {
      if (default_self) result.push_back(state.identity);
      return result;
    }
    for (std::size_t i = start_index; i < tokens.size(); ++i) {
      const auto low = to_lower_ascii(tokens[i]);
      if (low == "@all" || low == "all") {
        for (const auto& id : online_identities()) {
          if (std::ranges::find(result, id) == result.end()) result.push_back(id);
        }
      } else if (low == "@map" || low == "map") {
        if (state.world) {
          for (const auto& id : online_identities()) {
            const auto sess = online(id);
            if (sess && sess->world == state.world &&
                std::ranges::find(result, id) == result.end()) {
              result.push_back(id);
            }
          }
        }
      } else if (const auto acc = resolve_account(tokens[i])) {
        if (std::ranges::find(result, *acc) == result.end()) result.push_back(*acc);
      }
    }
    return result;
  };

  if (verb == "/admin-help") {
    reply("[ADMIN 原生指令] /create-drop /spawn-mob /spawn-sacrifice /refresh-map /force-shop /calculate-next-shop");
    reply("[ADMIN 状态控制] /dispell /invulnerable /uncollidable /skin /tap /kill /revive /kill-mobs");
    reply("[ADMIN 玩家与进度] /warp /goto /bring /levelup /reset-talents /complete-gallery /reset-crystal /reset-coin-delay");
    reply("[ADMIN 装备与系统] /one-of-everything /set-loadout /make-extra-slot /lock-in-hel /unlock-from-hel /change-name /disconnect /flush");
    return true;
  }

  if (verb == "/create-drop") {
    if (!state.playing || !state.world || !catalog) {
      reply("[ADMIN] 请先进入地图后再使用 /create-drop。");
      return true;
    }
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：/create-drop <花瓣[:稀有度]> [稀有度] [数量=1]");
      return true;
    }
    const auto [petal_part, colon_rarity] = split_colon_spec(tokens[1]);
    const auto found = find_petal_definition(*catalog, petal_part);
    if (!found.match) {
      reply("[ADMIN] 未找到花瓣：" + std::string(petal_part));
      return true;
    }
    std::optional<world::Rarity> rarity;
    std::size_t next_idx = 2;
    if (colon_rarity) {
      rarity = parse_rarity(*colon_rarity);
    } else if (tokens.size() >= 3) {
      if (const auto parsed_r = parse_rarity(tokens[2])) {
        rarity = parsed_r;
        next_idx = 3;
      }
    }
    if (!rarity) rarity = world::Rarity::super;
    if (!found.match->rarities[*rarity]) {
      reply("[ADMIN] 花瓣 " + found.match->name + " 不支持稀有度 " +
            std::string(rarity_display(world::client_rarity(*rarity))) + "。");
      return true;
    }
    std::uint64_t count = 1;
    if (next_idx < tokens.size()) {
      const auto parsed_c = parse_i64(tokens[next_idx]);
      if (!parsed_c || *parsed_c < 1 || *parsed_c > 100000) {
        reply("[ADMIN] 数量须为 1 ~ 100000。");
        return true;
      }
      count = static_cast<std::uint64_t>(*parsed_c);
    }
    const auto origin = self_position();
    const auto drop_id = state.world->spawn_drop(found.match->kind, *rarity,
                                                 origin + core::Vec2{48.0, 0.0},
                                                 state.account, count);
    if (!drop_id.valid()) {
      reply("[ADMIN] 当前地图掉落物或实体已满，生成失败。");
      return true;
    }
    guests_.admin_record_audit(
        state.identity, "create_drop",
        "生成掉落 " + std::string(rarity_display(world::client_rarity(*rarity))) + " " +
            found.match->name + " ×" + std::to_string(count),
        state.world->map().map_id(), state.world->map().map_id(), false, "");
    reply("[ADMIN] 已生成掉落：" + std::string(rarity_display(world::client_rarity(*rarity))) +
          " " + found.match->name + " ×" + std::to_string(count) + "。");
    return true;
  }

  if (verb == "/refresh-map") {
    if (!state.world) {
      reply("[ADMIN] 当前未绑定世界实例。");
      return true;
    }
    const bool include_rare =
        tokens.size() >= 2 &&
        (to_lower_ascii(tokens[1]) == "all" || to_lower_ascii(tokens[1]) == "rare");
    const auto map_id = state.world->map().map_id();
    const auto cleared_mobs = state.world->clear_wild_mobs(include_rare);
    const auto cleared_drops = state.world->clear_drops(false);
    if (map_id == "pyramid" && !state.world->pyramid_changing()) {
      state.world->begin_pyramid_shift();
    }
    guests_.admin_record_audit(
        state.identity, "refresh_map",
        "刷新地图 " + map_id + "（清理怪物 " + std::to_string(cleared_mobs) + "，掉落 " +
            std::to_string(cleared_drops) + "）",
        map_id, map_id, false, "");
    reply("[ADMIN] 已刷新地图 " + map_id + "：清理怪物 " + std::to_string(cleared_mobs) +
          " 只，清理掉落 " + std::to_string(cleared_drops) + " 项。");
    return true;
  }

  if (verb == "/spawn-mob") {
    if (!state.playing || !state.world || !catalog) {
      reply("[ADMIN] 请先进入地图后再使用 /spawn-mob。");
      return true;
    }
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：/spawn-mob <怪物[:稀有度]> [稀有度] [数量=1]");
      return true;
    }
    const auto [mob_part, colon_rarity] = split_colon_spec(tokens[1]);
    std::optional<world::Rarity> rarity;
    std::size_t next_idx = 2;
    std::string mob_query(mob_part);
    if (colon_rarity) {
      rarity = parse_rarity(*colon_rarity);
    } else if (tokens.size() >= 3) {
      std::size_t end = tokens.size();
      if (tokens.size() >= 4 && parse_i64(tokens.back())) --end;
      if (const auto parsed_r = parse_rarity(tokens[end - 1])) {
        rarity = parsed_r;
        mob_query = join_tokens(tokens, 1, end - 1);
        next_idx = end;
      }
    }
    if (!rarity) rarity = world::Rarity::super;
    std::int64_t count = 1;
    if (next_idx < tokens.size()) {
      const auto parsed_c = parse_i64(tokens[next_idx]);
      if (!parsed_c || *parsed_c < 1 || *parsed_c > 100) {
        reply("[ADMIN] 数量须为 1 ~ 100。");
        return true;
      }
      count = *parsed_c;
    }
    const auto found = find_mob_definition(*catalog, mob_query);
    if (!found.match) {
      reply("[ADMIN] 未找到怪物：" + mob_query);
      return true;
    }
    if (!found.match->rarities[*rarity]) {
      reply("[ADMIN] 怪物 " + found.match->name + " 不支持稀有度 " +
            std::string(rarity_display(world::client_rarity(*rarity))) + "。");
      return true;
    }
    const double clearance =
        world::radius_for_rarity(found.match->simulation_radius_max, *rarity);
    const auto point = find_spawn_point(state.world->map(), self_position(), clearance);
    if (!point) {
      reply("[ADMIN] 当前位置空间不足，请移至空旷处。");
      return true;
    }
    const auto batch = state.world->spawn_mobs_at_tracked(
        found.match->kind, *rarity, *point, static_cast<std::size_t>(count));
    if (batch.positions.empty()) {
      reply("[ADMIN] 当前地图怪物数量已达上限。");
      return true;
    }
    const auto map_id = state.world->map().map_id();
    const auto rev = map_revision_string(*state.world);
    std::string undo_payload = "{\"kind\":\"spawn\",\"map\":" + core::quote_json(map_id) +
                               ",\"revision\":" + core::quote_json(rev) + ",\"entities\":[";
    for (std::size_t i = 0; i < batch.entities.size(); ++i) {
      if (i) undo_payload += ',';
      undo_payload += '[' + std::to_string(batch.entities[i].slot) + ',' +
                      std::to_string(batch.entities[i].generation) + ']';
    }
    undo_payload += "]}";
    const auto audit = guests_.admin_record_audit(
        state.identity, "spawn_mob",
        "在 " + map_id + " 生成 " + std::to_string(batch.positions.size()) + " 只 " +
            std::string(rarity_display(world::client_rarity(*rarity))) + " " + found.match->name,
        map_id, map_id, true, undo_payload);
    reply("[ADMIN] 已生成 " + std::to_string(batch.positions.size()) + " 只 " +
          std::string(rarity_display(world::client_rarity(*rarity))) + " " + found.match->name +
          "（#" + std::to_string(audit.audit_id) + "，可撤销）。");
    return true;
  }

  if (verb == "/spawn-sacrifice") {
    if (!state.playing || !state.world || !catalog) {
      reply("[ADMIN] 请先进入地图后再使用 /spawn-sacrifice。");
      return true;
    }
    world::Mob kind = world::Mob::none;
    world::Rarity rarity = world::Rarity::super;
    const auto origin = self_position();
    if (tokens.size() >= 2) {
      const auto [mob_part, colon_rarity] = split_colon_spec(tokens[1]);
      std::string mob_query(mob_part);
      if (colon_rarity) {
        if (const auto parsed_r = parse_rarity(*colon_rarity)) rarity = *parsed_r;
      } else if (tokens.size() >= 3) {
        if (const auto parsed_r = parse_rarity(tokens.back())) {
          rarity = *parsed_r;
          mob_query = join_tokens(tokens, 1, tokens.size() - 1);
        }
      }
      if (const auto only_r = parse_rarity(tokens[1]); only_r && tokens.size() == 2) {
        rarity = *only_r;
      } else {
        const auto found = find_mob_definition(*catalog, mob_query);
        if (!found.match) {
          reply("[ADMIN] 未找到怪物：" + mob_query);
          return true;
        }
        kind = found.match->kind;
      }
    }
    if (kind == world::Mob::none) {
      const auto& areas = state.world->map().spawn_areas();
      for (const auto& area : areas) {
        if (!area.contains(origin)) continue;
        for (const auto& m : area.mobs) {
          if (m.kind != world::Mob::none && m.map_object == world::MapObjectKind::none &&
              m.weight > 0) {
            kind = m.kind;
            break;
          }
        }
        if (kind != world::Mob::none) break;
      }
      if (kind == world::Mob::none) {
        for (const auto& area : areas) {
          for (const auto& m : area.mobs) {
            if (m.kind != world::Mob::none && m.map_object == world::MapObjectKind::none &&
                m.weight > 0) {
              kind = m.kind;
              break;
            }
          }
          if (kind != world::Mob::none) break;
        }
      }
    }
    if (kind == world::Mob::none) {
      reply("[ADMIN] 当前地图没有可用的血祭怪物池，请指定怪物名称。");
      return true;
    }
    const auto spawned = state.world->spawn_sacrifice_mob(kind, rarity, origin);
    if (!spawned.valid()) {
      reply("[ADMIN] 血祭怪物生成失败（位置受阻或实体上限已满）。");
      return true;
    }
    const auto* def = catalog->find_mob(kind);
    const std::string mob_name = def ? def->name : std::string(world::mob_sid(kind));
    const auto map_id = state.world->map().map_id();
    const auto rev = map_revision_string(*state.world);
    const std::string undo_payload = "{\"kind\":\"spawn\",\"map\":" + core::quote_json(map_id) +
                                     ",\"revision\":" + core::quote_json(rev) + ",\"entities\":[[" +
                                     std::to_string(spawned.slot) + "," +
                                     std::to_string(spawned.generation) + "]]}";
    const auto audit = guests_.admin_record_audit(
        state.identity, "spawn_sacrifice",
        "血祭召唤 " + std::string(rarity_display(world::client_rarity(rarity))) + " " + mob_name,
        map_id, map_id, true, undo_payload);
    reply("[ADMIN] 已血祭召唤 " + std::string(rarity_display(world::client_rarity(rarity))) +
          " " + mob_name + "（#" + std::to_string(audit.audit_id) + "，可撤销）。");
    return true;
  }

  if (verb == "/force-shop") {
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    const auto now = unix_seconds();
    const auto cached_settings = guests_.cached_world_settings();
    const auto shop_rules = catalog->cached_effective_shop_rules(
        cached_settings.cache_id, cached_settings.value->gameplay_tuning);
    if (tokens.size() == 1 || to_lower_ascii(tokens[1]) == "refresh") {
      const auto res = guests_.admin_refresh_shop(state.identity, *shop_rules, now);
      if (!res.committed) {
        reply("[ADMIN] 刷新商店失败：" + res.error);
        return true;
      }
      invalidate_shop_projection();
      refresh_shop_projection(*catalog);
      reply("[ADMIN] 已强制刷新全服商店货架。");
      return true;
    }
    std::vector<store::ShopOffer> offers;
    const auto current = guests_.shop(state.identity, *shop_rules, now);
    for (std::size_t i = 1; i < tokens.size() && offers.size() < 10; ++i) {
      const auto [petal_part, rarity_part] = split_colon_spec(tokens[i]);
      const auto found = find_petal_definition(*catalog, petal_part);
      if (!found.match) {
        reply("[ADMIN] 未找到花瓣：" + std::string(petal_part));
        return true;
      }
      const auto r = rarity_part ? parse_rarity(*rarity_part) : std::optional{world::Rarity::super};
      if (!r || world::client_rarity(*r) > 9) {
        reply("[ADMIN] 商店花瓣稀有度须为 Common(0) ~ Unique(9)。");
        return true;
      }
      offers.push_back({world::client_petal(found.match->kind),
                        static_cast<int>(world::client_rarity(*r)), 0});
    }
    if (offers.empty()) {
      reply("[ADMIN] 用法：/force-shop [refresh | <花瓣:稀有度> ...]");
      return true;
    }
    std::size_t pad = 0;
    while (offers.size() < 10) {
      if (pad < current.offers.size()) offers.push_back(current.offers[pad++]);
      else offers.push_back(offers.front());
    }
    const auto res = guests_.admin_set_shop_offers(state.identity, offers, *shop_rules, now, false);
    if (!res.committed) {
      reply("[ADMIN] 设置商店失败：" + res.error);
      return true;
    }
    invalidate_shop_projection();
    refresh_shop_projection(*catalog);
    reply("[ADMIN] 已更新全服商店 10 格货架。");
    return true;
  }

  if (verb == "/calculate-next-shop") {
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    const auto now = unix_seconds();
    const auto cached_settings = guests_.cached_world_settings();
    const auto shop_rules = catalog->cached_effective_shop_rules(
        cached_settings.cache_id, cached_settings.value->gameplay_tuning);
    const auto current = guests_.shop(state.identity, *shop_rules, now);
    const auto remaining = std::max<std::int64_t>(
        0, static_cast<std::int64_t>(std::llround(current.next_refresh_at - now)));
    reply("[ADMIN] 当前商店轮次 #" + std::to_string(current.rotation) + "，距离下次刷新还剩 " +
          std::to_string(remaining / 3600) + "h " + std::to_string((remaining % 3600) / 60) +
          "m " + std::to_string(remaining % 60) + "s。");
    return true;
  }

  if (verb == "/dispell") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    std::size_t affected = 0;
    for (const auto& id : targets) {
      if (const auto sess = online(id); sess && sess->world && sess->playing) {
        if (sess->world->dispell_player(sess->account)) ++affected;
      }
    }
    reply("[ADMIN] 已净化并回满 " + std::to_string(affected) + " 名玩家的负面状态。");
    return true;
  }

  if (verb == "/invulnerable") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    for (const auto& id : targets) {
      const auto sess = online(id);
      if (!sess || !sess->world) continue;
      const bool enabled = sess->world->toggle_admin_invulnerable(sess->account);
      const auto target_name = sess->name.empty() ? store::public_account_id(id) : sess->name;
      reply("[ADMIN] " + target_name + " 无敌模式：" + (enabled ? "已开启" : "已关闭") + "。");
    }
    return true;
  }

  if (verb == "/uncollidable") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    for (const auto& id : targets) {
      const auto sess = online(id);
      if (!sess || !sess->world) continue;
      const bool enabled = sess->world->toggle_admin_uncollidable(sess->account);
      const auto target_name = sess->name.empty() ? store::public_account_id(id) : sess->name;
      reply("[ADMIN] " + target_name + " 穿墙/无碰撞模式：" + (enabled ? "已开启" : "已关闭") + "。");
    }
    return true;
  }

  if (verb == "/skin") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：/skin <皮肤ID 0~255> [玩家=self]");
      return true;
    }
    const auto parsed = parse_i64(tokens[1]);
    if (!parsed || *parsed < 0 || *parsed > 255) {
      reply("[ADMIN] 皮肤 ID 须为 0 ~ 255 的整数（0 表示恢复默认）。");
      return true;
    }
    const auto skin = static_cast<std::uint8_t>(*parsed);
    const auto clear_skin_everywhere = [&](core::AccountId account) {
      if (router_) {
        for (const auto& [route, instance] : router_->worlds()) {
          (void)route;
          if (instance) instance->set_custom_flower_skin(account, 0);
        }
      } else if (world_) {
        world_->set_custom_flower_skin(account, 0);
      }
    };
    if (skin == 0) {
      bool all_maps = false;
      bool current_map = false;
      for (std::size_t i = 2; i < tokens.size(); ++i) {
        const auto low = to_lower_ascii(tokens[i]);
        if (low == "all" || low == "@all") all_maps = true;
        else if (low == "map" || low == "@map") current_map = true;
      }
      if (all_maps) {
        if (router_) {
          for (const auto& [route, instance] : router_->worlds()) {
            (void)route;
            if (instance) instance->clear_all_custom_flower_skins();
          }
        } else if (world_) {
          world_->clear_all_custom_flower_skins();
        }
        reply("[ADMIN] 已清除全服所有地图的花朵自定义皮肤（含离线及切图残留）。");
        return true;
      }
      if (current_map && state.world) {
        state.world->clear_all_custom_flower_skins();
        reply("[ADMIN] 已清除当前地图所有花朵自定义皮肤。");
        return true;
      }
      const auto targets = resolve_targets(2, true);
      if (targets.empty()) {
        reply("[ADMIN] 未找到目标玩家。");
        return true;
      }
      for (const auto& id : targets) {
        clear_skin_everywhere(account_from_token(id));
      }
      reply("[ADMIN] 已为目标玩家恢复默认花朵皮肤（已同步清理全部地图）。");
      return true;
    }
    const auto targets = resolve_targets(2, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    for (const auto& id : targets) {
      const auto sess = online(id);
      if (!sess || !sess->world) continue;
      clear_skin_everywhere(sess->account);
      sess->world->set_custom_flower_skin(sess->account, skin);
    }
    reply("[ADMIN] 已设置花朵皮肤 ID 为 " + std::to_string(*parsed) + "。");
    return true;
  }

  if (verb == "/view-ghosts") {
    reply("[ADMIN] 当前地图已实时同步所有阵亡花朵/幽灵状态。");
    return true;
  }

  if (verb == "/complete-gallery") {
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    std::vector<std::pair<std::uint32_t, std::uint8_t>> entries;
    for (const auto& def : catalog->mobs()) {
      if (def.role == world::MobRole::segment) continue;
      const auto mob_id = world::client_mob(def.kind);
      if (mob_id < 1 || mob_id > 84 || mob_id == 57) continue;
      for (int r = 0; r <= store::limits::maximum_rarity; ++r) {
        if (const auto rr = world::rarity_from_client(r); rr && def.rarities[*rr]) {
          entries.emplace_back(mob_id, static_cast<std::uint8_t>(r));
        }
      }
    }
    std::size_t ok_count = 0;
    for (const auto& id : targets) {
      const auto res = guests_.admin_complete_gallery(state.identity, id, entries);
      if (res.committed) {
        refresh_admin_profile(id);
        ++ok_count;
      }
    }
    reply("[ADMIN] 已为 " + std::to_string(ok_count) + " 名玩家解锁全部怪物图鉴（共 " +
          std::to_string(entries.size()) + " 项）。");
    return true;
  }

  if (verb == "/reset-crystal") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    std::size_t ok_count = 0;
    const auto now = unix_seconds();
    for (const auto& id : targets) {
      if (guests_.admin_reset_crystal(state.identity, id, now).committed) {
        refresh_admin_profile(id);
        ++ok_count;
      }
    }
    reply("[ADMIN] 已为 " + std::to_string(ok_count) + " 名玩家重置水晶充能至 100%。");
    return true;
  }

  if (verb == "/reset-coin-delay") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    std::size_t ok_count = 0;
    for (const auto& id : targets) {
      if (guests_.admin_reset_coin_delay(state.identity, id).committed) {
        refresh_admin_profile(id);
        ++ok_count;
      }
    }
    reply("[ADMIN] 已为 " + std::to_string(ok_count) + " 名玩家重置 Trader / Oracle 冷却时间。");
    return true;
  }

  if (verb == "/force-open-rift") {
    reply("[ADMIN] 裂隙（Rift）为独立进程模式，当前世界服未内嵌裂隙实例。");
    return true;
  }

  if (verb == "/tap") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    std::size_t affected = 0;
    for (const auto& id : targets) {
      if (const auto sess = online(id); sess && sess->world && sess->playing) {
        if (sess->world->tap_player(sess->account)) ++affected;
      }
    }
    reply("[ADMIN] 已将 " + std::to_string(affected) + " 名玩家的血量压至 1 HP。");
    return true;
  }

  if (verb == "/make-extra-slot") {
    const auto targets = resolve_targets(1, true);
    if (targets.empty()) {
      reply("[ADMIN] 未找到目标玩家。");
      return true;
    }
    for (const auto& id : targets) {
      const auto current = guests_.talents(id);
      std::optional<std::uint32_t> next_slot;
      for (std::uint32_t tid = 7; tid <= 11; ++tid) {
        if (!current.contains(tid)) {
          next_slot = tid;
          break;
        }
      }
      if (!next_slot) {
        reply("[ADMIN] 玩家 " + guests_.name(id) + " 已拥有全部 10 个槽位。");
        continue;
      }
      const auto key = "admin-slot:" + std::to_string(static_cast<std::int64_t>(unix_seconds() * 1000)) +
                       ":" + std::to_string(*next_slot);
      const auto res = guests_.change_talents(id, key, *next_slot, true, 0);
      if (res.committed) {
        refresh_admin_profile(id);
        reply("[ADMIN] 已为 " + guests_.name(id) + " 解锁 1 个额外花瓣槽位。");
      } else {
        reply("[ADMIN] 解锁槽位失败（" + res.error + "，可先使用 /levelup 提升等级或重置天赋）。");
      }
    }
    return true;
  }

  if (verb == "/disconnect") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：/disconnect <原因或代码2~10> <玩家...> 或 /disconnect <玩家>");
      return true;
    }
    std::uint32_t code = wire::disconnect_reason::kicked;
    std::size_t target_start = 1;
    std::string reason_label = "kicked";
    if (const auto parsed = parse_disconnect_code(tokens[1])) {
      code = *parsed;
      reason_label = tokens[1];
      target_start = 2;
    }
    const auto targets = resolve_targets(target_start, false);
    if (targets.empty()) {
      reply("[ADMIN] 请指定要断开连接的目标玩家（或输入 self 断开自己）。");
      return true;
    }
    std::size_t disconnected = 0;
    for (const auto& id : targets) {
      const auto out = kick_admin_player(id, "Admin /disconnect (" + reason_label + ")", code);
      if (out.ok) ++disconnected;
    }
    guests_.admin_record_audit(
        state.identity, "disconnect",
        "使用 /disconnect (code=" + std::to_string(code) + ") 断开 " +
            std::to_string(disconnected) + " 名玩家",
        "disconnect", reason_label, false, "");
    reply("[ADMIN] 已断开 " + std::to_string(disconnected) + " 名玩家连接（code=" +
          std::to_string(code) + "）。");
    return true;
  }

  if (verb == "/warp" || verb == "/goto") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：" + verb + " <地图|玩家|x y> [目标玩家]");
      return true;
    }
    // Check coordinates: /warp x y [target]
    if (tokens.size() >= 3 && parse_number(tokens[1]) && parse_number(tokens[2])) {
      const core::Vec2 dest{*parse_number(tokens[1]), *parse_number(tokens[2])};
      const auto targets = resolve_targets(3, true);
      if (targets.empty() || !state.world) {
        reply("[ADMIN] 目标不可用。");
        return true;
      }
      const auto map_id = state.world->map().map_id();
      std::size_t moved = 0;
      for (const auto& id : targets) {
        if (teleport_admin_player(id, map_id, dest).ok) ++moved;
      }
      reply("[ADMIN] 已传送 " + std::to_string(moved) + " 名玩家至 (" +
            std::to_string(std::llround(dest.x)) + ", " + std::to_string(std::llround(dest.y)) + ")。");
      return true;
    }
    // Map target
    if (const auto map_id = resolve_map_name(tokens[1], router_, world_)) {
      const auto targets = resolve_targets(2, true);
      std::size_t moved = 0;
      for (const auto& id : targets) {
        if (teleport_admin_player(id, *map_id, std::nullopt).ok) ++moved;
      }
      reply("[ADMIN] 已将 " + std::to_string(moved) + " 名玩家传送至地图 " + *map_id + "。");
      return true;
    }
    // Player target (/goto <player>)
    if (const auto target_acc = resolve_account(tokens[1])) {
      const auto target_sess = online(*target_acc);
      if (!target_sess || !target_sess->world) {
        reply("[ADMIN] 目标玩家不在线。");
        return true;
      }
      core::Vec2 dest = target_sess->world->spawn_point();
      if (target_sess->playing) {
        if (const auto* tp = target_sess->world->players().find_account(target_sess->account)) {
          if (const auto* body = target_sess->world->bodies().find(tp->body)) {
            dest = body->position;
          }
        }
      }
      const auto out = teleport_admin_player(state.identity, target_sess->world->map().map_id(), dest);
      reply(out.ok ? "[ADMIN] 已传送至 " + target_sess->name + " 身边。"
                   : "[ADMIN] 传送失败：" + out.error);
      return true;
    }
    reply("[ADMIN] 未找到地图或在线玩家：" + tokens[1]);
    return true;
  }

  if (verb == "/bring") {
    if (tokens.size() < 2 || !state.world) {
      reply("[ADMIN] 用法：/bring <玩家...>");
      return true;
    }
    const auto targets = resolve_targets(1, false);
    const auto map_id = state.world->map().map_id();
    const auto dest = state.playing ? self_position() : state.world->spawn_point();
    std::size_t moved = 0;
    for (const auto& id : targets) {
      if (id == state.identity) continue;
      if (teleport_admin_player(id, map_id, dest).ok) ++moved;
    }
    reply("[ADMIN] 已将 " + std::to_string(moved) + " 名玩家拉取至你身边。");
    return true;
  }

  if (verb == "/kill") {
    const auto targets = resolve_targets(1, true);
    std::size_t killed = 0;
    for (const auto& id : targets) {
      if (kill_admin_player(id).ok) ++killed;
    }
    reply("[ADMIN] 已击杀 " + std::to_string(killed) + " 名在线玩家。");
    return true;
  }

  if (verb == "/kill-mobs") {
    if (!state.world) {
      reply("[ADMIN] 当前未绑定世界实例。");
      return true;
    }
    double radius = 0.0;
    bool with_drops = false;
    for (std::size_t i = 1; i < tokens.size(); ++i) {
      const auto low = to_lower_ascii(tokens[i]);
      if (low == "drops" || low == "true" || low == "1") {
        with_drops = true;
      } else if (low == "nodrops" || low == "false" || low == "0") {
        with_drops = false;
      } else if (const auto num = parse_number(tokens[i]); num && *num >= 0) {
        radius = *num;
      }
    }
    const auto count = state.world->kill_wild_mobs_in_radius(
        self_position(), radius, with_drops, state.account);
    guests_.admin_record_audit(
        state.identity, "kill_mobs",
        "击杀 " + state.world->map().map_id() + " 野生怪物 " + std::to_string(count) + " 只",
        state.world->map().map_id(), state.world->map().map_id(), false, "");
    reply("[ADMIN] 已清理/击杀 " + std::to_string(count) + " 只野生怪物" +
          (with_drops ? "（结算掉落）。" : "（无掉落）。"));
    return true;
  }

  if (verb == "/revive") {
    const auto targets = resolve_targets(1, true);
    std::size_t revived = 0;
    for (const auto& id : targets) {
      if (heal_admin_player(id).ok) ++revived;
    }
    reply("[ADMIN] 已复活/满血 " + std::to_string(revived) + " 名玩家。");
    return true;
  }

  if (verb == "/levelup" || verb == "/set-level") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：" + verb + " <等级或增量> [玩家=self]");
      return true;
    }
    const auto parsed = parse_i64(tokens[1]);
    if (!parsed || *parsed < 0 || *parsed > static_cast<std::int64_t>(core::Progression::max_level)) {
      reply("[ADMIN] 等级参数无效。");
      return true;
    }
    const auto targets = resolve_targets(2, true);
    const auto cap = guests_.progression().level_cap;
    std::size_t updated = 0;
    for (const auto& id : targets) {
      const auto current_lvl = guests_.level(id);
      const std::uint32_t next_lvl =
          verb == "/set-level"
              ? static_cast<std::uint32_t>(std::min<std::int64_t>(*parsed, cap))
              : static_cast<std::uint32_t>(
                    std::min<std::int64_t>(static_cast<std::int64_t>(current_lvl) + *parsed, cap));
      const auto res = guests_.admin_merge_user(state.identity, id, {}, next_lvl);
      if (res.committed) {
        refresh_admin_profile(id);
        ++updated;
      }
    }
    reply("[ADMIN] 已调整 " + std::to_string(updated) + " 名玩家的等级。");
    return true;
  }

  if (verb == "/reset-talents") {
    const auto targets = resolve_targets(1, true);
    std::size_t updated = 0;
    for (const auto& id : targets) {
      if (guests_.admin_reset_talents(state.identity, id).committed) {
        refresh_admin_profile(id);
        ++updated;
      }
    }
    reply("[ADMIN] 已重置 " + std::to_string(updated) + " 名玩家的天赋。");
    return true;
  }

  if (verb == "/one-of-everything") {
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    std::optional<world::Rarity> single_rarity = world::Rarity::super;
    bool all_rarities = false;
    std::size_t target_start = 1;
    if (tokens.size() >= 2) {
      const auto low = to_lower_ascii(tokens[1]);
      if (low == "all") {
        all_rarities = true;
        target_start = 2;
      } else if (const auto parsed_r = parse_rarity(tokens[1])) {
        single_rarity = *parsed_r;
        target_start = 2;
      }
    }
    const auto targets = resolve_targets(target_start, true);
    std::vector<store::InventoryEntry> items;
    for (const auto& def : catalog->petals()) {
      const auto type = world::client_petal(def.kind);
      if (type < 1 || type > store::limits::maximum_petal_type) continue;
      if (all_rarities) {
        for (int r = 0; r <= store::limits::maximum_droppable_rarity; ++r) {
          if (const auto rr = world::rarity_from_client(r); rr && def.rarities[*rr]) {
            items.push_back({type, r, 1});
          }
        }
      } else if (single_rarity && def.rarities[*single_rarity]) {
        items.push_back({type, static_cast<int>(world::client_rarity(*single_rarity)), 1});
      }
    }
    std::size_t granted = 0;
    for (const auto& id : targets) {
      const auto res = guests_.admin_bulk_grant_user(
          state.identity, id, std::nullopt, items, store::BulkGrantMode::add);
      if (res.committed) {
        refresh_admin_profile(id);
        ++granted;
      }
    }
    reply("[ADMIN] 已向 " + std::to_string(granted) + " 名玩家发放全图鉴花瓣（每项 ×1，共 " +
          std::to_string(items.size()) + " 种）。");
    return true;
  }

  if (verb == "/set-loadout") {
    if (!catalog) {
      reply("[ADMIN] 目录尚未就绪。");
      return true;
    }
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：/set-loadout <花瓣:稀有度> [花瓣:稀有度 ...]");
      return true;
    }
    std::vector<store::InventoryEntry> grant_items;
    std::vector<store::EquipmentEntry> equip_items;
    const auto slots = guests_.equipment_slots(state.identity);
    for (std::size_t i = 1; i < tokens.size() && equip_items.size() < slots; ++i) {
      const auto [petal_part, rarity_part] = split_colon_spec(tokens[i]);
      const auto found = find_petal_definition(*catalog, petal_part);
      if (!found.match) {
        reply("[ADMIN] 未找到花瓣：" + std::string(petal_part));
        return true;
      }
      const auto r = rarity_part ? parse_rarity(*rarity_part) : std::optional{world::Rarity::super};
      if (!r || !found.match->rarities[*r]) {
        reply("[ADMIN] 花瓣稀有度无效：" + tokens[i]);
        return true;
      }
      const auto type = world::client_petal(found.match->kind);
      const int cr = static_cast<int>(world::client_rarity(*r));
      equip_items.push_back({static_cast<std::uint32_t>(equip_items.size()), type, cr});
      auto it = std::ranges::find_if(grant_items, [&](const auto& e) {
        return e.type == type && e.rarity == cr;
      });
      if (it == grant_items.end()) grant_items.push_back({type, cr, 1});
      else ++it->count;
    }
    (void)guests_.admin_bulk_grant_user(state.identity, state.identity, std::nullopt, grant_items,
                                        store::BulkGrantMode::add);
    const auto key = "admin-loadout:" + std::to_string(static_cast<std::int64_t>(unix_seconds() * 1000));
    const auto res = guests_.change_equipment(state.identity, key, 0, equip_items);
    if (!res.committed) {
      reply("[ADMIN] 换装失败：" + res.error);
      return true;
    }
    refresh_admin_profile(state.identity);
    reply("[ADMIN] 已装备指定配装（共 " + std::to_string(equip_items.size()) + " 格）。");
    return true;
  }

  if (verb == "/lock-in-hel") {
    if (tokens.size() < 2) {
      reply("[ADMIN] 用法：/lock-in-hel <玩家> [秒数=3600]");
      return true;
    }
    const auto target_acc = resolve_account(tokens[1]);
    if (!target_acc) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    std::int64_t seconds = 3600;
    if (tokens.size() >= 3) {
      if (const auto parsed = parse_i64(tokens[2]); parsed && *parsed > 0 && *parsed <= 86400 * 30) {
        seconds = *parsed;
      }
    }
    guests_.mark_in_hel(*target_acc, unix_seconds() + static_cast<double>(seconds));
    refresh_admin_hel(*target_acc);
    guests_.admin_record_audit(
        state.identity, "lock_in_hel",
        "将玩家禁足于地狱 " + std::to_string(seconds) + " 秒",
        store::public_account_id(*target_acc), guests_.name(*target_acc), false, "");
    reply("[ADMIN] 已将 " + guests_.name(*target_acc) + " 禁足于地狱 " +
          std::to_string(seconds) + " 秒。");
    return true;
  }

  if (verb == "/unlock-from-hel") {
    const auto target_query = tokens.size() >= 2 ? tokens[1] : std::string("self");
    const auto target_acc = resolve_account(target_query);
    if (!target_acc) {
      reply("[ADMIN] 未找到玩家：" + target_query);
      return true;
    }
    const bool stay = tokens.size() >= 3 && to_lower_ascii(tokens[2]) == "stay";
    const auto res = guests_.admin_release_hel(state.identity, *target_acc, !stay, unix_seconds());
    if (!res.committed) {
      reply("[ADMIN] 解除地狱禁足失败：" + res.error);
      return true;
    }
    release_admin_hel(*target_acc, !stay);
    reply("[ADMIN] 已解除 " + guests_.name(*target_acc) + " 的地狱禁足。");
    return true;
  }

  if (verb == "/change-name") {
    if (tokens.size() != 3) {
      reply("[ADMIN] 用法：/change-name <原玩家名|self> <新昵称>");
      return true;
    }
    const auto target_acc = resolve_account(tokens[1]);
    if (!target_acc) {
      reply("[ADMIN] 未找到玩家：" + tokens[1]);
      return true;
    }
    const auto res = guests_.admin_set_name(state.identity, *target_acc, tokens[2]);
    if (!res.committed) {
      reply("[ADMIN] 改名失败：" + res.error);
      return true;
    }
    if (const auto sess = online(*target_acc)) {
      sess->name = tokens[2];
      if (sess->world) sess->world->enqueue_name(sess->account, tokens[2]);
    }
    refresh_admin_profile(*target_acc);
    reply("[ADMIN] 已将玩家昵称修改为 " + tokens[2] + "。");
    return true;
  }

  if (verb == "/flush") {
    const auto res = guests_.admin_flush(state.identity);
    if (!res.committed) {
      reply("[ADMIN] 刷盘失败：" + res.error);
      return true;
    }
    if (activity_log_) activity_log_->flush(true);
    reply("[ADMIN] 已执行数据库 WAL 与行为日志刷盘。");
    return true;
  }

  // Remaining sandbox / destructive / unsupported native dev commands:
  // acknowledge cleanly without leaking to public chat.
  reply("[ADMIN] 指令 " + verb + " 在当前生产世界服已受保护或暂未启用。");
  return true;
}

}  // namespace florr::app
