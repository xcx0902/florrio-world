#include "store/guests.hpp"
#include "store/transient.hpp"

#include "store/account_queries.hpp"
#include "store/operations.hpp"
#include "store/sqlite.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/npc_rules.hpp"
#include "core/plinko.hpp"
#include "core/rng.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <limits>
#include <map>
#include <random>
#include <set>

namespace florr::store {
namespace {
Bonus read_bonus(sqlite3* db, const std::string& token) {
  Statement query(db, "SELECT activated_at,streak FROM account_bonus WHERE account=?1", token);
  Bonus result;
  if (query.step() == SQLITE_ROW) {
    result.activated_at = sqlite3_column_double(query.value, 0);
    result.streak = static_cast<std::uint32_t>(sqlite3_column_int(query.value, 1));
  }
  return result;
}

EconomyResult rejected(const char* error) {
  EconomyResult result;
  result.error = error;
  return result;
}

// A key and fingerprint identify one mutation from replay check through commit.
// A failed roll or unavailable bonus can be a committed, replayable outcome.
template <typename Result>
struct Operation {
  Transaction transaction;
  OperationCache& cache;
  const std::string& token;
  const std::string& key;
  const std::string& fingerprint;

  std::optional<Result> replay() const {
    std::lock_guard lock(cache.mutex);
    const auto entry = cache.economy.find({token, key});
    if (entry == cache.economy.end()) return std::nullopt;
    if (entry->second.fingerprint != fingerprint) {
      Result conflict;
      conflict.error = "operation-conflict";
      return conflict;
    }
    Result result = entry->second.result;
    result.replayed = true;
    return result;
  }

  Result commit(Result result, bool equipment_only = false) {
    auto* db = transaction.db;
    run(db,
        "UPDATE profiles SET version=version+1 WHERE account=?1 "
        "AND version<9223372036854775807",
        token);
    if (sqlite3_changes(db) != 1) {
      throw std::runtime_error("Economy profile version exhausted");
    }
    Statement version(db, "SELECT version FROM profiles WHERE account=?1", token);
    version.step();
    result.version = static_cast<std::uint64_t>(sqlite3_column_int64(version.value, 0));
    result.committed = true;
    OperationCache::EconomyLog staged;
    auto& entry = staged[{token, key}];
    entry.fingerprint = fingerprint;
    static_cast<Result&>(entry.result) = result;
    std::lock_guard lock(cache.mutex);
    transaction.commit();
    if (equipment_only) cache.record_change(token, {result.version, ProfileChange::Kind::equipment});
    cache.economy.merge(staged);
    return result;
  }

  Result commit_success() {
    Result result;
    result.success = true;
    return commit(result);
  }
};

using EconomyOperation = Operation<EconomyResult>;
using NpcOperation = Operation<NpcResult>;

NpcResult reject_npc(const char* error) {
  NpcResult result;
  result.error = error;
  return result;
}

bool valid_npc_time(double now) {
  return std::isfinite(now) && now >= 0 && now < limits::maximum_npc_time;
}

NpcStatus read_npc_status(sqlite3* db, const std::string& token, double now) {
  NpcStatus result;
  Statement status(db,
                   "SELECT trade_ready_at,oracle_ready_at,crystal_debt,crystal_updated_at "
                   "FROM npc_accounts WHERE account=?1",
                   token);
  if (status.step() == SQLITE_ROW) {
    result.trade_ready_at = sqlite3_column_double(status.value, 0);
    result.oracle_ready_at = sqlite3_column_double(status.value, 1);
    result.crystal_debt = sqlite3_column_int64(status.value, 2);
    result.crystal_updated_at = sqlite3_column_double(status.value, 3);
    const auto elapsed = std::max(0.0, now - result.crystal_updated_at);
    result.crystal_decayed_debt = static_cast<std::int64_t>(
        result.crystal_debt * std::exp2(-elapsed / core::crystal_recharge_half_life));
  }
  Statement profile(db, "SELECT experience FROM profiles WHERE account=?1", token);
  const auto experience =
      profile.step() == SQLITE_ROW ? sqlite3_column_int64(profile.value, 0) : 0;
  // Cap decayed debt at experience/21 (0% energy floor) so lowering an account's
  // level/experience never traps Crystal energy at 0% for days/weeks.
  const auto max_debt = std::max<std::int64_t>(0, experience / 21);
  if (result.crystal_decayed_debt > max_debt) {
    result.crystal_decayed_debt = max_debt;
  }
  result.crystal_capacity = std::max<std::int64_t>(1, (experience - result.crystal_decayed_debt) / 20);
  result.crystal_energy = std::clamp(
      static_cast<double>(result.crystal_capacity - result.crystal_decayed_debt) /
          result.crystal_capacity,
      0.0, 1.0);
  return result;
}

std::int64_t free_materials(sqlite3* db, const std::string& token, std::uint32_t type, int rarity) {
  Statement equipped(db,
                     "SELECT count(*) FROM equipment WHERE account=?1 AND type=?2 AND rarity=?3",
                     token, type, rarity);
  equipped.step();
  auto reserved = sqlite3_column_int64(equipped.value, 0);
  if (rarity == 9) {
    Statement forged(db, "SELECT 1 FROM forged_uniques WHERE owner=?1 AND type=?2", token, type);
    if (forged.step() == SQLITE_ROW) reserved = std::max<std::int64_t>(0, reserved - 1);
  }
  return owned(db, token, type, rarity) - reserved;
}

bool inventory_can_add(sqlite3* db, const std::string& token, std::uint32_t type, int rarity,
                       std::int64_t count) {
  return count <= std::numeric_limits<std::uint32_t>::max() -
                      usable_owned(db, token, type, rarity);
}

std::string equipment_fingerprint(const EquipmentEntry& item) {
  return ":" + std::to_string(item.slot) + "," + std::to_string(item.type) + "," +
         std::to_string(item.rarity);
}
struct ShopRotation {
  std::int64_t rotation{};
  double refreshed_at{}, next_refresh_at{};
};

std::optional<ShopRotation> current_shop_rotation(sqlite3* db) {
  Statement query(db, "SELECT rotation,refreshed_at,refreshed_at+shop_refresh_seconds "
                      "FROM shop_rotation JOIN world_settings USING(id) WHERE id=1");
  if (query.step() != SQLITE_ROW) return std::nullopt;
  return ShopRotation{sqlite3_column_int64(query.value, 0), sqlite3_column_double(query.value, 1),
                      sqlite3_column_double(query.value, 2)};
}

// Caller holds a write transaction. Recheck after acquiring SQLite's writer
// lock so simultaneous logins cannot generate different shops for one period.
void ensure_shop(sqlite3* db, const core::ShopRules& rules, double now, bool force = false) {
  const auto previous = current_shop_rotation(db);
  if (!force && previous && now < previous->next_refresh_at) {
    return;
  }
  Statement settings(db, "SELECT shop_common_count,shop_unusual_count,shop_rare_count,"
                         "shop_epic_count,shop_legendary_count,shop_mythic_count,shop_ultra_count,"
                         "shop_super_count,shop_eternal_count,shop_unique_count,"
                         "shop_refresh_seconds FROM world_settings WHERE id=1");
  if (settings.step() != SQLITE_ROW) {
    throw std::runtime_error("Missing shop settings");
  }
  const auto seconds = sqlite3_column_int64(settings.value, 10);
  std::int64_t rotation = static_cast<std::int64_t>(now) / seconds;
  double refreshed_at = static_cast<double>(rotation * seconds);
  if (previous) {
    const auto periods =
        force ? std::int64_t{1}
              : std::max<std::int64_t>(
                    1, static_cast<std::int64_t>((now - previous->refreshed_at) / seconds));
    rotation = previous->rotation + periods;
    refreshed_at = force ? now : previous->refreshed_at + static_cast<double>(periods * seconds);
  } else if (force) {
    refreshed_at = now;
  }
  std::mt19937_64 random(core::random_seed());
  std::vector<ShopOffer> offers;
  offers.reserve(10);
  for (int rarity = 0; rarity < static_cast<int>(core::shop_rarity_count); ++rarity) {
    const auto r_idx = static_cast<std::size_t>(rarity);
    const auto count = sqlite3_column_int(settings.value, rarity);
    if (count <= 0) continue;
    std::vector<std::uint32_t> candidates;
    for (const auto& [type, petal] : rules) {
      if (petal.prices[r_idx] && petal.random_eligible[r_idx]) candidates.push_back(type);
    }
    if (candidates.empty()) {
      for (const auto& [type, petal] : rules) {
        if (petal.prices[r_idx]) candidates.push_back(type);
      }
    }
    if (candidates.empty()) {
      for (const auto& [type, petal] : rules) {
        (void)petal;
        if (type >= 1) candidates.push_back(type);
      }
    }
    if (candidates.empty()) {
      throw std::runtime_error("Not enough shoppable petals for shop rotation");
    }
    std::shuffle(candidates.begin(), candidates.end(), random);
    for (int slot = 0; slot < count; ++slot) {
      // LOCAL-CHOICE: occasional native discounts. Official discount odds are
      // not exposed by the client: 90% full, 5% -10%, 4% -20%, 1% -50%.
      const auto roll = std::uniform_int_distribution<int>(0, 99)(random);
      const auto discount = static_cast<std::uint8_t>(roll < 90 ? 0 : roll < 95 ? 1 : roll < 99 ? 2 : 3);
      offers.push_back({candidates[static_cast<std::size_t>(slot) % candidates.size()], rarity,
                        discount});
    }
  }
  execute(db, "DELETE FROM shop_offers");
  for (std::size_t slot = 0; slot < offers.size(); ++slot) {
    const auto& offer = offers[slot];
    run(db, "INSERT INTO shop_offers(slot,type,rarity,discount) VALUES(?1,?2,?3,?4)",
        slot, offer.type, offer.rarity, offer.discount);
  }
  run(db,
      "INSERT INTO shop_rotation(id,rotation,refreshed_at) VALUES(1,?1,?2) "
      "ON CONFLICT(id) DO UPDATE SET rotation=excluded.rotation,refreshed_at=excluded.refreshed_at",
      rotation, refreshed_at);
}

ShopState read_shop(sqlite3* db, const std::string& token) {
  ShopState result;
  if (const auto rotation = current_shop_rotation(db)) {
    result.rotation = rotation->rotation;
    result.next_refresh_at = rotation->next_refresh_at;
  }
  Statement locked(db, "SELECT rotation FROM locked_shops WHERE account=?1", token);
  result.locked = locked.step() == SQLITE_ROW;
  if (result.locked) result.rotation = sqlite3_column_int64(locked.value, 0);
  Statement offers(db, result.locked
      ? "SELECT type,rarity,discount FROM locked_shop_offers WHERE account=?1 ORDER BY slot"
      : "SELECT type,rarity,discount FROM shop_offers ORDER BY slot");
  if (result.locked) offers.bind(1, token);
  while (offers.step() == SQLITE_ROW) {
    result.offers.push_back({static_cast<std::uint32_t>(sqlite3_column_int64(offers.value, 0)),
                            sqlite3_column_int(offers.value, 1),
                            static_cast<std::uint8_t>(sqlite3_column_int(offers.value, 2))});
  }
  return result;
}
}  // namespace
std::vector<EquipmentEntry> Guests::equipment(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    std::vector<EquipmentEntry> result;
    if (const auto* account = memory_->find(token)) {
      for (const auto& [slot, item] : account->equipment) result.push_back(item);
    }
    return result;
  }
  return read_equipment(db_, token);
}

