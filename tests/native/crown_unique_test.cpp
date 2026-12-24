#include "store/guests.hpp"
#include "store/sqlite.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace florr::store;

void require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("crown-unique-" + std::to_string(
          std::chrono::steady_clock::now().time_since_epoch().count()));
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

std::int64_t protected_count(Guests& guests, const std::string& account, std::uint32_t type) {
  for (const auto& item : guests.protected_uniques(account))
    if (item.type == type) return item.count;
  return 0;
}

void grant(Guests& guests, const std::string& admin, const std::string& account,
           std::uint32_t type, bool protected_item = false) {
  const auto result = guests.admin_grant_unique(admin, account, guests.profile_version(account),
                                                type, protected_item);
  require(result.committed, "Administrator Crown grant failed");
}

void mark_admin(const std::filesystem::path& path, const std::string& admin) {
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open test database");
  sqlite3_stmt* statement{};
  require(sqlite3_prepare_v2(db, "UPDATE guests SET is_admin=1 WHERE token=?1", -1,
                             &statement, nullptr) == SQLITE_OK,
          "Cannot prepare admin fixture");
  sqlite3_bind_text(statement, 1, admin.c_str(), static_cast<int>(admin.size()), SQLITE_TRANSIENT);
  const auto result = sqlite3_step(statement);
  sqlite3_finalize(statement);
  sqlite3_close(db);
  require(result == SQLITE_DONE, "Cannot mark test administrator");
}

std::string receipt(char suffix) {
  return std::string(64, 'a') + ":" + std::string(64, suffix);
}

void global_crown_rules() {
  TemporaryDirectory temporary;
  const auto path = temporary.path / "accounts.sqlite";
  Guests guests(path);
  const auto admin = guests.identify("").token;
  const auto alice = guests.identify("").token;
  const auto bob = guests.identify("").token;
  const auto carol = guests.identify("").token;
  const auto dave = guests.identify("").token;
  mark_admin(path, admin);

  grant(guests, admin, alice, 104);
  grant(guests, admin, bob, 104);
  require(balance(guests, alice, 104) == 0 && balance(guests, bob, 104) == 1,
          "Ordinary Pharaoh Crown grants must transfer the sole ordinary holder");
  grant(guests, admin, alice, 104, true);
  grant(guests, admin, carol, 104, true);
  require(guests.pickup(alice, "ordinary-crown-pickup", 104, 9).committed &&
              balance(guests, alice, 104) == 2 && balance(guests, bob, 104) == 0 &&
              balance(guests, carol, 104) == 1 && protected_count(guests, alice, 104) == 1 &&
              protected_count(guests, carol, 104) == 1,
          "Pickup transfers ordinary ownership while multiple protected Crowns remain");

  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open Crown fixture");
  sqlite3_stmt* statement{};
  require(sqlite3_prepare_v2(db,
                             "UPDATE inventory SET count=count+1 WHERE account=?1 AND type=104 "
                             "AND rarity=9",
                             -1, &statement, nullptr) == SQLITE_OK,
          "Cannot prepare legacy Crown duplicate");
  sqlite3_bind_text(statement, 1, carol.c_str(), static_cast<int>(carol.size()), SQLITE_TRANSIENT);
  require(sqlite3_step(statement) == SQLITE_DONE, "Cannot add legacy Crown duplicate");
  sqlite3_finalize(statement);
  sqlite3_close(db);
  guests.reconcile_unique_crowns();
  require(balance(guests, alice, 104) == 2 && balance(guests, bob, 104) == 0 &&
              balance(guests, carol, 104) == 1 && protected_count(guests, carol, 104) == 1,
          "Reconciliation removes legacy ordinary duplicates but keeps protected copies");

  grant(guests, admin, dave, 104);
  require(guests.change_equipment(dave, "equip-ordinary-crown",
                                  equipment_operation::equip_from_inventory,
                                  {{0, 104, 9}}).committed &&
              guests.consume_equipped(dave, "lose-ordinary-crown", {0, 104, 9}).success &&
              balance(guests, dave, 104) == 0 && balance(guests, carol, 104) == 1 &&
              protected_count(guests, alice, 104) == 1 &&
              protected_count(guests, carol, 104) == 1,
          "Losing the ordinary Crown reconciles the remaining holder without deleting protected ones");

  grant(guests, admin, alice, 118, true);
  grant(guests, admin, carol, 118);
  require(guests.redeem_rift_reward(bob, receipt('1'), 118, 9, 1000).committed &&
              balance(guests, carol, 118) == 0 && balance(guests, bob, 118) == 1 &&
              protected_count(guests, alice, 118) == 1,
          "Champion Crown redemption removes other ordinary copies but keeps protected copies");
  const auto displaced_version = guests.profile_version(bob);
  const auto transferred = guests.redeem_rift_reward(carol, receipt('2'), 118, 9, 2000);
  require(transferred.committed && transferred.displaced_account == bob &&
              balance(guests, bob, 118) == 0 && balance(guests, carol, 118) == 1 &&
              guests.profile_version(bob) == displaced_version + 1 &&
              protected_count(guests, alice, 118) == 1,
          "Champion Crown transfer clears the previous holder and preserves protected copies");

  grant(guests, admin, alice, 94);
  grant(guests, admin, bob, 94);
  require(balance(guests, alice, 94) == 1 && balance(guests, bob, 94) == 1 &&
              protected_count(guests, alice, 94) == 0,
          "The global single-holder rule applies only to the two Crown types");
}
}  // namespace

int main() {
  try {
    global_crown_rules();
    std::cout << "Global Crown ownership and protected exceptions passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
