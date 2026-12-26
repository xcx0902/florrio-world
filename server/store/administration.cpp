#include "store/guests.hpp"

#include "core/id.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/npc_rules.hpp"
#include "store/account_queries.hpp"
#include "store/sqlite.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <random>
#include <set>

namespace florr::store {
namespace {
bool valid_bug_text(const std::string& text, std::size_t maximum, bool multiline) {
  if (!bounded_text(text, maximum)) {
    return false;
  }
  bool content{};
  for (const unsigned char c : text) {
    if ((c < 32 && !(multiline && (c == '\n' || c == '\r' || c == '\t'))) || c == 127) {
      return false;
    }
    content = content || c > 32;
  }
  return content;
}

bool valid_admin_inventory(const std::vector<InventoryEntry>& inventory) {
  std::set<std::pair<std::uint32_t, int>> seen;
  for (const auto& item : inventory) {
    if (item.type < 1 || item.type > limits::maximum_petal_type || item.rarity < 0 ||
        item.rarity > limits::maximum_rarity || item.count < 0 ||
        item.count > std::numeric_limits<std::uint32_t>::max() ||
        !seen.emplace(item.type, item.rarity).second) {
      return false;
    }
  }
  return true;
}

std::string profile_name(sqlite3* db, const std::string& account) {
  Statement query(db, "SELECT COALESCE(name,'') FROM profiles WHERE account=?1", account);
  return query.step() == SQLITE_ROW ? column_text(query.value, 0) : std::string{};
}

std::int64_t insert_audit_row(sqlite3* db, const std::string& actor, std::string_view action,
                              std::string_view summary, std::string_view target_id,
                              std::string_view target_name, bool undoable,
                              std::string_view undo_payload) {
  const auto actor_name = profile_name(db, actor);
  run(db,
      "INSERT INTO admin_audit_logs(actor,actor_name,action,summary,target_id,target_name,"
      "undoable,undo_payload) VALUES(?1,?2,?3,?4,?5,?6,?7,?8)",
      actor, actor_name, std::string(action), std::string(summary), std::string(target_id),
      std::string(target_name), undoable ? 1 : 0, std::string(undo_payload));
  return sqlite3_last_insert_rowid(db);
}

std::string encode_inv_array(const std::vector<InventoryEntry>& entries) {
  std::string out = "[";
  for (const auto& item : entries) {
    if (out.size() > 1) out += ',';
    out += '[' + std::to_string(item.type) + ',' + std::to_string(item.rarity) + ',' +
           std::to_string(item.count) + ']';
  }
  out += ']';
  return out;
}

enum class InventoryUndo { restore, subtract_delta };

std::string encode_user_restore_payload(const std::string& account, bool exp_changed,
                                        std::int64_t prev_exp, bool stars_changed,
                                        std::uint32_t prev_stars,
                                        const std::vector<InventoryEntry>& undo_inv,
                                        bool restore_talents, const core::TalentSet& prev_talents,
                                        InventoryUndo undo = InventoryUndo::restore,
                                        std::int64_t experience_delta = 0,
                                        std::int64_t applied_stars_delta = 0) {
  const auto kind = undo == InventoryUndo::subtract_delta ? "user_delta" : "user_restore";
  std::string out = "{\"kind\":" + core::quote_json(kind) + ",\"account\":" + core::quote_json(account) +
                    ",\"expChanged\":" + (exp_changed ? "true" : "false") +
                    ",\"prevExp\":" + std::to_string(prev_exp) +
                    ",\"starsChanged\":" + (stars_changed ? "true" : "false") +
                    ",\"prevStars\":" + std::to_string(prev_stars) +
                    ",\"inv\":" + encode_inv_array(undo_inv) +
                    (undo == InventoryUndo::subtract_delta
                         ? ",\"experienceDelta\":" + std::to_string(experience_delta) +
                               ",\"starsDelta\":" + std::to_string(applied_stars_delta)
                         : std::string{}) +
                    ",\"restoreTalents\":" + (restore_talents ? "true" : "false") +
                    ",\"talents\":[";
  if (restore_talents) {
    bool first = true;
    for (const auto id : prev_talents) {
      if (!first) out += ',';
      first = false;
      out += std::to_string(id);
    }
  }
  out += "]}";
  return out;
}

}  // namespace
bool valid_bug_status(std::string_view status) {
  return status == "open" || status == "in-progress" || status == "resolved" || status == "closed";
}

std::vector<BugReport> Guests::bug_reports(std::int64_t before, const std::string& status) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT b.id,b.username,b.title,b.description,b.status,b.created_at,"
                  "b.updated_at,b.version,"
                  "(SELECT count(*) FROM bug_replies WHERE bug_id=b.id),"
                  "r.type,r.rarity,r.granted_at FROM bug_reports b "
                  "LEFT JOIN bug_rewards r ON r.bug_id=b.id "
                  "WHERE (?1=0 OR b.id<?1) AND (?2='' OR b.status=?2) "
                  "ORDER BY b.id DESC LIMIT 51",
                  before, status);
  std::vector<BugReport> reports;
  while (query.step() == SQLITE_ROW) {
    reports.push_back({sqlite3_column_int64(query.value, 0), column_text(query.value, 1),
                       column_text(query.value, 2), column_text(query.value, 3),
                       column_text(query.value, 4), column_text(query.value, 5),
                       column_text(query.value, 6), sqlite3_column_int64(query.value, 7),
                       sqlite3_column_int64(query.value, 8), std::nullopt});
    if (sqlite3_column_type(query.value, 9) != SQLITE_NULL) {
      reports.back().reward =
          BugReward{static_cast<std::uint32_t>(sqlite3_column_int(query.value, 9)),
                    sqlite3_column_int(query.value, 10), column_text(query.value, 11)};
    }
  }
  return reports;
}

BugResult Guests::report_bug(const std::string& actor, const std::string& title,
                             const std::string& description) {
  if (memory_) return {0, "unavailable-in-rift"};
  if (!valid_bug_text(title, 300, false) || !valid_bug_text(description, 12000, true)) {
    return {0, "invalid-report"};
  }
  std::lock_guard lock(mutex_);
  // Select the reporter's name from the authenticated profile in the same write.
  run(db_,
      "INSERT INTO bug_reports(account,username,title,description) "
      "SELECT account,coalesce(name,''),?2,?3 FROM profiles WHERE account=?1",
      actor, title, description);
  if (sqlite3_changes(db_) != 1) {
    return {0, "invalid-token"};
  }
  return {sqlite3_last_insert_rowid(db_), {}};
}

std::optional<BugReplies> Guests::bug_replies(std::int64_t bug, std::int64_t before) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement find(db_,
                 "SELECT (SELECT count(*) FROM bug_replies WHERE bug_id=bug_reports.id) "
                 "FROM bug_reports WHERE id=?1",
                 bug);
  if (find.step() != SQLITE_ROW) {
    return std::nullopt;
  }
  BugReplies result{{}, sqlite3_column_int64(find.value, 0)};
  Statement query(db_,
                  "SELECT id,username,content,created_at FROM bug_replies "
                  "WHERE bug_id=?1 AND (?2=0 OR id<?2) ORDER BY id DESC LIMIT 51",
                  bug, before);
  while (query.step() == SQLITE_ROW) {
    result.replies.push_back({sqlite3_column_int64(query.value, 0), column_text(query.value, 1),
                              column_text(query.value, 2), column_text(query.value, 3)});
  }
  return result;
}