std::uint32_t Guests::equipment_slots(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->slots() : 5;
  }
  return read_equipment_slots(db_, token);
}

bool Guests::settle_equipment_slots(const std::string& token) {
  if (memory_) return false;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  const auto before = read_equipment_slots(db_, token);
  const auto after = core::talent_effects(read_talents(db_, token)).slots;
  if (before == after) {
    return false;
  }
  remap_equipment(db_, token, before, after, InventoryCheck::already_owned);
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", token);
  transaction.commit();
  return true;
}

EconomyResult Guests::consume_equipped(const std::string& token, const std::string& key,
                                       const EquipmentEntry& item, bool allow_slot_fallback) {
  if (memory_) {
    std::lock_guard lock(mutex_);
    return memory_->consume(token, key, item, *operations_);
  }
  if (!bounded_text(key, limits::operation_key_bytes)) {
    return rejected("invalid-operation");
  }
  const auto fingerprint = "consume/1" + equipment_fingerprint(item);
  auto admission = background_write_access();
  std::lock_guard lock(mutex_);
  // Simulation callbacks run on a connection with busy_timeout=0; wait briefly
  // if a WAL checkpoint or external reader/writer holds SQLite transiently.
  struct BusyTimeoutGuard {
    sqlite3* db;
    bool restore_zero;
    explicit BusyTimeoutGuard(sqlite3* handle, bool zero) : db(handle), restore_zero(zero) {
      if (db && restore_zero) sqlite3_busy_timeout(db, 250);
    }
    ~BusyTimeoutGuard() {
      if (db && restore_zero) sqlite3_busy_timeout(db, 0);
    }
  } busy_guard(db_, nonblocking_writes_ || !checkpointer_);
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) {
    return *replay;
  }
  run(db_, "DELETE FROM equipment WHERE account=?1 AND slot=?2 AND type=?3 AND rarity=?4",
      token, item.slot, item.type, item.rarity);
  if (sqlite3_changes(db_) != 1) {
    if (!allow_slot_fallback) {
      return rejected("stale-equipment");
    }
    // Same-tick loadout swaps or Soul Splitter sibling deaths may no longer
    // match the exact DB slot row; clear any matching equipped slot if present,
    // and still require an owned inventory copy below.
    run(db_,
        "DELETE FROM equipment WHERE rowid=(SELECT rowid FROM equipment "
        "WHERE account=?1 AND type=?2 AND rarity=?3 ORDER BY slot LIMIT 1)",
        token, item.type, item.rarity);
  }
  run(db_, "UPDATE inventory SET count=count-1 "
           "WHERE account=?1 AND type=?2 AND rarity=?3 AND count>0",
      token, item.type, item.rarity);
  if (sqlite3_changes(db_) != 1) {
    return rejected("item-not-available");
  }
  EconomyResult result;
  result.success = true;
  result.consumed = 1;
  return write.commit(result);
}

core::TalentSet Guests::talents(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  return read_talents(db_, token);
}

EconomyResult Guests::change_talents(const std::string& token, const std::string& key,
                                     std::optional<std::uint32_t> talent, bool unlock,
                                     std::uint32_t minimum_slots) {
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) ||
      minimum_slots > limits::maximum_active_loadout_slots ||
      (talent && !core::talent_definition(*talent))) {
    return rejected("invalid-talent");
  }
  const auto fingerprint =
      talent ? "talent/1:" + std::to_string(*talent) + (unlock ? ":unlock" : ":refund")
             : "talent/1:reset";
  std::lock_guard lock(mutex_);
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) {
    return *replay;
  }
  auto after = read_talents(db_, token);
  const auto old_slots = read_equipment_slots(db_, token);
  Statement profile(db_, "SELECT experience FROM profiles WHERE account=?1", token);
  if (profile.step() != SQLITE_ROW) {
    return rejected("unknown-account");
  }
  if (!talent) {
    after.clear();
  } else if (unlock) {
    const auto* definition = core::talent_definition(*talent);
    for (const auto dependency : definition->deps) {
      if (!after.contains(dependency)) {
        return rejected("talent-prerequisite");
      }
    }
    after.insert(*talent);
    const auto level = progression().level(sqlite3_column_int64(profile.value, 0));
    if (!within_talent_budget(after, level)) {
      return rejected("insufficient-talent-points");
    }
  } else {
    after.erase(*talent);
    bool removed;
    do {
      removed = false;
      for (const auto& definition : core::talent_definitions()) {
        if (after.contains(definition.id) &&
            std::any_of(definition.deps.begin(), definition.deps.end(),
                        [&](auto dependency) { return !after.contains(dependency); })) {
          after.erase(definition.id);
          removed = true;
        }
      }
    } while (removed);
  }
  run(db_, "DELETE FROM talents WHERE account=?1", token);
  for (const auto id : after) {
    run(db_, "INSERT INTO talents(account,id) VALUES(?1,?2)", token, id);
  }
  const auto new_slots = std::max<std::size_t>(minimum_slots, core::talent_effects(after).slots);
  if (new_slots != old_slots) {
    remap_equipment(db_, token, old_slots, new_slots, InventoryCheck::already_owned);
  }
  return write.commit_success();
}

namespace {
std::string encode_talent_set(const core::TalentSet& talents) {
  std::string out;
  bool first = true;
  for (const auto id : talents) {
    if (!first) out += ',';
    first = false;
    out += std::to_string(id);
  }
  return out;
}

std::optional<core::TalentSet> decode_talent_set(std::string_view text) {
  core::TalentSet result;
  if (text.empty()) return result;
  std::size_t pos = 0;
  while (pos < text.size()) {
    const auto comma = text.find(',', pos);
    const auto part =
        comma == std::string_view::npos ? text.substr(pos) : text.substr(pos, comma - pos);
    if (part.empty()) return std::nullopt;
    std::uint64_t value{};
    for (const char ch : part) {
      if (ch < '0' || ch > '9') return std::nullopt;
      value = value * 10 + static_cast<std::uint64_t>(ch - '0');
      if (value > std::numeric_limits<std::uint32_t>::max()) return std::nullopt;
    }
    const auto id = static_cast<std::uint32_t>(value);
    if (!core::talent_definition(id)) return std::nullopt;
    result.insert(id);
    if (comma == std::string_view::npos) break;
    pos = comma + 1;
  }
  return result;
}

bool valid_talent_dependencies(const core::TalentSet& talents) {
  for (const auto id : talents) {
    const auto* def = core::talent_definition(id);
    if (!def) return false;
    for (const auto dep : def->deps) {
      if (!talents.contains(dep)) return false;
    }
  }
  return true;
}

PlayerUiPreferences read_ui_preferences(sqlite3* db, const std::string& token) {
  PlayerUiPreferences result;
  Statement query(
      db,
      "SELECT auto_switch_talents,hide_low_rarity_drops,active_talent_preset "
      "FROM player_ui_preferences WHERE account=?1",
      token);
  if (query.step() == SQLITE_ROW) {
    result.auto_switch_talents = sqlite3_column_int(query.value, 0) != 0;
    result.hide_low_rarity_drops = sqlite3_column_int(query.value, 1) != 0;
    result.active_talent_preset = sqlite3_column_int(query.value, 2);
  }
  return result;
}

void write_active_talent_preset(sqlite3* db, const std::string& token, int slot) {
  run(db,
      "INSERT INTO player_ui_preferences(account,active_talent_preset) VALUES(?1,?2) "
      "ON CONFLICT(account) DO UPDATE SET active_talent_preset=excluded.active_talent_preset",
      token, slot);
}
}  // namespace

PlayerUiPreferences Guests::ui_preferences(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  return read_ui_preferences(db_, token);
}

bool Guests::save_ui_preferences(const std::string& token,
                                 const PlayerUiPreferences& preferences) {
  if (memory_) return false;
  constexpr int kMaxTalentPresetSlots = 20;
  if (preferences.active_talent_preset < -1 ||
      preferences.active_talent_preset >= kMaxTalentPresetSlots) {
    return false;
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!has_profile(db_, token)) return false;
  run(db_,
      "INSERT INTO player_ui_preferences(account,auto_switch_talents,hide_low_rarity_drops,"
      "active_talent_preset) VALUES(?1,?2,?3,?4) "
      "ON CONFLICT(account) DO UPDATE SET "
      "auto_switch_talents=excluded.auto_switch_talents,"
      "hide_low_rarity_drops=excluded.hide_low_rarity_drops,"
      "active_talent_preset=excluded.active_talent_preset",
      token, preferences.auto_switch_talents ? 1 : 0, preferences.hide_low_rarity_drops ? 1 : 0,
      preferences.active_talent_preset);
  transaction.commit();
  return true;
}

