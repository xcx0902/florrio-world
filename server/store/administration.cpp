#include "store/guests.hpp"

#include "core/id.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/npc_rules.hpp"
#include "core/rng.hpp"
#include "store/account_queries.hpp"
#include "store/operations.hpp"
#include "store/password.hpp"
#include "store/sqlite.hpp"

#include <algorithm>
#include <atomic>
#include <charconv>
#include <chrono>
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

bool valid_suggestion_status(std::string_view status) {
  return status == "pending" || status == "accepted" || status == "planned" ||
         status == "shipped" || status == "rejected" || status == "merged";
}

bool valid_suggestion_category(std::string_view category) {
  return category == "gameplay" || category == "economy" || category == "ui" ||
         category == "events" || category == "other";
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

std::vector<Suggestion> Guests::suggestions(std::int64_t before, const std::string& status,
                                            const std::string& category, const std::string& sort,
                                            const std::string& viewer, bool mine) const {
  if (memory_ || (mine && viewer.empty())) return {};
  std::lock_guard lock(mutex_);
  const bool hot = sort == "hot";
  const std::string order = hot ? "ORDER BY votes DESC,s.id DESC " : "ORDER BY s.id DESC ";
  const std::string sql =
      std::string("SELECT s.id,s.username,s.title,s.description,s.category,s.status,s.admin_note,") +
      "s.merged_into,s.version,s.created_at,s.updated_at,"
      "(SELECT coalesce(sum(v.weight),0) FROM suggestion_votes v WHERE v.suggestion_id=s.id) AS votes,"
      "(?3!='' AND EXISTS(SELECT 1 FROM suggestion_votes v WHERE v.suggestion_id=s.id "
      "AND v.account=?3)),r.type,r.rarity,r.granted_at FROM suggestions s "
      "LEFT JOIN suggestion_rewards r ON r.suggestion_id=s.id "
      "WHERE (?1=0 OR s.id<?1) AND (?2='' OR s.status=?2) "
      "AND (?4='' OR s.category=?4) AND (?5='' OR s.account=?5) " +
      order + "LIMIT 51";
  Statement query(db_, sql.c_str(), before, status, viewer, category,
                  mine ? viewer : std::string{});
  std::vector<Suggestion> items;
  while (query.step() == SQLITE_ROW) {
    Suggestion item;
    item.id = sqlite3_column_int64(query.value, 0);
    item.username = column_text(query.value, 1);
    item.title = column_text(query.value, 2);
    item.description = column_text(query.value, 3);
    item.category = column_text(query.value, 4);
    item.status = column_text(query.value, 5);
    item.admin_note = column_text(query.value, 6);
    if (sqlite3_column_type(query.value, 7) != SQLITE_NULL) {
      item.merged_into = sqlite3_column_int64(query.value, 7);
    }
    item.version = sqlite3_column_int64(query.value, 8);
    item.created_at = column_text(query.value, 9);
    item.updated_at = column_text(query.value, 10);
    item.votes = sqlite3_column_int64(query.value, 11);
    item.voted = sqlite3_column_int(query.value, 12) != 0;
    if (sqlite3_column_type(query.value, 13) != SQLITE_NULL) {
      item.reward =
          BugReward{static_cast<std::uint32_t>(sqlite3_column_int(query.value, 13)),
                    sqlite3_column_int(query.value, 14), column_text(query.value, 15)};
    }
    items.push_back(std::move(item));
  }
  return items;
}

SuggestionResult Guests::submit_suggestion(const std::string& actor, const std::string& title,
                                           const std::string& category,
                                           const std::string& description) {
  if (memory_) return {0, "unavailable-in-rift"};
  if (!valid_bug_text(title, 300, false) || !valid_suggestion_category(category) ||
      !valid_bug_text(description, 12000, true)) {
    return {0, "invalid-suggestion"};
  }
  std::lock_guard lock(mutex_);
  // Select the author's name from the authenticated profile in the same write.
  run(db_,
      "INSERT INTO suggestions(account,username,title,category,description) "
      "SELECT account,coalesce(name,''),?2,?3,?4 FROM profiles WHERE account=?1",
      actor, title, category, description);
  if (sqlite3_changes(db_) != 1) {
    return {0, "invalid-token"};
  }
  return {sqlite3_last_insert_rowid(db_), {}};
}

SuggestionVoteResult Guests::vote_suggestion(const std::string& actor, std::int64_t id,
                                             bool vote) {
  if (memory_) return {false, 0, "unavailable-in-rift"};
  if (id <= 0) return {false, 0, "invalid-request"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  Statement profile(db_,
                    "SELECT p.experience, "
                    "(EXISTS(SELECT 1 FROM account_passwords pw WHERE pw.account=p.account) OR "
                    "EXISTS(SELECT 1 FROM passkeys pk WHERE pk.account=p.account)) "
                    "FROM profiles p WHERE p.account=?1",
                    actor);
  if (profile.step() != SQLITE_ROW) {
    return {false, 0, "invalid-token"};
  }
  if (sqlite3_column_int(profile.value, 1) == 0) {
    return {false, 0, "account-required"};
  }
  // Website accounts vote with a weight derived from their linked game account's level.
  // Higher-level players carry more weight; the value is snapshotted when the vote is cast.
  const auto level = progression().level(sqlite3_column_int64(profile.value, 0));
  const auto weight = static_cast<std::int64_t>(level > 115 ? level - 115 : 1);
  Statement find(db_, "SELECT 1 FROM suggestions WHERE id=?1", id);
  if (find.step() != SQLITE_ROW) {
    return {false, 0, "unknown-suggestion"};
  }
  if (vote) {
    run(db_,
        "INSERT OR IGNORE INTO suggestion_votes(suggestion_id,account,weight) VALUES(?1,?2,?3)",
        id, actor, weight);
  } else {
    run(db_, "DELETE FROM suggestion_votes WHERE suggestion_id=?1 AND account=?2", id, actor);
  }
  Statement count(db_,
                  "SELECT coalesce(sum(weight),0) FROM suggestion_votes WHERE suggestion_id=?1",
                  id);
  count.step();
  const auto votes = sqlite3_column_int64(count.value, 0);
  transaction.commit();
  return {vote, votes, {}};
}

AdminResult Guests::reward_suggestion(const std::string& actor, std::int64_t id) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement suggestion(db_, "SELECT account FROM suggestions WHERE id=?1", id);
  if (suggestion.step() != SQLITE_ROW) {
    return {false, "unknown-suggestion"};
  }
  const auto account = column_text(suggestion.value, 0);
  Statement receipt(db_, "SELECT 1 FROM suggestion_rewards WHERE suggestion_id=?1", id);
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
      "INSERT INTO suggestion_rewards(suggestion_id,account,administrator,type,rarity) "
      "VALUES(?1,?2,?3,?4,?5)",
      id, account, actor, chosen.type, chosen.rarity);
  transaction.commit();
  return {true, {}};
}