BugResult Guests::reply_to_bug(const std::string& actor, std::int64_t bug,
                               const std::string& content) {
  if (memory_) return {0, "unavailable-in-rift"};
  if (bug <= 0 || !valid_bug_text(content, 12000, true)) {
    return {0, "invalid-reply"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  Statement author(db_, "SELECT name FROM profiles WHERE account=?1", actor);
  if (author.step() != SQLITE_ROW) {
    return {0, "invalid-token"};
  }
  Statement find(db_, "SELECT 1 FROM bug_reports WHERE id=?1", bug);
  if (find.step() != SQLITE_ROW) {
    return {0, "unknown-bug"};
  }
  run(db_,
      "INSERT INTO bug_replies(bug_id,account,username,content) "
      "SELECT ?1,account,coalesce(name,''),?3 FROM profiles WHERE account=?2",
      bug, actor, content);
  const auto id = sqlite3_last_insert_rowid(db_);
  transaction.commit();
  return {id, {}};
}

AdminResult Guests::reward_bug(const std::string& actor, std::int64_t bug) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement report(db_, "SELECT account FROM bug_reports WHERE id=?1", bug);
  if (report.step() != SQLITE_ROW) {
    return {false, "unknown-bug"};
  }
  const auto account = column_text(report.value, 0);
  Statement receipt(db_, "SELECT 1 FROM bug_rewards WHERE bug_id=?1", bug);
  if (receipt.step() == SQLITE_ROW) {
    return {false, "already-rewarded"};
  }
  std::vector<InventoryEntry> pool;
  Statement choices(db_, "SELECT type,rarity FROM bug_reward_pool ORDER BY type,rarity");
  while (choices.step() == SQLITE_ROW) {
    pool.push_back({static_cast<std::uint32_t>(sqlite3_column_int(choices.value, 0)),
                    sqlite3_column_int(choices.value, 1), 1});
  }
  if (pool.empty()) {
    return {false, "empty-reward-pool"};
  }
  std::random_device entropy;
  const auto& chosen =
      pool[std::uniform_int_distribution<std::size_t>(0, pool.size() - 1)(entropy)];
  Statement profile(db_, "SELECT version FROM profiles WHERE account=?1", account);
  profile.step();
  const auto version = sqlite3_column_int64(profile.value, 0);
  const auto count = owned(db_, account, chosen.type, chosen.rarity);
  if (version == std::numeric_limits<std::int64_t>::max() ||
      usable_owned(db_, account, chosen.type, chosen.rarity) >=
          std::numeric_limits<std::uint32_t>::max()) {
    return {false, "integer-overflow"};
  }
  set_balance(db_, account, chosen.type, chosen.rarity, count + 1);
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", account);
  run(db_,
      "INSERT INTO bug_rewards(bug_id,account,administrator,type,rarity) "
      "VALUES(?1,?2,?3,?4,?5)",
      bug, account, actor, chosen.type, chosen.rarity);
  transaction.commit();
  return {true, {}};
}

AdminResult Guests::moderate_bug(const std::string& actor, std::int64_t id, std::int64_t version,
                                 const std::optional<std::string>& status) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (id <= 0 || version < 0 || (status && !valid_bug_status(*status))) {
    return {false, "invalid-request"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement find(db_, "SELECT version FROM bug_reports WHERE id=?1", id);
  if (find.step() != SQLITE_ROW) {
    return {false, "unknown-bug"};
  }
  if (sqlite3_column_int64(find.value, 0) != version ||
      version == std::numeric_limits<std::int64_t>::max()) {
    return {false, "version-conflict"};
  }
  if (status) {
    run(db_,
        "UPDATE bug_reports SET status=?2,version=version+1,"
        "updated_at=CURRENT_TIMESTAMP WHERE id=?1",
        id, *status);
  } else {
    run(db_, "DELETE FROM bug_reports WHERE id=?1", id);
  }
  transaction.commit();
  return {true, {}};
}

std::vector<AdminUser> Guests::admin_users() const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(
      db_,
      "SELECT g.token,COALESCE(p.name,''),g.created_at,COALESCE(w.map_id,''),"
      "COALESCE(c.id,''),COALESCE(c.name,''),COALESCE(c.tag,''),p.experience,p.version,g.is_admin,"
      "COALESCE(b.ban_until,0),COALESCE(b.version,0),p.stars,COALESCE(h.until,0) "
      "FROM guests g JOIN profiles p ON p.account=g.token "
      "LEFT JOIN world_progress w ON w.account=g.token "
      "LEFT JOIN guild_members m ON m.account=g.token "
      "LEFT JOIN account_bans b ON b.account=g.token "
      "LEFT JOIN hel_confinement h ON h.account=g.token "
      "LEFT JOIN guilds c ON c.id=m.guild_id ORDER BY g.created_at DESC,g.token");
  std::vector<AdminUser> users;
  while (query.step() == SQLITE_ROW) {
    users.push_back({column_text(query.value, 0), column_text(query.value, 1),
                     column_text(query.value, 2), column_text(query.value, 3),
                     column_text(query.value, 4), column_text(query.value, 5),
                     column_text(query.value, 6), sqlite3_column_int64(query.value, 7),
                     static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 8)),
                     sqlite3_column_int(query.value, 9) != 0,
                     sqlite3_column_int64(query.value, 10),
                     static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 11)),
                     static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 12)),
                     sqlite3_column_double(query.value, 13)});
  }
  return users;
}

std::optional<std::int64_t> Guests::ban_until(const std::string& account, double now) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT ban_until FROM account_bans WHERE account=?1 AND ban_until>?2", account, now);
  if (query.step() != SQLITE_ROW) return std::nullopt;
  return sqlite3_column_int64(query.value, 0);
}

std::optional<std::uint64_t> Guests::ban_version(const std::string& account) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT COALESCE(b.version,0) FROM profiles p "
                  "LEFT JOIN account_bans b ON b.account=p.account WHERE p.account=?1",
                  account);
  if (query.step() != SQLITE_ROW) return std::nullopt;
  return static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 0));
}

AdminResult Guests::admin_ban_user(const std::string& actor, const std::string& account,
                                   std::uint64_t version,
                                   std::optional<std::int64_t> duration_seconds, double now) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!std::isfinite(now) || now < 0 || now >= 1e12 ||
      (duration_seconds && (*duration_seconds < 0 ||
                           *duration_seconds > std::numeric_limits<std::uint32_t>::max()))) {
    return {false, "invalid-ban-duration"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  Statement profile(db_,
                    "SELECT COALESCE(b.version,0),COALESCE(b.ban_until,0),COALESCE(p.name,'') "
                    "FROM profiles p LEFT JOIN account_bans b ON b.account=p.account "
                    "WHERE p.account=?1",
                    account);
  if (profile.step() != SQLITE_ROW) return {false, "unknown-user"};
  if (version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) ||
      static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0)) != version) {
    return {false, "version-conflict"};
  }
  const auto prev_until = sqlite3_column_int64(profile.value, 1);
  const auto target_name = column_text(profile.value, 2);
  const auto until = !duration_seconds ? std::numeric_limits<std::int64_t>::max()
      : *duration_seconds == 0 ? 0 : static_cast<std::int64_t>(std::ceil(now)) + *duration_seconds;
  run(db_, "INSERT INTO account_bans(account,ban_until,version) VALUES(?1,?2,?3) "
           "ON CONFLICT(account) DO UPDATE SET ban_until=excluded.ban_until,version=excluded.version",
      account, until, static_cast<std::int64_t>(version + 1));
  const std::string action = duration_seconds && *duration_seconds == 0 ? "unban" : "ban";
  std::string summary;
  if (!duration_seconds) {
    summary = "永久封禁玩家";
  } else if (*duration_seconds == 0) {
    summary = "解除玩家封禁";
  } else {
    summary = "限时封禁 " + std::to_string(*duration_seconds) + " 秒";
  }
  const std::string payload = "{\"kind\":\"ban_restore\",\"account\":" + core::quote_json(account) +
                              ",\"prevBanUntil\":" + std::to_string(prev_until) + "}";
  const auto audit_id = insert_audit_row(db_, actor, action, summary, public_account_id(account),
                                         target_name, true, payload);
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_release_hel(const std::string& actor, const std::string& account,
                                      bool move_to_garden, double now, bool in_hel) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!std::isfinite(now) || now < 0 || now >= 1e12) {
    return {false, "invalid-request"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  Statement find(db_,
                 "SELECT COALESCE(p.name,''),COALESCE(h.until,0),"
                 "COALESCE(w.map_id,''),COALESCE(w.selected_map,'') "
                 "FROM profiles p "
                 "LEFT JOIN hel_confinement h ON h.account=p.account "
                 "LEFT JOIN world_progress w ON w.account=p.account "
                 "WHERE p.account=?1",
                 account);
  if (find.step() != SQLITE_ROW) return {false, "unknown-user"};
  const auto target_name = column_text(find.value, 0);
  const double prev_until = sqlite3_column_double(find.value, 1);
  const auto map_id = column_text(find.value, 2);
  const auto selected_map = column_text(find.value, 3);
  const bool active_confinement = prev_until > now;
  const bool target_in_hel = in_hel || map_id == "hel" || selected_map == "hel";
  if (!active_confinement && (!move_to_garden || !target_in_hel)) {
    return {false, "not-confined"};
  }
  run(db_, "DELETE FROM hel_confinement WHERE account=?1", account);
  if (move_to_garden && (target_in_hel || active_confinement)) {
    run(db_,
        "INSERT INTO world_progress(account,map_id,checkpoint_map,checkpoint_id,tier,"
        "last_touched,death_count,eligible,selected_map) "
        "VALUES(?1,'garden','','',0,0,0,1,'garden') ON CONFLICT(account) DO UPDATE SET "
        "map_id='garden',checkpoint_map='',checkpoint_id='',tier=0,last_touched=0,"
        "death_count=0,eligible=1,selected_map='garden'",
        account);
  }
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const std::string summary =
      move_to_garden
          ? (active_confinement ? "解除地狱禁足并送回花园" : "将玩家从地狱送回花园")
          : "解除地狱禁足";
  const std::string payload =
      active_confinement
          ? ("{\"kind\":\"hel_restore\",\"account\":" + core::quote_json(account) +
             ",\"prevHelUntil\":" + std::to_string(static_cast<std::int64_t>(std::ceil(prev_until))) +
             "}")
          : std::string{};
  const auto audit_id =
      insert_audit_row(db_, actor, "hel_release", summary, public_account_id(account),
                       target_name, active_confinement, payload);
  transaction.commit();
  return {true, {}, audit_id};
}

StarterGrant Guests::starter_grant() const {
  if (memory_) return {1, {{1, 0, 4}, {5, 0, 1}}};
  std::lock_guard lock(mutex_);
  StarterGrant result;
  Statement version(db_, "SELECT version FROM starter_grant_config WHERE id=1");
  version.step();
  result.version = static_cast<std::uint64_t>(sqlite3_column_int64(version.value, 0));
  Statement query(db_, "SELECT type,rarity,count FROM starter_grant ORDER BY type,rarity");
  while (query.step() == SQLITE_ROW) {
    result.inventory.push_back({static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0)),
                                sqlite3_column_int(query.value, 1),
                                sqlite3_column_int64(query.value, 2)});
  }
  return result;
}