std::vector<TalentPreset> Guests::talent_presets(const std::string& token) const {
  std::vector<TalentPreset> result;
  if (memory_) return result;
  constexpr std::uint32_t kMaxTalentPresetSlots = 20;
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT slot,talents FROM talent_presets WHERE account=?1 ORDER BY slot",
                  token);
  while (query.step() == SQLITE_ROW) {
    const auto slot = static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0));
    const auto parsed = decode_talent_set(column_text(query.value, 1));
    if (slot < kMaxTalentPresetSlots && parsed) {
      result.push_back({slot, *parsed});
    }
  }
  return result;
}

bool Guests::save_talent_preset(const std::string& token, std::uint32_t slot,
                                std::optional<core::TalentSet> explicit_talents, bool set_active) {
  constexpr std::uint32_t kMaxTalentPresetSlots = 20;
  if (memory_ || slot >= kMaxTalentPresetSlots) return false;
  if (explicit_talents && !valid_talent_dependencies(*explicit_talents)) return false;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!has_profile(db_, token)) return false;
  const auto snapshot = explicit_talents ? *explicit_talents : read_talents(db_, token);
  if (!valid_talent_dependencies(snapshot)) return false;
  run(db_,
      "INSERT INTO talent_presets(account,slot,talents) VALUES(?1,?2,?3) "
      "ON CONFLICT(account,slot) DO UPDATE SET talents=excluded.talents",
      token, slot, encode_talent_set(snapshot));
  if (set_active) {
    write_active_talent_preset(db_, token, static_cast<int>(slot));
  }
  transaction.commit();
  return true;
}

bool Guests::delete_talent_preset(const std::string& token, std::uint32_t slot) {
  constexpr std::uint32_t kMaxTalentPresetSlots = 20;
  if (memory_ || slot >= kMaxTalentPresetSlots) return false;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!has_profile(db_, token)) return false;
  run(db_, "DELETE FROM talent_presets WHERE account=?1 AND slot=?2", token, slot);
  const auto prefs = read_ui_preferences(db_, token);
  if (prefs.active_talent_preset == static_cast<int>(slot)) {
    write_active_talent_preset(db_, token, -1);
  }
  transaction.commit();
  return true;
}

EconomyResult Guests::apply_talent_preset(const std::string& token, std::uint32_t slot,
                                          std::uint32_t minimum_slots) {
  constexpr std::uint32_t kMaxTalentPresetSlots = 20;
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  if (slot >= kMaxTalentPresetSlots ||
      minimum_slots > limits::maximum_active_loadout_slots) {
    return rejected("invalid-talent-preset");
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  Statement profile(db_, "SELECT experience FROM profiles WHERE account=?1", token);
  if (profile.step() != SQLITE_ROW) {
    return rejected("unknown-account");
  }
  const auto level = progression().level(sqlite3_column_int64(profile.value, 0));
  Statement query(db_, "SELECT talents FROM talent_presets WHERE account=?1 AND slot=?2", token,
                  slot);
  if (query.step() != SQLITE_ROW) {
    return rejected("preset-not-found");
  }
  const auto parsed = decode_talent_set(column_text(query.value, 0));
  if (!parsed || !valid_talent_dependencies(*parsed)) {
    return rejected("invalid-talent-preset");
  }
  if (!within_talent_budget(*parsed, level)) {
    return rejected("insufficient-talent-points");
  }
  const auto old_slots = read_equipment_slots(db_, token);
  run(db_, "DELETE FROM talents WHERE account=?1", token);
  for (const auto id : *parsed) {
    run(db_, "INSERT INTO talents(account,id) VALUES(?1,?2)", token, id);
  }
  const auto new_slots = std::max<std::size_t>(minimum_slots, core::talent_effects(*parsed).slots);
  if (new_slots != old_slots) {
    remap_equipment(db_, token, old_slots, new_slots, InventoryCheck::already_owned);
  }
  write_active_talent_preset(db_, token, static_cast<int>(slot));
  run(db_,
      "UPDATE profiles SET version=version+1 WHERE account=?1 "
      "AND version<9223372036854775807",
      token);
  if (sqlite3_changes(db_) != 1) {
    throw std::runtime_error("Economy profile version exhausted");
  }
  Statement version(db_, "SELECT version FROM profiles WHERE account=?1", token);
  version.step();
  EconomyResult result;
  result.committed = true;
  result.success = true;
  result.version = static_cast<std::uint64_t>(sqlite3_column_int64(version.value, 0));
  transaction.commit();
  return result;
}

std::vector<std::optional<core::TalentSet>> Guests::split_talents(
    const std::string& token) const {
  std::vector<std::optional<core::TalentSet>> result;
  if (memory_) return result;
  constexpr std::uint32_t kMaxSplitParts = 3;
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT part,talents FROM player_split_talents WHERE account=?1 ORDER BY part",
                  token);
  while (query.step() == SQLITE_ROW) {
    const auto part = static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0));
    const auto parsed = decode_talent_set(column_text(query.value, 1));
    if (part > 0 && part < kMaxSplitParts && parsed && valid_talent_dependencies(*parsed)) {
      if (result.size() <= part) result.resize(part + 1);
      result[part] = *parsed;
    }
  }
  return result;
}

bool Guests::save_split_talents(const std::string& token, std::uint32_t part,
                                const core::TalentSet& talents) {
  constexpr std::uint32_t kMaxSplitParts = 3;
  if (memory_ || part == 0 || part >= kMaxSplitParts) return false;
  if (!valid_talent_dependencies(talents)) return false;
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!has_profile(db_, token)) return false;
  run(db_,
      "INSERT INTO player_split_talents(account,part,talents) VALUES(?1,?2,?3) "
      "ON CONFLICT(account,part) DO UPDATE SET talents=excluded.talents",
      token, part, encode_talent_set(talents));
  transaction.commit();
  return true;
}

EconomyResult Guests::change_equipment(const std::string& token, const std::string& key,
                                       std::uint32_t operation,
                                       const std::vector<EquipmentEntry>& items,
                                       std::optional<std::uint32_t> loadout_index,
                                       std::span<const std::size_t> locked_slots) {
  if (memory_) {
    std::lock_guard lock(mutex_);
    return memory_->change_equipment(token, key, operation, items, loadout_index, locked_slots,
                                     *operations_);
  }
  if (!bounded_text(key, limits::operation_key_bytes) || items.empty() ||
      items.size() > limits::maximum_inventory_slots ||
      (loadout_index &&
       (operation != equipment_operation::select_loadout ||
        *loadout_index >= limits::maximum_inventory_slots))) {
    return rejected("invalid-equipment");
  }
  std::string fingerprint = "equipment/1:" + std::to_string(operation);
  if (loadout_index) {
    fingerprint += ":loadout=" + std::to_string(*loadout_index);
  }
  for (const auto& item : items) {
    if (item.slot >= limits::maximum_inventory_slots ||
        item.type > limits::maximum_petal_type || item.rarity < 0 ||
        item.rarity > limits::maximum_rarity) {
      return rejected("invalid-equipment");
    }
    fingerprint += equipment_fingerprint(item);
  }
  std::lock_guard lock(mutex_);
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) {
    return *replay;
  }
  const auto slots = read_equipment_slots(db_, token);
  for (const auto& item : items) {
    if (item.slot >= 2 * slots) {
      return rejected("invalid-equipment");
    }
  }
  auto before = read_equipment(db_, token);
  std::map<std::uint32_t, EquipmentEntry> after;
  for (const auto& item : before) {
    after[item.slot] = item;
  }
  std::vector<EquipmentEntry> locked_items;
  locked_items.reserve(locked_slots.size());
  for (const auto locked_slot : locked_slots) {
    if (locked_slot >= slots || !after.contains(static_cast<std::uint32_t>(locked_slot))) {
      return rejected("bandage-locked");
    }
    const auto& entry = after.at(static_cast<std::uint32_t>(locked_slot));
    locked_items.push_back(entry);
    if (!loadout_index && std::ranges::any_of(items, [&](const auto& item) {
          return item.slot == locked_slot;
        })) {
      return rejected(entry.type == 103 ? "bandage-locked" : "petal-locked");
    }
  }
  const auto matches = [&](const EquipmentEntry& expected) {
    const auto found = after.find(expected.slot);
    return found == after.end() ? expected.type == 0 : found->second == expected;
  };
  const auto set = [&](const EquipmentEntry& item) {
    if (item.type) {
      after[item.slot] = item;
    } else {
      after.erase(item.slot);
    }
  };
  if ((operation == equipment_operation::equip_from_inventory ||
       operation == equipment_operation::assign_secondary) &&
      items.size() == 1) {
    set(items[0]);
  } else if (operation == equipment_operation::unequip_to_inventory && items.size() == 1 &&
             matches(items[0])) {
    after.erase(items[0].slot);
  } else if (operation == equipment_operation::swap && items.size() == 2 &&
             items[0].slot != items[1].slot && matches(items[0]) && matches(items[1])) {
    set({items[0].slot, items[1].type, items[1].rarity});
    set({items[1].slot, items[0].type, items[0].rarity});
  } else if (operation == equipment_operation::select_loadout) {
    after.clear();
    // Reserve every locked copy (Bandage / Unique Corruption) before applying a preset.
    std::map<std::pair<std::uint32_t, int>, std::int64_t> spare_by_item;
    for (const auto& entry : locked_items) {
      set(entry);
      const auto key_pair = std::pair{entry.type, entry.rarity};
      auto [it, inserted] = spare_by_item.emplace(key_pair, 0);
      if (inserted) {
        it->second = usable_owned(db_, token, entry.type, entry.rarity);
      }
      --it->second;
    }
    for (const auto& item : items) {
      if (std::ranges::any_of(locked_items, [&](const auto& entry) {
            return entry.slot == item.slot;
          })) {
        continue;
      }
      if (const auto found = spare_by_item.find({item.type, item.rarity});
          found != spare_by_item.end()) {
        if (found->second <= 0) continue;
        --found->second;
      }
      set(item);
    }
  } else {
    return rejected("stale-equipment");
  }
  std::map<std::pair<std::uint32_t, int>, std::int64_t> used;
  for (const auto& [slot, item] : after) {
    if (++used[{item.type, item.rarity}] > usable_owned(db_, token, item.type, item.rarity)) {
      return rejected("item-not-available");
    }
  }
  run(db_, "DELETE FROM equipment WHERE account=?1", token);
  for (const auto& [slot, item] : after) {
    insert_equipment(db_, token, slot, item.type, item.rarity);
  }
  if (loadout_index) {
    run(db_,
        "INSERT INTO player_settings(account,selected_loadout) VALUES(?1,?2) "
        "ON CONFLICT(account) DO UPDATE SET selected_loadout=excluded.selected_loadout",
        token, *loadout_index);
  }
  EconomyResult result;
  result.success = true;
  return write.commit(result, true);
}

