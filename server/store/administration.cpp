#include "store/guests.hpp"

#include "core/id.hpp"
#include "core/level_stats.hpp"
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
      "COALESCE(b.ban_until,0),COALESCE(b.version,0),p.stars "
      "FROM guests g JOIN profiles p ON p.account=g.token "
      "LEFT JOIN world_progress w ON w.account=g.token "
      "LEFT JOIN guild_members m ON m.account=g.token "
      "LEFT JOIN account_bans b ON b.account=g.token "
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
                     static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 12))});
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
  Statement profile(db_, "SELECT COALESCE(b.version,0) FROM profiles p "
                        "LEFT JOIN account_bans b ON b.account=p.account WHERE p.account=?1", account);
  if (profile.step() != SQLITE_ROW) return {false, "unknown-user"};
  if (version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) ||
      static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0)) != version) {
    return {false, "version-conflict"};
  }
  const auto until = !duration_seconds ? std::numeric_limits<std::int64_t>::max()
      : *duration_seconds == 0 ? 0 : static_cast<std::int64_t>(std::ceil(now)) + *duration_seconds;
  run(db_, "INSERT INTO account_bans(account,ban_until,version) VALUES(?1,?2,?3) "
           "ON CONFLICT(account) DO UPDATE SET ban_until=excluded.ban_until,version=excluded.version",
      account, until, static_cast<std::int64_t>(version + 1));
  transaction.commit();
  return {true, {}};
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
  Statement query(db_, "SELECT version,allow_guests,base_drop_multiplier,squad_level_limit,"
                       "initial_level,forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,daily_login_stars,"
                       "cancel_mark_confinement "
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
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 7)), {},
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 8)), {},
                       static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 9)),
                       sqlite3_column_int(query.value, 10) != 0};
  if (include_lists) {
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

AdminResult
Guests::admin_update_settings(const std::string& actor, std::uint64_t version, bool allow_guests,
                              std::int64_t base_drop_multiplier,
                              const std::optional<std::vector<InventoryEntry>>& reward_pool,
                              std::optional<std::int64_t> squad_level_limit,
                              std::optional<std::int64_t> initial_level,
                              std::optional<ForgeCooldown> forge_cooldown,
                              std::optional<std::int64_t> super_spawn_cooldown_seconds,
                              const std::optional<std::map<std::uint32_t, std::uint32_t>>&
                                  super_spawn_cooldowns,
                              std::optional<std::int64_t> area_per_mob,
                              const std::optional<std::map<std::string, std::uint32_t>>&
                                  area_per_mob_overrides,
                              std::optional<std::int64_t> daily_login_stars,
                              std::optional<bool> cancel_mark_confinement) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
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
  transaction.commit();
  if (squad_level_limit) {
    squad_level_limit_.store(static_cast<std::uint32_t>(*squad_level_limit),
                             std::memory_order_relaxed);
  }
  return {true, {}};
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
  transaction.commit();
  return {true, {}};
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
  execute(db_, "DELETE FROM starter_grant");
  for (const auto& item : inventory) {
    if (item.count == 0) {
      continue;
    }
    run(db_, "INSERT INTO starter_grant(type,rarity,count) VALUES(?1,?2,?3)", item.type,
        item.rarity, item.count);
  }
  transaction.commit();
  return {true, {}};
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
  Statement profile(db_, "SELECT version,experience FROM profiles WHERE account=?1", account);
  if (profile.step() != SQLITE_ROW) {
    return {false, "unknown-user"};
  }
  if (static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0)) != version ||
      version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
    return {false, "version-conflict"};
  }
  const auto previous_level = core::level_from_experience(sqlite3_column_int64(profile.value, 1));
  const auto before_talents = read_talents(db_, account);
  const auto old_slots = read_equipment_slots(db_, account);
  auto new_slots = core::talent_effects(before_talents).slots;
  if (level && *level < previous_level && !within_talent_budget(before_talents, *level)) {
    run(db_, "DELETE FROM talents WHERE account=?1", account);
    new_slots = core::talent_effects({}).slots;
  }
  for (const auto& item : inventory) {
    if (item.count > std::numeric_limits<std::uint32_t>::max() -
                         (usable_owned(db_, account, item.type, item.rarity) -
                          owned(db_, account, item.type, item.rarity))) {
      return {false, "inventory-overflow"};
    }
    const auto previous_count = owned(db_, account, item.type, item.rarity);
    set_balance(db_, account, item.type, item.rarity, item.count);
    if (item.rarity == 9) {
      const auto protected_count =
          std::min(protected_owned(db_, account, item.type), item.count);
      set_protected_owned(db_, account, item.type, protected_count);
      if (global_crown_type(item.type) && item.count > previous_count &&
          item.count > protected_count) {
        std::string crown_error;
        if (!transfer_crown_holder(db_, item.type, account, crown_error))
          return {false, crown_error};
      }
    }
  }
  reconcile_crown_holders(db_);
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  // Saving inventory alone preserves progress within the current level.
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1", account,
      level && *level != previous_level ? core::level_experience_thresholds.at(*level - 1)
                                        : sqlite3_column_int64(profile.value, 1),
      stars ? static_cast<std::int64_t>(*stars) : -1);
  transaction.commit();
  return {true, {}};
}

AdminResult Guests::admin_grant_unique(const std::string& actor, const std::string& account,
                                        std::uint64_t version, std::uint32_t type,
                                        bool protected_item) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (type < 1 || type > limits::maximum_petal_type) return {false, "invalid-unique-grant"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  Statement profile(db_, "SELECT version FROM profiles WHERE account=?1", account);
  if (profile.step() != SQLITE_ROW) return {false, "unknown-user"};
  if (static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0)) != version ||
      version >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
    return {false, "version-conflict"};
  }
  const auto current = owned(db_, account, type, 9);
  if (current >= std::numeric_limits<std::uint32_t>::max())
    return {false, "inventory-overflow"};
  if (!protected_item && global_crown_type(type)) {
    std::string crown_error;
    if (!transfer_crown_holder(db_, type, account, crown_error))
      return {false, crown_error};
  }
  set_balance(db_, account, type, 9, current + 1);
  if (protected_item) {
    const auto protected_count = protected_owned(db_, account, type);
    if (protected_count >= std::numeric_limits<std::uint32_t>::max())
      return {false, "inventory-overflow"};
    set_protected_owned(db_, account, type, protected_count + 1);
  }
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", account);
  transaction.commit();
  return {true, {}};
}

void Guests::reconcile_unique_crowns() {
  if (memory_) return;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  reconcile_crown_holders(db_);
  transaction.commit();
}

}  // namespace florr::store