WorldSettings Guests::world_settings(bool include_lists) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(
      db_,
      "SELECT version,allow_guests,base_drop_multiplier,squad_level_limit,"
      "initial_level,forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,daily_login_stars,"
      "cancel_mark_confinement,shop_legendary_count,shop_mythic_count,"
      "shop_ultra_count,shop_super_count,shop_refresh_seconds "
      "FROM world_settings WHERE id=1");
  if (query.step() != SQLITE_ROW) {
    throw std::runtime_error("Missing world settings");
  }
  WorldSettings result{static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 0)),
                       sqlite3_column_int(query.value, 1) != 0,
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 2)),
                       {},
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 3)),
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 4)),
                       {sqlite3_column_int64(query.value, 5), sqlite3_column_int64(query.value, 6)},
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 7)),
                       {},
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 8)),
                       {},
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 9)),
                       sqlite3_column_int(query.value, 10) != 0,
                       {},
                       {}};
  for (std::size_t i = 0; i < result.shop.rarity_counts.size(); ++i) {
    result.shop.rarity_counts[i] = sqlite3_column_int64(query.value, 11 + static_cast<int>(i));
  }
  result.shop.refresh_seconds = sqlite3_column_int64(query.value, 15);
  if (include_lists) {
    result.unique_fixed_cooldowns = unique_fixed_cooldowns(db_);
    Statement areas(db_, "SELECT map_id,area_per_mob FROM spawn_area_overrides");
    while (areas.step() == SQLITE_ROW) {
      result.area_per_mob_overrides.emplace(column_text(areas.value, 0),
          static_cast<std::uint32_t>(sqlite3_column_int64(areas.value, 1)));
    }
    Statement cooldowns(db_, "SELECT type,seconds FROM super_spawn_cooldowns");
    while (cooldowns.step() == SQLITE_ROW) {
      result.super_spawn_cooldowns.emplace(
          static_cast<std::uint32_t>(sqlite3_column_int64(cooldowns.value, 0)),
          static_cast<std::uint32_t>(sqlite3_column_int64(cooldowns.value, 1)));
    }
    Statement pool(db_, "SELECT type,rarity FROM bug_reward_pool ORDER BY type,rarity");
    while (pool.step() == SQLITE_ROW) {
      result.bug_reward_pool.push_back(
          {static_cast<std::uint32_t>(sqlite3_column_int(pool.value, 0)),
           sqlite3_column_int(pool.value, 1), 1});
    }
  }
  return result;
}

AdminResult Guests::admin_update_settings(
    const std::string& actor, std::uint64_t version, bool allow_guests,
    std::int64_t base_drop_multiplier,
    const std::optional<std::vector<InventoryEntry>>& reward_pool,
    std::optional<std::int64_t> squad_level_limit, std::optional<std::int64_t> initial_level,
    std::optional<ForgeCooldown> forge_cooldown,
    std::optional<std::int64_t> super_spawn_cooldown_seconds,
    const std::optional<std::map<std::uint32_t, std::uint32_t>>& super_spawn_cooldowns,
    std::optional<std::int64_t> area_per_mob,
    const std::optional<std::map<std::string, std::uint32_t>>& area_per_mob_overrides,
    std::optional<std::int64_t> daily_login_stars, std::optional<bool> cancel_mark_confinement,
    const std::optional<std::map<std::uint32_t, std::uint32_t>>& fixed_cooldowns,
    const std::optional<ShopSettings>& shop) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  if (shop) {
    std::int64_t total{};
    for (const auto count : shop->rarity_counts) {
      if (count < 0 || count > 10) {
        return {false, "invalid-shop-settings"};
      }
      total += count;
    }
    if (total != 10 || shop->refresh_seconds < 1 ||
        shop->refresh_seconds > std::numeric_limits<std::uint32_t>::max()) {
      return {false, "invalid-shop-settings"};
    }
  }
  if (base_drop_multiplier < 1 ||
      base_drop_multiplier > std::numeric_limits<std::uint32_t>::max()) {
    return {false, "invalid-drop-multiplier"};
  }
  if (daily_login_stars && (*daily_login_stars < 0 ||
                           *daily_login_stars > std::numeric_limits<std::uint32_t>::max())) {
    return {false, "invalid-daily-login-stars"};
  }
  if (squad_level_limit &&
      (*squad_level_limit < 0 ||
       *squad_level_limit >= static_cast<std::int64_t>(core::level_experience_thresholds.size()))) {
    return {false, "invalid-squad-level-limit"};
  }
  if (initial_level &&
      (*initial_level < 0 ||
       *initial_level > static_cast<std::int64_t>(core::level_experience_thresholds.size()))) {
    return {false, "invalid-initial-level"};
  }
  if (forge_cooldown &&
      (forge_cooldown->min_seconds < 0 || forge_cooldown->min_seconds > forge_cooldown->max_seconds ||
       forge_cooldown->max_seconds > std::numeric_limits<std::uint32_t>::max())) {
    return {false, "invalid-forge-cooldown"};
  }
  if (fixed_cooldowns &&
      std::ranges::any_of(*fixed_cooldowns, [](const auto& entry) {
        return !core::forgeable_petal(entry.first);
      })) {
    return {false, "invalid-forge-cooldown"};
  }
  if (super_spawn_cooldown_seconds &&
      (*super_spawn_cooldown_seconds < 0 ||
       *super_spawn_cooldown_seconds > std::numeric_limits<std::uint32_t>::max())) {
    return {false, "invalid-super-spawn-cooldown"};
  }
  if ((area_per_mob && (*area_per_mob < 1 ||
                       *area_per_mob > std::numeric_limits<std::uint32_t>::max())) ||
      (area_per_mob_overrides &&
       (area_per_mob_overrides->size() > limits::maximum_area_overrides ||
        std::ranges::any_of(*area_per_mob_overrides, [](const auto& entry) {
          return entry.first.empty() || entry.first.size() > core::map_id_bytes || !entry.second;
        })))) {
    return {false, "invalid-area-per-mob"};
  }
  if (reward_pool && (reward_pool->size() > limits::maximum_reward_pool_entries ||
                      !valid_admin_inventory(*reward_pool) ||
                      std::any_of(reward_pool->begin(), reward_pool->end(),
                                  [](const auto& item) { return item.count != 1; }))) {
    return {false, "invalid-reward-pool"};
  }
  run(db_,
      "UPDATE world_settings SET allow_guests=?1,base_drop_multiplier=?2,"
      "squad_level_limit=CASE WHEN ?4<0 THEN squad_level_limit ELSE ?4 END,"
      "initial_level=CASE WHEN ?5<0 THEN initial_level ELSE ?5 END,"
      "forge_min_seconds=CASE WHEN ?6<0 THEN forge_min_seconds ELSE ?6 END,"
      "forge_max_seconds=CASE WHEN ?7<0 THEN forge_max_seconds ELSE ?7 END,"
      "super_spawn_cooldown_seconds=CASE WHEN ?8<0 THEN super_spawn_cooldown_seconds ELSE ?8 END,"
      "area_per_mob=CASE WHEN ?9<0 THEN area_per_mob ELSE ?9 END,"
      "daily_login_stars=CASE WHEN ?10<0 THEN daily_login_stars ELSE ?10 END,"
      "cancel_mark_confinement=CASE WHEN ?11<0 THEN cancel_mark_confinement ELSE ?11 END,"
      "version=version+1 WHERE id=1 "
      "AND version=?3 AND version<9223372036854775807",
      allow_guests, base_drop_multiplier, static_cast<std::int64_t>(version),
      squad_level_limit.value_or(-1), initial_level.value_or(-1),
      forge_cooldown ? forge_cooldown->min_seconds : -1,
      forge_cooldown ? forge_cooldown->max_seconds : -1,
      super_spawn_cooldown_seconds.value_or(-1), area_per_mob.value_or(-1),
      daily_login_stars.value_or(-1),
      cancel_mark_confinement ? static_cast<int>(*cancel_mark_confinement) : -1);
  if (sqlite3_changes(db_) != 1) {
    return {false, "version-conflict"};
  }
  if (cancel_mark_confinement.value_or(false)) {
    // Invalidate cached native profiles before removing their Hel countdowns.
    execute(db_, "UPDATE profiles SET version=version+1 WHERE version<9223372036854775807 "
                 "AND account IN (SELECT account FROM hel_confinement);"
                 "DELETE FROM hel_confinement;");
  }
  if (shop) {
    run(db_,
        "UPDATE world_settings SET shop_legendary_count=?1,shop_mythic_count=?2,"
        "shop_ultra_count=?3,shop_super_count=?4,shop_refresh_seconds=?5 WHERE id=1",
        shop->rarity_counts[0], shop->rarity_counts[1], shop->rarity_counts[2],
        shop->rarity_counts[3], shop->refresh_seconds);
  }
  if (fixed_cooldowns) {
    std::string encoded = "[";
    for (const auto& [type, seconds] : *fixed_cooldowns) {
      if (encoded.size() > 1) encoded += ',';
      encoded += "{\"type\":" + std::to_string(type) +
                 ",\"seconds\":" + std::to_string(seconds) + "}";
    }
    encoded += ']';
    run(db_, "UPDATE world_settings SET unique_fixed_cooldowns=?1 WHERE id=1", encoded);
  }
  if (area_per_mob_overrides) {
    execute(db_, "DELETE FROM spawn_area_overrides");
    for (const auto& [map, area] : *area_per_mob_overrides) {
      run(db_, "INSERT INTO spawn_area_overrides(map_id,area_per_mob) VALUES(?1,?2)", map, area);
    }
  }
  if (super_spawn_cooldowns) {
    execute(db_, "DELETE FROM super_spawn_cooldowns");
    for (const auto& [type, seconds] : *super_spawn_cooldowns) {
      run(db_, "INSERT INTO super_spawn_cooldowns(type,seconds) VALUES(?1,?2)", type, seconds);
    }
  }
  if (reward_pool) {
    execute(db_, "DELETE FROM bug_reward_pool");
    for (const auto& item : *reward_pool) {
      run(db_, "INSERT INTO bug_reward_pool(type,rarity) VALUES(?1,?2)", item.type, item.rarity);
    }
  }
  std::string summary = "更新全局设置（掉落倍率 ×" + std::to_string(base_drop_multiplier) +
                        "，游客=" + (allow_guests ? "允许" : "禁止");
  if (area_per_mob) summary += "，刷怪面积=" + std::to_string(*area_per_mob);
  if (shop) {
    summary += "，商店L/M/U/S=" + std::to_string(shop->rarity_counts[0]) + "/" +
               std::to_string(shop->rarity_counts[1]) + "/" +
               std::to_string(shop->rarity_counts[2]) + "/" +
               std::to_string(shop->rarity_counts[3]) +
               "，刷新间隔=" + std::to_string(shop->refresh_seconds) + "秒";
  }
  if (cancel_mark_confinement) {
    summary += *cancel_mark_confinement ? "，取消Mark禁足" : "，启用Mark禁足";
  }
  summary += "）";
  const auto audit_id = insert_audit_row(db_, actor, "settings", summary, "", "全局设置", false, "");
  transaction.commit();
  if (squad_level_limit) {
    squad_level_limit_.store(static_cast<std::uint32_t>(*squad_level_limit),
                             std::memory_order_relaxed);
  }
  return {true, {}, audit_id};
}