PlayerSettings Guests::settings(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->settings : PlayerSettings{};
  }
  PlayerSettings result;
  Statement settings(db_,
                     "SELECT auto_save,selected_loadout,auto_activate_bonus "
                     "FROM player_settings WHERE account=?1",
                     token);
  if (settings.step() == SQLITE_ROW) {
    result.auto_save = sqlite3_column_int(settings.value, 0) != 0;
    if (sqlite3_column_type(settings.value, 1) != SQLITE_NULL) {
      result.selected_loadout = static_cast<std::uint32_t>(sqlite3_column_int(settings.value, 1));
    }
    result.auto_activate_bonus = sqlite3_column_int(settings.value, 2) != 0;
  }
  Statement loadouts(db_,
                     "SELECT loadout_index,zoom FROM saved_loadouts "
                     "WHERE account=?1 ORDER BY loadout_index",
                     token);
  while (loadouts.step() == SQLITE_ROW) {
    SavedLoadout loadout;
    loadout.index = static_cast<std::uint32_t>(sqlite3_column_int(loadouts.value, 0));
    loadout.zoom = static_cast<float>(sqlite3_column_double(loadouts.value, 1));
    Statement items(db_,
                    "SELECT slot,type,rarity FROM saved_loadout_equipment "
                    "WHERE account=?1 AND loadout_index=?2 ORDER BY slot",
                    token, loadout.index);
    while (items.step() == SQLITE_ROW) {
      loadout.equipment.push_back({static_cast<std::uint32_t>(sqlite3_column_int(items.value, 0)),
                                   static_cast<std::uint32_t>(sqlite3_column_int(items.value, 1)),
                                   sqlite3_column_int(items.value, 2)});
    }
    result.loadouts.push_back(std::move(loadout));
  }
  Statement fields(db_, "SELECT tag,value FROM player_setting_fields WHERE account=?1 ORDER BY tag",
                   token);
  while (fields.step() == SQLITE_ROW) {
    const auto tag = static_cast<std::uint32_t>(sqlite3_column_int(fields.value, 0));
    const auto size = sqlite3_column_bytes(fields.value, 1);
    const auto* bytes = static_cast<const std::uint8_t*>(sqlite3_column_blob(fields.value, 1));
    auto& field = result.extra_fields[tag];
    if (size > 0) {
      field.assign(bytes, bytes + size);
    }
    if (tag == 3 && field.size() == 1) {
      result.equip_drops = (field[0] & 1) != 0;
    }
    if (tag == 11 && field.size() == 1) {
      result.hide_other_petals = (field[0] & 1) != 0;
    }
  }
  return result;
}

bool Bonus::available(double now) const {
  return std::isfinite(now) && now >= 0 && (!activated_at || now >= *activated_at + cooldown);
}

std::uint32_t Bonus::multiplier(double now) const {
  if (!activated_at || !std::isfinite(now) || now < *activated_at ||
      now >= *activated_at + duration) {
    return 1;
  }
  return streak != 0 && streak % 7 == 0 ? 3 : 2;
}

Bonus Guests::bonus(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  return read_bonus(db_, token);
}

std::map<std::string, std::uint32_t> Guests::active_bonuses(double now) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  // Each activation invalidates all connections to this save. Include future
  // activations for manual clocks and re-evaluate expiry at the tick boundary.
  const auto revision = operations_->bonus_revision.load();
  if (bonus_read_time_ < 0 || now < bonus_read_time_ || revision != bonus_revision_) {
    std::map<std::string, Bonus> bonuses;
    Statement query(db_, "SELECT account,activated_at,streak FROM account_bonus "
                         "WHERE activated_at>?1", now - Bonus::duration);
    while (query.step() == SQLITE_ROW) {
      bonuses.emplace(column_text(query.value, 0),
                      Bonus{sqlite3_column_double(query.value, 1),
                            static_cast<std::uint32_t>(sqlite3_column_int(query.value, 2))});
    }
    recent_bonuses_ = std::move(bonuses);
    bonus_revision_ = revision;
  }
  bonus_read_time_ = now;
  std::map<std::string, std::uint32_t> result;
  for (const auto& [identity, bonus] : recent_bonuses_) {
    const auto multiplier = bonus.multiplier(now);
    if (multiplier > 1) result.emplace(identity, multiplier);
  }
  return result;
}

std::uint32_t Guests::stars(const std::string& token) const {
  if (memory_) return 0;
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT stars FROM profiles WHERE account=?1", token);
  return query.step() == SQLITE_ROW
             ? static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 0)) : 0;
}

std::uint32_t shop_price(const ShopOffer& offer, const core::ShopRules& rules) {
  if (offer.rarity < 0 || offer.rarity > limits::maximum_rarity ||
      !limits::is_valid_shop_discount(offer.discount)) {
    return 0;
  }
  const auto petal = rules.find(offer.type);
  if (petal == rules.end()) return 0;
  const auto base = static_cast<std::uint64_t>(
      petal->second.prices[static_cast<std::size_t>(offer.rarity)]);
  if (base == 0) return 0;
  const auto pct = static_cast<std::uint64_t>(limits::shop_discount_percent(offer.discount));
  if (pct == 0) return static_cast<std::uint32_t>(base);
  const auto discounted = base * (100ULL - pct) / 100ULL;
  return static_cast<std::uint32_t>(discounted > 0 ? discounted : 1ULL);
}

ShopState Guests::shop(const std::string& token, const core::ShopRules& rules, double now) {
  if (memory_) return {};
  if (!std::isfinite(now) || now < 0 || now >= limits::maximum_npc_time) {
    throw std::invalid_argument("Invalid shop clock");
  }
  std::lock_guard lock(mutex_);
  const auto rotation = current_shop_rotation(db_);
  if (!rotation || now >= rotation->next_refresh_at) {
    try {
      Transaction write(db_);
      ensure_shop(db_, rules, now);
      write.commit();
    } catch (const WriterBusy&) {
      // Continue projecting the committed offers until the next refresh.
      // Purchases always revalidate the rotation in their write transaction.
      if (!rotation || !nonblocking_writes_) throw;
    }
  }
  Transaction snapshot(db_, Transaction::Mode::read);
  auto result = read_shop(db_, token);
  snapshot.commit();
  return result;
}

