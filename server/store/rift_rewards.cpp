#include "store/guests.hpp"

#include "core/clock.hpp"
#include "store/account_queries.hpp"
#include "store/operations.hpp"
#include "store/sqlite.hpp"

#include <cmath>
#include <limits>

namespace florr::store {
namespace {
bool valid_receipt_id(std::string_view id) {
  return id.size() == 129 && id[64] == ':' &&
         id.substr(0, 64).find_first_not_of("0123456789abcdef") == std::string_view::npos &&
         id.substr(65).find_first_not_of("0123456789abcdef") == std::string_view::npos;
}

std::uint64_t version_of(sqlite3* db, const std::string& token) {
  Statement profile(db, "SELECT version FROM profiles WHERE account=?1", token);
  return profile.step() == SQLITE_ROW
             ? static_cast<std::uint64_t>(sqlite3_column_int64(profile.value, 0))
             : 0;
}
}  // namespace

PickupResult Guests::redeem_rift_reward(const std::string& token, const std::string& receipt_id,
                                        std::uint32_t type, int rarity, double now) {
  if (transient() || !bounded_text(token, limits::token_bytes) || !valid_receipt_id(receipt_id) ||
      !((type == 1 && rarity == 7) || (type == 118 && rarity == 9))) {
    return {false, false, 0, 0, "invalid-rift-reward"};
  }
  if (now == -1) now = static_cast<double>(core::SystemWallClock{}.unix_milliseconds()) / 1000;
  if (!std::isfinite(now) || now < 0 || now >= limits::maximum_npc_time) {
    return {false, false, 0, 0, "invalid-rift-reward-time"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  {
    Statement previous(db_, "SELECT account,type,rarity FROM rift_rewards WHERE receipt=?1",
                       receipt_id);
    if (previous.step() == SQLITE_ROW) {
      if (column_text(previous.value, 0) != token ||
          sqlite3_column_int64(previous.value, 1) != type ||
          sqlite3_column_int(previous.value, 2) != rarity) {
        return {false, false, 0, 0, "rift-reward-already-redeemed"};
      }
      return {true, true, version_of(db_, token), usable_owned(db_, token, type, rarity), {}};
    }
  }
  const auto version = version_of(db_, token);
  if (!version) return {false, false, 0, 0, "unknown-account"};
  const auto balance = usable_owned(db_, token, type, rarity);
  std::string previous_owner;
  std::int64_t forge_count{};
  if (type == 118) {
    Statement previous(db_, "SELECT owner,forge_count FROM forged_uniques WHERE type=118");
    if (previous.step() == SQLITE_ROW) {
      previous_owner = column_text(previous.value, 0);
      forge_count = sqlite3_column_int64(previous.value, 1);
    }
  }
  if (version >= static_cast<std::uint64_t>(limits::maximum_version) ||
      (balance >= std::numeric_limits<std::uint32_t>::max() && previous_owner != token) ||
      forge_count == std::numeric_limits<std::int64_t>::max() ||
      (!previous_owner.empty() && previous_owner != token &&
       version_of(db_, previous_owner) >= static_cast<std::uint64_t>(limits::maximum_version))) {
    return {false, false, 0, 0, "integer-overflow"};
  }
  run(db_, "INSERT INTO rift_rewards(receipt,account,type,rarity) VALUES(?1,?2,?3,?4)", receipt_id,
      token, type, rarity);
  if (type == 118) {
    run(db_, "INSERT INTO forged_uniques(type,owner,forged_at,ready_at,forge_count) "
             "VALUES(118,?1,?2,?2,?3) ON CONFLICT(type) DO UPDATE SET owner=excluded.owner,"
             "forged_at=excluded.forged_at,ready_at=excluded.ready_at,forge_count=excluded.forge_count",
        token, now, forge_count + 1);
    if (!previous_owner.empty() && previous_owner != token) {
      const auto available = usable_owned(db_, previous_owner, type, rarity);
      std::int64_t equipped{};
      for (const auto& item : read_equipment(db_, previous_owner)) {
        if (item.type == type && item.rarity == rarity && ++equipped > available)
          run(db_, "DELETE FROM equipment WHERE account=?1 AND slot=?2", previous_owner, item.slot);
      }
      run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", previous_owner);
    }
  } else {
    set_balance(db_, token, type, rarity, balance + 1);
  }
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", token);
  const auto next = version + 1;
  const auto count = usable_owned(db_, token, type, rarity);
  std::lock_guard cache_lock(operations_->mutex);
  transaction.commit();
  if (type == 118) {
    // Ownership changes require absolute inventories, not ordinary pickup increments.
    for (const auto& account : {token, previous_owner}) {
      if (const auto history = operations_->profile_history.find(account);
          history != operations_->profile_history.end())
        history->second = {};
    }
  } else {
    operations_->record_change(token, {next, ProfileChange::Kind::pickup, type, rarity, 1});
    operations_->notices.emplace(std::pair{token, next},
                                 PickupOutbox{"rift:" + receipt_id, type, rarity, 1, next});
  }
  PickupResult result{true, false, next, count, {}};
  if (previous_owner != token) result.displaced_account = std::move(previous_owner);
  return result;
}
}  // namespace florr::store