std::vector<PublicUnique> Guests::public_uniques() const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT f.type,p.name,f.owner,round(f.forged_at*1000),round(f.ready_at*1000),"
                       "f.forge_count FROM forged_uniques f JOIN profiles p ON p.account=f.owner "
                       "ORDER BY f.ready_at,f.type");
  std::vector<PublicUnique> result;
  while (query.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0)),
                      column_text(query.value, 1), public_account_id(column_text(query.value, 2)),
                      sqlite3_column_int64(query.value, 3), sqlite3_column_int64(query.value, 4),
                      sqlite3_column_int64(query.value, 5)});
  }
  return result;
}

AdminResult Guests::admin_update_unique(const std::string& actor, std::int64_t type,
                                         std::uint64_t forge_count, std::int64_t ready_at_ms,
                                         std::int64_t remaining_seconds, double now) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  if (type < 1 || type > limits::maximum_petal_type || remaining_seconds < 0 ||
      remaining_seconds > std::numeric_limits<std::uint32_t>::max() ||
      !std::isfinite(now) || now < 0 || now >= limits::maximum_npc_time) {
    return {false, "invalid-forge-cooldown"};
  }
  // Reject both a reforge and another admin's edit since the list was loaded.
  run(db_, "UPDATE forged_uniques SET ready_at=?1 WHERE type=?2 AND forge_count=?3 "
           "AND round(ready_at*1000)=?4 AND forged_at<=?1",
      now + remaining_seconds, type, forge_count, ready_at_ms);
  if (sqlite3_changes(db_) != 1) return {false, "version-conflict"};
  const auto audit_id = insert_audit_row(
      db_, actor, "unique_cooldown",
      "调整 Unique #" + std::to_string(type) + " 剩余冷却为 " +
          std::to_string(remaining_seconds) + " 秒",
      std::to_string(type), "#" + std::to_string(type), false, "");
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_update_starter(const std::string& actor, std::uint64_t version,
                                         const std::vector<InventoryEntry>& inventory) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!valid_admin_inventory(inventory)) {
    return {false, "invalid-inventory"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  run(db_,
      "UPDATE starter_grant_config SET version=version+1 WHERE id=1 "
      "AND version=?1 AND version<9223372036854775807",
      static_cast<std::int64_t>(version));
  if (sqlite3_changes(db_) != 1) {
    return {false, "version-conflict"};
  }
  std::vector<InventoryEntry> prev_starter;
  Statement prev_query(db_, "SELECT type,rarity,count FROM starter_grant ORDER BY type,rarity");
  while (prev_query.step() == SQLITE_ROW) {
    prev_starter.push_back({static_cast<std::uint32_t>(sqlite3_column_int(prev_query.value, 0)),
                            sqlite3_column_int(prev_query.value, 1),
                            sqlite3_column_int64(prev_query.value, 2)});
  }
  execute(db_, "DELETE FROM starter_grant");
  std::size_t active_items{};
  for (const auto& item : inventory) {
    if (item.count == 0) {
      continue;
    }
    run(db_, "INSERT INTO starter_grant(type,rarity,count) VALUES(?1,?2,?3)", item.type,
        item.rarity, item.count);
    ++active_items;
  }
  const std::string payload =
      "{\"kind\":\"starter_restore\",\"inv\":" + encode_inv_array(prev_starter) + "}";
  const auto audit_id = insert_audit_row(
      db_, actor, "starter_grant",
      "更新初始花瓣（共 " + std::to_string(active_items) + " 项）", "", "初始花瓣", true, payload);
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_update_user(const std::string& actor, const std::string& account,
                                      std::uint64_t version,
                                      const std::vector<InventoryEntry>& inventory,
                                      std::optional<std::uint32_t> level,
                                      std::optional<std::uint32_t> stars) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!valid_admin_inventory(inventory) ||
      (level && (*level < 1 || *level > core::level_experience_thresholds.size()))) {
    return {false, "invalid-profile"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement profile(db_,
                    "SELECT version,experience,stars,COALESCE(name,'') FROM profiles WHERE account=?1",
                    account);
  if (profile.step() != SQLITE_ROW) {
    return {false, "unknown-user"};
  }
  if (static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0)) != version ||
      version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
    return {false, "version-conflict"};
  }
  const auto previous_exp = sqlite3_column_int64(profile.value, 1);
  const auto previous_stars = static_cast<std::uint32_t>(sqlite3_column_int64(profile.value, 2));
  const auto target_name = column_text(profile.value, 3);
  const auto previous_level = core::level_from_experience(previous_exp);
  const auto before_talents = read_talents(db_, account);
  const auto old_slots = read_equipment_slots(db_, account);
  auto new_slots = core::talent_effects(before_talents).slots;
  bool talents_wiped = false;
  if (level && *level < previous_level && !within_talent_budget(before_talents, *level)) {
    run(db_, "DELETE FROM talents WHERE account=?1", account);
    new_slots = core::talent_effects({}).slots;
    talents_wiped = !before_talents.empty();
  }
  std::vector<InventoryEntry> prev_inv;
  prev_inv.reserve(inventory.size());
  for (const auto& item : inventory) {
    const auto prev_count = owned(db_, account, item.type, item.rarity);
    if (item.count > std::numeric_limits<std::uint32_t>::max() -
                         (usable_owned(db_, account, item.type, item.rarity) - prev_count)) {
      return {false, "inventory-overflow"};
    }
    if (prev_count != item.count) {
      prev_inv.push_back({item.type, item.rarity, prev_count});
    }
    set_balance(db_, account, item.type, item.rarity, item.count);
  }
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  const bool exp_changed = level.has_value() && *level != previous_level;
  const bool stars_changed = stars.has_value() && *stars != previous_stars;
  // Saving inventory alone preserves progress within the current level.
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1", account,
      exp_changed ? core::level_experience_thresholds.at(*level - 1) : previous_exp,
      stars ? static_cast<std::int64_t>(*stars) : -1);
  std::string summary = "修改存档";
  std::vector<std::string> parts;
  if (!prev_inv.empty()) parts.push_back("花瓣 " + std::to_string(prev_inv.size()) + " 项");
  if (exp_changed) {
    parts.push_back("等级 " + std::to_string(previous_level) + "→" + std::to_string(*level));
  }
  if (stars_changed) {
    parts.push_back("Stars " + std::to_string(previous_stars) + "→" + std::to_string(*stars));
  }
  if (!parts.empty()) {
    summary += "：";
    for (std::size_t i = 0; i < parts.size(); ++i) {
      if (i) summary += "，";
      summary += parts[i];
    }
  }
  const bool any_change = !prev_inv.empty() || exp_changed || stars_changed;
  std::int64_t audit_id{};
  if (any_change) {
    const auto payload = encode_user_restore_payload(account, exp_changed, previous_exp,
                                                     stars_changed, previous_stars, prev_inv,
                                                     talents_wiped, before_talents);
    audit_id = insert_audit_row(db_, actor, "user_edit", summary, public_account_id(account),
                                target_name, true, payload);
  }
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_merge_user(const std::string& actor, const std::string& account,
                                     const std::vector<InventoryDelta>& deltas,
                                     std::optional<std::uint32_t> level,
                                     std::optional<std::uint32_t> stars,
                                     std::optional<std::int64_t> stars_delta) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (level && (*level < 1 || *level > core::level_experience_thresholds.size())) {
    return {false, "invalid-profile"};
  }
  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  if (stars && stars_delta) {
    return {false, "invalid-stars"};
  }
  if (stars_delta && (*stars_delta == 0 || *stars_delta < -max_u32 || *stars_delta > max_u32)) {
    return {false, "invalid-stars"};
  }
  if (deltas.empty() && !level && !stars && !stars_delta) {
    return {false, "empty-update"};
  }
  std::set<std::pair<std::uint32_t, int>> seen;
  for (const auto& item : deltas) {
    if (item.type < 1 || item.type > limits::maximum_petal_type || item.rarity < 0 ||
        item.rarity > limits::maximum_rarity || item.delta == 0 || item.delta < -max_u32 ||
        item.delta > max_u32 || !seen.emplace(item.type, item.rarity).second) {
      return {false, "invalid-profile"};
    }
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement profile(db_,
                    "SELECT version,experience,stars,COALESCE(name,'') FROM profiles WHERE account=?1",
                    account);
  if (profile.step() != SQLITE_ROW) {
    return {false, "unknown-user"};
  }
  const auto current_version = static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0));
  if (current_version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
    return {false, "version-conflict"};
  }
  const auto previous_exp = sqlite3_column_int64(profile.value, 1);
  const auto previous_stars = static_cast<std::uint32_t>(sqlite3_column_int64(profile.value, 2));
  const auto target_name = column_text(profile.value, 3);
  const auto previous_level = core::level_from_experience(previous_exp);
  const auto before_talents = read_talents(db_, account);
  const auto old_slots = read_equipment_slots(db_, account);
  auto new_slots = core::talent_effects(before_talents).slots;
  bool talents_wiped = false;
  if (level && *level < previous_level && !within_talent_budget(before_talents, *level)) {
    run(db_, "DELETE FROM talents WHERE account=?1", account);
    new_slots = core::talent_effects({}).slots;
    talents_wiped = !before_talents.empty();
  }
  std::vector<InventoryEntry> inv_deltas;
  inv_deltas.reserve(deltas.size());
  for (const auto& item : deltas) {
    const auto prev_count = owned(db_, account, item.type, item.rarity);
    const auto forged_bonus = usable_owned(db_, account, item.type, item.rarity) - prev_count;
    const auto max_ordinary = max_u32 - forged_bonus;
    const auto next_count =
        std::clamp<std::int64_t>(prev_count + item.delta, 0, max_ordinary);
    if (next_count != prev_count) {
      inv_deltas.push_back({item.type, item.rarity, next_count - prev_count});
      set_balance(db_, account, item.type, item.rarity, next_count);
    }
  }
  const bool exp_changed = level.has_value() && *level != previous_level;
  std::optional<std::uint32_t> target_stars = stars;
  if (stars_delta) {
    target_stars = static_cast<std::uint32_t>(
        std::clamp<std::int64_t>(static_cast<std::int64_t>(previous_stars) + *stars_delta, 0, max_u32));
  }
  const bool stars_changed = target_stars.has_value() && *target_stars != previous_stars;
  const bool any_change = !inv_deltas.empty() || exp_changed || stars_changed;
  if (!any_change) {
    transaction.commit();
    return {true, {}, 0};
  }
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1",
      account, exp_changed ? core::level_experience_thresholds.at(*level - 1) : previous_exp,
      target_stars ? static_cast<std::int64_t>(*target_stars) : -1);
  std::string summary;
  if (stars_delta && inv_deltas.empty() && !exp_changed) {
    const std::int64_t applied =
        static_cast<std::int64_t>(*target_stars) - static_cast<std::int64_t>(previous_stars);
    summary = std::string(applied >= 0 ? "发放 Stars：+" : "扣除 Stars：") +
              std::to_string(applied) + "（" + std::to_string(previous_stars) + "→" +
              std::to_string(*target_stars) + "）";
  } else {
    summary = "实时合并存档";
    std::vector<std::string> parts;
    if (!inv_deltas.empty()) parts.push_back("花瓣 " + std::to_string(inv_deltas.size()) + " 项");
    if (exp_changed) {
      parts.push_back("等级 " + std::to_string(previous_level) + "→" + std::to_string(*level));
    }
    if (stars_changed) {
      parts.push_back("Stars " + std::to_string(previous_stars) + "→" +
                      std::to_string(*target_stars));
    }
    if (!parts.empty()) {
      summary += "：";
      for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i) summary += "，";
        summary += parts[i];
      }
    }
  }
  const auto payload = encode_user_restore_payload(account, exp_changed, previous_exp,
                                                   stars_changed, previous_stars, inv_deltas,
                                                   talents_wiped, before_talents,
                                                   InventoryUndo::subtract_delta,
                                                   exp_changed ? core::level_experience_thresholds.at(*level - 1) - previous_exp : 0,
                                                   stars_changed ? static_cast<std::int64_t>(*target_stars) - previous_stars : 0);
  const auto audit_id = insert_audit_row(db_, actor, "user_edit", summary,
                                         public_account_id(account), target_name, true, payload);
  transaction.commit();
  return {true, {}, audit_id};
}