AdminResult Guests::moderate_suggestion(const std::string& actor, std::int64_t id,
                                        std::int64_t version,
                                        const std::optional<std::string>& status,
                                        const std::optional<std::string>& admin_note,
                                        bool set_merged, std::optional<std::int64_t> merged_into) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (id <= 0 || version < 0 || (status && !valid_suggestion_status(*status)) ||
      (admin_note && !admin_note->empty() && !valid_bug_text(*admin_note, 2000, true)) ||
      (!status && !admin_note && !set_merged)) {
    return {false, "invalid-request"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement find(db_, "SELECT version,status,merged_into,admin_note FROM suggestions WHERE id=?1",
                 id);
  if (find.step() != SQLITE_ROW) {
    return {false, "unknown-suggestion"};
  }
  if (sqlite3_column_int64(find.value, 0) != version ||
      version == std::numeric_limits<std::int64_t>::max()) {
    return {false, "version-conflict"};
  }
  const auto current_status = column_text(find.value, 1);
  const bool has_merged = sqlite3_column_type(find.value, 2) != SQLITE_NULL;
  const auto current_merged = has_merged ? sqlite3_column_int64(find.value, 2) : 0;
  const auto current_note = column_text(find.value, 3);
  const auto final_status = status ? *status : current_status;
  std::optional<std::int64_t> final_merged;
  if (set_merged) {
    final_merged = merged_into;
  } else if (has_merged) {
    final_merged = current_merged;
  }
  if (final_status == "merged") {
    if (!final_merged || *final_merged <= 0 || *final_merged == id) {
      return {false, "invalid-request"};
    }
    Statement target(db_, "SELECT 1 FROM suggestions WHERE id=?1", *final_merged);
    if (target.step() != SQLITE_ROW) {
      return {false, "invalid-request"};
    }
  } else {
    if (set_merged) {
      return {false, "invalid-request"};
    }
    final_merged.reset();
  }
  const auto final_note = admin_note ? *admin_note : current_note;
  run(db_,
      "UPDATE suggestions SET status=?2,admin_note=?3,version=version+1,"
      "updated_at=CURRENT_TIMESTAMP WHERE id=?1",
      id, final_status, final_note);
  if (final_merged) {
    run(db_, "UPDATE suggestions SET merged_into=?2 WHERE id=?1", id, *final_merged);
  } else {
    run(db_, "UPDATE suggestions SET merged_into=NULL WHERE id=?1", id);
  }
  transaction.commit();
  return {true, {}};
}

AdminResult Guests::delete_suggestion(const std::string& actor, std::int64_t id,
                                      std::int64_t version) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (id <= 0 || version < 0) {
    return {false, "invalid-request"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement find(db_, "SELECT version FROM suggestions WHERE id=?1", id);
  if (find.step() != SQLITE_ROW) {
    return {false, "unknown-suggestion"};
  }
  if (sqlite3_column_int64(find.value, 0) != version ||
      version == std::numeric_limits<std::int64_t>::max()) {
    return {false, "version-conflict"};
  }
  run(db_, "DELETE FROM suggestions WHERE id=?1", id);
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
      "COALESCE(b.ban_until,0),COALESCE(b.version,0),p.stars,COALESCE(h.until,0),"
      "EXISTS(SELECT 1 FROM mob_defeats d WHERE d.account=g.token) "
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
                     sqlite3_column_double(query.value, 13),
                     sqlite3_column_int(query.value, 14) != 0});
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

BatchBanResult Guests::admin_batch_ban(const std::string& actor,
                                       const std::vector<std::string>& accounts,
                                       std::optional<std::int64_t> duration_seconds,
                                       const std::string& summary, double now) {
  BatchBanResult result;
  if (memory_) {
    result.error = "unavailable-in-rift";
    return result;
  }
  if (accounts.empty() || accounts.size() > 1000 || !std::isfinite(now) || now < 0 ||
      now >= 1e12 ||
      (duration_seconds &&
       (*duration_seconds < 0 || *duration_seconds > std::numeric_limits<std::uint32_t>::max()))) {
    result.error = "invalid-ban-duration";
    return result;
  }
  const bool is_unban = duration_seconds && *duration_seconds == 0;
  const std::int64_t until = !duration_seconds
                                 ? std::numeric_limits<std::int64_t>::max()
                                 : *duration_seconds == 0
                                       ? 0
                                       : static_cast<std::int64_t>(std::ceil(now)) +
                                             *duration_seconds;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    result.error = "admin-required";
    return result;
  }
  Statement lookup(db_,
                   "SELECT g.is_admin,COALESCE(b.version,0),COALESCE(b.ban_until,0) "
                   "FROM guests g JOIN profiles p ON p.account=g.token "
                   "LEFT JOIN account_bans b ON b.account=g.token WHERE g.token=?1");
  std::set<std::string> seen;
  std::string payload = "{\"kind\":\"batch_ban_restore\",\"entries\":[";
  bool first_entry = true;
  for (const auto& account : accounts) {
    if (!seen.insert(account).second) continue;
    lookup.bind(1, account);
    if (lookup.step() != SQLITE_ROW) {
      check(sqlite3_reset(lookup.value), db_);
      continue;
    }
    const bool is_target_admin = sqlite3_column_int(lookup.value, 0) != 0;
    const auto version = sqlite3_column_int64(lookup.value, 1);
    const auto prev_until = sqlite3_column_int64(lookup.value, 2);
    check(sqlite3_reset(lookup.value), db_);
    if (!is_unban && (is_target_admin || account == actor)) {
      ++result.skipped_admins;
      continue;
    }
    if (is_unban && prev_until <= static_cast<std::int64_t>(now)) {
      continue;
    }
    if (!is_unban && prev_until == until) {
      continue;
    }
    const auto next_version =
        version < std::numeric_limits<std::int64_t>::max() ? version + 1 : version;
    run(db_,
        "INSERT INTO account_bans(account,ban_until,version) VALUES(?1,?2,?3) "
        "ON CONFLICT(account) DO UPDATE SET ban_until=excluded.ban_until,version=excluded.version",
        account, until, next_version);
    if (!first_entry) payload += ',';
    first_entry = false;
    payload += '[' + core::quote_json(account) + ',' + std::to_string(prev_until) + ']';
    result.affected_tokens.push_back(account);
    ++result.affected_accounts;
  }
  payload += "]}";
  if (result.affected_accounts == 0) {
    result.error = "empty-update";
    return result;
  }
  const std::string action = is_unban ? "batch_unban" : "batch_ban";
  const std::string full_summary =
      summary + "（实际影响 " + std::to_string(result.affected_accounts) + " 人" +
      (result.skipped_admins ? "，已跳过管理员 " + std::to_string(result.skipped_admins) + " 人" : "") +
      "）";
  result.audit_id =
      insert_audit_row(db_, actor, action, full_summary, "batch",
                       std::to_string(result.affected_accounts) + " 位玩家", true, payload);
  transaction.commit();
  result.committed = true;
  return result;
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

AdminResult Guests::admin_set_admin(const std::string& actor, const std::string& account,
                                    bool is_admin) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  if (actor == account && !is_admin) return {false, "cannot-demote-self"};
  Statement find(db_,
                 "SELECT g.is_admin,COALESCE(p.name,'') FROM guests g "
                 "JOIN profiles p ON p.account=g.token WHERE g.token=?1",
                 account);
  if (find.step() != SQLITE_ROW) return {false, "unknown-user"};
  const bool prev_is_admin = sqlite3_column_int(find.value, 0) != 0;
  const auto target_name = column_text(find.value, 1);
  if (prev_is_admin == is_admin) return {false, "empty-update"};
  run(db_, "UPDATE guests SET is_admin=?2 WHERE token=?1", account, is_admin ? 1 : 0);
  const std::string summary = is_admin ? "授予管理员权限" : "撤销管理员权限";
  const std::string payload = "{\"kind\":\"admin_role_restore\",\"account\":" +
                              core::quote_json(account) + ",\"prevIsAdmin\":" +
                              (prev_is_admin ? "true" : "false") + "}";
  const auto audit_id = insert_audit_row(db_, actor, "admin_role", summary,
                                         public_account_id(account), target_name, true, payload);
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_reset_talents(const std::string& actor, const std::string& account) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) return {false, "admin-required"};
  Statement find(db_,
                 "SELECT COALESCE(name,''),experience,stars FROM profiles WHERE account=?1",
                 account);
  if (find.step() != SQLITE_ROW) return {false, "unknown-user"};
  const auto target_name = column_text(find.value, 0);
  const auto exp = sqlite3_column_int64(find.value, 1);
  const auto stars = static_cast<std::uint32_t>(sqlite3_column_int64(find.value, 2));
  const auto before_talents = read_talents(db_, account);
  if (before_talents.empty()) return {false, "empty-update"};
  const auto old_slots = read_equipment_slots(db_, account);
  run(db_, "DELETE FROM talents WHERE account=?1", account);
  const auto new_slots = core::talent_effects({}).slots;
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const std::string summary =
      "重置玩家天赋（共清除 " + std::to_string(before_talents.size()) + " 项已点天赋）";
  const std::string payload = encode_user_restore_payload(
      account, false, exp, false, stars, {}, true, before_talents);
  const auto audit_id = insert_audit_row(db_, actor, "reset_talents", summary,
                                         public_account_id(account), target_name, true, payload);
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

namespace {
Guests::CachedWorldSettings load_base_world_settings(
    sqlite3* db, std::mutex& db_mutex, const std::shared_ptr<OperationCache>& operations,
    std::uint32_t current_level_cap, bool allow_cache) {
  std::uint64_t observed_epoch{};
  if (operations) {
    std::lock_guard cache_lock(operations->settings_mutex);
    if (allow_cache && operations->base_settings &&
        (operations->base_settings->level_cap.has_value() ||
         operations->settings_fallback_level_cap == current_level_cap)) {
      return {operations->settings_cache_id, operations->base_settings};
    }
    observed_epoch = operations->settings_invalidation_epoch;
  }
  WorldSettings loaded;
  {
    std::lock_guard lock(db_mutex);
    Statement query(
        db,
        "SELECT version,allow_guests,base_drop_multiplier,squad_level_limit,"
        "initial_level,forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,daily_login_stars,"
        "cancel_mark_confinement,shop_common_count,shop_unusual_count,shop_rare_count,"
        "shop_epic_count,shop_legendary_count,shop_mythic_count,shop_ultra_count,"
        "shop_super_count,shop_eternal_count,shop_unique_count,shop_refresh_seconds,"
        "gameplay_tuning,level_cap,tp_multiplier "
        "FROM world_settings WHERE id=1");
    if (query.step() != SQLITE_ROW) {
      throw std::runtime_error("Missing world settings");
    }
    const std::uint32_t effective_level_cap =
        sqlite3_column_type(query.value, 23) != SQLITE_NULL
            ? static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 23))
            : current_level_cap;
    loaded = WorldSettings{static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 0)),
                           sqlite3_column_int(query.value, 1) != 0,
                           static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 2)),
                           {},
                           std::min(effective_level_cap - 1,
                                    static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 3))),
                           std::min(effective_level_cap,
                                    static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 4))),
                           {sqlite3_column_int64(query.value, 5), sqlite3_column_int64(query.value, 6)},
                           static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 7)),
                           {},
                           static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 8)),
                           {},
                           static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 9)),
                           sqlite3_column_int(query.value, 10) != 0,
                           {},
                           {},
                           core::GameplayTuning::parse_persisted_json(column_text(query.value, 22)),
                           sqlite3_column_type(query.value, 23) != SQLITE_NULL
                               ? std::optional<std::uint32_t>(
                                     static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 23)))
                               : std::nullopt,
                           sqlite3_column_type(query.value, 24) != SQLITE_NULL
                               ? std::optional<std::uint32_t>(
                                     static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 24)))
                               : std::nullopt};
    for (std::size_t i = 0; i < loaded.shop.rarity_counts.size(); ++i) {
      loaded.shop.rarity_counts[i] = sqlite3_column_int64(query.value, 11 + static_cast<int>(i));
    }
    loaded.shop.refresh_seconds = sqlite3_column_int64(query.value, 21);
  }
  static std::atomic<std::uint64_t> next_cache_id{1};
  const auto id = next_cache_id.fetch_add(1, std::memory_order_relaxed);
  auto shared = std::make_shared<const WorldSettings>(std::move(loaded));
  if (operations) {
    std::lock_guard cache_lock(operations->settings_mutex);
    if (operations->settings_invalidation_epoch == observed_epoch) {
      operations->settings_cache_id = id;
      operations->settings_fallback_level_cap = current_level_cap;
      operations->base_settings = shared;
    } else {
      return {0, std::move(shared)};
    }
  }
  return {id, std::move(shared)};
}
}  // namespace

Guests::CachedWorldSettings Guests::cached_world_settings() const {
  if (memory_) {
    static const auto empty = std::make_shared<const WorldSettings>();
    return {0, empty};
  }
  return load_base_world_settings(db_, mutex_, operations_, progression().level_cap, true);
}

