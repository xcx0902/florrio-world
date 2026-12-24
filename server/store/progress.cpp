#include "store/guests.hpp"
#include "store/transient.hpp"

#include "core/id.hpp"
#include "store/account_queries.hpp"
#include "store/operations.hpp"
#include "store/sqlite.hpp"

#include <limits>
#include <cmath>

namespace florr::store {
namespace {
struct PickupBatch {
  sqlite3* db;
  OperationCache& cache;
  const std::string& rules_version;
  OperationCache::Pickups pickups;
  OperationCache::Notices notices;
  bool invalidate_profile_history{};

  PickupResult claim(const PickupClaim& claim, std::int64_t max_balance);

  void publish(Transaction& transaction) {
    std::lock_guard lock(cache.mutex);
    transaction.commit();
    if (invalidate_profile_history) cache.profile_history.clear();
    for (const auto& [key, pickup] : pickups) {
      if (pickup.rarity == 9 && global_crown_type(pickup.type)) continue;
      cache.record_change(pickup.account, {pickup.result.version, ProfileChange::Kind::pickup,
                                           pickup.type, pickup.rarity, pickup.quantity});
    }
    cache.pickups.merge(pickups);
    cache.notices.merge(notices);
  }
};

PickupResult PickupBatch::claim(const PickupClaim& claim, std::int64_t max_balance) {
  const auto& [token, drop_key, type, rarity, count] = claim;
  if (!bounded_text(token, limits::token_bytes) ||
      !bounded_text(drop_key, limits::drop_key_bytes) ||
      !bounded_text(rules_version, limits::rules_version_bytes) || type == 0 || type > 65535 ||
      rarity < 0 || rarity > limits::maximum_rarity ||
      count <= 0) {
    return {false, false, 0, 0, "invalid-pickup"};
  }
  {
    std::lock_guard lock(cache.mutex);
    // A drop can occur twice even within the same uncommitted batch.
    const auto& source = pickups.contains(drop_key) ? pickups : cache.pickups;
    const auto found = source.find(drop_key);
    if (found != source.end()) {
      const auto& previous = found->second;
      if (previous.account != token) {
        return {false, false, 0, 0, "drop-already-claimed"};
      }
      if (previous.type != type || previous.rarity != rarity || previous.quantity != count ||
          previous.rules != rules_version) {
        return {false, false, 0, 0, "operation-conflict"};
      }
      auto result = previous.result;
      result.replayed = true;
      return result;
    }
  }
  std::int64_t version;
  {
    Statement profile(db, "SELECT version FROM profiles WHERE account=?1", token);
    if (profile.step() != SQLITE_ROW) {
      return {false, false, 0, 0, "unknown-account"};
    }
    version = sqlite3_column_int64(profile.value, 0);
  }
  const auto current = owned(db, token, type, rarity);
  constexpr auto maximum = std::numeric_limits<std::int64_t>::max();
  const auto usable = rarity == 9 ? usable_owned(db, token, type, rarity) : current;
  if (version == maximum || usable > max_balance - count) {
    return {false, false, 0, 0, "integer-overflow"};
  }
  ++version;
  const auto after = current + count;
  set_balance(db, token, type, rarity, after);
  if (rarity == 9 && global_crown_type(type)) {
    std::string crown_error;
    if (!transfer_crown_holder(db, type, token, crown_error))
      throw std::runtime_error("Cannot transfer Crown pickup: " + crown_error);
    invalidate_profile_history = true;
  }
  run(db, "UPDATE profiles SET version=?1 WHERE account=?2", version, token);
  const auto profile_version = static_cast<std::uint64_t>(version);
  PickupResult result{true, false, profile_version, after, {}};
  pickups.emplace(drop_key, OperationCache::Pickup{token, rules_version, type, rarity, count, result});
  if (!(rarity == 9 && global_crown_type(type))) {
    notices.emplace(std::pair{token, profile_version},
                    PickupOutbox{drop_key, type, rarity, count, profile_version});
  }
  return result;
}
}  // namespace

PickupResult Guests::pickup(const std::string& token, const std::string& drop_key,
                            std::uint32_t type, int rarity, std::int64_t count,
                            const std::string& rules_version) {
  std::lock_guard lock(mutex_);
  if (memory_) return memory_->pickup({token, drop_key, type, rarity, count}, rules_version,
                                      *operations_, std::numeric_limits<std::int64_t>::max());
  Transaction transaction(db_);
  PickupBatch batch{db_, *operations_, rules_version, {}, {}};
  auto result = batch.claim({token, drop_key, type, rarity, count},
                            std::numeric_limits<std::int64_t>::max());
  batch.publish(transaction);
  return result;
}

std::vector<bool> Guests::claim_pickups(std::span<const PickupClaim> claims,
                                        const std::string& rules_version) {
  std::vector<bool> committed;
  if (claims.empty()) return committed;
  committed.reserve(claims.size());
  std::lock_guard lock(mutex_);
  if (memory_) {
    for (const auto& claim : claims) {
      committed.push_back(memory_->pickup(claim, rules_version, *operations_,
                                          std::numeric_limits<std::uint32_t>::max()).committed);
    }
    return committed;
  }
  Transaction transaction(db_);
  PickupBatch batch{db_, *operations_, rules_version, {}, {}};
  for (const auto& claim : claims) {
    committed.push_back(batch.claim(claim, std::numeric_limits<std::uint32_t>::max()).committed);
  }
  batch.publish(transaction);
  return committed;
}

std::vector<InventoryEntry> Guests::inventory(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    std::vector<InventoryEntry> result;
    if (const auto* account = memory_->find(token)) {
      for (const auto& [item, count] : account->inventory) {
        if (count > 0) result.push_back({item.first, item.second, count});
      }
    }
    return result;
  }
  Statement select(
      db_, "SELECT type,rarity,sum(count) FROM ("
           "SELECT type,rarity,count FROM inventory WHERE account=?1 "
           "UNION ALL SELECT type,9,1 FROM forged_uniques WHERE owner=?1)"
           "GROUP BY type,rarity ORDER BY type,rarity", token);
  std::vector<InventoryEntry> result;
  while (select.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int64(select.value, 0)),
                      sqlite3_column_int(select.value, 1), sqlite3_column_int64(select.value, 2)});
  }
  return result;
}

