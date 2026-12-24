#include "store/guests.hpp"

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
      ("protected-unique-" + std::to_string(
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
  require(result.committed, "Administrator Unique grant failed");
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

void protected_grant_lifecycle() {
  TemporaryDirectory temporary;
  const auto path = temporary.path / "accounts.sqlite";
  Guests guests(path);
  const auto admin = guests.identify("").token;
  const auto alice = guests.identify("").token;
  mark_admin(path, admin);

  grant(guests, admin, alice, 94, true);
  grant(guests, admin, alice, 94, false);
  require(balance(guests, alice, 94) == 2 && protected_count(guests, alice, 94) == 1,
          "Protected and ordinary Unique copies must be tracked separately");
  require(guests.change_equipment(alice, "equip-unprotected-unique",
                                  equipment_operation::equip_from_inventory,
                                  {{0, 94, 9}}).committed,
          "A protected Unique can still be equipped");
  require(guests.consume_equipped(alice, "consume-ordinary-copy", {0, 94, 9}).success &&
              balance(guests, alice, 94) == 1 && protected_count(guests, alice, 94) == 1,
          "An ordinary duplicate can be consumed without consuming the protected copy");
  require(guests.change_equipment(alice, "equip-protected-unique",
                                  equipment_operation::equip_from_inventory,
                                  {{0, 94, 9}}).committed &&
              guests.consume_equipped(alice, "consume-protected-copy", {0, 94, 9}).error ==
                  "protected-unique" &&
              balance(guests, alice, 94) == 1 && protected_count(guests, alice, 94) == 1,
          "The last protected copy cannot be consumed through the player economy");
}
}  // namespace

int main() {
  try {
    protected_grant_lifecycle();
    std::cout << "Protected Unique grant and lifecycle passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