WorldSettings Guests::world_settings(bool include_lists) const {
  if (memory_) return {};
  WorldSettings result =
      *load_base_world_settings(db_, mutex_, operations_, progression().level_cap, false).value;
  if (include_lists) {
    std::lock_guard lock(mutex_);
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
    const std::optional<ShopSettings>& shop,
    const std::optional<core::GameplayTuning>& gameplay_tuning,
    std::optional<std::uint32_t> level_cap, std::optional<std::uint32_t> tp_multiplier) {
  if (memory_) return {false, "unavailable-in-rift"};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  if (gameplay_tuning && !gameplay_tuning->valid()) {
    return {false, "invalid-gameplay-tuning"};
  }
  if (level_cap && (*level_cap < 1 || *level_cap > core::Progression::max_level)) {
    return {false, "invalid-progression"};
  }
  if (tp_multiplier && (*tp_multiplier < 1 || *tp_multiplier > 1000)) {
    return {false, "invalid-progression"};
  }
  const std::uint32_t effective_level_cap = level_cap.value_or(progression().level_cap);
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
      (*squad_level_limit < 0 || *squad_level_limit >= effective_level_cap)) {
    return {false, "invalid-squad-level-limit"};
  }
  if (initial_level && (*initial_level < 0 || *initial_level > effective_level_cap)) {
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
        "UPDATE world_settings SET shop_common_count=?1,shop_unusual_count=?2,"
        "shop_rare_count=?3,shop_epic_count=?4,shop_legendary_count=?5,shop_mythic_count=?6,"
        "shop_ultra_count=?7,shop_super_count=?8,shop_eternal_count=?9,shop_unique_count=?10,"
        "shop_refresh_seconds=?11 WHERE id=1",
        shop->rarity_counts[0], shop->rarity_counts[1], shop->rarity_counts[2],
        shop->rarity_counts[3], shop->rarity_counts[4], shop->rarity_counts[5],
        shop->rarity_counts[6], shop->rarity_counts[7], shop->rarity_counts[8],
        shop->rarity_counts[9], shop->refresh_seconds);
  }
  if (gameplay_tuning) {
    run(db_, "UPDATE world_settings SET gameplay_tuning=?1 WHERE id=1",
        gameplay_tuning->to_json());
  }
  if (level_cap) {
    run(db_, "UPDATE world_settings SET level_cap=?1 WHERE id=1", *level_cap);
  }
  if (tp_multiplier) {
    run(db_, "UPDATE world_settings SET tp_multiplier=?1 WHERE id=1", *tp_multiplier);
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
  if (level_cap || tp_multiplier) {
    summary += "，等级上限=" + std::to_string(level_cap.value_or(progression().level_cap)) +
               "，天赋点倍率=×" + std::to_string(tp_multiplier.value_or(progression().tp_multiplier));
  }
  if (area_per_mob) summary += "，刷怪面积=" + std::to_string(*area_per_mob);
  if (shop) {
    static constexpr std::array<std::string_view, core::shop_rarity_count> kLabels{
        "C", "Un", "R", "E", "L", "M", "U", "S", "Et", "Q"};
    summary += "，商店配额=";
    bool first_rarity = true;
    for (std::size_t i = 0; i < shop->rarity_counts.size(); ++i) {
      if (shop->rarity_counts[i] <= 0) continue;
      if (!first_rarity) summary += "/";
      first_rarity = false;
      summary += std::string(kLabels[i]) + ":" + std::to_string(shop->rarity_counts[i]);
    }
    summary += "，刷新间隔=" + std::to_string(shop->refresh_seconds) + "秒";
  }
  if (cancel_mark_confinement) {
    summary += *cancel_mark_confinement ? "，取消Mark禁足" : "，启用Mark禁足";
  }
  if (gameplay_tuning) {
    summary += "，实时玩法参数已更新";
  }
  summary += "）";
  const auto audit_id = insert_audit_row(db_, actor, "settings", summary, "", "全局设置", false, "");
  transaction.commit();
  if (squad_level_limit) {
    squad_level_limit_.store(static_cast<std::uint32_t>(*squad_level_limit),
                             std::memory_order_relaxed);
  }
  if (level_cap) {
    progression_->level_cap.store(*level_cap, std::memory_order_relaxed);
    const auto clamped_squad =
        std::min(*level_cap - 1, squad_level_limit_.load(std::memory_order_relaxed));
    squad_level_limit_.store(clamped_squad, std::memory_order_relaxed);
  }
  if (tp_multiplier) {
    progression_->tp_multiplier.store(*tp_multiplier, std::memory_order_relaxed);
  }
  if (operations_) {
    std::lock_guard cache_lock(operations_->settings_mutex);
    ++operations_->settings_invalidation_epoch;
    operations_->base_settings.reset();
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

void clamp_crystal_debt_for_experience(sqlite3* db, const std::string& account,
                                       std::int64_t experience) {
  const auto max_debt = std::max<std::int64_t>(0, experience / 21);
  run(db,
      "UPDATE npc_accounts SET crystal_debt=?2 "
      "WHERE account=?1 AND crystal_debt>?2",
      account, max_debt);
}

AdminResult Guests::admin_update_user(const std::string& actor, const std::string& account,
                                      std::uint64_t version,
                                      const std::vector<InventoryEntry>& inventory,
                                      std::optional<std::uint32_t> level,
                                      std::optional<std::uint32_t> stars) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!valid_admin_inventory(inventory) ||
      (level && (*level < 1 || *level > progression().level_cap))) {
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
  const auto previous_level = progression().level(previous_exp);
  capture_profile_snapshot_locked(db_, account, "pre_admin_edit", "管理员修改存档前自动备份", 0, 0,
                                  false);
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
  const auto next_exp = exp_changed ? core::level_experience_thresholds.at(*level - 1) : previous_exp;
  // Saving inventory alone preserves progress within the current level.
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1", account,
      next_exp,
      stars ? static_cast<std::int64_t>(*stars) : -1);
  if (exp_changed) {
    clamp_crystal_debt_for_experience(db_, account, next_exp);
  }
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
  if (level && (*level < 1 || *level > progression().level_cap)) {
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
  const auto previous_level = progression().level(previous_exp);
  capture_profile_snapshot_locked(db_, account, "pre_admin_edit", "管理员修改存档前自动备份", 0, 0,
                                  false);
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
  const auto next_exp = exp_changed ? core::level_experience_thresholds.at(*level - 1) : previous_exp;
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1",
      account, next_exp,
      target_stars ? static_cast<std::int64_t>(*target_stars) : -1);
  if (exp_changed) {
    clamp_crystal_debt_for_experience(db_, account, next_exp);
  }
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
      (level && (*level < 1 || *level > progression().level_cap))) {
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
  const auto previous_level = progression().level(previous_exp);
  capture_profile_snapshot_locked(db_, account, "pre_admin_edit", "管理员修改存档前自动备份", 0, 0,
                                  false);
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
  const auto next_exp =
      level_changed ? core::level_experience_thresholds.at(*level - 1) : previous_exp;
  remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  run(db_, "UPDATE profiles SET version=version+1,experience=?2,"
           "stars=CASE WHEN ?3<0 THEN stars ELSE ?3 END WHERE account=?1",
      account,
      next_exp,
      stars ? static_cast<std::int64_t>(*stars) : -1);
  if (level_changed) {
    clamp_crystal_debt_for_experience(db_, account, next_exp);
  }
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

BroadcastLevelResult Guests::admin_broadcast_level(
    const std::string& actor, LevelAdjustMode mode, double value,
    const std::optional<std::vector<std::string>>& target_accounts, const std::string& summary,
    const std::string& scope_label, bool reset_talents, bool exclude_banned, double now) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (!std::isfinite(value)) return {false, "invalid-level"};
  if (mode == LevelAdjustMode::set || mode == LevelAdjustMode::cap) {
    if (value < 1.0 || value > static_cast<double>(progression().level_cap) ||
        std::floor(value) != value) {
      return {false, "invalid-level"};
    }
  } else if (mode == LevelAdjustMode::delta) {
    const double max_delta = static_cast<double>(core::Progression::max_level);
    if (value == 0.0 || value < -max_delta || value > max_delta || std::floor(value) != value) {
      return {false, "invalid-level"};
    }
  } else if (mode == LevelAdjustMode::scale) {
    if (value < 0.05 || value > 10.0) {
      return {false, "invalid-level"};
    }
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
    std::int64_t experience{};
    std::int64_t ban_until{};
  };
  std::map<std::string, ProfileRow> profiles;
  Statement prof_query(db_,
                       "SELECT p.account,p.version,p.experience,COALESCE(b.ban_until,0) "
                       "FROM profiles p "
                       "LEFT JOIN account_bans b ON b.account=p.account "
                       "ORDER BY p.account");
  while (prof_query.step() == SQLITE_ROW) {
    profiles.emplace(
        column_text(prof_query.value, 0),
        ProfileRow{static_cast<std::uint64_t>(sqlite3_column_int64(prof_query.value, 1)),
                   sqlite3_column_int64(prof_query.value, 2),
                   sqlite3_column_int64(prof_query.value, 3)});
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

  constexpr auto max_ver = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
  BroadcastLevelResult result;
  struct UndoAccount {
    std::string token;
    std::int64_t prev_exp{};
    bool restore_talents{};
    core::TalentSet talents;
  };
  std::vector<UndoAccount> undo_accounts;

  for (const auto& account : targets) {
    const auto& prof = profiles.at(account);
    if (prof.version >= max_ver) continue;
    const auto prev_level = progression().level(prof.experience);
    std::uint32_t next_level = prev_level;
    if (mode == LevelAdjustMode::set) {
      next_level = static_cast<std::uint32_t>(value);
    } else if (mode == LevelAdjustMode::cap) {
      next_level = std::min(prev_level, static_cast<std::uint32_t>(value));
    } else if (mode == LevelAdjustMode::delta) {
      const auto shifted = static_cast<std::int64_t>(prev_level) + static_cast<std::int64_t>(value);
      next_level = static_cast<std::uint32_t>(
          std::clamp<std::int64_t>(shifted, 1, progression().level_cap));
    } else if (mode == LevelAdjustMode::scale) {
      const auto scaled = std::llround(static_cast<double>(prev_level) * value);
      next_level = static_cast<std::uint32_t>(
          std::clamp<long long>(scaled, 1, static_cast<long long>(progression().level_cap)));
    }
    const auto before_talents = read_talents(db_, account);
    const bool over_budget = !within_talent_budget(before_talents, next_level);
    const bool wipe_talents = !before_talents.empty() && (reset_talents || over_budget);
    const std::int64_t next_exp = core::level_experience_thresholds.at(next_level - 1);
    const bool above_cap_xp =
        mode == LevelAdjustMode::cap && next_level < core::Progression::max_level &&
        prof.experience >= core::level_experience_thresholds.at(next_level);
    const bool exp_changed = next_level != prev_level || above_cap_xp;
    if (!exp_changed && !wipe_talents) continue;

    if (wipe_talents) {
      const auto old_slots = read_equipment_slots(db_, account);
      run(db_, "DELETE FROM talents WHERE account=?1", account);
      const auto new_slots = core::talent_effects({}).slots;
      remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
      ++result.talents_reset;
    }
    const auto final_exp = exp_changed ? next_exp : prof.experience;
    run(db_, "UPDATE profiles SET version=version+1,experience=?2 WHERE account=?1", account,
        final_exp);
    if (exp_changed) {
      clamp_crystal_debt_for_experience(db_, account, final_exp);
    }
    result.affected_tokens.push_back(account);
    undo_accounts.push_back({account, prof.experience, wipe_talents, before_talents});
  }

  result.affected_accounts = result.affected_tokens.size();
  if (result.affected_accounts == 0) {
    return {false, "empty-update"};
  }

  std::string payload = "{\"kind\":\"broadcast_level\",\"chunks\":[";
  constexpr std::size_t chunk_size = 1024;
  for (std::size_t i = 0; i < undo_accounts.size(); i += chunk_size) {
    if (i > 0) payload += ',';
    payload += '[';
    const std::size_t end = std::min(undo_accounts.size(), i + chunk_size);
    for (std::size_t j = i; j < end; ++j) {
      if (j > i) payload += ',';
      const auto& entry = undo_accounts[j];
      payload += "{\"a\":" + core::quote_json(entry.token) +
                 ",\"e\":" + std::to_string(entry.prev_exp) +
                 ",\"r\":" + (entry.restore_talents ? "true" : "false") + ",\"t\":[";
      bool first = true;
      for (const auto tid : entry.talents) {
        if (!first) payload += ',';
        first = false;
        payload += std::to_string(tid);
      }
      payload += "]}";
    }
    payload += ']';
  }
  payload += "]}";

  std::string full_summary =
      summary + "（影响 " + std::to_string(result.affected_accounts) + " 人";
  if (result.talents_reset > 0) {
    full_summary += "，重置天赋 " + std::to_string(result.talents_reset) + " 人";
  }
  full_summary += "）";

  result.audit_id = insert_audit_row(db_, actor, "broadcast_level", full_summary, scope_label,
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
    } else if (kind == "broadcast_level") {
      for (const auto& chunk : payload.at("chunks").items()) {
        for (const auto& item : chunk.items()) {
          const auto& account = item.at("a").as_string();
          if (!has_profile(db_, account)) continue;
          const auto target_exp = item.at("e").as_integer();
          const auto target_level = progression().level(target_exp);
          const auto old_slots = read_equipment_slots(db_, account);
          auto target_talents = read_talents(db_, account);
          if (item.at("r").as_bool()) {
            core::TalentSet saved;
            for (const auto& tid : item.at("t").items()) {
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
              "ELSE version END,experience=?2 WHERE account=?1",
              account, target_exp);
          result.affected_tokens.push_back(account);
          ++result.restored_accounts;
        }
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
      const auto target_level = progression().level(target_exp);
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
    } else if (kind == "batch_ban_restore") {
      for (const auto& entry : payload.at("entries").items()) {
        const auto& account = entry.at(0).as_string();
        if (!has_profile(db_, account)) continue;
        const auto prev_until = entry.at(1).as_integer();
        run(db_,
            "INSERT INTO account_bans(account,ban_until,version) VALUES(?1,?2,1) "
            "ON CONFLICT(account) DO UPDATE SET ban_until=excluded.ban_until,"
            "version=CASE WHEN account_bans.version<9223372036854775807 THEN account_bans.version+1 "
            "ELSE account_bans.version END",
            account, prev_until);
        result.affected_tokens.push_back(account);
        ++result.restored_accounts;
      }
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
    } else if (kind == "admin_role_restore") {
      const auto& account = payload.at("account").as_string();
      const bool prev_is_admin = payload.at("prevIsAdmin").as_bool();
      if (actor == account && !prev_is_admin) return {false, "cannot-demote-self"};
      Statement exists(db_, "SELECT 1 FROM guests WHERE token=?1", account);
      if (exists.step() != SQLITE_ROW) return {false, "unknown-user"};
      run(db_, "UPDATE guests SET is_admin=?2 WHERE token=?1", account, prev_is_admin ? 1 : 0);
      result.affected_tokens.push_back(account);
      result.restored_accounts = 1;
    } else if (kind == "locked_shop_restore") {
      for (const auto& group : payload.at("groups").items()) {
        const auto rotation = group.at("r").as_integer();
        std::vector<ShopOffer> offers;
        for (const auto& entry : group.at("o").items()) {
          offers.push_back({static_cast<std::uint32_t>(entry.at(0).as_integer()),
                            static_cast<int>(entry.at(1).as_integer()),
                            static_cast<std::uint8_t>(entry.at(2).as_integer())});
        }
        if (offers.empty()) continue;
        for (const auto& acc_val : group.at("a").items()) {
          const auto& account = acc_val.as_string();
          if (!has_profile(db_, account)) continue;
          run(db_, "DELETE FROM locked_shops WHERE account=?1", account);
          run(db_, "INSERT INTO locked_shops(account,rotation) VALUES(?1,?2)", account, rotation);
          for (std::size_t slot = 0; slot < offers.size(); ++slot) {
            const auto& offer = offers[slot];
            run(db_,
                "INSERT INTO locked_shop_offers(account,slot,type,rarity,discount) "
                "VALUES(?1,?2,?3,?4,?5)",
                account, slot, offer.type, offer.rarity, offer.discount);
          }
          run(db_,
              "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
              "ELSE version END WHERE account=?1",
              account);
          result.affected_tokens.push_back(account);
          ++result.restored_accounts;
        }
      }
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

AdminResult Guests::admin_reset_crystal(const std::string& actor, const std::string& account,
                                        double now) {
  if (memory_) return {false, "unavailable-in-rift", 0};
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0};
  if (!has_profile(db_, account)) return {false, "unknown-user", 0};
  Transaction transaction(db_);
  run(db_,
      "INSERT INTO npc_accounts(account,crystal_debt,crystal_updated_at) VALUES(?1,0,?2) "
      "ON CONFLICT(account) DO UPDATE SET crystal_debt=0,crystal_updated_at=excluded.crystal_updated_at",
      account, std::isfinite(now) && now >= 0 ? now : 0.0);
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const auto target_name = profile_name(db_, account);
  const auto audit_id = insert_audit_row(db_, actor, "reset_crystal", "重置水晶充能债务",
                                         public_account_id(account), target_name, false, "");
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_reset_coin_delay(const std::string& actor, const std::string& account) {
  if (memory_) return {false, "unavailable-in-rift", 0};
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0};
  if (!has_profile(db_, account)) return {false, "unknown-user", 0};
  Transaction transaction(db_);
  run(db_,
      "INSERT INTO npc_accounts(account,trade_ready_at,oracle_ready_at) VALUES(?1,0,0) "
      "ON CONFLICT(account) DO UPDATE SET trade_ready_at=0,oracle_ready_at=0",
      account);
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const auto target_name = profile_name(db_, account);
  const auto audit_id = insert_audit_row(db_, actor, "reset_coin_delay", "重置交易/预言机冷却",
                                         public_account_id(account), target_name, false, "");
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_complete_gallery(
    const std::string& actor, const std::string& account,
    const std::vector<std::pair<std::uint32_t, std::uint8_t>>& entries) {
  if (memory_) return {false, "unavailable-in-rift", 0};
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0};
  if (!has_profile(db_, account)) return {false, "unknown-user", 0};
  Transaction transaction(db_);
  for (const auto& [type, rarity] : entries) {
    if (type < 1 || type > 84 || type == 57 || rarity > limits::maximum_rarity) continue;
    run(db_,
        "INSERT INTO mob_defeats(account,type,rarity,count) VALUES(?1,?2,?3,1) "
        "ON CONFLICT(account,type,rarity) DO UPDATE SET count=MAX(count,1)",
        account, type, static_cast<int>(rarity));
  }
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const auto target_name = profile_name(db_, account);
  const auto audit_id = insert_audit_row(db_, actor, "complete_gallery", "解锁全部怪物图鉴",
                                         public_account_id(account), target_name, false, "");
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_set_name(const std::string& actor, const std::string& account,
                                   const std::string& next_name) {
  if (memory_) return {false, "unavailable-in-rift", 0};
  if (!valid_nickname(next_name)) return {false, "invalid-name", 0};
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0};
  if (!has_profile(db_, account)) return {false, "unknown-user", 0};
  Statement dup(db_,
                "SELECT account FROM profiles WHERE name=?1 COLLATE NOCASE AND account<>?2",
                next_name, account);
  if (dup.step() == SQLITE_ROW) return {false, "name-taken", 0};
  Transaction transaction(db_);
  const auto old_name = profile_name(db_, account);
  run(db_,
      "UPDATE profiles SET name=?2,"
      "version=CASE WHEN version<9223372036854775807 THEN version+1 ELSE version END "
      "WHERE account=?1",
      account, next_name);
  const auto audit_id = insert_audit_row(
      db_, actor, "change_name",
      "修改玩家昵称：" + (old_name.empty() ? std::string("(未命名)") : old_name) + " -> " + next_name,
      public_account_id(account), next_name, false, "");
  transaction.commit();
  ++guild_revision_;
  return {true, {}, audit_id};
}

Guests::AdminPasswordResetResult Guests::admin_reset_password(const std::string& actor,
                                                              const std::string& account,
                                                              const std::string& password,
                                                              bool clear_passkeys,
                                                              const std::string& note) {
  if (memory_) return {false, "unavailable-in-rift", 0, 0, {}};
  if (!valid_password(password)) return {false, "invalid-password", 0, 0, {}};
  if (account == actor) return {false, "cannot-reset-self-password", 0, 0, {}};
  {
    std::lock_guard lock(mutex_);
    if (!administrator(db_, actor)) return {false, "admin-required", 0, 0, {}};
    if (!has_profile(db_, account)) return {false, "unknown-user", 0, 0, {}};
  }
  // Derive scrypt verifier outside the shared store lock.
  const auto verifier = hash_password(password);
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0, 0, {}};
  if (!has_profile(db_, account)) return {false, "unknown-user", 0, 0, {}};
  Transaction transaction(db_);
  capture_profile_snapshot_locked(db_, account, "pre_password_reset", "管理员强制改密前自动备份", 0,
                                  0, false);
  run(db_,
      "INSERT INTO account_passwords(account,scheme,salt,digest) VALUES(?1,'scrypt/1',?2,?3) "
      "ON CONFLICT(account) DO UPDATE SET scheme=excluded.scheme,salt=excluded.salt,"
      "digest=excluded.digest",
      account, verifier.salt, verifier.digest);
  std::string replacement;
  do {
    replacement = core::random_token();
    Statement taken(db_,
                    "SELECT 1 FROM guests WHERE token=?1 UNION ALL "
                    "SELECT 1 FROM account_tokens WHERE token=?1",
                    replacement);
    if (taken.step() != SQLITE_ROW) break;
  } while (true);
  run(db_,
      "INSERT INTO account_tokens(account,token) VALUES(?1,?2) "
      "ON CONFLICT(account) DO UPDATE SET token=excluded.token",
      account, replacement);
  std::uint32_t cleared_passkeys = 0;
  if (clear_passkeys) {
    run(db_, "DELETE FROM passkeys WHERE account=?1", account);
    cleared_passkeys = static_cast<std::uint32_t>(sqlite3_changes(db_));
  }
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const auto target_name = profile_name(db_, account);
  std::string summary = "管理员强制重设密码（已轮换登录 Token";
  if (clear_passkeys) {
    if (cleared_passkeys > 0) {
      summary += "，并清除 " + std::to_string(cleared_passkeys) + " 个 Passkey";
    } else {
      summary += "，无绑定 Passkey";
    }
  } else {
    summary += "，保留原有 Passkey";
  }
  summary += "）";
  if (!note.empty()) summary += " · " + note;
  const auto audit_id = insert_audit_row(db_, actor, "reset_password", summary,
                                         public_account_id(account), target_name, false, "");
  {
    std::lock_guard cache_lock(operations_->mutex);
    transaction.commit();
    const auto found = operations_->account_access.find(account);
    if (found != operations_->account_access.end()) {
      if (auto valid = found->second.lock()) {
        valid->store(false);
      }
      operations_->account_access.erase(found);
    }
  }
  return {true, {}, static_cast<std::uint64_t>(audit_id), cleared_passkeys, target_name};
}

AdminResult Guests::admin_lock_player_shop(const std::string& actor, const std::string& account,
                                           const std::vector<ShopOffer>& offers) {
  if (memory_) return {false, "unavailable-in-rift", 0};
  if (offers.size() != 10) return {false, "invalid-shop-offers", 0};
  for (const auto& offer : offers) {
    if (offer.type < 1 || offer.type > limits::maximum_petal_type ||
        offer.rarity < 0 || offer.rarity > limits::maximum_rarity ||
        !limits::is_valid_shop_discount(offer.discount)) {
      return {false, "invalid-shop-offers", 0};
    }
  }
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0};
  if (!has_profile(db_, account)) return {false, "unknown-user", 0};
  Transaction transaction(db_);
  std::int64_t rotation = 0;
  Statement rot(db_, "SELECT rotation FROM shop_rotation WHERE id=1");
  if (rot.step() == SQLITE_ROW) rotation = sqlite3_column_int64(rot.value, 0);
  run(db_,
      "INSERT INTO locked_shops(account,rotation) VALUES(?1,?2) "
      "ON CONFLICT(account) DO UPDATE SET rotation=excluded.rotation",
      account, rotation);
  run(db_, "DELETE FROM locked_shop_offers WHERE account=?1", account);
  for (std::size_t slot = 0; slot < offers.size(); ++slot) {
    run(db_,
        "INSERT INTO locked_shop_offers(account,slot,type,rarity,discount) VALUES(?1,?2,?3,?4,?5)",
        account, static_cast<int>(slot), offers[slot].type, offers[slot].rarity,
        static_cast<int>(offers[slot].discount));
  }
  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END WHERE account=?1",
      account);
  const auto target_name = profile_name(db_, account);
  const auto audit_id = insert_audit_row(db_, actor, "force_shop", "锁定玩家个人商店货架",
                                         public_account_id(account), target_name, false, "");
  transaction.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_flush(const std::string& actor) {
  if (memory_) return {false, "unavailable-in-rift", 0};
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0};
  sqlite3_wal_checkpoint_v2(db_, "main", SQLITE_CHECKPOINT_PASSIVE, nullptr, nullptr);
  return {true, {}, 0};
}

namespace {
constexpr int kMaxProfileSnapshotsPerAccount = 40;
constexpr int kSnapshotKeyframeInterval = 10;
constexpr int kMaxSnapshotDeltaChainHops = 32;

std::int64_t resolve_snapshot_now_ms(std::int64_t now_ms) {
  if (now_ms > 0) return now_ms;
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now().time_since_epoch())
      .count();
}

std::string encode_inventory_blob(const std::vector<InventoryEntry>& items) {
  std::string out;
  out.reserve(items.size() * 10);
  for (const auto& item : items) {
    if (item.count <= 0) continue;
    if (!out.empty()) out += ',';
    out += std::to_string(item.type);
    out += ':';
    out += std::to_string(item.rarity);
    out += ':';
    out += std::to_string(item.count);
  }
  return out;
}

std::string encode_inventory_delta(const std::vector<InventoryEntry>& prev,
                                   const std::vector<InventoryEntry>& cur) {
  // Both prev and cur are sorted by (type, rarity). Emits type:rarity:new_count
  // for added/modified stacks, and type:rarity:0 for removed stacks.
  std::string out;
  const auto emit = [&](std::uint32_t type, int rarity, std::int64_t count) {
    if (!out.empty()) out += ',';
    out += std::to_string(type);
    out += ':';
    out += std::to_string(rarity);
    out += ':';
    out += std::to_string(count);
  };
  std::size_t i = 0, j = 0;
  while (i < prev.size() && j < cur.size()) {
    const auto pk = std::pair{prev[i].type, prev[i].rarity};
    const auto ck = std::pair{cur[j].type, cur[j].rarity};
    if (pk == ck) {
      if (prev[i].count != cur[j].count) emit(cur[j].type, cur[j].rarity, cur[j].count);
      ++i;
      ++j;
    } else if (pk < ck) {
      emit(prev[i].type, prev[i].rarity, 0);
      ++i;
    } else {
      emit(cur[j].type, cur[j].rarity, cur[j].count);
      ++j;
    }
  }
  while (i < prev.size()) {
    emit(prev[i].type, prev[i].rarity, 0);
    ++i;
  }
  while (j < cur.size()) {
    emit(cur[j].type, cur[j].rarity, cur[j].count);
    ++j;
  }
  return out;
}

void apply_inventory_blob_to_map(std::map<std::pair<std::uint32_t, int>, std::int64_t>& inv_map,
                                 std::string_view blob, bool allow_zero_delete) {
  std::size_t pos = 0;
  while (pos < blob.size()) {
    const auto comma = blob.find(',', pos);
    const auto token =
        blob.substr(pos, comma == std::string_view::npos ? blob.size() - pos : comma - pos);
    pos = comma == std::string_view::npos ? blob.size() : comma + 1;
    const auto c1 = token.find(':');
    const auto c2 = c1 == std::string_view::npos ? std::string_view::npos : token.find(':', c1 + 1);
    if (c1 == std::string_view::npos || c2 == std::string_view::npos) continue;
    std::uint32_t type{};
    int rarity{};
    std::int64_t count{};
    const auto r1 = std::from_chars(token.data(), token.data() + c1, type);
    const auto r2 = std::from_chars(token.data() + c1 + 1, token.data() + c2, rarity);
    const auto r3 = std::from_chars(token.data() + c2 + 1, token.data() + token.size(), count);
    if (r1.ec == std::errc{} && r2.ec == std::errc{} && r3.ec == std::errc{} &&
        type >= 1 && type <= limits::maximum_petal_type &&
        rarity >= 0 && rarity <= limits::maximum_rarity) {
      if (count > 0) {
        inv_map[{type, rarity}] = count;
      } else if (allow_zero_delete && count == 0) {
        inv_map.erase({type, rarity});
      }
    }
  }
}

std::string encode_talents_blob(const core::TalentSet& talents) {
  std::string out;
  for (const auto id : talents) {
    if (!out.empty()) out += ',';
    out += std::to_string(id);
  }
  return out;
}

core::TalentSet decode_talents_blob(std::string_view blob) {
  core::TalentSet talents;
  std::size_t pos = 0;
  while (pos < blob.size()) {
    const auto comma = blob.find(',', pos);
    const auto token =
        blob.substr(pos, comma == std::string_view::npos ? blob.size() - pos : comma - pos);
    pos = comma == std::string_view::npos ? blob.size() : comma + 1;
    std::uint32_t id{};
    const auto r = std::from_chars(token.data(), token.data() + token.size(), id);
    if (r.ec == std::errc{} && core::talent_definition(id)) talents.insert(id);
  }
  return talents;
}

std::string encode_equipment_blob(const std::vector<EquipmentEntry>& equipment) {
  std::string out;
  for (const auto& item : equipment) {
    if (!out.empty()) out += ',';
    out += std::to_string(item.slot);
    out += ':';
    out += std::to_string(item.type);
    out += ':';
    out += std::to_string(item.rarity);
  }
  return out;
}

std::vector<EquipmentEntry> decode_equipment_blob(std::string_view blob) {
  std::vector<EquipmentEntry> out;
  std::size_t pos = 0;
  while (pos < blob.size()) {
    const auto comma = blob.find(',', pos);
    const auto token =
        blob.substr(pos, comma == std::string_view::npos ? blob.size() - pos : comma - pos);
    pos = comma == std::string_view::npos ? blob.size() : comma + 1;
    const auto c1 = token.find(':');
    const auto c2 = c1 == std::string_view::npos ? std::string_view::npos : token.find(':', c1 + 1);
    if (c1 == std::string_view::npos || c2 == std::string_view::npos) continue;
    std::uint32_t slot{}, type{};
    int rarity{};
    const auto r1 = std::from_chars(token.data(), token.data() + c1, slot);
    const auto r2 = std::from_chars(token.data() + c1 + 1, token.data() + c2, type);
    const auto r3 = std::from_chars(token.data() + c2 + 1, token.data() + token.size(), rarity);
    if (r1.ec == std::errc{} && r2.ec == std::errc{} && r3.ec == std::errc{} &&
        type >= 1 && type <= limits::maximum_petal_type &&
        rarity >= 0 && rarity <= limits::maximum_rarity) {
      out.push_back({slot, type, rarity});
    }
  }
  return out;
}

struct SnapshotCounts {
  std::uint64_t total_petals{};
  std::uint32_t unique_stacks{};
  std::uint32_t high_rarity_petals{};
  std::uint32_t talent_count{};
};

SnapshotCounts compute_snapshot_counts(const std::vector<InventoryEntry>& items,
                                       const core::TalentSet& talents) {
  SnapshotCounts c;
  c.unique_stacks = static_cast<std::uint32_t>(items.size());
  for (const auto& item : items) {
    if (item.count <= 0) continue;
    c.total_petals += static_cast<std::uint64_t>(item.count);
    if (item.rarity >= 7) {
      const auto cap = std::numeric_limits<std::uint32_t>::max() - c.high_rarity_petals;
      c.high_rarity_petals += static_cast<std::uint32_t>(
          std::min<std::uint64_t>(static_cast<std::uint64_t>(item.count), cap));
    }
  }
  c.talent_count = static_cast<std::uint32_t>(talents.size());
  return c;
}

struct ReconstructedSnapshot {
  std::int64_t id{};
  std::int64_t created_at_ms{};
  std::string reason;
  std::string summary;
  std::int64_t experience{};
  std::uint32_t stars{};
  std::uint32_t equipment_slots{5};
  bool is_delta{};
  std::uint32_t stored_bytes{};
  int chain_depth{};
  std::vector<InventoryEntry> inventory;
  core::TalentSet talents;
  std::vector<EquipmentEntry> equipment;
  std::string full_talents_blob;
  std::string full_equipment_blob;
};

struct RawSnapshotFrame {
  std::int64_t id{};
  std::int64_t base_id{};
  std::int64_t created_at_ms{};
  std::string reason;
  std::string summary;
  std::int64_t experience{};
  std::uint32_t stars{};
  std::uint32_t equipment_slots{5};
  std::string inv_blob;
  std::optional<std::string> tal_blob;
  std::optional<std::string> eq_blob;
};

std::optional<ReconstructedSnapshot> reconstruct_snapshot_locked(sqlite3* db,
                                                                 const std::string& account,
                                                                 std::int64_t snapshot_id) {
  if (!db || snapshot_id <= 0) return std::nullopt;
  std::vector<RawSnapshotFrame> chain;
  std::set<std::int64_t> seen;
  std::int64_t cur = snapshot_id;
  for (int hop = 0; hop < kMaxSnapshotDeltaChainHops && cur > 0; ++hop) {
    if (!seen.insert(cur).second) return std::nullopt;
    Statement q(db,
                "SELECT id,base_snapshot_id,created_at_ms,reason,summary,experience,stars,"
                "equipment_slots,inventory_blob,talents_blob,equipment_blob "
                "FROM profile_snapshots WHERE id=?1 AND account=?2",
                cur, account);
    if (q.step() != SQLITE_ROW) return std::nullopt;
    RawSnapshotFrame f;
    f.id = sqlite3_column_int64(q.value, 0);
    f.base_id = sqlite3_column_type(q.value, 1) == SQLITE_NULL ? 0 : sqlite3_column_int64(q.value, 1);
    f.created_at_ms = sqlite3_column_int64(q.value, 2);
    f.reason = column_text(q.value, 3);
    f.summary = column_text(q.value, 4);
    f.experience = sqlite3_column_int64(q.value, 5);
    f.stars = static_cast<std::uint32_t>(sqlite3_column_int64(q.value, 6));
    f.equipment_slots = static_cast<std::uint32_t>(std::max<std::int64_t>(5, sqlite3_column_int64(q.value, 7)));
    f.inv_blob = column_text(q.value, 8);
    if (sqlite3_column_type(q.value, 9) != SQLITE_NULL) f.tal_blob = column_text(q.value, 9);
    if (sqlite3_column_type(q.value, 10) != SQLITE_NULL) f.eq_blob = column_text(q.value, 10);
    const auto next = f.base_id;
    chain.push_back(std::move(f));
    cur = next;
  }
  if (chain.empty() || chain.back().base_id != 0) return std::nullopt;

  std::map<std::pair<std::uint32_t, int>, std::int64_t> inv_map;
  std::string tal_blob;
  std::string eq_blob;
  for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
    const bool is_delta = it->base_id != 0;
    apply_inventory_blob_to_map(inv_map, it->inv_blob, is_delta);
    if (it->tal_blob.has_value()) tal_blob = *it->tal_blob;
    if (it->eq_blob.has_value()) eq_blob = *it->eq_blob;
  }

  const auto& target = chain.front();
  ReconstructedSnapshot out;
  out.id = target.id;
  out.created_at_ms = target.created_at_ms;
  out.reason = target.reason;
  out.summary = target.summary;
  out.experience = target.experience;
  out.stars = target.stars;
  out.equipment_slots = target.equipment_slots;
  out.is_delta = target.base_id != 0;
  out.stored_bytes = static_cast<std::uint32_t>(
      target.inv_blob.size() + (target.tal_blob ? target.tal_blob->size() : 0) +
      (target.eq_blob ? target.eq_blob->size() : 0));
  out.chain_depth = static_cast<int>(chain.size()) - 1;
  out.inventory.reserve(inv_map.size());
  for (const auto& [key, count] : inv_map) {
    if (count > 0) out.inventory.push_back({key.first, key.second, count});
  }
  out.full_talents_blob = std::move(tal_blob);
  out.full_equipment_blob = std::move(eq_blob);
  out.talents = decode_talents_blob(out.full_talents_blob);
  out.equipment = decode_equipment_blob(out.full_equipment_blob);
  return out;
}