std::vector<InventoryEntry> Guests::administrative_inventory(const std::string& token) const {
  if (memory_) return inventory(token);
  std::lock_guard lock(mutex_);
  Statement select(
      db_, "SELECT type,rarity,count FROM inventory WHERE account=?1 ORDER BY type,rarity", token);
  std::vector<InventoryEntry> result;
  while (select.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int64(select.value, 0)),
                      sqlite3_column_int(select.value, 1), sqlite3_column_int64(select.value, 2)});
  }
  return result;
}

std::vector<ProtectedUniqueEntry> Guests::protected_uniques(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement select(db_, "SELECT type,count FROM protected_uniques WHERE account=?1 ORDER BY type", token);
  std::vector<ProtectedUniqueEntry> result;
  while (select.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int64(select.value, 0)),
                      sqlite3_column_int64(select.value, 1)});
  }
  return result;
}
void Guests::record_mob_defeat(const std::string& token, const std::string& key, std::uint32_t type,
                               std::uint8_t rarity, std::uint32_t experience) {
  const DefeatReward reward{token, key, type, rarity, experience};
  record_mob_defeats({&reward, 1});
}

void Guests::record_mob_defeats(std::span<const DefeatReward> rewards) {
  if (rewards.empty()) {
    return;
  }
  std::lock_guard lock(mutex_);
  if (memory_) {
    std::lock_guard guard(operations_->mutex);
    for (const auto& [token, key, type, rarity, experience] : rewards) {
      auto* account = memory_->find(token);
      if (!account || key.empty() || key.size() > limits::drop_key_bytes ||
          type == 0 || rarity > limits::maximum_rarity ||
          !operations_->defeats.insert(key).second) continue;
      auto& count = account->defeats[{type, rarity}];
      const auto increment = count != std::numeric_limits<std::uint32_t>::max() ? 1 : 0;
      count += increment;
      account->score = std::min(account->score, limits::maximum_experience - experience) + experience;
      operations_->record_change(token, {++account->version, ProfileChange::Kind::defeat, type,
                                         rarity, increment, account->score});
    }
    return;
  }
  Transaction transaction(db_);
  std::set<std::string> staged;
  std::vector<std::pair<const std::string*, ProfileChange>> changes;
  Statement current(db_, "SELECT version,experience FROM profiles WHERE account=?1");
  for (const auto& [token, key, type, rarity, experience] : rewards) {
    {
      std::lock_guard guard(operations_->mutex);
      if (operations_->defeats.contains(key) || !staged.insert(key).second) continue;
    }
    run(db_,
        "INSERT INTO mob_defeats(account,type,rarity,count) VALUES(?1,?2,?3,1) "
        "ON CONFLICT(account,type,rarity) DO UPDATE SET count=count+1 "
        "WHERE count<4294967295",
        token, type, rarity);
    const auto increment = sqlite3_changes(db_);
    if (increment || experience != 0) {
      run(db_,
          "UPDATE profiles SET version=version+1, "
          "experience=MIN(experience,?3)+?2 WHERE account=?1 "
          "AND version<9223372036854775807",
          token, experience, limits::maximum_experience - experience);
      if (sqlite3_changes(db_) != 1) {
        throw std::runtime_error("Mob defeat profile version exhausted");
      }
      current.bind(1, token);
      if (current.step() != SQLITE_ROW) throw std::runtime_error("Missing defeat profile");
      changes.emplace_back(&token, ProfileChange{
          static_cast<std::uint64_t>(sqlite3_column_int64(current.value, 0)),
          ProfileChange::Kind::defeat, type, rarity, increment, sqlite3_column_int64(current.value, 1)});
      check(sqlite3_reset(current.value), db_);
    }
  }
  std::lock_guard guard(operations_->mutex);
  transaction.commit();
  for (const auto& [token, change] : changes) operations_->record_change(*token, change);
  operations_->defeats.merge(staged);
}

