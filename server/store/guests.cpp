#include "store/guests.hpp"

#include "store/account_queries.hpp"
#include "store/sqlite.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"
#include "core/level_stats.hpp"
#include "core/rng.hpp"
#include "store/password.hpp"
#include "store/operations.hpp"
#include "store/transient.hpp"

#include <limits>
#include <map>

namespace florr::store {
std::string public_account_id(std::string_view token) {
  return core::sha256_hex("passkey-user/1:" + std::string(token));
}

bool bounded_text(const std::string& value, std::size_t maximum) {
  return !value.empty() && value.size() <= maximum && value.find('\0') == std::string::npos;
}

bool administrator(sqlite3* db, const std::string& token) {
  Statement query(db, "SELECT is_admin FROM guests WHERE token=?1", token);
  return query.step() == SQLITE_ROW && sqlite3_column_int(query.value, 0) == 1;
}

core::TalentSet read_talents(sqlite3* db, const std::string& token) {
  Statement query(db, "SELECT id FROM talents WHERE account=?1 ORDER BY id", token);
  core::TalentSet result;
  while (query.step() == SQLITE_ROW) {
    result.insert(static_cast<std::uint32_t>(sqlite3_column_int(query.value, 0)));
  }
  return result;
}

bool valid_nickname(const std::string& value) {
  if (value.size() < limits::minimum_nickname_bytes ||
      value.size() > limits::maximum_nickname_bytes) {
    return false;
  }
  std::size_t alphanumeric{};
  char previous{};
  for (const char raw : value) {
    const auto character = static_cast<unsigned char>(raw);
    const bool digit = character >= '0' && character <= '9';
    const bool letter =
        (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z');
    if (!digit && !letter && character != '_' && character != '-') {
      return false;
    }
    if (digit || letter) {
      ++alphanumeric;
    }
    if ((character == '_' || character == '-') && (previous == '_' || previous == '-')) {
      return false;
    }
    previous = static_cast<char>(character);
  }
  return alphanumeric >= 3;
}

std::vector<EquipmentEntry> read_equipment(sqlite3* db, const std::string& token) {
  Statement select(db, "SELECT slot,type,rarity FROM equipment WHERE account=?1 ORDER BY slot",
                   token);
  std::vector<EquipmentEntry> result;
  while (select.step() == SQLITE_ROW) {
    result.push_back({static_cast<std::uint32_t>(sqlite3_column_int(select.value, 0)),
                      static_cast<std::uint32_t>(sqlite3_column_int(select.value, 1)),
                      sqlite3_column_int(select.value, 2)});
  }
  return result;
}

std::uint32_t read_equipment_slots(sqlite3* db, const std::string& token) {
  Statement select(db, "SELECT equipment_slots FROM profiles WHERE account=?1", token);
  return select.step() == SQLITE_ROW
             ? static_cast<std::uint32_t>(sqlite3_column_int(select.value, 0))
             : 5;
}
std::int64_t owned(sqlite3* db, const std::string& token, std::int64_t type, int rarity) {
  Statement query(db, "SELECT count FROM inventory WHERE account=?1 AND type=?2 AND rarity=?3",
                  token, type, rarity);
  return query.step() == SQLITE_ROW ? sqlite3_column_int64(query.value, 0) : 0;
}

std::int64_t usable_owned(sqlite3* db, const std::string& token, std::int64_t type, int rarity) {
  const auto ordinary = owned(db, token, type, rarity);
  if (rarity != 9) return ordinary;
  Statement forged(db, "SELECT 1 FROM forged_uniques WHERE owner=?1 AND type=?2", token, type);
  return ordinary + (forged.step() == SQLITE_ROW ? 1 : 0);
}

NpcResult transfer_unique_ownership(sqlite3* db, std::uint32_t type, const std::string& account,
                                    double now, double ready_at) {
  NpcResult result;
  Statement previous(db, "SELECT owner,forge_count FROM forged_uniques WHERE type=?1", type);
  std::int64_t generation{};
  if (previous.step() == SQLITE_ROW) {
    result.displaced_account = column_text(previous.value, 0);
    generation = sqlite3_column_int64(previous.value, 1);
  }
  const auto reject = [&](const char* error) {
    result.error = error;
    return result;
  };
  if (generation == std::numeric_limits<std::int64_t>::max())
    return reject("forge-version-exhausted");
  if (result.displaced_account != account &&
      owned(db, account, type, 9) >= std::numeric_limits<std::uint32_t>::max())
    return reject("inventory-overflow");
  if (result.displaced_account == account) result.displaced_account.clear();
  if (!result.displaced_account.empty()) {
    Statement profile(db, "SELECT version FROM profiles WHERE account=?1", result.displaced_account);
    if (profile.step() != SQLITE_ROW ||
        sqlite3_column_int64(profile.value, 0) == std::numeric_limits<std::int64_t>::max())
      return reject("profile-version-exhausted");
  }
  run(db, "INSERT INTO forged_uniques(type,owner,forged_at,ready_at,forge_count) "
          "VALUES(?1,?2,?3,?4,?5) ON CONFLICT(type) DO UPDATE SET owner=excluded.owner,"
          "forged_at=excluded.forged_at,ready_at=excluded.ready_at,forge_count=excluded.forge_count",
      type, account, now, ready_at, generation + 1);
  if (!result.displaced_account.empty()) {
    const auto remaining = owned(db, result.displaced_account, type, 9);
    std::int64_t equipped{};
    for (const auto& item : read_equipment(db, result.displaced_account)) {
      if (item.type == type && item.rarity == 9 && ++equipped > remaining)
        run(db, "DELETE FROM equipment WHERE account=?1 AND slot=?2",
            result.displaced_account, item.slot);
    }
    run(db, "UPDATE profiles SET version=version+1 WHERE account=?1", result.displaced_account);
  }
  result.success = true;
  return result;
}

std::map<std::uint32_t, std::uint32_t> unique_fixed_cooldowns(sqlite3* db) {
  Statement query(db, "SELECT unique_fixed_cooldowns FROM world_settings WHERE id=1");
  if (query.step() != SQLITE_ROW) throw std::runtime_error("Missing world settings");
  const auto values = core::parse_json(column_text(query.value, 0));
  std::map<std::uint32_t, std::uint32_t> result;
  for (const auto& item : values.items()) {
    result.emplace(static_cast<std::uint32_t>(item.at("type").as_integer()),
                   static_cast<std::uint32_t>(item.at("seconds").as_integer()));
  }
  return result;
}

bool has_profile(sqlite3* db, const std::string& token) {
  Statement profile(db, "SELECT 1 FROM profiles WHERE account=?1", token);
  return profile.step() == SQLITE_ROW;
}

void set_balance(sqlite3* db, const std::string& token, std::int64_t type, int rarity,
                 std::int64_t count) {
  run(db,
      "INSERT INTO inventory(account,type,rarity,count) VALUES(?1,?2,?3,?4) "
      "ON CONFLICT(account,type,rarity) DO UPDATE SET count=excluded.count",
      token, type, rarity, count);
}

void insert_equipment(sqlite3* db, const std::string& token, std::uint32_t slot, std::int64_t type,
                      int rarity) {
  run(db, "INSERT INTO equipment(account,slot,type,rarity) VALUES(?1,?2,?3,?4)", token, slot, type,
      rarity);
}

bool within_talent_budget(const core::TalentSet& talents, std::uint32_t level) {
  std::uint32_t spent{};
  for (const auto id : talents) {
    spent += core::talent_definition(id)->cost;
  }
  return spent <= level - 1 + level / 5 + 8 * (level / 10);
}

void remap_equipment(sqlite3* db, const std::string& token, std::uint32_t old_slots,
                     std::uint32_t new_slots, InventoryCheck check_inventory) {
  const auto equipped = read_equipment(db, token);
  run(db, "DELETE FROM equipment WHERE account=?1", token);
  std::map<std::pair<std::uint32_t, int>, std::int64_t> used;
  for (const auto& item : equipped) {
    const bool reserve = item.slot >= old_slots;
    const auto index = reserve ? item.slot - old_slots : item.slot;
    if (index >= new_slots) {
      continue;
    }
    if (check_inventory == InventoryCheck::required &&
        ++used[{item.type, item.rarity}] > usable_owned(db, token, item.type, item.rarity)) {
      continue;
    }
    insert_equipment(db, token, index + (reserve ? new_slots : 0), item.type, item.rarity);
  }
  run(db, "UPDATE profiles SET equipment_slots=?2 WHERE account=?1", token, new_slots);
}

static std::int64_t initial_experience(sqlite3* db) {
  Statement query(db, "SELECT initial_level FROM world_settings WHERE id=1");
  if (query.step() != SQLITE_ROW) {
    throw std::runtime_error("Missing world settings");
  }
  const auto level = static_cast<std::size_t>(sqlite3_column_int(query.value, 0));
  if (level == 0) return 0;
  // Each threshold starts a level. Stop one XP before the next promotion.
  const auto& thresholds = core::level_experience_thresholds;
  return level == thresholds.size() ? thresholds.back() : thresholds.at(level) - 1;
}

static std::string login_account(sqlite3* db, const std::string& token) {
  Statement query(db,
                  "SELECT account FROM account_tokens WHERE token=?1 UNION ALL "
                  "SELECT account FROM profiles WHERE account=?1 AND NOT EXISTS "
                  "(SELECT 1 FROM account_tokens WHERE account=?1)",
                  token);
  return query.step() == SQLITE_ROW ? column_text(query.value, 0) : std::string{};
}

Guest Guests::identify(const std::string& token) {
  std::lock_guard lock(mutex_);
  if (memory_) return memory_->identify(token);
  if (bounded_text(token, limits::token_bytes)) {
    const auto account = login_account(db_, token);
    if (!account.empty()) {
      ensure_starter_locked(account);
      return {account, true};
    }
  }
  Guest guest{core::random_token(), false};
  Transaction transaction(db_);
  {
    run(db_, "INSERT INTO guests(token) VALUES(?1)", guest.token);
    run(db_, "INSERT INTO profiles(account,experience) VALUES(?1,?2)", guest.token,
        initial_experience(db_));
  }
  transaction.commit();
  ensure_starter_locked(guest.token);
  return guest;
}

AccountResult Guests::register_account(const std::string& value, const std::string& password) {
  if (memory_) return {false, {}, {}, "unavailable-in-rift"};
  if (!valid_nickname(value)) {
    return {false, {}, {}, "invalid-name"};
  }
  if (!valid_password(password)) {
    return {false, {}, {}, "invalid-password"};
  }
  // Password work must happen outside the shared store lock.
  const auto verifier = hash_password(password);
  auto admission = background_write_access();
  std::lock_guard lock(mutex_);
  const auto token = core::random_token();
  {
    Transaction transaction(db_);
    Statement taken(db_, "SELECT account FROM profiles WHERE name=?1 COLLATE NOCASE", value);
    if (taken.step() == SQLITE_ROW) {
      return {false, {}, {}, "name-taken"};
    }
    run(db_, "INSERT INTO guests(token) VALUES(?1)", token);
    run(db_, "INSERT INTO profiles(account,name,version,experience) VALUES(?1,?2,1,?3)", token,
        value, initial_experience(db_));
    run(db_,
        "INSERT INTO account_passwords(account,scheme,salt,digest) "
        "VALUES(?1,'scrypt/1',?2,?3)",
        token, verifier.salt, verifier.digest);
    transaction.commit();
  }
  ensure_starter_locked(token);
  return {true, token, value, {}};
}

AccountResult Guests::reset_password(const std::string& token, const std::string& password,
                                     const std::string& name) {
  if (memory_) return {false, {}, {}, "unavailable-in-rift"};
  if (!valid_password(password)) {
    return {false, {}, {}, "invalid-password"};
  }
  if (!bounded_text(token, limits::token_bytes)) {
    return {false, {}, {}, "invalid-token"};
  }
  std::string current, account;
  {
    std::lock_guard lock(mutex_);
    account = login_account(db_, token);
    Statement profile(db_, "SELECT name FROM profiles WHERE account=?1", account);
    if (profile.step() != SQLITE_ROW) {
      return {false, {}, {}, "invalid-token"};
    }
    current = column_text(profile.value, 0);
  }
  if (current.empty()) {
    if (name.empty()) {
      return {false, {}, {}, "name-required"};
    }
    if (!valid_nickname(name)) {
      return {false, {}, {}, "invalid-name"};
    }
  }
  // Permanent names can be read before hashing. Claim a first name in the password transaction.
  const auto verifier = hash_password(password);
  auto admission = background_write_access();
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  // Hashing runs outside the lock; another reset may already have retired this token.
  if (login_account(db_, token) != account) {
    return {false, {}, {}, "invalid-token"};
  }
  if (current.empty()) {
    const auto result = set_name_locked(account, name);
    if (!result.committed) {
      return {false, {}, {}, result.error};
    }
    current = result.name;
  }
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
    if (taken.step() != SQLITE_ROW) {
      break;
    }
  } while (true);
  run(db_,
      "INSERT INTO account_tokens(account,token) VALUES(?1,?2) "
      "ON CONFLICT(account) DO UPDATE SET token=excluded.token",
      account, replacement);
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
  return {true, replacement, current, {}};
}

AccountResult Guests::account_token(const std::string& value, const std::string& password) const {
  if (memory_) return {false, {}, {}, "unavailable-in-rift"};
  if (!valid_nickname(value) || !valid_password(password)) {
    return {false, {}, {}, "invalid-credentials"};
  }
  AccountResult result;
  // Unknown names take the same password derivation path as registered names.
  PasswordHash verifier{std::string(limits::password_salt_bytes * 2, '0'),
                        std::string(limits::password_digest_bytes, '0')};
  {
    std::lock_guard lock(mutex_);
    Statement query(db_,
                    "SELECT COALESCE(t.token,p.account),p.name,a.salt,a.digest FROM profiles p "
                    "JOIN account_passwords a ON a.account=p.account "
                    "LEFT JOIN account_tokens t ON t.account=p.account "
                    "WHERE p.name=?1 COLLATE NOCASE AND a.scheme='scrypt/1'",
                    value);
    if (query.step() == SQLITE_ROW) {
      result.token = column_text(query.value, 0);
      result.name = column_text(query.value, 1);
      verifier = {column_text(query.value, 2), column_text(query.value, 3)};
    }
  }
  if (!verify_password(password, verifier) || result.token.empty() ||
      account_for_token(result.token).empty()) {
    return {false, {}, {}, "invalid-credentials"};
  }
  result.success = true;
  return result;
}

bool Guests::has_account(const std::string& token) const {
  return !account_for_token(token).empty();
}

std::string Guests::account_for_token(const std::string& token) const {
  if (memory_ || !bounded_text(token, limits::token_bytes)) {
    return {};
  }
  std::lock_guard lock(mutex_);
  return login_account(db_, token);
}

AccountAccess Guests::account_access(const std::string& account) {
  std::lock_guard lock(mutex_);
  if (memory_) {
    return {account, {}};
  }
  std::lock_guard cache_lock(operations_->mutex);
  Statement query(db_,
                  "SELECT COALESCE(t.token,p.account) FROM profiles p "
                  "LEFT JOIN account_tokens t ON t.account=p.account WHERE p.account=?1",
                  account);
  if (query.step() != SQLITE_ROW) {
    throw std::runtime_error("Unknown account");
  }
  auto& entry = operations_->account_access[account];
  auto valid = entry.lock();
  if (!valid) {
    valid = std::make_shared<std::atomic<bool>>(true);
    entry = valid;
  }
  return {column_text(query.value, 0), std::move(valid)};
}

bool Guests::has_passkey(const std::string& token) const {
  if (memory_) return false;
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT 1 FROM passkeys WHERE account=?1 LIMIT 1", token);
  return query.step() == SQLITE_ROW;
}

std::optional<Passkey> Guests::passkey(const std::string& credential_id) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT account,public_key,user_handle,algorithm,sign_count FROM passkeys "
                  "WHERE credential_id=?1",
                  credential_id);
  if (query.step() != SQLITE_ROW) {
    return std::nullopt;
  }
  return Passkey{credential_id,
                 column_text(query.value, 0),
                 column_text(query.value, 1),
                 column_text(query.value, 2),
                 sqlite3_column_int(query.value, 3),
                 static_cast<std::uint32_t>(sqlite3_column_int64(query.value, 4))};
}