void prune_old_snapshots_locked(sqlite3* db, const std::string& account) {
  std::vector<std::int64_t> ids;
  {
    Statement q(db, "SELECT id FROM profile_snapshots WHERE account=?1 ORDER BY id DESC", account);
    while (q.step() == SQLITE_ROW) {
      ids.push_back(sqlite3_column_int64(q.value, 0));
    }
  }
  if (static_cast<int>(ids.size()) <= kMaxProfileSnapshotsPerAccount) return;
  const std::int64_t max_expired_id = ids[static_cast<std::size_t>(kMaxProfileSnapshotsPerAccount)];

  // Promote any surviving child whose base_snapshot_id is about to be pruned
  // into a self-contained full keyframe BEFORE deleting expired rows.
  std::vector<std::int64_t> promote_ids;
  {
    Statement children(
        db,
        "SELECT id FROM profile_snapshots "
        "WHERE account=?1 AND id>?2 AND base_snapshot_id IS NOT NULL AND base_snapshot_id<=?2",
        account, max_expired_id);
    while (children.step() == SQLITE_ROW) {
      promote_ids.push_back(sqlite3_column_int64(children.value, 0));
    }
  }
  for (const auto child_id : promote_ids) {
    const auto full = reconstruct_snapshot_locked(db, account, child_id);
    if (!full) continue;
    run(db,
        "UPDATE profile_snapshots SET base_snapshot_id=NULL,inventory_blob=?2,"
        "talents_blob=?3,equipment_blob=?4 WHERE id=?1 AND account=?5",
        child_id, encode_inventory_blob(full->inventory), full->full_talents_blob,
        full->full_equipment_blob, account);
  }
  run(db, "DELETE FROM profile_snapshots WHERE account=?1 AND id<=?2", account, max_expired_id);
}
}  // namespace