AdminResult Guests::admin_refresh_shop(const std::string& actor, const core::ShopRules& rules,
                                       double now) {
  if (memory_) {
    return {false, "unavailable-in-rift"};
  }
  if (!std::isfinite(now) || now < 0 || now >= limits::maximum_npc_time) {
    return {false, "invalid-shop-clock"};
  }
  std::lock_guard lock(mutex_);
  Transaction write(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  ensure_shop(db_, rules, now, true);
  run(db_,
      "INSERT INTO admin_audit_logs(actor,actor_name,action,summary,target_name) "
      "SELECT ?1,COALESCE(name,''),'shop_refresh','立即刷新商店','商店' "
      "FROM profiles WHERE account=?1",
      actor);
  const auto audit_id = sqlite3_last_insert_rowid(db_);
  write.commit();
  return {true, {}, audit_id};
}

AdminResult Guests::admin_set_shop_offers(const std::string& actor,
                                          const std::vector<ShopOffer>& offers,
                                          const core::ShopRules& rules, double now,
                                          bool reset_timer) {
  if (memory_) {
    return {false, "unavailable-in-rift"};
  }
  if (!std::isfinite(now) || now < 0 || now >= limits::maximum_npc_time) {
    return {false, "invalid-shop-clock"};
  }
  if (offers.size() != 10) {
    return {false, "invalid-shop-offers"};
  }
  for (const auto& offer : offers) {
    if (offer.rarity < 0 || offer.rarity > limits::maximum_rarity ||
        !limits::is_valid_shop_discount(offer.discount) || shop_price(offer, rules) == 0) {
      return {false, "invalid-shop-offers"};
    }
  }
  std::lock_guard lock(mutex_);
  Transaction write(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  Statement settings(db_, "SELECT shop_refresh_seconds FROM world_settings WHERE id=1");
  if (settings.step() != SQLITE_ROW) {
    throw std::runtime_error("Missing shop settings");
  }
  const auto seconds = std::max<std::int64_t>(1, sqlite3_column_int64(settings.value, 0));
  const auto previous = current_shop_rotation(db_);
  std::int64_t rotation = std::max<std::int64_t>(1, static_cast<std::int64_t>(now) / seconds);
  double refreshed_at = now;
  if (previous) {
    rotation = previous->rotation + 1;
    refreshed_at = (reset_timer || now >= previous->next_refresh_at) ? now : previous->refreshed_at;
  }
  execute(db_, "DELETE FROM shop_offers");
  for (std::size_t slot = 0; slot < offers.size(); ++slot) {
    const auto& offer = offers[slot];
    run(db_, "INSERT INTO shop_offers(slot,type,rarity,discount) VALUES(?1,?2,?3,?4)",
        slot, offer.type, offer.rarity, offer.discount);
  }
  run(db_,
      "INSERT INTO shop_rotation(id,rotation,refreshed_at) VALUES(1,?1,?2) "
      "ON CONFLICT(id) DO UPDATE SET rotation=excluded.rotation,refreshed_at=excluded.refreshed_at",
      rotation, refreshed_at);
  run(db_,
      "INSERT INTO admin_audit_logs(actor,actor_name,action,summary,target_name) "
      "SELECT ?1,COALESCE(name,''),'shop_edit',?2,'商店' "
      "FROM profiles WHERE account=?1",
      actor, reset_timer ? "实时修改商店在售商品并重置刷新倒计时" : "实时修改商店在售商品");
  const auto audit_id = sqlite3_last_insert_rowid(db_);
  write.commit();
  return {true, {}, audit_id};
}

namespace {
std::string locked_shop_signature(std::int64_t rotation, const std::vector<ShopOffer>& offers) {
  std::string out = std::to_string(rotation) + "|";
  for (std::size_t i = 0; i < offers.size(); ++i) {
    if (i) out += ',';
    out += std::to_string(offers[i].type) + ':' + std::to_string(offers[i].rarity) + ':' +
           std::to_string(static_cast<unsigned>(offers[i].discount));
  }
  return out;
}

struct AccountLockedShopRow {
  std::string account;
  std::string name;
  std::int64_t rotation{};
  std::vector<ShopOffer> offers;
};

std::vector<AccountLockedShopRow> load_all_locked_shops(sqlite3* db) {
  std::vector<AccountLockedShopRow> rows;
  Statement query(
      db,
      "SELECT l.account,l.rotation,COALESCE(p.name,''),o.slot,o.type,o.rarity,o.discount "
      "FROM locked_shops l "
      "LEFT JOIN profiles p ON p.account=l.account "
      "JOIN locked_shop_offers o ON o.account=l.account "
      "ORDER BY l.account,o.slot");
  while (query.step() == SQLITE_ROW) {
    const auto account = column_text(query.value, 0);
    const auto rotation = sqlite3_column_int64(query.value, 1);
    const auto name = column_text(query.value, 2);
    const auto type = static_cast<std::uint32_t>(sqlite3_column_int(query.value, 4));
    const auto rarity = sqlite3_column_int(query.value, 5);
    const auto discount = static_cast<std::uint8_t>(sqlite3_column_int(query.value, 6));
    if (rows.empty() || rows.back().account != account) {
      AccountLockedShopRow entry;
      entry.account = account;
      entry.name = name;
      entry.rotation = rotation;
      entry.offers.reserve(10);
      rows.push_back(std::move(entry));
    }
    rows.back().offers.push_back({type, rarity, discount});
  }
  return rows;
}
}  // namespace

std::vector<LockedShopGroup> Guests::admin_locked_shop_groups() const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  const auto rows = load_all_locked_shops(db_);
  std::map<std::string, LockedShopGroup> by_sig;
  for (const auto& row : rows) {
    if (row.offers.empty()) continue;
    const auto sig = locked_shop_signature(row.rotation, row.offers);
    auto [it, inserted] = by_sig.try_emplace(sig);
    auto& group = it->second;
    if (inserted) {
      group.signature = sig;
      group.rotation = row.rotation;
      group.offers = row.offers;
      for (const auto& offer : row.offers) {
        if (limits::shop_discount_percent(offer.discount) >= 50) ++group.half_off_count;
      }
    }
    ++group.account_count;
    if (group.sample_names.size() < 30) {
      group.sample_names.push_back(row.name.empty() ? public_account_id(row.account) : row.name);
      group.sample_ids.push_back(public_account_id(row.account));
    }
  }
  std::vector<LockedShopGroup> out;
  out.reserve(by_sig.size());
  for (auto& [sig, group] : by_sig) {
    (void)sig;
    out.push_back(std::move(group));
  }
  std::sort(out.begin(), out.end(), [](const LockedShopGroup& a, const LockedShopGroup& b) {
    if (a.account_count != b.account_count) return a.account_count > b.account_count;
    if (a.rotation != b.rotation) return a.rotation > b.rotation;
    return a.signature < b.signature;
  });
  return out;
}

ShopUnlockResult Guests::admin_unlock_locked_shops(const std::string& actor,
                                                   const std::vector<std::string>& signatures,
                                                   const std::string& note) {
  if (memory_) return {false, "unavailable-in-rift"};
  if (signatures.empty() || signatures.size() > 500) {
    return {false, "invalid-request"};
  }
  std::set<std::string> wanted(signatures.begin(), signatures.end());
  std::lock_guard lock(mutex_);
  Transaction write(db_);
  if (!administrator(db_, actor)) {
    return {false, "admin-required"};
  }
  const auto rows = load_all_locked_shops(db_);
  struct MatchedGroup {
    std::int64_t rotation{};
    std::vector<ShopOffer> offers;
    std::vector<std::string> accounts;
  };
  std::map<std::string, MatchedGroup> matched;
  for (const auto& row : rows) {
    if (row.offers.empty()) continue;
    const auto sig = locked_shop_signature(row.rotation, row.offers);
    if (!wanted.contains(sig)) continue;
    auto& group = matched[sig];
    if (group.offers.empty()) {
      group.rotation = row.rotation;
      group.offers = row.offers;
    }
    group.accounts.push_back(row.account);
  }
  if (matched.empty()) {
    return {false, "empty-update"};
  }
  ShopUnlockResult result;
  result.matched_groups = matched.size();
  std::string undo_payload = "{\"kind\":\"locked_shop_restore\",\"groups\":[";
  bool first_group = true;
  for (const auto& [sig, group] : matched) {
    (void)sig;
    if (!first_group) undo_payload += ',';
    first_group = false;
    undo_payload += "{\"r\":" + std::to_string(group.rotation) + ",\"o\":[";
    for (std::size_t i = 0; i < group.offers.size(); ++i) {
      if (i) undo_payload += ',';
      undo_payload += '[' + std::to_string(group.offers[i].type) + ',' +
                      std::to_string(group.offers[i].rarity) + ',' +
                      std::to_string(static_cast<unsigned>(group.offers[i].discount)) + ']';
    }
    undo_payload += "],\"a\":[";
    for (std::size_t i = 0; i < group.accounts.size(); ++i) {
      if (i) undo_payload += ',';
      undo_payload += core::quote_json(group.accounts[i]);
      run(db_, "DELETE FROM locked_shops WHERE account=?1", group.accounts[i]);
      run(db_,
          "UPDATE profiles SET version=CASE WHEN version<9223372036854775807 THEN version+1 "
          "ELSE version END WHERE account=?1",
          group.accounts[i]);
      result.affected_tokens.push_back(group.accounts[i]);
      ++result.unlocked_accounts;
    }
    undo_payload += "]}";
  }
  undo_payload += "]}";
  std::string summary = "精准解锁锁定商店（" + std::to_string(result.matched_groups) + " 个排版，" +
                        std::to_string(result.unlocked_accounts) + " 人）";
  if (!note.empty()) summary += " · " + note;
  run(db_,
      "INSERT INTO admin_audit_logs(actor,actor_name,action,summary,target_name,undoable,"
      "undo_payload) SELECT ?1,COALESCE(name,''),'shop_unlock',?2,'商店',1,?3 "
      "FROM profiles WHERE account=?1",
      actor, summary, undo_payload);
  result.audit_id = sqlite3_last_insert_rowid(db_);
  write.commit();
  result.committed = true;
  return result;
}

EconomyResult Guests::lock_shop(const std::string& token, const std::string& key, bool locked,
                                const core::ShopRules& rules, double now) {
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !std::isfinite(now) || now < 0 ||
      now >= limits::maximum_npc_time) {
    return rejected("invalid-shop-lock");
  }
  std::lock_guard lock(mutex_);
  const std::string fingerprint = std::string("shop-lock/1:") + (locked ? "1" : "0");
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return rejected("unknown-account");
  ensure_shop(db_, rules, now);
  if (locked) {
    run(db_, "INSERT INTO locked_shops(account,rotation) "
             "SELECT ?1,rotation FROM shop_rotation WHERE id=1 ON CONFLICT DO NOTHING", token);
    if (sqlite3_changes(db_) != 0) {
      run(db_, "INSERT INTO locked_shop_offers(account,slot,type,rarity,discount) "
               "SELECT ?1,slot,type,rarity,discount FROM shop_offers", token);
    }
  } else {
    run(db_, "DELETE FROM locked_shops WHERE account=?1", token);
  }
  return write.commit_success();
}

EconomyResult Guests::buy_shop_petal(const std::string& token, const std::string& key,
                                     const ShopOffer& offer, const core::ShopRules& rules,
                                     double now) {
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  const auto price = shop_price(offer, rules);
  if (!price || !bounded_text(key, limits::operation_key_bytes) || !std::isfinite(now) ||
      now < 0 || now >= limits::maximum_npc_time) {
    return rejected("invalid-shop-purchase");
  }
  std::lock_guard lock(mutex_);
  const std::string fingerprint = "shop-buy/1:" + std::to_string(offer.type) + ":" +
      std::to_string(offer.rarity) + ":" + std::to_string(offer.discount);
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return rejected("unknown-account");
  ensure_shop(db_, rules, now);
  const auto current = read_shop(db_, token);
  if (std::find(current.offers.begin(), current.offers.end(), offer) == current.offers.end()) {
    return rejected("stale-shop-offer");
  }
  if (rules.at(offer.type).magic) {
    Statement mana(db_, "SELECT 1 FROM inventory WHERE account=?1 AND type=81 AND count>0 LIMIT 1", token);
    if (mana.step() != SQLITE_ROW) return rejected("mana-orb-required");
  }
  const auto owned_count = owned(db_, token, offer.type, offer.rarity);
  if (owned_count >= std::numeric_limits<std::uint32_t>::max() ||
      (offer.rarity == 9 &&
       usable_owned(db_, token, offer.type, 9) >= std::numeric_limits<std::uint32_t>::max())) {
    return rejected("inventory-overflow");
  }
  if (offer.rarity >= 6) {
    capture_profile_snapshot_locked(db_, token, "pre_shop_high", "商店高阶花瓣购买前自动备份",
                                    static_cast<std::int64_t>(now * 1000.0), 120000, false);
  }
  run(db_, "UPDATE profiles SET stars=stars-?2 WHERE account=?1 AND stars>=?2", token, price);
  if (sqlite3_changes(db_) != 1) return rejected("insufficient-stars");
  set_balance(db_, token, offer.type, offer.rarity, owned_count + 1);
  EconomyResult result;
  result.success = true;
  result.produced = 1;
  result.consumed = price;
  return write.commit(result);
}