bool Guests::profile_changes(const std::string& token, std::uint64_t from,
                             std::uint64_t through, std::vector<ProfileChange>& out) const {
  out.clear();
  std::unique_lock lock(operations_->mutex, std::try_to_lock);
  if (!lock) return false;  // The caller can reload the committed WAL snapshot.
  const auto& history = operations_->profile_history.try_emplace(token).first->second;
  if (from > through || through - from > history.size()) return false;
  while (from < through) {
    ++from;
    const auto& change = history[from % history.size()];
    if (change.version != from) return false;
    out.push_back(change);
  }
  return true;
}

std::vector<MobDefeatCount> Guests::mob_defeats(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    std::vector<MobDefeatCount> result;
    if (const auto* account = memory_->find(token)) {
      for (const auto& [item, count] : account->defeats) {
        result.push_back({item.first, static_cast<std::uint8_t>(item.second), count});
      }
    }
    return result;
  }
  Statement select(db_,
                   "SELECT type,rarity,count FROM mob_defeats WHERE account=?1 "
                   "ORDER BY type,rarity",
                   token);
  std::vector<MobDefeatCount> result;
  while (select.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int(select.value, 0)),
                      static_cast<std::uint8_t>(sqlite3_column_int(select.value, 1)),
                      static_cast<std::uint32_t>(sqlite3_column_int64(select.value, 2))});
  }
  return result;
}

std::uint64_t Guests::pickup_count() const {
  std::lock_guard lock(operations_->mutex);
  return operations_->pickups.size();
}

std::vector<PickupOutbox> Guests::pending_pickups(const std::string& token, std::size_t limit,
                                                  std::uint64_t after_version) const {
  std::lock_guard lock(operations_->mutex);
  const auto& notices = operations_->notices;
  std::vector<PickupOutbox> result;
  limit = std::min<std::size_t>(limit, limits::maximum_progress_page);
  auto it = notices.upper_bound({token, after_version});
  while (it != notices.end() && it->first.first == token && result.size() < limit) {
    result.push_back(it->second);
    ++it;
  }
  return result;
}