bool Guests::add_passkey(const Passkey& credential) {
  if (memory_) return false;
  if (!bounded_text(credential.credential_id, limits::passkey_credential_id_bytes) ||
      !bounded_text(credential.public_key, limits::passkey_public_key_bytes) ||
      !bounded_text(credential.user_handle, limits::passkey_user_handle_bytes) ||
      (credential.algorithm != -7 && credential.algorithm != -257) || credential.sign_count != 0) {
    return false;
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  Statement limit(db_, "SELECT count(*) FROM passkeys WHERE account=?1", credential.account);
  limit.step();
  if (sqlite3_column_int(limit.value, 0) >= 10) {
    return false;
  }
  run(db_,
      "INSERT INTO passkeys(credential_id,account,public_key,user_handle,algorithm) "
      "SELECT ?1,?2,?3,?4,?5 WHERE EXISTS(SELECT 1 FROM profiles WHERE account=?2) "
      "ON CONFLICT(credential_id) DO NOTHING",
      credential.credential_id, credential.account, credential.public_key, credential.user_handle,
      credential.algorithm);
  if (sqlite3_changes(db_) != 1) {
    return false;
  }
  run(db_, "UPDATE profiles SET version=version+1 WHERE account=?1", credential.account);
  transaction.commit();
  return true;
}

bool Guests::advance_passkey_counter(const std::string& credential_id, std::uint32_t previous,
                                     std::uint32_t next) {
  if (memory_) return false;
  if ((previous != 0 || next != 0) && next <= previous) {
    return false;
  }
  std::lock_guard lock(mutex_);
  run(db_, "UPDATE passkeys SET sign_count=?1 WHERE credential_id=?2 AND sign_count=?3", next,
      credential_id, previous);
  return sqlite3_changes(db_) == 1;
}

bool Guests::ensure_starter(const std::string& token) {
  std::lock_guard lock(mutex_);
  return ensure_starter_locked(token);
}

bool Guests::ensure_starter_locked(const std::string& token) {
  if (memory_) return memory_->find(token) != nullptr;
  Transaction transaction(db_);
  std::int64_t version{};
  {
    Statement profile(db_, "SELECT starter_granted,version FROM profiles WHERE account=?1", token);
    if (profile.step() != SQLITE_ROW) {
      return false;
    }
    if (sqlite3_column_int(profile.value, 0)) {
      transaction.commit();
      return true;
    }
    version = sqlite3_column_int64(profile.value, 1);
  }
  if (version == std::numeric_limits<std::int64_t>::max()) {
    throw std::overflow_error("Starter profile version overflow");
  }
  Statement grant(db_, "SELECT type,rarity,count FROM starter_grant ORDER BY type,rarity");
  int slot = 0;
  while (grant.step() == SQLITE_ROW) {
    const auto type = sqlite3_column_int64(grant.value, 0);
    const auto rarity = sqlite3_column_int(grant.value, 1);
    const auto quantity = sqlite3_column_int64(grant.value, 2);
    const auto current = owned(db_, token, type, rarity);
    if (usable_owned(db_, token, type, rarity) >
        std::numeric_limits<std::uint32_t>::max() - quantity) {
      throw std::overflow_error("Starter inventory overflow");
    }
    set_balance(db_, token, type, rarity, current + quantity);
    for (std::int64_t copy = 0; copy < quantity && slot < 5; ++copy, ++slot) {
      insert_equipment(db_, token, slot, type, rarity);
    }
  }
  run(db_, "UPDATE profiles SET starter_granted=1,version=version+1 WHERE account=?1", token);
  transaction.commit();
  return true;
}

bool Guests::is_admin(const std::string& token) const {
  if (memory_) return false;
  std::lock_guard lock(mutex_);
  return administrator(db_, token);
}

std::int64_t Guests::experience(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->score : 0;
  }
  Statement select(db_, "SELECT experience FROM profiles WHERE account=?1", token);
  return select.step() == SQLITE_ROW ? sqlite3_column_int64(select.value, 0) : 0;
}