std::vector<UserForgedUnique> Guests::user_forged_uniques(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT type,round(forged_at*1000),round(ready_at*1000) "
                  "FROM forged_uniques WHERE owner=?1 ORDER BY type",
                  token);
  std::vector<UserForgedUnique> result;
  while (query.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0)),
                      sqlite3_column_int64(query.value, 1),
                      sqlite3_column_int64(query.value, 2)});
  }
  return result;
}

BulkGrantResult Guests::admin_bulk_grant_user(const std::string& actor, const std::string& account,
                                              std::optional<std::uint64_t> version,
                                              const std::vector<InventoryEntry>& items,
                                              BulkGrantMode mode,
                                              std::optional<std::uint32_t> level,
                                              std::optional<std::uint32_t> stars) {
  if (memory_) return {false, "unavailable-in-rift", 0, 0, 0};
  if (!valid_admin_inventory(items) ||
      (level && (*level < 1 || *level > core::level_experience_thresholds.size()))) {
    return {false, "invalid-profile", 0, 0, 0};
  }
  if (items.empty() && !level && !stars) {
    return {false, "empty-update", 0, 0, 0};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required", 0, 0, 0};
  }
  Statement profile(db_,
                    "SELECT version,experience,stars,COALESCE(name,'') FROM profiles WHERE account=?1",
                    account);
  if (profile.step() != SQLITE_ROW) {
    return {false, "unknown-user", 0, 0, 0};
  }
  const auto current_version = static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0));
  if (current_version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) ||
      (version && current_version != *version)) {
    return {false, "version-conflict", 0, 0, 0};
  }
  const auto previous_exp = sqlite3_column_int64(profile.value, 1);
  const auto previous_stars = static_cast<std::uint32_t>(sqlite3_column_int64(profile.value, 2));
  const auto target_name = column_text(profile.value, 3);
  const auto previous_level = core::level_from_experience(previous_exp);
  const auto before_talents = read_talents(db_, account);
  const auto old_slots = read_equipment_slots(db_, account);
  auto new_slots = core::talent_effects(before_talents).slots;
  bool talents_wiped = false;
  if (level && *level < previous_level && !within_talent_budget(before_talents, *level)) {
    run(db_, "DELETE FROM talents WHERE account=?1", account);
    new_slots = core::talent_effects({}).slots;
    talents_wiped = !before_talents.empty();
  }

  std::map<std::pair<std::uint32_t, int>, std::int64_t> existing;
  Statement inv_query(db_, "SELECT type,rarity,count FROM inventory WHERE account=?1", account);
  while (inv_query.step() == SQLITE_ROW) {
    existing.emplace(
        std::pair{static_cast<std::uint32_t>(sqlite3_column_int(inv_query.value, 0)),
                  sqlite3_column_int(inv_query.value, 1)},
        sqlite3_column_int64(inv_query.value, 2));
  }
  std::set<std::uint32_t> forged_types;
  Statement forged_query(db_, "SELECT type FROM forged_uniques WHERE owner=?1", account);
  while (forged_query.step() == SQLITE_ROW) {
    forged_types.insert(static_cast<std::uint32_t>(sqlite3_column_int(forged_query.value, 0)));
  }

  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  // Live add/min grants must not undo later pickups or other grants.
  const bool live_delta = !version && mode != BulkGrantMode::set;
  std::size_t updated{};
  std::vector<InventoryEntry> undo_inv;
  undo_inv.reserve(items.size());
  for (const auto& item : items) {
    const auto it = existing.find({item.type, item.rarity});
    const std::int64_t current = it == existing.end() ? 0 : it->second;
    const std::int64_t forged_bonus =
        (item.rarity == 9 && forged_types.contains(item.type)) ? 1 : 0;
    const std::int64_t max_ordinary = max_u32 - forged_bonus;
    std::int64_t target = current;
    if (mode == BulkGrantMode::set) {
      if (item.count > max_ordinary) return {false, "inventory-overflow", 0, 0, 0};
      target = item.count;
    } else if (mode == BulkGrantMode::min) {
      if (item.count > max_ordinary) return {false, "inventory-overflow", 0, 0, 0};
      target = std::max(current, item.count);
    } else {
      if (item.count > max_ordinary - current) return {false, "inventory-overflow", 0, 0, 0};
      target = current + item.count;
    }
    if (target != current) {
      undo_inv.push_back({item.type, item.rarity, live_delta ? target - current : current});
      set_balance(db_, account, item.type, item.rarity, target);
      ++updated;
    }
  }
  const bool level_changed = level.has_value() && *level != previous_level;
  const bool stars_changed = stars.has_value() && *stars != previous_stars;
  if (updated == 0 && !level_changed && !stars_changed) {
    transaction.commit();
    return {true, {}, 0, current_version, 0};
  }
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1",
      account,
      level_changed ? core::level_experience_thresholds.at(*level - 1) : previous_exp,
      stars ? static_cast<std::int64_t>(*stars) : -1);
  const bool clearing = mode == BulkGrantMode::set && !items.empty() && items.front().count == 0;
  std::string summary = clearing ? "单人批量清空"
                        : mode == BulkGrantMode::min ? "单人批量补足"
                        : mode == BulkGrantMode::set ? "单人批量设为"
                                                     : "单人批量累加";
  summary += "：更新 " + std::to_string(updated) + " 项花瓣";
  if (level_changed) {
    summary += "，等级 " + std::to_string(previous_level) + "→" + std::to_string(*level);
  }
  if (stars_changed) {
    summary += "，Stars " + std::to_string(previous_stars) + "→" + std::to_string(*stars);
  }
  const auto payload = encode_user_restore_payload(account, level_changed, previous_exp,
                                                   stars_changed, previous_stars, undo_inv,
                                                   talents_wiped, before_talents,
                                                   live_delta ? InventoryUndo::subtract_delta : InventoryUndo::restore,
                                                   live_delta && level_changed ? core::level_experience_thresholds.at(*level - 1) - previous_exp : 0,
                                                   live_delta && stars_changed ? static_cast<std::int64_t>(*stars) - previous_stars : 0);
  const auto audit_id = insert_audit_row(db_, actor, "bulk_grant", summary,
                                         public_account_id(account), target_name, true, payload);
  transaction.commit();
  return {true, {}, updated, current_version + 1, audit_id};
}