std::optional<std::vector<PickupOutbox>> Guests::try_pickup_range(
    const std::string& token, std::uint64_t after, std::uint64_t through) const {
  // Copy one consistent interval. A busy commit must not look like an empty
  // page, or publication could advance the profile past an unseen notice.
  std::unique_lock lock(operations_->mutex, std::try_to_lock);
  if (!lock) return std::nullopt;
  std::vector<PickupOutbox> result;
  const auto& notices = operations_->notices;
  auto it = notices.upper_bound({token, after});
  while (it != notices.end() && it->first.first == token && it->first.second <= through) {
    result.push_back(it++->second);
  }
  return result;
}

bool Guests::acknowledge_pickups_through(const std::string& token, std::uint64_t version) {
  std::unique_lock lock(operations_->mutex, std::try_to_lock);
  if (!lock) return true;
  auto& notices = operations_->notices;
  auto it = notices.lower_bound({token, 0});
  for (std::size_t count = 0; count < limits::maximum_progress_notice_batch; ++count) {
    if (it == notices.end() || it->first.first != token || it->first.second > version) return false;
    it = notices.erase(it);
  }
  return true;
}

void Guests::acknowledge_pickup(const std::string& token, const std::string& drop_key) {
  std::lock_guard lock(operations_->mutex);
  const auto it = operations_->pickups.find(drop_key);
  if (it != operations_->pickups.end() && it->second.account == token) {
    operations_->notices.erase({token, it->second.result.version});
  }
}

void Guests::prune_operations(const std::set<std::string>& retryable,
                              const std::set<std::string>& recipients) {
  // Never delay a simulation step waiting for an in-flight commit.
  std::unique_lock lock(operations_->mutex, std::try_to_lock);
  if (!lock) return;
  std::erase_if(operations_->profile_history, [&](const auto& entry) {
    return !recipients.contains(entry.first);
  });
  std::erase_if(operations_->notices, [&](const auto& entry) {
    return !recipients.contains(entry.first.first);
  });
  std::erase_if(operations_->pickups, [&](const auto& entry) {
    const auto& pickup = entry.second;
    return !retryable.contains(entry.first) &&
           !operations_->notices.contains({pickup.account, pickup.result.version});
  });
  std::erase_if(operations_->defeats, [&](const auto& key) { return !retryable.contains(key); });
  std::erase_if(operations_->economy, [&](const auto& entry) {
    return !retryable.contains(entry.first.second);
  });
}

std::optional<WorldProgress> Guests::world_progress(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->progress : std::nullopt;
  }
  Statement query(
      db_,
      "SELECT map_id,checkpoint_map,checkpoint_id,tier,last_touched,death_count,eligible,selected_map "
      "FROM world_progress WHERE account=?1",
      token);
  if (query.step() != SQLITE_ROW) {
    return std::nullopt;
  }
  return WorldProgress{column_text(query.value, 0),
                       column_text(query.value, 1),
                       column_text(query.value, 2),
                       sqlite3_column_int(query.value, 3),
                       static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 4)),
                       static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 5)),
                       sqlite3_column_int(query.value, 6) != 0,
                       column_text(query.value, 7)};
}
std::vector<std::string> Guests::visited_maps(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? std::vector<std::string>(account->visited.begin(), account->visited.end())
                   : std::vector<std::string>{};
  }
  Statement query(db_, "SELECT map_id FROM visited_maps WHERE account=?1 ORDER BY map_id", token);
  std::vector<std::string> result;
  while (query.step() == SQLITE_ROW) {
    result.push_back(column_text(query.value, 0));
  }
  return result;
}
double Guests::hel_until(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->hel_until : 0;
  }
  Statement query(db_, "SELECT until FROM hel_confinement WHERE account=?1", token);
  return query.step() == SQLITE_ROW ? sqlite3_column_double(query.value, 0) : 0;
}