bool Guests::claim_daily_stars(const std::string& token, double now, std::uint32_t min_level) {
  if (memory_) return false;
  if (!std::isfinite(now) || now < 0 || now >= limits::maximum_npc_time) return false;
  const auto day = static_cast<std::int64_t>(std::floor((now + 8 * 3600) / 86400));
  std::int64_t min_exp = 0;
  if (min_level > 1) {
    const auto idx =
        std::min<std::size_t>(min_level, core::level_experience_thresholds.size()) - 1;
    min_exp = core::level_experience_thresholds[idx];
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  // The conditional write also arbitrates independent SQLite connections. Never
  // move the claim date backwards when the wall clock is corrected.
  run(db_, "UPDATE profiles SET stars=MIN(4294967295,stars+"
           "(SELECT daily_login_stars FROM world_settings WHERE id=1)),"
           "last_stars_day=?2,version=version+(stars<4294967295 AND "
           "(SELECT daily_login_stars FROM world_settings WHERE id=1)>0) WHERE account=?1 "
           "AND last_stars_day<?2 AND experience>=?3 AND version<9223372036854775807",
      token, day, min_exp);
  const bool claimed = sqlite3_changes(db_) == 1;
  transaction.commit();
  return claimed;
}

EconomyResult Guests::activate_bonus(const std::string& token, const std::string& key, double now) {
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !std::isfinite(now) || now < 0) {
    return rejected("invalid-bonus");
  }
  std::lock_guard lock(mutex_);
  const std::string fingerprint = "activate-bonus/1";
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) {
    return *replay;
  }
  if (!has_profile(db_, token)) {
    return rejected("unknown-account");
  }
  const auto previous = read_bonus(db_, token);
  EconomyResult result;
  result.success = previous.available(now);
  if (result.success) {
    const auto streak = previous.activated_at && now < *previous.activated_at + Bonus::streak_expiry
                            ? previous.streak % 7 + 1
                            : 1;
    run(db_,
        "INSERT INTO account_bonus(account,activated_at,streak) VALUES(?1,?2,?3) "
        "ON CONFLICT(account) DO UPDATE SET activated_at=excluded.activated_at,"
        "streak=excluded.streak",
        token, now, streak);
  } else {
    result.error = "bonus-unavailable";
  }
  // Cache rejected activations too: retrying that request after the
  // cooldown must not turn it into a new activation.
  auto committed = write.commit(result);
  if (committed.success) ++operations_->bonus_revision;
  return committed;
}

EconomyResult
Guests::save_settings(const std::string& token, const std::string& key,
                      const std::vector<SavedLoadout>& loadouts, std::optional<bool> auto_save,
                      std::optional<bool> auto_activate_bonus,
                      const std::map<std::uint32_t, std::vector<std::uint8_t>>& extra_fields) {
  if (!bounded_text(key, limits::operation_key_bytes) ||
      loadouts.size() > limits::maximum_inventory_slots ||
      extra_fields.size() > limits::maximum_loadout_fields ||
      (loadouts.empty() && !auto_save && !auto_activate_bonus && extra_fields.empty())) {
    return rejected("invalid-settings");
  }
  auto normalized = loadouts;
  std::sort(normalized.begin(), normalized.end(),
            [](const auto& left, const auto& right) { return left.index < right.index; });
  std::string fingerprint =
      "settings/1:auto=" + (auto_save ? std::to_string(*auto_save) : std::string("unchanged"));
  if (auto_activate_bonus) {
    fingerprint += ":bonus=" + std::to_string(*auto_activate_bonus);
  }
  std::size_t field_bytes{};
  for (const auto& [tag, bytes] : extra_fields) {
    field_bytes += bytes.size();
    if (tag == 0 || tag > limits::maximum_field_tag || tag == 2 ||
        bytes.size() > limits::maximum_field_bytes ||
        field_bytes > limits::maximum_field_batch_bytes ||
        ((tag == 3 || tag == 11) && (bytes.size() != 1 || bytes[0] > 1))) {
      return rejected("invalid-settings");
    }
    fingerprint += ":field=" + std::to_string(tag) + "," + std::to_string(bytes.size());
    for (const auto byte : bytes) {
      fingerprint += "," + std::to_string(byte);
    }
  }
  std::optional<std::uint32_t> previous;
  for (auto& loadout : normalized) {
    if (loadout.index >= limits::maximum_inventory_slots || previous == loadout.index ||
        !std::isfinite(loadout.zoom) || loadout.zoom < 0 ||
        loadout.equipment.size() > limits::maximum_inventory_slots) {
      return rejected("invalid-settings");
    }
    previous = loadout.index;
    std::sort(loadout.equipment.begin(), loadout.equipment.end(),
              [](const auto& left, const auto& right) { return left.slot < right.slot; });
    std::optional<std::uint32_t> previous_slot;
    for (const auto& item : loadout.equipment) {
      if (item.slot >= limits::maximum_inventory_slots || previous_slot == item.slot ||
          item.type > limits::maximum_petal_type || item.rarity < 0 ||
          item.rarity > limits::maximum_rarity) {
        return rejected("invalid-settings");
      }
      previous_slot = item.slot;
    }
    std::erase_if(loadout.equipment, [](const auto& item) { return item.type == 0; });
    fingerprint += ":" + std::to_string(loadout.index) + "," +
                   std::to_string(std::bit_cast<std::uint32_t>(loadout.zoom));
    for (const auto& item : loadout.equipment) {
      fingerprint += equipment_fingerprint(item);
    }
  }
  std::lock_guard lock(mutex_);
  if (memory_) {
    auto* account = memory_->find(token);
    if (!account) return TransientStore::rejected("unknown-account");
    std::lock_guard guard(operations_->mutex);
    if (const auto prior = TransientStore::replay(*operations_, token, key, fingerprint))
      return *prior;
    auto updated = account->settings;
    if (auto_save) updated.auto_save = *auto_save;
    if (auto_activate_bonus) updated.auto_activate_bonus = *auto_activate_bonus;
    for (const auto& [tag, bytes] : extra_fields) updated.extra_fields[tag] = bytes;
    std::size_t bytes{};
    for (const auto& [tag, field] : updated.extra_fields) bytes += field.size();
    if (updated.extra_fields.size() > limits::maximum_loadout_fields ||
        bytes > limits::maximum_field_batch_bytes) return TransientStore::rejected("invalid-settings");
    if (const auto field = updated.extra_fields.find(3); field != updated.extra_fields.end())
      updated.equip_drops = field->second[0] != 0;
    if (const auto field = updated.extra_fields.find(11); field != updated.extra_fields.end())
      updated.hide_other_petals = field->second[0] != 0;
    for (const auto& loadout : normalized) {
      const auto existing = std::ranges::find(updated.loadouts, loadout.index, &SavedLoadout::index);
      if (existing == updated.loadouts.end()) updated.loadouts.push_back(loadout);
      else *existing = loadout;
    }
    std::ranges::sort(updated.loadouts, {}, &SavedLoadout::index);
    account->settings = std::move(updated);
    return TransientStore::commit(*account, *operations_, token, key, fingerprint);
  }
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) {
    return *replay;
  }
  if (!has_profile(db_, token)) {
    return rejected("unknown-account");
  }
  if (auto_save) {
    run(db_,
        "INSERT INTO player_settings(account,auto_save) VALUES(?1,?2) "
        "ON CONFLICT(account) DO UPDATE SET auto_save=excluded.auto_save",
        token, *auto_save);
  }
  if (auto_activate_bonus) {
    run(db_,
        "INSERT INTO player_settings(account,auto_activate_bonus) VALUES(?1,?2) "
        "ON CONFLICT(account) DO UPDATE SET "
        "auto_activate_bonus=excluded.auto_activate_bonus",
        token, *auto_activate_bonus);
  }
  for (const auto& [tag, bytes] : extra_fields) {
    run(db_,
        "INSERT INTO player_setting_fields(account,tag,value) VALUES(?1,?2,?3) "
        "ON CONFLICT(account,tag) DO UPDATE SET value=excluded.value",
        token, tag, bytes);
  }
  if (!extra_fields.empty()) {
    Statement size(db_,
                   "SELECT count(*),coalesce(sum(length(value)),0) "
                   "FROM player_setting_fields WHERE account=?1",
                   token);
    size.step();
    if (sqlite3_column_int(size.value, 0) >
            static_cast<int>(limits::maximum_loadout_fields) ||
        sqlite3_column_int(size.value, 1) >
            static_cast<int>(limits::maximum_field_batch_bytes)) {
      return rejected("invalid-settings");
    }
  }
  for (const auto& loadout : normalized) {
    run(db_,
        "INSERT INTO saved_loadouts(account,loadout_index,zoom) VALUES(?1,?2,?3) "
        "ON CONFLICT(account,loadout_index) DO UPDATE SET zoom=excluded.zoom",
        token, loadout.index, loadout.zoom);
    run(db_, "DELETE FROM saved_loadout_equipment WHERE account=?1 AND loadout_index=?2", token,
        loadout.index);
    for (const auto& item : loadout.equipment) {
      run(db_,
          "INSERT INTO saved_loadout_equipment(account,loadout_index,slot,type,rarity) "
          "VALUES(?1,?2,?3,?4,?5)",
          token, loadout.index, item.slot, item.type, item.rarity);
    }
  }
  return write.commit_success();
}