std::string Guests::name(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->name : std::string{};
  }
  Statement select(db_, "SELECT name FROM profiles WHERE account=?1", token);
  return select.step() == SQLITE_ROW ? column_text(select.value, 0) : std::string{};
}

NameResult Guests::set_name(const std::string& token, const std::string& value) {
  if (memory_) {
    std::lock_guard lock(mutex_);
    const auto* account = memory_->find(token);
    return account ? NameResult{false, false, account->version, account->name, "name-permanent"}
                   : NameResult{false, false, 0, {}, "unknown-account"};
  }
  if (!bounded_text(token, limits::token_bytes) || !valid_nickname(value)) {
    return {false, false, 0, {}, "invalid-name"};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  auto result = set_name_locked(token, value);
  if (result.committed) {
    transaction.commit();
  }
  return result;
}

NameResult Guests::set_name_locked(const std::string& token, const std::string& value) {
  std::string current;
  std::int64_t version{};
  {
    Statement profile(db_, "SELECT name,version FROM profiles WHERE account=?1", token);
    if (profile.step() != SQLITE_ROW) {
      return {false, false, 0, {}, "unknown-account"};
    }
    current = column_text(profile.value, 0);
    version = sqlite3_column_int64(profile.value, 1);
  }
  if (current == value) {
    return {true, true, static_cast<std::uint64_t>(version), current, {}};
  }
  if (!current.empty()) {
    return {false, false, 0, current, "name-permanent"};
  }
  {
    Statement taken(db_,
                    "SELECT account FROM profiles WHERE name=?1 COLLATE NOCASE AND account<>?2",
                    value, token);
    if (taken.step() == SQLITE_ROW) {
      return {false, false, 0, {}, "name-taken"};
    }
  }
  if (version == std::numeric_limits<std::int64_t>::max()) {
    return {false, false, 0, {}, "profile-version-exhausted"};
  }
  {
    // Only an unset name can be committed; a concurrent writer's value is
    // preserved instead of overwritten.
    run(db_,
        "UPDATE profiles SET name=?1,version=version+1 "
        "WHERE account=?2 AND name IS NULL",
        value, token);
    if (sqlite3_changes(db_) != 1) {
      return {false, false, 0, {}, "name-permanent"};
    }
  }
  {
    Statement read(db_, "SELECT version FROM profiles WHERE account=?1", token);
    read.step();
    version = sqlite3_column_int64(read.value, 0);
  }
  return {true, false, static_cast<std::uint64_t>(version), value, {}};
}

std::uint64_t Guests::profile_version(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->version : 0;
  }
  Statement select(db_, "SELECT version FROM profiles WHERE account=?1", token);
  return select.step() == SQLITE_ROW
             ? static_cast<std::uint64_t>(sqlite3_column_int64(select.value, 0))
             : 0;
}

