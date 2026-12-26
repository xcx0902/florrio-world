#include "app/session.hpp"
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
  const std::array<double, 4> radii{
      std::max(30.0, clearance * 0.5),
      std::max(60.0, clearance + 10.0),
      std::max(100.0, clearance + 60.0),
      std::max(160.0, clearance + 120.0),
  };
  constexpr double kPi = 3.14159265358979323846;
  for (const double r : radii) {
    for (int step = 0; step < 12; ++step) {
      const double angle = (2.0 * kPi * step) / 12.0;
      const core::Vec2 candidate{origin.x + std::cos(angle) * r, origin.y + std::sin(angle) * r};
      if (valid(candidate)) return candidate;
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
      verb != "!unban" && verb != "!unhel" && verb != "!release" && verb != "!tp") {
    return false;
  }

  auto reply = [&](std::string_view text) {
    social_notice(state, text);
  };

  if (verb == "!help") {
    reply("[ADMIN 指令帮助]");
    reply("!all <内容> — 发送红色全服通告");
    reply("!spawn <怪物> <稀有度> [数量] — 在当前位置刷怪（支持 !undo）");
    reply("!give <玩家> <花瓣> <稀有度> [数量] — 给玩家发花瓣（支持 !undo）");
    reply("!giveall <all|online> <花瓣> <稀有度> [数量] — 全服/在线发花瓣（支持 !undo）");
    reply("!giverandom <人数N> [all|online] <花瓣> <稀有度> [数量] — 随机抽 N 人发花瓣（支持 !undo）");
    reply("!givestar <玩家> <数量如 10000/10k/5w> — 给单人发 Stars（支持 !undo）");
    reply("!giveallstar <all|online|random N> <数量> / !giverandomstar <人数N> [all|online] <数量> — 群体/随机发 Stars");
    reply("!undo [记录ID] — 撤销最近一次或指定 ID 的可撤销操作");
    reply("!ban <玩家> <1h/7d/perm> / !unban <玩家> — 封禁或解封（支持 !undo）");
    reply("!unhel <玩家> [stay] — 解除地狱禁足并送回花园（加 stay 仅解除禁足，支持 !undo）");
    reply("!tp <玩家|地图|x y> — 传送到指定玩家、地图或坐标");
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
    if (const auto* player = instance->players().find_account(state.account)) {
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
    if (record->action == "spawn") {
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

  return false;
}

}  // namespace florr::app