BroadcastGrantResult Guests::admin_broadcast_grant(
    const std::string& actor, const std::vector<InventoryEntry>& items, std::uint32_t add_stars,
    const std::optional<std::vector<std::string>>& target_accounts, const std::string& summary,
    const std::string& scope_label, std::optional<std::size_t> random_count, bool exclude_banned,
    double now) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!valid_admin_inventory(items) ||
      std::any_of(items.begin(), items.end(), [](const auto& item) { return item.count <= 0; })) {
    return {false, "invalid-profile"};
  }
  if (items.empty() && add_stars == 0) {
    return {false, "empty-update"};
  }
  if (random_count && (*random_count == 0 || *random_count > 100000)) {
    return {false, "invalid-random-count"};
  }
  if (exclude_banned && (!std::isfinite(now) || now < 0 || now >= 1e12)) {
    return {false, "invalid-request"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }

  struct ProfileRow {
    std::uint64_t version{};
    std::uint32_t stars{};
    std::string name;
    std::int64_t ban_until{};
  };
  std::map<std::string, ProfileRow> profiles;
  Statement prof_query(db_,
                       "SELECT p.account,p.version,p.stars,COALESCE(p.name,''),"
                       "COALESCE(b.ban_until,0) "
                       "FROM profiles p "
                       "LEFT JOIN account_bans b ON b.account=p.account "
                       "ORDER BY p.account");
  while (prof_query.step() == SQLITE_ROW) {
    profiles.emplace(
        column_text(prof_query.value, 0),
        ProfileRow{static_cast<std::uint64_t>(sqlite3_column_int64(prof_query.value, 1)),
                   static_cast<std::uint32_t>(sqlite3_column_int64(prof_query.value, 2)),
                   column_text(prof_query.value, 3),
                   sqlite3_column_int64(prof_query.value, 4)});
  }

  auto eligible_profile = [&](const ProfileRow& row) {
    return !exclude_banned || static_cast<double>(row.ban_until) <= now;
  };

  std::vector<std::string> targets;
  if (target_accounts) {
    std::set<std::string> seen;
    for (const auto& token : *target_accounts) {
      const auto it = profiles.find(token);
      if (it != profiles.end() && eligible_profile(it->second) && seen.insert(token).second) {
        targets.push_back(token);
      }
    }
  } else {
    targets.reserve(profiles.size());
    for (const auto& [token, row] : profiles) {
      if (eligible_profile(row)) {
        targets.push_back(token);
      }
    }
  }
  if (targets.empty()) {
    return {false, "no-recipients"};
  }
  if (random_count) {
    std::random_device device;
    std::seed_seq seed{device(), device(), device(), device()};
    std::mt19937_64 rng(seed);
    std::shuffle(targets.begin(), targets.end(), rng);
  }

  const bool has_unique_item =
      std::any_of(items.begin(), items.end(), [](const auto& item) { return item.rarity == 9; });
  std::set<std::pair<std::string, std::uint32_t>> forged_owners;
  if (has_unique_item) {
    Statement forged_query(db_, "SELECT owner,type FROM forged_uniques");
    while (forged_query.step() == SQLITE_ROW) {
      forged_owners.emplace(column_text(forged_query.value, 0),
                            static_cast<std::uint32_t>(sqlite3_column_int(forged_query.value, 1)));
    }
  }

  // Load existing balances once per requested (type, rarity) rather than per account.
  std::vector<std::map<std::string, std::int64_t>> balances(items.size());
  for (std::size_t idx = 0; idx < items.size(); ++idx) {
    Statement bal_query(db_, "SELECT account,count FROM inventory WHERE type=?1 AND rarity=?2",
                        items[idx].type, items[idx].rarity);
    while (bal_query.step() == SQLITE_ROW) {
      balances[idx].emplace(column_text(bal_query.value, 0),
                            sqlite3_column_int64(bal_query.value, 1));
    }
  }

  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  constexpr auto max_ver = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
  BroadcastGrantResult result;
  std::vector<std::string> full_accounts;
  struct PartialAccount {
    std::string token;
    std::uint32_t stars{};
    std::vector<InventoryEntry> deltas;
  };
  std::vector<PartialAccount> partial_accounts;

  for (const auto& account : targets) {
    const auto& prof = profiles.at(account);
    if (prof.version >= max_ver) continue;
    bool all_full = true;
    bool any_delta = false;
    std::vector<InventoryEntry> deltas;
    deltas.reserve(items.size());
    for (std::size_t idx = 0; idx < items.size(); ++idx) {
      const auto& item = items[idx];
      const auto bit = balances[idx].find(account);
      const std::int64_t current = bit == balances[idx].end() ? 0 : bit->second;
      const std::int64_t forged_bonus =
          (item.rarity == 9 && forged_owners.contains({account, item.type})) ? 1 : 0;
      const std::int64_t headroom = std::max<std::int64_t>(0, (max_u32 - forged_bonus) - current);
      const std::int64_t delta = std::min(item.count, headroom);
      if (delta != item.count) all_full = false;
      if (delta > 0) {
        set_balance(db_, account, item.type, item.rarity, current + delta);
        deltas.push_back({item.type, item.rarity, delta});
        ++result.updated_entries;
        any_delta = true;
      }
    }
    const std::int64_t star_headroom =
        std::max<std::int64_t>(0, max_u32 - static_cast<std::int64_t>(prof.stars));
    const auto star_delta =
        static_cast<std::uint32_t>(std::min<std::int64_t>(add_stars, star_headroom));
    if (star_delta != add_stars) all_full = false;
    if (star_delta > 0) any_delta = true;
    if (!any_delta) continue;

    run(db_, "UPDATE profiles SET version=version+1,stars=?2 WHERE account=?1", account,
        static_cast<std::int64_t>(prof.stars + star_delta));
    result.affected_tokens.push_back(account);
    if (random_count && result.recipients.size() < 200) {
      result.recipients.push_back({public_account_id(account), prof.name});
    }
    if (all_full) {
      full_accounts.push_back(account);
    } else {
      partial_accounts.push_back({account, star_delta, std::move(deltas)});
    }
    if (random_count && result.affected_tokens.size() >= *random_count) {
      break;
    }
  }

  result.affected_accounts = result.affected_tokens.size();
  if (result.affected_accounts == 0) {
    return {false, "inventory-overflow"};
  }

  // Chunk full account arrays so core::parse_json stays comfortably below array item limits.
  std::string payload = "{\"kind\":\"broadcast_delta\",\"items\":" + encode_inv_array(items) +
                        ",\"stars\":" + std::to_string(add_stars) + ",\"fullChunks\":[";
  constexpr std::size_t chunk_size = 4096;
  for (std::size_t i = 0; i < full_accounts.size(); i += chunk_size) {
    if (i > 0) payload += ',';
    payload += '[';
    const std::size_t end = std::min(full_accounts.size(), i + chunk_size);
    for (std::size_t j = i; j < end; ++j) {
      if (j > i) payload += ',';
      payload += core::quote_json(full_accounts[j]);
    }
    payload += ']';
  }
  payload += "],\"partial\":[";
  for (std::size_t i = 0; i < partial_accounts.size(); ++i) {
    if (i > 0) payload += ',';
    const auto& entry = partial_accounts[i];
    payload += "{\"a\":" + core::quote_json(entry.token) + ",\"s\":" + std::to_string(entry.stars) +
               ",\"i\":" + encode_inv_array(entry.deltas) + "}";
  }
  payload += "]}";

  std::string full_summary =
      summary + "（影响 " + std::to_string(result.affected_accounts) + " 人";
  if (random_count && !result.recipients.empty()) {
    full_summary += "：";
    const std::size_t preview_limit = std::min<std::size_t>(result.recipients.size(), 5);
    for (std::size_t i = 0; i < preview_limit; ++i) {
      if (i > 0) full_summary += "、";
      const auto& rec = result.recipients[i];
      full_summary += rec.name.empty() ? rec.id.substr(0, std::min<std::size_t>(rec.id.size(), 8))
                                       : rec.name;
    }
    if (result.affected_accounts > preview_limit) {
      full_summary += " 等";
    }
  }
  full_summary += "）";
  result.audit_id = insert_audit_row(db_, actor, "broadcast_grant", full_summary, scope_label,
                                     scope_label, true, payload);
  transaction.commit();
  result.committed = true;
  return result;
}