void Guests::mark_in_hel(const std::string& token, double until) {
  if (!bounded_text(token, limits::token_bytes) || !std::isfinite(until) || until < 0 ||
      until > static_cast<double>(limits::maximum_experience)) {
    throw std::invalid_argument("Invalid Hel deadline");
  }
  std::lock_guard lock(mutex_);
  if (memory_) {
    if (auto* account = memory_->find(token)) {
      account->hel_until = until;
      account->visited.insert("br/hel");
      account->progress = WorldProgress{"br/hel", {}, {}, 0, 0, 0, true, "br/hel"};
      ++account->version;
    }
    return;
  }
  Transaction transaction(db_);
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1 AND version<9223372036854775807", token);
  if (sqlite3_changes(db_) != 1) throw std::runtime_error("Unknown account or exhausted profile version");
  if (until == 0) {
    run(db_, "DELETE FROM hel_confinement WHERE account=?1", token);
  } else {
    run(db_, "INSERT INTO hel_confinement(account,until) VALUES(?1,?2) "
             "ON CONFLICT(account) DO UPDATE SET until=excluded.until", token, until);
  }
  run(db_, "INSERT INTO visited_maps(account,map_id) VALUES(?1,'hel') ON CONFLICT DO NOTHING", token);
  run(db_, "INSERT INTO world_progress(account,map_id,checkpoint_map,checkpoint_id,tier,last_touched,death_count,eligible,selected_map) "
           "VALUES(?1,'hel','','',0,0,0,1,'hel') ON CONFLICT(account) DO UPDATE SET "
           "map_id='hel',checkpoint_map='',checkpoint_id='',tier=0,last_touched=0,death_count=0,eligible=1,selected_map='hel'", token);
  transaction.commit();
}

void Guests::save_world_progress(const std::string& token, const WorldProgress& progress) {
  if (!bounded_text(progress.map_id, core::map_id_bytes) ||
      progress.checkpoint_map.size() > core::map_id_bytes ||
      progress.checkpoint_id.size() > core::checkpoint_id_bytes ||
      progress.selected_map.size() > core::map_id_bytes || progress.tier < 0 ||
      progress.last_touched > static_cast<std::uint64_t>(limits::maximum_version) ||
      progress.death_count > static_cast<std::uint64_t>(limits::maximum_version)) {
    throw std::invalid_argument("Invalid world progress");
  }
  std::lock_guard lock(mutex_);
  if (memory_) {
    if (auto* account = memory_->find(token)) {
      if (account->visited.insert(progress.map_id).second) ++account->version;
      auto updated = progress;
      if (updated.selected_map.empty() && account->progress)
        updated.selected_map = account->progress->selected_map;
      account->progress = std::move(updated);
    }
    return;
  }
  Transaction transaction(db_);
  run(db_, "INSERT INTO visited_maps(account,map_id) VALUES(?1,?2) ON CONFLICT DO NOTHING", token,
      progress.map_id);
  if (sqlite3_changes(db_) != 0) {
    run(db_,
        "UPDATE profiles SET version=version+1 WHERE account=?1 "
        "AND version<9223372036854775807",
        token);
    if (sqlite3_changes(db_) != 1) {
      throw std::runtime_error("Profile version exhausted");
    }
  }
  run(db_,
      "INSERT INTO world_progress(account,map_id,checkpoint_map,checkpoint_id,tier,last_touched,death_count,eligible,selected_map) "
      "VALUES(?1,?2,?3,?4,?5,?6,?7,?8,?9) ON CONFLICT(account) DO UPDATE SET "
      "map_id=excluded.map_id,checkpoint_map=excluded.checkpoint_map,checkpoint_id=excluded.checkpoint_id,"
      "tier=excluded.tier,last_touched=excluded.last_touched,death_count=excluded.death_count,eligible=excluded.eligible,"
      "selected_map=CASE WHEN excluded.selected_map='' THEN world_progress.selected_map ELSE excluded.selected_map END",
      token, progress.map_id, progress.checkpoint_map, progress.checkpoint_id, progress.tier,
      static_cast<std::int64_t>(progress.last_touched),
      static_cast<std::int64_t>(progress.death_count), progress.eligible, progress.selected_map);
  transaction.commit();
}

}  // namespace florr::store