std::int64_t capture_profile_snapshot_locked(sqlite3* db, const std::string& account,
                                             std::string_view reason, std::string_view summary,
                                             std::int64_t now_ms, std::int64_t min_interval_ms,
                                             bool force_if_same_version) {
  if (!db || account.empty()) return 0;
  const auto ts_ms = resolve_snapshot_now_ms(now_ms);
  std::int64_t version{}, experience{}, stars{};
  std::uint32_t eq_slots{5};
  {
    Statement prof(db,
                   "SELECT version,experience,stars,equipment_slots FROM profiles WHERE account=?1",
                   account);
    if (prof.step() != SQLITE_ROW) return 0;
    version = sqlite3_column_int64(prof.value, 0);
    experience = sqlite3_column_int64(prof.value, 1);
    stars = sqlite3_column_int64(prof.value, 2);
    eq_slots =
        static_cast<std::uint32_t>(std::max<std::int64_t>(5, sqlite3_column_int64(prof.value, 3)));
  }
  std::int64_t latest_id = 0;
  {
    Statement latest(
        db,
        "SELECT id,created_at_ms,profile_version,reason FROM profile_snapshots "
        "WHERE account=?1 ORDER BY id DESC LIMIT 1",
        account);
    if (latest.step() == SQLITE_ROW) {
      latest_id = sqlite3_column_int64(latest.value, 0);
      const auto last_ts = sqlite3_column_int64(latest.value, 1);
      const auto last_ver = sqlite3_column_int64(latest.value, 2);
      const auto last_reason = column_text(latest.value, 3);
      if (!force_if_same_version && last_ver == version) return 0;
      if (min_interval_ms > 0 && ts_ms >= last_ts && (ts_ms - last_ts) < min_interval_ms &&
          last_reason == reason) {
        return 0;
      }
    }
  }
  std::vector<InventoryEntry> items;
  {
    Statement inv(db,
                  "SELECT type,rarity,count FROM inventory "
                  "WHERE account=?1 AND count>0 ORDER BY type,rarity",
                  account);
    while (inv.step() == SQLITE_ROW) {
      items.push_back({static_cast<std::uint32_t>(sqlite3_column_int64(inv.value, 0)),
                       sqlite3_column_int(inv.value, 1),
                       sqlite3_column_int64(inv.value, 2)});
    }
  }
  const auto talents = read_talents(db, account);
  const auto equipment = read_equipment(db, account);
  const auto counts = compute_snapshot_counts(items, talents);
  const auto full_inv_blob = encode_inventory_blob(items);
  const auto full_tal_blob = encode_talents_blob(talents);
  const auto full_eq_blob = encode_equipment_blob(equipment);
  const auto full_bytes = full_inv_blob.size() + full_tal_blob.size() + full_eq_blob.size();

  std::optional<std::int64_t> base_id;
  std::string stored_inv = full_inv_blob;
  std::optional<std::string> stored_tal = full_tal_blob;
  std::optional<std::string> stored_eq = full_eq_blob;

  if (latest_id > 0 && full_bytes > 0) {
    if (const auto prev = reconstruct_snapshot_locked(db, account, latest_id);
        prev && prev->chain_depth + 1 < kSnapshotKeyframeInterval) {
      auto inv_delta = encode_inventory_delta(prev->inventory, items);
      std::optional<std::string> tal_opt;
      if (full_tal_blob != prev->full_talents_blob) tal_opt = full_tal_blob;
      std::optional<std::string> eq_opt;
      if (full_eq_blob != prev->full_equipment_blob) eq_opt = full_eq_blob;
      const auto delta_bytes =
          inv_delta.size() + (tal_opt ? tal_opt->size() : 0) + (eq_opt ? eq_opt->size() : 0);
      if (delta_bytes * 4 <= full_bytes * 3) {
        base_id = latest_id;
        stored_inv = std::move(inv_delta);
        stored_tal = std::move(tal_opt);
        stored_eq = std::move(eq_opt);
      }
    }
  }

  Statement ins(db,
                "INSERT INTO profile_snapshots("
                "account,created_at_ms,reason,summary,experience,stars,equipment_slots,"
                "profile_version,base_snapshot_id,total_petals,unique_stacks,high_rarity_petals,"
                "talent_count,inventory_blob,talents_blob,equipment_blob) "
                "VALUES(?1,?2,?3,?4,?5,?6,?7,?8,NULLIF(?9,0),?10,?11,?12,?13,?14,?15,?16)",
                account, ts_ms, std::string(reason), std::string(summary), experience, stars,
                static_cast<std::int64_t>(eq_slots), version, base_id.value_or(0),
                static_cast<std::int64_t>(counts.total_petals),
                static_cast<std::int64_t>(counts.unique_stacks),
                static_cast<std::int64_t>(counts.high_rarity_petals),
                static_cast<std::int64_t>(counts.talent_count), stored_inv);
  if (stored_tal) ins.bind(15, *stored_tal);
  else check(sqlite3_bind_null(ins.value, 15), db);
  if (stored_eq) ins.bind(16, *stored_eq);
  else check(sqlite3_bind_null(ins.value, 16), db);
  ins.step();
  const auto inserted_id = sqlite3_last_insert_rowid(db);
  prune_old_snapshots_locked(db, account);
  return inserted_id;
}