void Guests::reset_score(const std::string& token) {
  std::lock_guard lock(mutex_);
  if (!memory_) throw std::logic_error("Score reset is only available in Rift");
  if (auto* account = memory_->find(token)) {
    account->score = 0;
    ++account->version;
  }
}

void Guests::add_score(const std::string& token, std::int64_t amount) {
  std::lock_guard lock(mutex_);
  if (!memory_) throw std::logic_error("Score awards are only available in Rift");
  if (amount < 0) throw std::invalid_argument("Negative Rift score award");
  if (auto* account = memory_->find(token)) {
    account->score = std::min(account->score, limits::maximum_experience -
                             std::min(amount, limits::maximum_experience)) +
                     std::min(amount, limits::maximum_experience);
    ++account->version;
  }
}

int Guests::highest_rarity(const std::string& token) const {
  std::lock_guard lock(mutex_);
  const auto* account = memory_ ? memory_->find(token) : nullptr;
  return account ? account->highest : 0;
}

EconomyResult Guests::death_drop(const std::string& token, const std::string& key,
                                 const std::vector<EquipmentEntry>& items) {
  if (!memory_) return TransientStore::rejected("only-available-in-rift");
  if (key.empty() || key.size() > limits::operation_key_bytes || items.size() > 3)
    return TransientStore::rejected("invalid-death-drop");
  std::lock_guard lock(mutex_);
  auto* account = memory_->find(token);
  if (!account) return TransientStore::rejected("unknown-account");
  std::string fingerprint = "death-drop/1";
  std::map<TransientStore::Item, std::int64_t> lost;
  for (const auto& item : items) {
    if (item.type == 0 || item.type > limits::maximum_petal_type ||
        item.rarity < 0 || item.rarity > limits::maximum_rarity)
      return TransientStore::rejected("invalid-death-drop");
    fingerprint += TransientStore::fingerprint(item);
    ++lost[{item.type, item.rarity}];
  }
  std::lock_guard guard(operations_->mutex);
  if (const auto prior = TransientStore::replay(*operations_, token, key, fingerprint))
    return *prior;
  for (const auto& [item, count] : lost) {
    const auto balance = account->inventory.find(item);
    if (balance == account->inventory.end() || balance->second < count)
      return TransientStore::rejected("item-not-available");
  }
  for (const auto& [item, count] : lost) {
    auto& balance = account->inventory[item];
    balance -= count;
    std::int64_t retained{};
    std::erase_if(account->equipment, [&](const auto& entry) {
      const auto& equipped = entry.second;
      return equipped.type == item.first && equipped.rarity == item.second &&
             ++retained > balance;
    });
  }
  return TransientStore::commit(*account, *operations_, token, key, std::move(fingerprint),
                                static_cast<std::uint32_t>(items.size()));
}

}  // namespace florr::store
