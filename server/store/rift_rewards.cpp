#include "store/guests.hpp"

#include "core/clock.hpp"
#include "store/account_queries.hpp"
#include "store/operations.hpp"
#include "store/sqlite.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace florr::store {
namespace {
bool valid_receipt_id(std::string_view id) {
  return id.size() == 129 && id[64] == ':' &&
         id.substr(0, 64).find_first_not_of("0123456789abcdef") == std::string_view::npos &&
         id.substr(65).find_first_not_of("0123456789abcdef") == std::string_view::npos;
}

bool valid_time(double now) {
  return std::isfinite(now) && now >= 0 && now < limits::maximum_npc_time;
}

std::uint64_t version_of(sqlite3* db, const std::string& token) {
  Statement profile(db, "SELECT version FROM profiles WHERE account=?1", token);
  return profile.step() == SQLITE_ROW
             ? static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0))
             : 0;
}

void reward_schema(sqlite3* db) {
  execute(db, "CREATE TABLE IF NOT EXISTS rift_rewards("
              "receipt TEXT PRIMARY KEY,account TEXT NOT NULL REFERENCES guests(token),"
              "type INTEGER NOT NULL,rarity INTEGER NOT NULL,"
              "redeemed_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
              "CREATE TABLE IF NOT EXISTS rift_crown_leases("
              "receipt TEXT PRIMARY KEY REFERENCES rift_rewards(receipt),"
              "account TEXT NOT NULL REFERENCES guests(token),expires_at REAL NOT NULL);"
              "CREATE INDEX IF NOT EXISTS rift_crown_expiry ON rift_crown_leases(expires_at)");
}
}  // namespace

PickupResult Guests::redeem_rift_reward(const std::string& token, const std::string& receipt_id,
                                        std::uint32_t type, int rarity, double now) {
  if (transient() || !bounded_text(token, limits::token_bytes) || !valid_receipt_id(receipt_id) ||
      !((type == 1 && rarity == 7) || (type == 118 && rarity == 9))) {
    return {false, false, 0, 0, "invalid-rift-reward"};
  }
  if (now == -1) {
    const core::SystemWallClock clock;
    now = static_cast<double>(clock.unix_milliseconds()) / 1000;
  }
  if (!valid_time(now)) {
    return {false, false, 0, 0, "invalid-rift-reward-time"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  reward_schema(db_);
  {
    Statement previous(db_, "SELECT account,type,rarity FROM rift_rewards WHERE receipt=?1",
                       receipt_id);
    if (previous.step() == SQLITE_ROW) {
      if (column_text(previous.value, 0) != token ||
          sqlite3_column_int64(previous.value, 1) != type ||
          sqlite3_column_int(previous.value, 2) != rarity) {
        return {false, false, 0, 0, "rift-reward-already-redeemed"};
      }
      return {true, true, version_of(db_, token), owned(db_, token, type, rarity), {}};
    }
  }
  Statement account(db_, "SELECT version FROM profiles WHERE account=?1", token);
  if (account.step() != SQLITE_ROW) {
    return {false, false, 0, 0, "unknown-account"};
  }
  const auto version = sqlite3_column_int64(account.value, 0);
  const auto balance = owned(db_, token, type, rarity);
  if (version == std::numeric_limits<std::int64_t>::max() ||
      balance >= std::numeric_limits<std::uint32_t>::max()) {
    return {false, false, 0, 0, "integer-overflow"};
  }
  run(db_, "INSERT INTO rift_rewards(receipt,account,type,rarity) VALUES(?1,?2,?3,?4)", receipt_id,
      token, type, rarity);
  if (type == 118) {
    // The retained wiki describes approximately 2-4 hours, without an exact
    // server timer. Use a fixed three-hour lease instead of making it permanent.
    run(db_, "INSERT INTO rift_crown_leases(receipt,account,expires_at) VALUES(?1,?2,?3)",
        receipt_id, token, now + rift_crown_lease_seconds);
  }
  set_balance(db_, token, type, rarity, balance + 1);
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", token);
  const auto next = static_cast<std::uint64_t>(version + 1);
  const auto key = "rift:" + receipt_id;
  OperationCache::Notices notices;
  notices.emplace(std::pair{token, next}, PickupOutbox{key, type, rarity, 1, next});
  std::lock_guard cache_lock(operations_->mutex);
  transaction.commit();
  operations_->record_change(token, {next, ProfileChange::Kind::pickup, type, rarity, 1});
  operations_->notices.merge(notices);
  return {true, false, next, balance + 1, {}};
}

std::vector<std::string> Guests::expire_rift_crowns(double now) {
  if (transient()) {
    return {};
  }
  if (!valid_time(now)) {
    throw std::invalid_argument("Invalid Rift Crown expiry time");
  }
  std::lock_guard lock(mutex_);
  {
    Statement table(db_,
                    "SELECT 1 FROM sqlite_master WHERE type='table' AND name='rift_crown_leases'");
    if (table.step() != SQLITE_ROW) {
      return {};
    }
    Statement due(db_, "SELECT 1 FROM rift_crown_leases WHERE expires_at<=?1 LIMIT 1", now);
    if (due.step() != SQLITE_ROW) {
      return {};
    }
  }
  Transaction transaction(db_);
  std::map<std::string, std::int64_t> expired;
  std::vector<std::pair<std::string, std::string>> receipts;
  {
    Statement due(db_,
                  "SELECT account,receipt FROM rift_crown_leases WHERE expires_at<=?1 "
                  "ORDER BY account,receipt",
                  now);
    while (due.step() == SQLITE_ROW) {
      auto token = column_text(due.value, 0);
      ++expired[token];
      receipts.emplace_back(std::move(token), "rift:" + column_text(due.value, 1));
    }
  }
  std::vector<std::string> changed;
  std::vector<std::uint64_t> versions;
  changed.reserve(expired.size());
  versions.reserve(expired.size());
  for (const auto& [token, count] : expired) {
    const auto version = version_of(db_, token);
    if (version == 0) {
      continue;
    }
    if (version >= static_cast<std::uint64_t>(limits::maximum_version)) {
      throw std::overflow_error("Rift Crown expiry profile version exhausted");
    }
    const auto before = owned(db_, token, 118, 9);
    set_balance(db_, token, 118, 9, before - std::min(before, count));
    const auto available = usable_owned(db_, token, 118, 9);
    std::int64_t equipped{};
    for (const auto& item : read_equipment(db_, token)) {
      if (item.type == 118 && item.rarity == 9 && ++equipped > available) {
        run(db_, "DELETE FROM equipment WHERE account=?1 AND slot=?2", token, item.slot);
      }
    }
    run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", token);
    changed.push_back(token);
    versions.push_back(version + 1);
  }
  run(db_, "DELETE FROM rift_crown_leases WHERE expires_at<=?1", now);
  std::lock_guard cache_lock(operations_->mutex);
  transaction.commit();
  for (std::size_t i = 0; i < changed.size(); ++i) {
    if (const auto history = operations_->profile_history.find(changed[i]);
        history != operations_->profile_history.end()) {
      // Removal is an absolute profile update, never an unsigned pickup notice.
      history->second[versions[i] % history->second.size()] = {};
    }
  }
  for (const auto& [token, key] : receipts) {
    auto it = operations_->notices.lower_bound({token, 0});
    while (it != operations_->notices.end() && it->first.first == token) {
      if (it->second.key == key) {
        it = operations_->notices.erase(it);
      } else {
        ++it;
      }
    }
  }
  return changed;
}
}  // namespace florr::store