std::int64_t Guests::capture_profile_snapshot(const std::string& account, std::string_view reason,
                                              std::string_view summary, std::int64_t now_ms,
                                              std::int64_t min_interval_ms,
                                              bool force_if_same_version) {
  if (memory_ || !bounded_text(account, limits::token_bytes)) return 0;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  const auto id = capture_profile_snapshot_locked(db_, account, reason, summary, now_ms,
                                                  min_interval_ms, force_if_same_version);
  if (id > 0) transaction.commit();
  return id;
}

std::int64_t Guests::ensure_initial_profile_snapshot(const std::string& account,
                                                     std::int64_t now_ms) {
  if (memory_ || !bounded_text(account, limits::token_bytes)) return 0;
  std::lock_guard lock(mutex_);
  {
    Statement exists(db_, "SELECT 1 FROM profile_snapshots WHERE account=?1 LIMIT 1", account);
    if (exists.step() == SQLITE_ROW) return 0;
  }
  Transaction transaction(db_);
  {
    Statement exists(db_, "SELECT 1 FROM profile_snapshots WHERE account=?1 LIMIT 1", account);
    if (exists.step() == SQLITE_ROW) return 0;
  }
  const auto id = capture_profile_snapshot_locked(db_, account, "initial", "首次自动基线快照",
                                                  now_ms, 0, true);
  if (id > 0) transaction.commit();
  return id;
}