EconomyResult Guests::craft(const std::string& token, const std::string& key, std::uint32_t type,
                            int rarity, std::uint32_t selected, std::uint32_t observed_count,
                            const std::function<CraftRoll()>& next_roll) {
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  // LOCAL-CHOICE: five-material attempts, client odds table (64%..1%, Super->Eternal 0.1%), 1..4 loss.
  // Official server pity/boost rules remain unknown; this never consumes equipment.
  if (!bounded_text(key, limits::operation_key_bytes) || type == 0 ||
      type > limits::maximum_petal_type || rarity < 0 ||
      rarity > limits::maximum_droppable_rarity ||
      (type == 1 && rarity == 0) || selected < 5 || !next_roll) {
    return rejected("invalid-craft");
  }
  const auto fingerprint = "craft/1:" + std::to_string(type) + ":" + std::to_string(rarity) + ":" +
                           std::to_string(selected) + ":" + std::to_string(observed_count);
  const auto craft_chances = cached_world_settings().value->gameplay_tuning.craft_chances;
  static_assert(std::tuple_size_v<decltype(craft_chances)> == limits::maximum_droppable_rarity + 1);
  std::lock_guard lock(mutex_);
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) {
    return *replay;
  }
  const auto count = owned(db_, token, type, rarity);
  std::int64_t equipped{};
  for (const auto& item : read_equipment(db_, token)) {
    if (item.type == type && item.rarity == rarity) {
      ++equipped;
    }
  }
  if (count - equipped < selected) {
    return rejected("insufficient-materials");
  }
  if (rarity >= 6) {
    capture_profile_snapshot_locked(db_, token, "pre_craft_high",
                                    rarity >= 7 ? "Super→Eternal 合卡前自动备份"
                                                : "Ultra→Super 合卡前自动备份",
                                    0, 120000, false);
  }
  EconomyResult result;
  const auto target = owned(db_, token, type, rarity + 1);
  // Craft-All command 7 selects any count, including nonmultiples of five.
  // Reuse failed attempts' survivors until fewer than five selected copies remain;
  // command 34 reports the aggregate output and loss (e.g. 36 -> 2 outputs, 35 loss).
  // Each attempt draws independently, after the replay and ownership checks.
  // Square (type 4) crafts with a guaranteed 100% success rate across all rarities;
  // Blood Sacrifice (type 108) Super -> Eternal (rarity 7) also crafts at 100%.
  const auto chance = (type == 4 || (type == 108 && rarity == 7))
                          ? 1.0
                          : craft_chances[static_cast<std::size_t>(rarity)];
  while (selected - result.consumed >= 5) {
    const auto roll = next_roll();
    if (!std::isfinite(roll.value) || roll.value < 0 || roll.value >= 1 || roll.failure_loss < 1 ||
        roll.failure_loss > 4) {
      return rejected("invalid-craft");
    }
    if (roll.value < chance) {
      ++result.produced;
      result.consumed += 5;
      if (static_cast<std::uint64_t>(target) + result.produced >
          std::numeric_limits<std::uint32_t>::max()) {
        return rejected("inventory-overflow");
      }
    } else {
      result.consumed += roll.failure_loss;
    }
  }
  result.success = result.produced != 0;
  run(db_,
      "UPDATE inventory SET count=count-?4 "
      "WHERE account=?1 AND type=?2 AND rarity=?3",
      token, type, rarity, result.consumed);
  if (result.produced) {
    run(db_,
        "INSERT INTO inventory(account,type,rarity,count) VALUES(?1,?2,?3,?4) "
        "ON CONFLICT(account,type,rarity) DO UPDATE SET count=count+excluded.count",
        token, type, rarity + 1, result.produced);
  }
  return write.commit(result);
}

EconomyResult Guests::plinko(const std::string& token, const std::string& key, std::uint32_t roll,
                             std::uint32_t type, int rarity,
                             const std::function<std::uint32_t()>& next_path) {
  if (memory_) return TransientStore::rejected("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || type != 75 || rarity < 0 ||
      rarity > limits::maximum_droppable_rarity || !next_path)
    return rejected("invalid-plinko");
  const auto fingerprint = "plinko/1:" + std::to_string(roll) + ":" +
                           std::to_string(type) + ":" + std::to_string(rarity);
  std::lock_guard lock(mutex_);
  EconomyOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return rejected("unknown-account");
  if (free_materials(db_, token, type, rarity) < 1) return rejected("insufficient-materials");
  const auto path = next_path();
  if (path > limits::maximum_plinko_path) return rejected("invalid-plinko-path");
  const auto payout = core::plinko_multiplier(static_cast<std::uint16_t>(path));
  const auto balance = owned(db_, token, type, rarity) - 1 + payout;
  if (balance > std::numeric_limits<std::uint32_t>::max()) return rejected("inventory-overflow");
  set_balance(db_, token, type, rarity, balance);
  EconomyResult result;
  result.success = true;  // A zero-payout bucket is still an accepted roll.
  result.consumed = 1;
  result.produced = payout;
  result.plinko_path = static_cast<std::uint16_t>(path);
  return write.commit(result);
}

NpcStatus Guests::npc_status(const std::string& token, double now) const {
  if (memory_) return {};
  if (!valid_npc_time(now)) return {};
  std::lock_guard lock(mutex_);
  return read_npc_status(db_, token, now);
}

std::vector<ForgeState> Guests::forge_states() const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT type,owner,forged_at,ready_at,forge_count FROM forged_uniques "
                       "ORDER BY type");
  std::vector<ForgeState> result;
  while (query.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0)),
                      column_text(query.value, 1), sqlite3_column_double(query.value, 2),
                      sqlite3_column_double(query.value, 3),
                      static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 4))});
  }
  return result;
}

NpcResult Guests::trade(const std::string& token, const std::string& key, std::uint32_t type,
                        int rarity, double now) {
  if (memory_) return reject_npc("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !valid_npc_time(now) ||
      !core::tradable_petal(type, rarity))
    return reject_npc("invalid-trade");
  const auto fingerprint = "trade/1:" + std::to_string(type) + ":" + std::to_string(rarity);
  std::lock_guard lock(mutex_);
  NpcOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return reject_npc("unknown-account");
  if (read_npc_status(db_, token, now).trade_ready_at > now) return reject_npc("trade-cooldown");
  if (free_materials(db_, token, type, rarity) < 1) return reject_npc("insufficient-materials");
  const auto coins = owned(db_, token, 74, rarity);
  if (!inventory_can_add(db_, token, 74, rarity, 1)) return reject_npc("inventory-overflow");
  set_balance(db_, token, type, rarity, owned(db_, token, type, rarity) - 1);
  set_balance(db_, token, 74, rarity, coins + 1);
  run(db_,
      "INSERT INTO npc_accounts(account,trade_ready_at) VALUES(?1,?2) "
      "ON CONFLICT(account) DO UPDATE SET trade_ready_at=excluded.trade_ready_at",
      token, now + core::trader_cooldown);
  NpcResult result;
  result.success = true;
  result.produced = result.consumed = 1;
  return write.commit(result);
}

NpcResult Guests::oracle_craft(const std::string& token, const std::string& key,
                               std::uint32_t type, int rarity, double now) {
  if (memory_) return reject_npc("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !valid_npc_time(now) || type == 0 ||
      type > limits::maximum_petal_type || rarity < 0 ||
      rarity > limits::maximum_droppable_rarity || type == 1)
    return reject_npc("invalid-oracle-craft");
  const auto fingerprint = "oracle/1:" + std::to_string(type) + ":" + std::to_string(rarity);
  std::lock_guard lock(mutex_);
  NpcOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return reject_npc("unknown-account");
  if (read_npc_status(db_, token, now).oracle_ready_at > now) return reject_npc("oracle-cooldown");
  const auto cost = (type == 4 || (type == 108 && rarity == 7))
                        ? 5u
                        : core::oracle_costs[static_cast<std::size_t>(rarity)];
  if (free_materials(db_, token, type, rarity) < cost) return reject_npc("insufficient-materials");
  const auto output = owned(db_, token, type, rarity + 1);
  if (!inventory_can_add(db_, token, type, rarity + 1, 1)) return reject_npc("inventory-overflow");
  set_balance(db_, token, type, rarity, owned(db_, token, type, rarity) - cost);
  set_balance(db_, token, type, rarity + 1, output + 1);
  run(db_,
      "INSERT INTO npc_accounts(account,oracle_ready_at) VALUES(?1,?2) "
      "ON CONFLICT(account) DO UPDATE SET oracle_ready_at=excluded.oracle_ready_at",
      token, now + core::oracle_cooldown);
  NpcResult result;
  result.success = true;
  result.produced = 1;
  result.consumed = cost;
  return write.commit(result);
}

NpcResult Guests::forge(const std::string& token, const std::string& key, std::uint32_t type,
                        double now) {
  if (memory_) return reject_npc("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !valid_npc_time(now) ||
      !core::forgeable_petal(type))
    return reject_npc("invalid-forge");
  const auto fingerprint = "forge/1:" + std::to_string(type);
  std::lock_guard lock(mutex_);
  NpcOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return reject_npc("unknown-account");
  ForgeState previous;
  {
    Statement find(db_, "SELECT owner,forged_at,ready_at,forge_count FROM forged_uniques WHERE type=?1",
                   type);
    if (find.step() == SQLITE_ROW) {
      previous = {type, column_text(find.value, 0), sqlite3_column_double(find.value, 1),
                  sqlite3_column_double(find.value, 2),
                  static_cast<std::uint64_t>(sqlite3_column_int64(find.value, 3))};
      if (previous.owner == token) return reject_npc("already-forged-owner");
      if (previous.ready_at > now) return reject_npc("forge-cooldown");
    }
  }
  if (free_materials(db_, token, type, 7) < 5) return reject_npc("insufficient-materials");
  if (owned(db_, token, type, 9) >= std::numeric_limits<std::uint32_t>::max())
    return reject_npc("inventory-overflow");
  if (!previous.owner.empty() &&
      owned(db_, previous.owner, type, 7) > std::numeric_limits<std::uint32_t>::max() - 4)
    return reject_npc("refund-overflow");
  if (previous.forge_count >= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))
    return reject_npc("forge-version-exhausted");
  capture_profile_snapshot_locked(db_, token, "pre_forge", "Unique 锻造前自动备份",
                                  static_cast<std::int64_t>(now * 1000.0), 0, false);
  set_balance(db_, token, type, 7, owned(db_, token, type, 7) - 5);
  Statement bounds(db_, "SELECT forge_min_seconds,forge_max_seconds FROM world_settings WHERE id=1");
  if (bounds.step() != SQLITE_ROW) throw std::runtime_error("Missing world settings");
  const auto minimum = sqlite3_column_double(bounds.value, 0);
  const auto maximum = sqlite3_column_double(bounds.value, 1);
  auto cooldown = previous.owner.empty()
                      ? maximum
                      : std::clamp((now - previous.forged_at) / 2, minimum, maximum);
  const auto fixed = unique_fixed_cooldowns(db_);
  if (const auto configured = fixed.find(type); configured != fixed.end())
    cooldown = configured->second;
  auto result = transfer_unique_ownership(db_, type, token, now, now + cooldown);
  if (!result.success) return result;
  if (!previous.owner.empty()) {
    set_balance(db_, previous.owner, type, 7, owned(db_, previous.owner, type, 7) + 4);
  }
  result.produced = 1;
  result.consumed = 5;
  result.displaced_account = previous.owner;
  return write.commit(result);
}