AdminResult Guests::admin_record_audit(const std::string& actor, const std::string& action,
                                       const std::string& summary, const std::string& target_id,
                                       const std::string& target_name, bool undoable,
                                       const std::string& undo_payload) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  const auto id =
      insert_audit_row(db_, actor, action, summary, target_id, target_name, undoable, undo_payload);
  transaction.commit();
  return {true, {}, id};
}

std::vector<AdminAuditEntry> Guests::admin_audit_logs(std::size_t limit,
                                                      const std::string& action_filter) const {
  if (memory_) return {};
  const auto bounded = std::clamp<std::size_t>(limit, 1, 200);
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT id,created_at,actor,actor_name,action,summary,target_id,target_name,"
                  "undoable,COALESCE(undone_at,''),undone_by,undone_by_name "
                  "FROM admin_audit_logs "
                  "WHERE (?1='' OR action=?1) ORDER BY id DESC LIMIT ?2",
                  action_filter, static_cast<std::int64_t>(bounded));
  std::vector<AdminAuditEntry> entries;
  while (query.step() == SQLITE_ROW) {
    const auto actor = column_text(query.value, 2);
    const auto undone_by = column_text(query.value, 10);
    entries.push_back({sqlite3_column_int64(query.value, 0),
                       column_text(query.value, 1),
                       public_account_id(actor),
                       column_text(query.value, 3),
                       column_text(query.value, 4),
                       column_text(query.value, 5),
                       column_text(query.value, 6),
                       column_text(query.value, 7),
                       sqlite3_column_int(query.value, 8) != 0,
                       column_text(query.value, 9),
                       undone_by.empty() ? std::string{} : public_account_id(undone_by),
                       column_text(query.value, 11)});
  }
  return entries;
}

std::optional<AdminAuditRecord> Guests::admin_audit_record(std::int64_t id) const {
  if (memory_ || id <= 0) return std::nullopt;
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT id,created_at,actor,actor_name,action,summary,target_id,target_name,"
                  "undoable,COALESCE(undone_at,''),undone_by,undone_by_name,undo_payload "
                  "FROM admin_audit_logs WHERE id=?1",
                  id);
  if (query.step() != SQLITE_ROW) return std::nullopt;
  const auto actor = column_text(query.value, 2);
  const auto undone_by = column_text(query.value, 10);
  AdminAuditRecord record;
  record.id = sqlite3_column_int64(query.value, 0);
  record.created_at = column_text(query.value, 1);
  record.actor_id = public_account_id(actor);
  record.actor_name = column_text(query.value, 3);
  record.action = column_text(query.value, 4);
  record.summary = column_text(query.value, 5);
  record.target_id = column_text(query.value, 6);
  record.target_name = column_text(query.value, 7);
  record.undoable = sqlite3_column_int(query.value, 8) != 0;
  record.undone_at = column_text(query.value, 9);
  record.undone_by_id = undone_by.empty() ? std::string{} : public_account_id(undone_by);
  record.undone_by_name = column_text(query.value, 11);
  record.undo_payload = column_text(query.value, 12);
  return record;
}

AdminResult Guests::admin_mark_audit_undone(const std::string& actor, std::int64_t id) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (id <= 0) return {false, "unknown-audit"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  Statement find(db_, "SELECT undoable,undone_at FROM admin_audit_logs WHERE id=?1", id);
  if (find.step() != SQLITE_ROW) return {false, "unknown-audit"};
  if (sqlite3_column_int(find.value, 0) == 0) return {false, "not-undoable"};
  if (sqlite3_column_type(find.value, 1) != SQLITE_NULL) return {false, "already-undone"};
  const auto actor_name = profile_name(db_, actor);
  run(db_,
      "UPDATE admin_audit_logs SET undone_at=CURRENT_TIMESTAMP,undone_by=?2,undone_by_name=?3 "
      "WHERE id=?1 AND undone_at IS NULL",
      id, actor, actor_name);
  if (sqlite3_changes(db_) != 1) return {false, "already-undone"};
  transaction.commit();
  return {true, {}, id};
}