Guests::BulkSnapshotResult Guests::admin_bulk_capture_snapshots(
    const std::string& actor, const std::vector<std::string>& accounts, bool only_missing,
    const std::string& scope_label, const std::string& note, std::int64_t now_ms) {
  if (memory_) return {false, "unavailable-in-rift", 0, 0, 0, 0};
  std::vector<std::string> targets;
  {
    std::lock_guard lock(mutex_);
    if (!administrator(db_, actor)) return {false, "admin-required", 0, 0, 0, 0};
    if (!accounts.empty()) {
      targets = accounts;
    } else {
      Statement q(db_,
                  "SELECT p.account FROM profiles p "
                  "WHERE p.experience>0 OR p.stars>0 OR EXISTS("
                  "SELECT 1 FROM inventory i WHERE i.account=p.account AND i.count>0)");
      while (q.step() == SQLITE_ROW) {
        targets.push_back(column_text(q.value, 0));
      }
    }
  }
  const auto ts_ms = resolve_snapshot_now_ms(now_ms);
  const std::string snap_summary = note.empty() ? "批量快照 (" + scope_label + ")" : note;
  std::size_t scanned = 0;
  std::size_t created = 0;
  std::size_t skipped = 0;
  constexpr std::size_t kBatchSize = 100;
  for (std::size_t offset = 0; offset < targets.size(); offset += kBatchSize) {
    const std::size_t end = std::min(targets.size(), offset + kBatchSize);
    auto admission = background_write_access();
    std::lock_guard lock(mutex_);
    Transaction transaction(db_);
    for (std::size_t i = offset; i < end; ++i) {
      const auto& account = targets[i];
      if (!bounded_text(account, limits::token_bytes)) continue;
      ++scanned;
      if (only_missing) {
        Statement exists(db_, "SELECT 1 FROM profile_snapshots WHERE account=?1 LIMIT 1", account);
        if (exists.step() == SQLITE_ROW) {
          ++skipped;
          continue;
        }
      }
      const auto id = capture_profile_snapshot_locked(
          db_, account, only_missing ? "initial" : "manual", snap_summary, ts_ms, 0, false);
      if (id > 0) ++created;
      else ++skipped;
    }
    transaction.commit();
  }
  std::int64_t audit_id = 0;
  {
    auto admission = background_write_access();
    std::lock_guard lock(mutex_);
    Transaction transaction(db_);
    std::string summary = "一键批量快照（" + scope_label + "）：扫描 " + std::to_string(scanned) +
                          " 人，新建 " + std::to_string(created) + " 份，未变化/已有跳过 " +
                          std::to_string(skipped) + " 人";
    if (!note.empty()) summary += " · " + note;
    audit_id = insert_audit_row(db_, actor, "snapshot_bulk", summary, scope_label, "批量快照",
                                false, "");
    transaction.commit();
  }
  return {true, {}, audit_id, scanned, created, skipped};
}

std::vector<Guests::ProfileSnapshotMeta> Guests::admin_profile_snapshots(
    const std::string& account, std::size_t limit) const {
  std::vector<ProfileSnapshotMeta> out;
  if (memory_ || !bounded_text(account, limits::token_bytes)) return out;
  const auto bounded_limit = static_cast<int>(std::clamp<std::size_t>(limit ? limit : 40, 1, 100));
  const auto prog = progression();
  std::lock_guard lock(mutex_);
  Statement query(
      db_,
      "SELECT id,created_at_ms,reason,summary,experience,stars,"
      "total_petals,unique_stacks,high_rarity_petals,talent_count,"
      "(base_snapshot_id IS NOT NULL),"
      "length(CAST(inventory_blob AS BLOB))+"
      "COALESCE(length(CAST(talents_blob AS BLOB)),0)+"
      "COALESCE(length(CAST(equipment_blob AS BLOB)),0) "
      "FROM profile_snapshots WHERE account=?1 ORDER BY created_at_ms DESC,id DESC LIMIT ?2",
      account, bounded_limit);
  while (query.step() == SQLITE_ROW) {
    ProfileSnapshotMeta meta;
    meta.id = sqlite3_column_int64(query.value, 0);
    meta.created_at_ms = sqlite3_column_int64(query.value, 1);
    meta.reason = column_text(query.value, 2);
    meta.summary = column_text(query.value, 3);
    meta.experience = sqlite3_column_int64(query.value, 4);
    meta.level = prog.level(meta.experience);
    meta.stars = static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 5));
    meta.total_petals = static_cast<std::uint64_t>(std::max<std::int64_t>(0, sqlite3_column_int64(query.value, 6)));
    meta.unique_stacks = static_cast<std::uint32_t>(std::max<std::int64_t>(0, sqlite3_column_int64(query.value, 7)));
    meta.high_rarity_petals = static_cast<std::uint32_t>(std::max<std::int64_t>(0, sqlite3_column_int64(query.value, 8)));
    meta.talent_count = static_cast<std::uint32_t>(std::max<std::int64_t>(0, sqlite3_column_int64(query.value, 9)));
    meta.is_delta = sqlite3_column_int(query.value, 10) != 0;
    meta.stored_bytes = static_cast<std::uint32_t>(std::max<std::int64_t>(0, sqlite3_column_int64(query.value, 11)));
    out.push_back(std::move(meta));
  }
  return out;
}