NpcResult Guests::absorb(const std::string& token, const std::string& key,
                         const std::vector<InventoryEntry>& items, double now) {
  if (memory_) return reject_npc("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !valid_npc_time(now) ||
      items.empty() || items.size() > limits::maximum_absorb_items)
    return reject_npc("invalid-absorb");
  std::map<std::pair<std::uint32_t, int>, std::int64_t> materials;
  std::uint64_t selected{};
  std::int64_t gain{};
  for (const auto& item : items) {
    if (!core::absorbable_petal(item.type, item.rarity) || item.count <= 0 ||
        item.count > std::numeric_limits<std::uint32_t>::max())
      return reject_npc("invalid-absorb");
    const auto unit = core::absorb_experience[static_cast<std::size_t>(item.rarity)];
    if (item.count > (limits::maximum_experience - gain) / unit)
      return reject_npc("experience-overflow");
    gain += unit * item.count;
    selected += static_cast<std::uint64_t>(item.count);
    if (selected > std::numeric_limits<std::uint32_t>::max())
      return reject_npc("invalid-absorb");
    materials[{item.type, item.rarity}] += item.count;
  }
  std::string fingerprint = "absorb/1";
  for (const auto& [item, count] : materials)
    fingerprint += ":" + std::to_string(item.first) + "/" + std::to_string(item.second) + "/" +
                   std::to_string(count);
  std::lock_guard lock(mutex_);
  NpcOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  Statement profile(db_, "SELECT experience FROM profiles WHERE account=?1", token);
  if (profile.step() != SQLITE_ROW) return reject_npc("unknown-account");
  const auto experience = sqlite3_column_int64(profile.value, 0);
  if (gain > limits::maximum_experience - experience) return reject_npc("experience-overflow");
  const auto status = read_npc_status(db_, token, now);
  if (gain > status.crystal_capacity - status.crystal_decayed_debt)
    return reject_npc("insufficient-crystal-energy");
  for (const auto& [item, count] : materials) {
    if (free_materials(db_, token, item.first, item.second) < count)
      return reject_npc("insufficient-materials");
  }
  capture_profile_snapshot_locked(db_, token, "pre_absorb", "水晶融卡前自动备份",
                                  static_cast<std::int64_t>(now * 1000.0), 60000, false);
  for (const auto& [item, count] : materials)
    set_balance(db_, token, item.first, item.second,
                owned(db_, token, item.first, item.second) - count);
  run(db_, "UPDATE profiles SET experience=experience+?2 WHERE account=?1", token, gain);
  run(db_,
      "INSERT INTO npc_accounts(account,crystal_debt,crystal_updated_at) VALUES(?1,?2,?3) "
      "ON CONFLICT(account) DO UPDATE SET crystal_debt=excluded.crystal_debt,"
      "crystal_updated_at=excluded.crystal_updated_at",
      token, status.crystal_decayed_debt + gain, std::max(now, status.crystal_updated_at));
  NpcResult result;
  result.success = true;
  result.consumed = static_cast<std::uint32_t>(selected);
  result.experience_gained = gain;
  return write.commit(result);
}

NpcResult Guests::assemble(const std::string& token, const std::string& key,
                           std::uint32_t recipe_index, int rarity, double now) {
  return assemble(token, key, recipe_index, rarity, 1, now);
}

NpcResult Guests::assemble(const std::string& token, const std::string& key,
                           std::uint32_t recipe_index, int rarity, std::uint32_t count, double now) {
  if (memory_) return reject_npc("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !valid_npc_time(now) ||
      rarity < 0 || rarity > limits::maximum_rarity ||
      recipe_index >= core::assembler_recipes.size() || !count)
    return reject_npc("invalid-assemble");
  const auto fingerprint =
      "assemble/1:" + std::to_string(recipe_index) + ":" + std::to_string(rarity) + ":" +
      std::to_string(count);
  std::lock_guard lock(mutex_);
  NpcOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return reject_npc("unknown-account");
  const auto& recipe = core::assembler_recipes[recipe_index];
  std::map<std::uint32_t, std::int64_t> delta;
  NpcResult result;
  for (const auto& input : recipe.inputs) {
    if (!input.type) continue;
    const auto quantity = static_cast<std::int64_t>(input.count) * count;
    if (quantity > std::numeric_limits<std::uint32_t>::max() - result.consumed)
      return reject_npc("invalid-assemble");
    if (free_materials(db_, token, input.type, rarity) < quantity)
      return reject_npc("insufficient-materials");
    delta[input.type] -= quantity;
    result.consumed += static_cast<std::uint32_t>(quantity);
  }
  for (const auto& output : recipe.outputs) {
    if (!output.type) continue;
    const auto quantity = static_cast<std::int64_t>(output.count) * count;
    if (quantity > std::numeric_limits<std::uint32_t>::max() - result.produced)
      return reject_npc("invalid-assemble");
    delta[output.type] += quantity;
    result.produced += static_cast<std::uint32_t>(quantity);
  }
  for (const auto& [type, change] : delta) {
    const auto next = owned(db_, token, type, rarity) + change;
    if (next < 0 || next > std::numeric_limits<std::uint32_t>::max() ||
        (rarity == 9 && usable_owned(db_, token, type, rarity) + change >
                            std::numeric_limits<std::uint32_t>::max()))
      return reject_npc("inventory-overflow");
  }
  for (const auto& [type, change] : delta)
    set_balance(db_, token, type, rarity, owned(db_, token, type, rarity) + change);
  result.success = true;
  return write.commit(result);
}

NpcResult Guests::assemble_custom(const std::string& token, const std::string& key,
                                  const core::CustomAssemblerRecipe& recipe, std::uint32_t count,
                                  double now) {
  if (memory_) return reject_npc("unavailable-in-rift");
  if (!bounded_text(key, limits::operation_key_bytes) || !valid_npc_time(now) || !count ||
      recipe.inputs.empty() || recipe.outputs.empty() ||
      recipe.inputs.size() > core::CustomAssemblerRecipe::max_ingredients ||
      recipe.outputs.size() > core::CustomAssemblerRecipe::max_ingredients) {
    return reject_npc("invalid-assemble");
  }
  std::string fingerprint = "assemble-custom/1:" + std::to_string(count) + ":in";
  for (const auto& input : recipe.inputs) {
    if (!input.type || input.type > limits::maximum_petal_type ||
        input.rarity > limits::maximum_rarity || !input.count) {
      return reject_npc("invalid-assemble");
    }
    fingerprint += ":" + std::to_string(input.type) + "," + std::to_string(input.rarity) + "," +
                   std::to_string(input.count);
  }
  fingerprint += ":out";
  for (const auto& output : recipe.outputs) {
    if (!output.type || output.type > limits::maximum_petal_type ||
        output.rarity > limits::maximum_rarity || !output.count) {
      return reject_npc("invalid-assemble");
    }
    fingerprint += ":" + std::to_string(output.type) + "," + std::to_string(output.rarity) + "," +
                   std::to_string(output.count);
  }
  std::lock_guard lock(mutex_);
  NpcOperation write{Transaction(db_), *operations_, token, key, fingerprint};
  if (const auto replay = write.replay()) return *replay;
  if (!has_profile(db_, token)) return reject_npc("unknown-account");
  std::map<std::pair<std::uint32_t, int>, std::int64_t> required_inputs;
  std::map<std::pair<std::uint32_t, int>, std::int64_t> delta;
  NpcResult result;
  for (const auto& input : recipe.inputs) {
    const auto quantity = static_cast<std::int64_t>(input.count) * count;
    if (quantity <= 0 || quantity > std::numeric_limits<std::uint32_t>::max() - result.consumed) {
      return reject_npc("invalid-assemble");
    }
    const auto item_key = std::pair{input.type, static_cast<int>(input.rarity)};
    required_inputs[item_key] += quantity;
    delta[item_key] -= quantity;
    result.consumed += static_cast<std::uint32_t>(quantity);
  }
  for (const auto& [item_key, need] : required_inputs) {
    if (free_materials(db_, token, item_key.first, item_key.second) < need) {
      return reject_npc("insufficient-materials");
    }
  }
  for (const auto& output : recipe.outputs) {
    const auto quantity = static_cast<std::int64_t>(output.count) * count;
    if (quantity <= 0 || quantity > std::numeric_limits<std::uint32_t>::max() - result.produced) {
      return reject_npc("invalid-assemble");
    }
    const auto item_key = std::pair{output.type, static_cast<int>(output.rarity)};
    delta[item_key] += quantity;
    result.produced += static_cast<std::uint32_t>(quantity);
  }
  for (const auto& [item_key, change] : delta) {
    const auto [type, rarity] = item_key;
    const auto next = owned(db_, token, type, rarity) + change;
    if (next < 0 || next > std::numeric_limits<std::uint32_t>::max() ||
        (rarity == 9 && usable_owned(db_, token, type, rarity) + change >
                            std::numeric_limits<std::uint32_t>::max())) {
      return reject_npc("inventory-overflow");
    }
  }
  for (const auto& [item_key, change] : delta) {
    const auto [type, rarity] = item_key;
    set_balance(db_, token, type, rarity, owned(db_, token, type, rarity) + change);
  }
  result.success = true;
  return write.commit(result);
}

}  // namespace florr::store