UndoResult Guests::admin_undo_audit(const std::string& actor, std::int64_t id, double now) {
  (void)now;
  if (memory_) return {false, "unavailable-in-rift"};
  if (id <= 0) return {false, "unknown-audit"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  Statement find(db_,
                 "SELECT action,undoable,undo_payload,undone_at FROM admin_audit_logs WHERE id=?1",
                 id);
  if (find.step() != SQLITE_ROW) return {false, "unknown-audit"};
  const auto action = column_text(find.value, 0);
  if (sqlite3_column_int(find.value, 1) == 0) return {false, "not-undoable"};
  if (sqlite3_column_type(find.value, 3) != SQLITE_NULL) return {false, "already-undone"};
  const auto raw_payload = column_text(find.value, 2);

  UndoResult result;
  result.action = action;
  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());

  try {
    const auto payload = core::parse_json(raw_payload);
    const auto& kind = payload.at("kind").as_string();

    if (kind == "broadcast_delta") {
      std::vector<InventoryEntry> base_items;
      for (const auto& entry : payload.at("items").items()) {
        base_items.push_back({static_cast<std::uint32_t>(entry.at(0).as_integer()),
                              static_cast<int>(entry.at(1).as_integer()),
                              entry.at(2).as_integer()});
      }
      const auto base_stars = static_cast<std::uint32_t>(payload.at("stars").as_integer());
      auto rollback_account = [&](const std::string& account,
                                  const std::vector<InventoryEntry>& deltas,
                                  std::uint32_t stars_delta) {
        Statement prof(db_, "SELECT stars FROM profiles WHERE account=?1", account);
        if (prof.step() != SQLITE_ROW) return;
        const auto cur_stars = static_cast<std::uint32_t>(sqlite3_column_int64(prof.value, 0));
        bool inv_reduced = false;
        for (const auto& item : deltas) {
          const auto cur = owned(db_, account, item.type, item.rarity);
          const auto next = std::max<std::int64_t>(0, cur - item.count);
          if (next != cur) {
            set_balance(db_, account, item.type, item.rarity, next);
            inv_reduced = true;
          }
        }
        if (inv_reduced) {
          const auto slots = read_equipment_slots(db_, account);
          remap_equipment(db_, account, slots, slots, InventoryCheck::required);
        }
        const auto next_stars = cur_stars > stars_delta ? cur_stars - stars_delta : 0U;
        run(db_,
            "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
            "ELSE version END,stars=?2 WHERE account=?1",
            account, static_cast<std::int64_t>(next_stars));
        result.affected_tokens.push_back(account);
        ++result.restored_accounts;
      };
      for (const auto& chunk : payload.at("fullChunks").items()) {
        for (const auto& token_val : chunk.items()) {
          rollback_account(token_val.as_string(), base_items, base_stars);
        }
      }
      for (const auto& partial : payload.at("partial").items()) {
        std::vector<InventoryEntry> deltas;
        for (const auto& entry : partial.at("i").items()) {
          deltas.push_back({static_cast<std::uint32_t>(entry.at(0).as_integer()),
                            static_cast<int>(entry.at(1).as_integer()),
                            entry.at(2).as_integer()});
        }
        rollback_account(partial.at("a").as_string(), deltas,
                         static_cast<std::uint32_t>(partial.at("s").as_integer()));
      }
    } else if (kind == "user_restore" || kind == "user_delta") {
      const auto& account = payload.at("account").as_string();
      Statement prof(db_, "SELECT experience,stars FROM profiles WHERE account=?1", account);
      if (prof.step() != SQLITE_ROW) return {false, "unknown-user"};
      const auto cur_exp = sqlite3_column_int64(prof.value, 0);
      const auto cur_stars = static_cast<std::uint32_t>(sqlite3_column_int64(prof.value, 1));
      const bool exp_changed = payload.at("expChanged").as_bool();
      const auto target_exp = exp_changed
                                 ? (kind == "user_delta" ? cur_exp - payload.at("experienceDelta").as_integer()
                                                          : payload.at("prevExp").as_integer())
                                 : cur_exp;
      const bool stars_changed = payload.at("starsChanged").as_bool();
      const auto target_stars =
          stars_changed ? (kind == "user_delta"
                             ? static_cast<std::uint32_t>(std::clamp<std::int64_t>(
                                   static_cast<std::int64_t>(cur_stars) - payload.at("starsDelta").as_integer(), 0, max_u32))
                             : static_cast<std::uint32_t>(payload.at("prevStars").as_integer()))
                       : cur_stars;
      const auto old_slots = read_equipment_slots(db_, account);

      for (const auto& entry : payload.at("inv").items()) {
        const auto type = static_cast<std::uint32_t>(entry.at(0).as_integer());
        const auto rarity = static_cast<int>(entry.at(1).as_integer());
        const auto recorded = entry.at(2).as_integer();
        const auto cur = owned(db_, account, type, rarity);
        const auto forged_bonus = usable_owned(db_, account, type, rarity) - cur;
        const auto target = kind == "user_delta" ? cur - recorded : recorded;
        const auto clamped = std::clamp<std::int64_t>(target, 0, max_u32 - forged_bonus);
        set_balance(db_, account, type, rarity, clamped);
      }

      auto target_talents = read_talents(db_, account);
      const auto target_level = core::level_from_experience(target_exp);
      if (payload.at("restoreTalents").as_bool()) {
        core::TalentSet saved;
        for (const auto& tid : payload.at("talents").items()) {
          saved.insert(static_cast<std::uint32_t>(tid.as_integer()));
        }
        if (within_talent_budget(saved, target_level)) {
          run(db_, "DELETE FROM talents WHERE account=?1", account);
          for (const auto tid : saved) {
            run(db_, "INSERT INTO talents(account,id) VALUES(?1,?2)", account, tid);
          }
          target_talents = std::move(saved);
        }
      } else if (!within_talent_budget(target_talents, target_level)) {
        run(db_, "DELETE FROM talents WHERE account=?1", account);
        target_talents.clear();
      }
      const auto new_slots = core::talent_effects(target_talents).slots;
      remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
      run(db_,
          "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
          "ELSE version END,experience=?2,stars=?3 WHERE account=?1",
          account, target_exp, static_cast<std::int64_t>(target_stars));
      result.affected_tokens.push_back(account);
      result.restored_accounts = 1;
    } else if (kind == "ban_restore") {
      const auto& account = payload.at("account").as_string();
      if (!has_profile(db_, account)) return {false, "unknown-user"};
      const auto prev_until = payload.at("prevBanUntil").as_integer();
      run(db_,
          "INSERT INTO account_bans(account,ban_until,version) VALUES(?1,?2,1) "
          "ON CONFLICT(account) DO UPDATE SET ban_until=excluded.ban_until,"
          "version=CASE WHEN account_bans.version<9223372036854775807 THEN account_bans.version+1 "
          "ELSE account_bans.version END",
          account, prev_until);
      result.affected_tokens.push_back(account);
      result.restored_accounts = 1;
      result.ban_changed = true;
    } else if (kind == "hel_restore") {
      const auto& account = payload.at("account").as_string();
      if (!has_profile(db_, account)) return {false, "unknown-user"};
      const auto prev_until = static_cast<double>(payload.at("prevHelUntil").as_integer());
      if (prev_until > now) {
        run(db_,
            "INSERT INTO hel_confinement(account,until) VALUES(?1,?2) "
            "ON CONFLICT(account) DO UPDATE SET until=excluded.until",
            account, prev_until);
      } else {
        run(db_, "DELETE FROM hel_confinement WHERE account=?1", account);
      }
      run(db_,
          "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
          "ELSE version END WHERE account=?1",
          account);
      result.affected_tokens.push_back(account);
      result.restored_accounts = 1;
      result.hel_changed = true;
    } else if (kind == "starter_restore") {
      run(db_,
          "UPDATE starter_grant_config SET version=CASE WHEN version<9223372036854775807 "
          "THEN version+1 ELSE version END WHERE id=1");
      execute(db_, "DELETE FROM starter_grant");
      for (const auto& entry : payload.at("inv").items()) {
        const auto count = entry.at(2).as_integer();
        if (count <= 0) continue;
        run(db_, "INSERT INTO starter_grant(type,rarity,count) VALUES(?1,?2,?3)",
            static_cast<std::uint32_t>(entry.at(0).as_integer()),
            static_cast<int>(entry.at(1).as_integer()), count);
      }
    } else {
      return {false, "not-undoable"};
    }
  } catch (const core::JsonError&) {
    return {false, "not-undoable"};
  }

  const auto actor_name = profile_name(db_, actor);
  run(db_,
      "UPDATE admin_audit_logs SET undone_at=CURRENT_TIMESTAMP,undone_by=?2,undone_by_name=?3 "
      "WHERE id=?1 AND undone_at IS NULL",
      id, actor, actor_name);
  if (sqlite3_changes(db_) != 1) return {false, "already-undone"};
  transaction.commit();
  result.committed = true;
  return result;
}

}  // namespace florr::store