std::optional<Guests::ProfileSnapshotDetail> Guests::admin_profile_snapshot_detail(
    const std::string& account, std::int64_t snapshot_id) const {
  if (memory_ || snapshot_id <= 0 || !bounded_text(account, limits::token_bytes)) {
    return std::nullopt;
  }
  const auto prog = progression();
  std::lock_guard lock(mutex_);
  auto rec = reconstruct_snapshot_locked(db_, account, snapshot_id);
  if (!rec) return std::nullopt;
  ProfileSnapshotDetail detail;
  detail.meta.id = rec->id;
  detail.meta.created_at_ms = rec->created_at_ms;
  detail.meta.reason = std::move(rec->reason);
  detail.meta.summary = std::move(rec->summary);
  detail.meta.experience = rec->experience;
  detail.meta.level = prog.level(rec->experience);
  detail.meta.stars = rec->stars;
  detail.meta.is_delta = rec->is_delta;
  detail.meta.stored_bytes = rec->stored_bytes;
  const auto counts = compute_snapshot_counts(rec->inventory, rec->talents);
  detail.meta.total_petals = counts.total_petals;
  detail.meta.unique_stacks = counts.unique_stacks;
  detail.meta.high_rarity_petals = counts.high_rarity_petals;
  detail.meta.talent_count = counts.talent_count;
  detail.equipment_slots = rec->equipment_slots;
  detail.inventory = std::move(rec->inventory);
  detail.talents = std::move(rec->talents);
  detail.equipment = std::move(rec->equipment);
  return detail;
}

Guests::SnapshotRestoreResult Guests::admin_restore_snapshot(
    const std::string& actor, const std::string& account, std::int64_t snapshot_id,
    const SnapshotRestoreOptions& options, std::int64_t now_ms, const std::string& note) {
  if (memory_) return {false, "unavailable-in-rift", 0, 0, 0, 0, 0};
  if (snapshot_id <= 0) return {false, "unknown-snapshot", 0, 0, 0, 0, 0};
  if (!options.restore_inventory && !options.restore_stars && !options.restore_experience &&
      !options.restore_talents) {
    return {false, "empty-update", 0, 0, 0, 0, 0};
  }
  const auto prog = progression();
  constexpr auto max_u32 = static_cast<std::int64_t>(std::numeric_limits<std::uint32_t>::max());
  std::lock_guard lock(mutex_);
  if (!administrator(db_, actor)) return {false, "admin-required", 0, 0, 0, 0, 0};
  Transaction transaction(db_);
  Statement prof(db_,
                 "SELECT version,experience,stars,COALESCE(name,'') FROM profiles WHERE account=?1",
                 account);
  if (prof.step() != SQLITE_ROW) return {false, "unknown-user", 0, 0, 0, 0, 0};
  const auto cur_exp = sqlite3_column_int64(prof.value, 1);
  const auto cur_stars = static_cast<std::uint32_t>(sqlite3_column_int64(prof.value, 2));
  const auto target_name = column_text(prof.value, 3);
  const auto cur_level = prog.level(cur_exp);

  const auto rec = reconstruct_snapshot_locked(db_, account, snapshot_id);
  if (!rec) return {false, "unknown-snapshot", 0, 0, 0, 0, 0};
  const auto snap_exp = rec->experience;
  const auto snap_stars = rec->stars;
  const auto& snap_inv = rec->inventory;
  const auto& snap_talents = rec->talents;
  const auto& snap_equipment = rec->equipment;

  const auto pre_id = capture_profile_snapshot_locked(
      db_, account, "pre_rollback",
      "回档至快照 #" + std::to_string(snapshot_id) + " 前自动留底", now_ms, 0, true);

  const auto before_talents = read_talents(db_, account);
  const auto old_slots = read_equipment_slots(db_, account);

  std::vector<InventoryEntry> prev_inv;
  if (options.restore_inventory) {
    std::map<std::pair<std::uint32_t, int>, std::int64_t> cur_map;
    {
      Statement cur_q(db_, "SELECT type,rarity,count FROM inventory WHERE account=?1 AND count>0",
                      account);
      while (cur_q.step() == SQLITE_ROW) {
        cur_map[{static_cast<std::uint32_t>(sqlite3_column_int64(cur_q.value, 0)),
                 sqlite3_column_int(cur_q.value, 1)}] = sqlite3_column_int64(cur_q.value, 2);
      }
    }
    std::map<std::pair<std::uint32_t, int>, std::int64_t> target_map;
    for (const auto& item : snap_inv) {
      target_map[{item.type, item.rarity}] = item.count;
    }
    std::set<std::pair<std::uint32_t, int>> all_keys;
    for (const auto& [k, _] : cur_map) all_keys.insert(k);
    for (const auto& [k, _] : target_map) all_keys.insert(k);
    for (const auto& key : all_keys) {
      const auto prev_count = cur_map.contains(key) ? cur_map[key] : 0;
      const auto want_count = target_map.contains(key) ? target_map[key] : 0;
      const auto forged_bonus = usable_owned(db_, account, key.first, key.second) -
                                owned(db_, account, key.first, key.second);
      const auto clamped = std::clamp<std::int64_t>(want_count, 0, max_u32 - forged_bonus);
      if (clamped != prev_count) {
        prev_inv.push_back({key.first, key.second, prev_count});
        set_balance(db_, account, key.first, key.second, clamped);
      }
    }
  }

  const auto next_exp = options.restore_experience ? snap_exp : cur_exp;
  const auto next_stars = options.restore_stars ? snap_stars : cur_stars;
  const bool exp_changed = next_exp != cur_exp;
  const bool stars_changed = next_stars != cur_stars;
  const auto next_level = prog.level(next_exp);

  auto next_talents = before_talents;
  bool talents_changed = false;
  if (options.restore_talents) {
    if (within_talent_budget(snap_talents, next_level)) {
      if (snap_talents != before_talents) {
        run(db_, "DELETE FROM talents WHERE account=?1", account);
        for (const auto tid : snap_talents) {
          run(db_, "INSERT INTO talents(account,id) VALUES(?1,?2)", account, tid);
        }
        next_talents = snap_talents;
        talents_changed = true;
      }
    } else if (!within_talent_budget(before_talents, next_level)) {
      run(db_, "DELETE FROM talents WHERE account=?1", account);
      next_talents.clear();
      talents_changed = !before_talents.empty();
    }
  } else if (!within_talent_budget(before_talents, next_level)) {
    run(db_, "DELETE FROM talents WHERE account=?1", account);
    next_talents.clear();
    talents_changed = !before_talents.empty();
  }

  const auto new_slots = core::talent_effects(next_talents).slots;
  if (options.restore_inventory && !snap_equipment.empty()) {
    run(db_, "DELETE FROM equipment WHERE account=?1", account);
    std::map<std::pair<std::uint32_t, int>, std::int64_t> used;
    for (const auto& item : snap_equipment) {
      if (item.slot >= new_slots * 2) continue;
      if (++used[{item.type, item.rarity}] > usable_owned(db_, account, item.type, item.rarity)) {
        continue;
      }
      insert_equipment(db_, account, item.slot, item.type, item.rarity);
    }
    run(db_, "UPDATE profiles SET equipment_slots=?2 WHERE account=?1", account, new_slots);
  } else {
    remap_equipment(db_, account, old_slots, new_slots, InventoryCheck::required);
  }

  if (prev_inv.empty() && !exp_changed && !stars_changed && !talents_changed) {
    return {false, "empty-update", 0, 0, 0, 0, 0};
  }

  run(db_,
      "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
      "ELSE version END,experience=?2,stars=?3 WHERE account=?1",
      account, next_exp, static_cast<std::int64_t>(next_stars));
  if (exp_changed) {
    clamp_crystal_debt_for_experience(db_, account, next_exp);
  }

  std::string summary = "快照回档 (#" + std::to_string(snapshot_id) + ")：";
  std::vector<std::string> parts;
  if (!prev_inv.empty()) parts.push_back("花瓣 " + std::to_string(prev_inv.size()) + " 项");
  if (stars_changed) {
    parts.push_back("Stars " + std::to_string(cur_stars) + "→" + std::to_string(next_stars));
  }
  if (exp_changed) {
    parts.push_back("等级 " + std::to_string(cur_level) + "→" + std::to_string(next_level));
  }
  if (talents_changed) parts.push_back("天赋已还原");
  for (std::size_t i = 0; i < parts.size(); ++i) {
    if (i) summary += "，";
    summary += parts[i];
  }
  if (!note.empty()) summary += " · " + note;

  const auto payload = encode_user_restore_payload(
      account, exp_changed, cur_exp, stars_changed, cur_stars, prev_inv,
      talents_changed, before_talents);
  const auto audit_id = insert_audit_row(db_, actor, "snapshot_restore", summary,
                                         public_account_id(account), target_name, true, payload);
  transaction.commit();
  return {true, {}, audit_id, pre_id, prev_inv.size(),
          static_cast<std::int64_t>(next_stars) - static_cast<std::int64_t>(cur_stars),
          next_exp - cur_exp};
}

}  // namespace florr::store
