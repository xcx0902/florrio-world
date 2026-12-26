#include "store/guests.hpp"
#include "store/sqlite.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace florr::store;

void require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("crown-unique-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};

std::int64_t balance(Guests& guests, const std::string& account, std::uint32_t type) {
  for (const auto& item : guests.inventory(account))
    if (item.type == type && item.rarity == 9) return item.count;
  return 0;
}

std::string receipt(char suffix) {
  return std::string(64, 'a') + ":" + std::string(64, suffix);
}

void crown_ownership() {
  TemporaryDirectory temporary;
  const auto path = temporary.path / "accounts.sqlite";
  Guests guests(path);
  const auto alice = guests.identify("").token;
  const auto bob = guests.identify("").token;
  sqlite3* db{};
  check(sqlite3_open(path.string().c_str(), &db), db);
  run(db, "UPDATE guests SET is_admin=1 WHERE token=?1", alice);
  for (const auto type : {104u, 118u}) {
    require(guests.admin_update_user(alice, alice, guests.profile_version(alice),
                                     {{type, 9, 2}}, std::nullopt).committed &&
                guests.pickup(alice, "first-" + std::to_string(type), type, 9).committed &&
                balance(guests, alice, type) == 3,
            "Admin copies and the globally owned Crown must be independent");
    require(guests.change_equipment(alice, "equip-" + std::to_string(type),
                equipment_operation::select_loadout,
                {{0, type, 9}, {1, type, 9}, {2, type, 9}}).committed,
            "All available Crown copies must be equippable");
    const auto version = guests.profile_version(alice);
    std::vector<ProfileChange> changes;
    require(guests.profile_changes(alice, version, version, changes),
            "Cannot initialize Crown profile history");
    const auto key = "second-" + std::to_string(type);
    require(guests.pickup(bob, key, type, 9).committed &&
                balance(guests, alice, type) == 2 && balance(guests, bob, type) == 1 &&
                guests.equipment(alice).size() == 2 &&
                guests.profile_version(alice) == version + 1 &&
                !guests.profile_changes(alice, version, guests.profile_version(alice), changes),
            "Crown transfer must retain admin copies and force an absolute profile");
    require(guests.pickup(bob, key, type, 9).replayed &&
                guests.pickup(bob, key + "-again", type, 9).committed &&
                balance(guests, bob, type) == 1,
            "Repeated pickups by the holder cannot duplicate global ownership");
    require(!guests.consume_equipped(alice, "missing-" + key, {2, type, 9}).committed,
            "Displaced equipment must be removed");
    const auto bob_version = guests.profile_version(bob);
    run(db, "UPDATE profiles SET version=9223372036854775807 WHERE account=?1", bob);
    require(!guests.pickup(alice, "overflow-" + key, type, 9).committed &&
                balance(guests, bob, type) == 1 && balance(guests, alice, type) == 2,
            "A transfer with an exhausted displaced version must leave both owners unchanged");
    run(db, "UPDATE profiles SET version=?2 WHERE account=?1", bob, bob_version);
  }
  const auto redeemed = guests.redeem_rift_reward(alice, receipt('1'), 118, 9, 1000);
  require(redeemed.committed && redeemed.displaced_account == bob &&
              balance(guests, alice, 118) == 3 && balance(guests, bob, 118) == 0,
          "Champion reward redemption must use the same ledger as Crown pickups");
  require(guests.pickup(bob, "champion-return", 118, 9).committed &&
              guests.redeem_rift_reward(alice, receipt('1'), 118, 9, 2000).replayed &&
              balance(guests, alice, 118) == 2 && balance(guests, bob, 118) == 1,
          "Replaying a reward receipt cannot reclaim global ownership");
  Statement tables(db, "SELECT count(*) FROM sqlite_master WHERE type='table' AND "
                       "name IN('protected_uniques','crown_unique_owners')");
  require(tables.step() == SQLITE_ROW && sqlite3_column_int(tables.value, 0) == 0,
          "Crown ownership must not create separate tables");
  sqlite3_close_v2(db);
  Guests reopened(path);
  require(balance(reopened, alice, 104) == 2 && balance(reopened, bob, 104) == 1 &&
              balance(reopened, alice, 118) == 2 && balance(reopened, bob, 118) == 1,
          "Crown ownership and independent inventory must survive restart");
}

void migrate_guide_branch() {
  TemporaryDirectory temporary;
  const auto path = temporary.path / "accounts.sqlite";
  std::string alice, bob;
  {
    Guests guests(path);
    alice = guests.identify("").token;
    bob = guests.identify("").token;
  }
  sqlite3* db{};
  check(sqlite3_open(path.string().c_str(), &db), db);
  execute(
      db,
      "CREATE TABLE protected_uniques(account TEXT,type INTEGER,count INTEGER);"
      "CREATE TABLE crown_unique_owners(type INTEGER PRIMARY KEY,account TEXT);"
      "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
      "ALTER TABLE shop_rotation DROP COLUMN refreshed_at;"
      "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;"
      "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
      "DELETE FROM schema_migrations WHERE version>=42; PRAGMA user_version=41;");
  run(db, "INSERT INTO inventory(account,type,rarity,count) VALUES(?1,104,9,3)", alice);
  run(db, "INSERT INTO protected_uniques VALUES(?1,104,2)", alice);
  run(db, "INSERT INTO inventory(account,type,rarity,count) VALUES(?1,104,9,1)", bob);
  run(db, "INSERT INTO protected_uniques VALUES(?1,104,1)", bob);
  run(db, "INSERT INTO crown_unique_owners VALUES(104,?1)", alice);
  sqlite3_close(db);
  Guests migrated(path);
  require(balance(migrated, alice, 104) == 3 && balance(migrated, bob, 104) == 1 &&
              migrated.pickup(bob, "migrated-transfer", 104, 9).committed &&
              balance(migrated, alice, 104) == 2 && balance(migrated, bob, 104) == 2,
          "Upgrading the guide branch must move ordinary ownership and preserve granted copies");
}
}  // namespace

int main() {
  try {
    crown_ownership();
    migrate_guide_branch();
    std::cout << "Crown forge-ledger ownership and independent admin inventory passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
