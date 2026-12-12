#include "store/guests.hpp"

#include <atomic>
#include <chrono>
#include <exception>
#include <filesystem>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <thread>

namespace equipment_operation = florr::store::equipment_operation;

namespace {
void require(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}
struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() /
      ("world-store-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};
struct Database {
  sqlite3* value{};
  explicit Database(const std::filesystem::path& path) {
    require(sqlite3_open(path.string().c_str(), &value) == SQLITE_OK, "Cannot open test database");
  }
  ~Database() { sqlite3_close(value); }
  void execute(const char* sql) {
    require(sqlite3_exec(value, sql, nullptr, nullptr, nullptr) == SQLITE_OK,
            "Cannot install database fixture");
  }
  std::int64_t scalar(const char* sql) {
    sqlite3_stmt* statement{};
    require(sqlite3_prepare_v2(value, sql, -1, &statement, nullptr) == SQLITE_OK,
            "Cannot prepare database inspection");
    const auto rc = sqlite3_step(statement);
    const auto result = sqlite3_column_int64(statement, 0);
    sqlite3_finalize(statement);
    require(rc == SQLITE_ROW, "Database inspection returned no row");
    return result;
  }
};

auto fixed_craft_roll(double value, std::uint32_t failure_loss) {
  return [=] { return florr::store::CraftRoll{value, failure_loss}; };
}

void identities_and_restart(const std::filesystem::path& path) {
  std::string first, second;
  {
    florr::store::Guests guests(path);
    const auto fresh = guests.identify("");
    require(!fresh.restored && fresh.token.size() == 64,
            "New guest must receive a generated token");
    require(fresh.token.find_first_not_of("0123456789abcdef") == std::string::npos,
            "Generated token must be ASCII hex");
    first = fresh.token;
    const auto restored = guests.identify(first);
    require(restored.restored && restored.token == first,
            "Existing token must restore the same guest");
    const auto unknown = guests.identify("untrusted-unknown-token");
    require(!unknown.restored && unknown.token != "untrusted-unknown-token" &&
                unknown.token != first,
            "Unknown token must not be adopted as an account identifier");
    second = unknown.token;
    const auto separate = guests.identify("");
    require(!separate.restored && separate.token != first && separate.token != second,
            "Separate anonymous contexts must receive separate identities");
    const auto starter = guests.inventory(first);
    require(guests.profile_version(first) == 1 && starter.size() == 2 && starter[0].type == 1 &&
                starter[0].rarity == 0 && starter[0].count == 5 && starter[1].type == 5 &&
                starter[1].rarity == 0 && starter[1].count == 1,
            "Fresh profile owns exactly five Common Basic and one Common Rose");
    const auto equipped = guests.equipment(first);
    require(equipped.size() == 5 && guests.ensure_starter(first),
            "Initial starter grant equips five Basic and can be retried");
    for (std::size_t slot = 0; slot < equipped.size(); ++slot) {
      require(equipped[slot].slot == slot && equipped[slot].type == 1 && equipped[slot].rarity == 0,
              "Five active starter slots refer to owned Common Basic copies");
    }
    require(guests.profile_version(first) == 1 && guests.pickup_count() == 0 &&
                guests.pending_pickups(first).empty() && !guests.ensure_starter("unknown"),
            "Starter retries never duplicate ownership or create pickup operations");
    const auto pickup = guests.pickup(first, "persistent-world/drop/1", 5, 1);
    require(pickup.committed && !pickup.replayed && pickup.count == 1 && pickup.version == 2,
            "Pickup must commit inventory and profile version");
    const auto replay = guests.pickup(first, "persistent-world/drop/1", 5, 1);
    require(replay.committed && replay.replayed && replay.count == 1 && replay.version == 2 &&
                guests.pickup_count() == 1,
            "Repeating a committed drop may return its result but must not credit it again");
    require(!guests.pickup(second, "persistent-world/drop/1", 5, 1).committed,
            "A second account must not receive an already claimed drop");
    require(guests.pickup(first, "persistent-world/drop/1", 1, 1).error == "operation-conflict",
            "Same operation key with changed item must be rejected");
    require(guests.pickup(first, "persistent-world/drop/1", 5, 1, 2).error == "operation-conflict",
            "Same operation key with changed count must be rejected");
    require(guests.pickup(first, "persistent-world/drop/1", 5, 1, 1, "other-rules").error ==
                "operation-conflict",
            "Rule identity belongs to the operation fingerprint");
    require(!guests.pickup("unknown", "persistent-world/drop/2", 5, 1).committed,
            "Unknown account must not create inventory");
    require(!guests.pickup(first, "", 5, 1).committed &&
                !guests.pickup(first, "invalid-type", 0, 1).committed &&
                !guests.pickup(first, "invalid-rarity", 1, 10).committed &&
                !guests.pickup(first, "invalid-count", 1, 0, -1).committed,
            "Invalid pickup parameters must not commit");
    const auto outbox = guests.pending_pickups(first);
    require(outbox.size() == 1 && outbox[0].key == "persistent-world/drop/1" &&
                outbox[0].type == 5 && outbox[0].count == 1 && outbox[0].version == 2 &&
                guests.pending_pickups(second).empty(),
            "Only the committed owner's result belongs in their outbox");
  }
  {
    florr::store::Guests reopened(path);
    require(reopened.identify(first).restored && reopened.identify(second).restored,
            "Committed guest identities must survive host restart");
    const auto inventory = reopened.inventory(first);
    require(inventory.size() == 3 && inventory[0].type == 1 && inventory[0].count == 5 &&
                inventory[1].type == 5 && inventory[1].rarity == 0 && inventory[1].count == 1 &&
                inventory[2].type == 5 && inventory[2].rarity == 1 && inventory[2].count == 1 &&
                reopened.profile_version(first) == 2 && reopened.equipment(first).size() == 5 &&
                reopened.pending_pickups(first).size() == 1 && reopened.pickup_count() == 1,
            "Committed inventory, version and outbox must survive restart");
    require(reopened.pickup(first, "persistent-world/drop/1", 5, 1).replayed,
            "A restarted host must not credit the same drop twice");
    reopened.acknowledge_pickup(second, "persistent-world/drop/1");
    require(reopened.pending_pickups(first).size() == 1,
            "Another account cannot acknowledge an owner's notification");
    reopened.acknowledge_pickup(first, "persistent-world/drop/1");
    reopened.acknowledge_pickup(first, "persistent-world/drop/1");
    require(reopened.pending_pickups(first).empty() && reopened.pickup_count() == 1,
            "Acknowledgement is idempotent and cannot change committed inventory");
  }
  Database inspect(path);
  require(inspect.scalar("PRAGMA user_version") == 21 &&
              inspect.scalar("SELECT count(*) FROM schema_migrations") == 21 &&
              inspect.scalar("SELECT count(*) FROM pickup_operations") == 1,
          "Database must record versioned migrations and exactly one immutable operation");
  require(sqlite3_exec(inspect.value, "DELETE FROM pickup_operations", nullptr, nullptr, nullptr) !=
              SQLITE_OK,
          "Committed operation ledger must be immutable");
}

void concurrent_claim(const std::filesystem::path& path) {
  florr::store::Guests first(path), second(path);
  const auto a = first.identify("").token;
  const auto b = second.identify("").token;
  std::atomic<unsigned> ready{};
  florr::store::PickupResult result_a, result_b;
  std::exception_ptr error_a, error_b;
  auto claim = [&](florr::store::Guests& store, const std::string& token,
                   florr::store::PickupResult& result, std::exception_ptr& error) {
    ++ready;
    while (ready.load() != 2) {
      std::this_thread::yield();
    }
    try {
      result = store.pickup(token, "shared-world/contested-drop", 1, 1);
    } catch (...) {
      error = std::current_exception();
    }
  };
  std::thread one(claim, std::ref(first), std::cref(a), std::ref(result_a), std::ref(error_a));
  std::thread two(claim, std::ref(second), std::cref(b), std::ref(result_b), std::ref(error_b));
  one.join();
  two.join();
  require(!error_a && !error_b, "Concurrent pickup writers must serialize within busy timeout");
  require(result_a.committed != result_b.committed && first.pickup_count() == 1,
          "Two accounts racing on independent SQLite connections must produce one winner");
  const auto inventory_a = first.inventory(a);
  const auto inventory_b = first.inventory(b);
  require(inventory_a.size() + inventory_b.size() == 5,
          "A contested drop must credit only the winning account");
}

void failure_boundaries(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto account = guests.identify("").token;
  Database control(path);
  control.execute("CREATE TRIGGER fail_outbox BEFORE INSERT ON pickup_outbox "
                  "BEGIN SELECT RAISE(ABORT,'injected failure before commit'); END;");
  bool failed = false;
  try {
    (void)guests.pickup(account, "rollback-drop", 9, 1);
  } catch (const std::runtime_error&) {
    failed = true;
  }
  require(failed && guests.inventory(account).size() == 2 && guests.profile_version(account) == 1 &&
              guests.pickup_count() == 0 && guests.pending_pickups(account).empty(),
          "Failure after inventory writes must roll back balance, version, operation and outbox");
  control.execute("DROP TRIGGER fail_outbox;");
  require(guests.pickup(account, "rollback-drop", 9, 1).committed,
          "Retry after a failed transaction must commit exactly once");
  const auto maximum = std::numeric_limits<std::int64_t>::max();
  require(guests.pickup(account, "fill-limit", 1, 1, maximum).committed,
          "The largest representable inventory count must stay an integer");
  require(guests.pickup(account, "overflow", 1, 1).error == "integer-overflow" &&
              guests.pickup_count() == 2,
          "Overflow must not promote SQLite integers to floating point or commit an operation");
  control.execute("UPDATE profiles SET version=9223372036854775807;");
  require(guests.pickup(account, "version-overflow", 5, 1).error == "integer-overflow" &&
              guests.pickup_count() == 2,
          "Profile version overflow must reject without creating inventory");
  control.execute("BEGIN IMMEDIATE;");
  const auto start = std::chrono::steady_clock::now();
  bool busy = false;
  try {
    (void)guests.pickup(account, "busy-drop", 5, 1);
  } catch (const std::runtime_error&) {
    busy = true;
  }
  const auto elapsed = std::chrono::steady_clock::now() - start;
  control.execute("ROLLBACK;");
  require(busy && elapsed < std::chrono::seconds(2) && guests.pickup_count() == 2,
          "A locked database must fail within a bounded wait without leaving a transaction");
}

void starter_for_existing_accounts(const std::filesystem::path& path) {
  {
    // Version 2 accounts already own loot but have never received a starter.
    Database old(path);
    old.execute("CREATE TABLE guests(token TEXT PRIMARY KEY);"
                "INSERT INTO guests VALUES('existing-account');"
                "CREATE TABLE profiles(account TEXT PRIMARY KEY,version INTEGER NOT NULL);"
                "INSERT INTO profiles VALUES('existing-account',7);"
                "CREATE TABLE inventory(account TEXT,type INTEGER,rarity INTEGER,count INTEGER,"
                "PRIMARY KEY(account,type,rarity));"
                "INSERT INTO inventory VALUES('existing-account',1,0,2),('existing-account',5,0,3);"
                "CREATE TABLE schema_migrations(version INTEGER PRIMARY KEY,checksum TEXT);"
                "PRAGMA user_version=2;");
  }
  florr::store::Guests first(path), second(path);
  Database control(path);
  control.execute("CREATE TRIGGER fail_starter BEFORE INSERT ON equipment "
                  "BEGIN SELECT RAISE(ABORT,'injected starter failure'); END;");
  bool failed{};
  try {
    (void)first.identify("existing-account");
  } catch (const std::runtime_error&) {
    failed = true;
  }
  auto inventory = first.inventory("existing-account");
  require(failed && inventory.size() == 2 && inventory[0].count == 2 && inventory[1].count == 3 &&
              first.profile_version("existing-account") == 7 &&
              first.equipment("existing-account").empty(),
          "Starter failure rolls back both item grants, equipment, version and marker");
  control.execute("DROP TRIGGER fail_starter;");
  std::atomic<unsigned> ready{};
  std::exception_ptr errors[2];
  auto admit = [&](florr::store::Guests& guests, unsigned index) {
    ++ready;
    while (ready.load() != 2) {
      std::this_thread::yield();
    }
    try {
      require(guests.identify("existing-account").restored, "Existing identity must restore");
    } catch (...) {
      errors[index] = std::current_exception();
    }
  };
  std::thread one(admit, std::ref(first), 0), two(admit, std::ref(second), 1);
  one.join();
  two.join();
  inventory = first.inventory("existing-account");
  require(!errors[0] && !errors[1] && inventory.size() == 2 && inventory[0].count == 7 &&
              inventory[1].count == 4 && first.profile_version("existing-account") == 8 &&
              first.equipment("existing-account").size() == 5,
          "Concurrent admissions grant an old account exactly once and preserve earned loot");
}

std::int64_t item_count(florr::store::Guests& guests, const std::string& token, std::uint32_t type,
                        int rarity) {
  for (const auto& item : guests.inventory(token)) {
    if (item.type == type && item.rarity == rarity) {
      return item.count;
    }
  }
  return 0;
}

void equipment_and_crafting(const std::filesystem::path& path) {
  std::string token;
  std::uint64_t version{};
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    const auto unequip = guests.change_equipment(
        token, "unequip", equipment_operation::unequip_to_inventory, {{0, 1, 0}});
    require(unequip.committed && guests.equipment(token).size() == 4 &&
                item_count(guests, token, 1, 0) == 5,
            "Unequipping releases a copy without changing total ownership");
    require(guests.change_equipment(token, "unequip", equipment_operation::unequip_to_inventory,
                                    {{0, 1, 0}})
                    .replayed &&
                guests.change_equipment(token, "unequip", equipment_operation::unequip_to_inventory,
                                        {{1, 1, 0}})
                        .error == "operation-conflict",
            "Equipment retries must be idempotent and bind their original arguments");
    require(guests.change_equipment(token, "equip", equipment_operation::equip_from_inventory,
                                    {{0, 5, 0}})
                    .committed &&
                guests.change_equipment(token, "duplicate",
                                        equipment_operation::equip_from_inventory, {{5, 5, 0}})
                        .error == "item-not-available" &&
                guests.change_equipment(token, "locked", equipment_operation::equip_from_inventory,
                                        {{10, 1, 0}})
                        .error == "invalid-equipment",
            "Only owned free copies and unlocked equipment slots may be assigned");
    require(
        guests.change_equipment(token, "reserve", equipment_operation::assign_secondary,
                                {{5, 1, 0}})
                .committed &&
            guests
                .change_equipment(token, "swap", equipment_operation::swap, {{0, 5, 0}, {5, 1, 0}})
                .committed &&
            guests.equipment(token).back() == florr::store::EquipmentEntry{5, 5, 0},
        "Main and reserve slots swap their descriptors atomically");
    const auto before = guests.profile_version(token);
    require(
        guests.change_equipment(token, "stale", equipment_operation::swap, {{0, 5, 0}, {5, 1, 0}})
                    .error == "stale-equipment" &&
            guests.profile_version(token) == before,
        "Stale equipment actions cannot alter the loadout or profile version");
    require(guests.pickup(token, "craft-materials", 5, 0, 9).committed,
            "Craft material fixture failed");
    const auto success = guests.craft(token, "success", 5, 0, 5, 10, fixed_craft_roll(0.0, 1));
    require(success.committed && success.success && success.produced == 1 &&
                success.consumed == 5 && item_count(guests, token, 5, 0) == 5 &&
                item_count(guests, token, 5, 1) == 1,
            "Successful craft consumes five free copies and produces the next rarity");
    const auto replay = guests.craft(token, "success", 5, 0, 5, 10, fixed_craft_roll(0.99, 4));
    require(replay.replayed && replay.success && replay.version == success.version &&
                item_count(guests, token, 5, 0) == 5,
            "Retrying a craft must preserve its result rather than roll or spend again");
    require(guests.craft(token, "protected", 5, 0, 5, 5, fixed_craft_roll(0.0, 1)).error ==
                "insufficient-materials",
            "Reserve equipment is protected from crafting just like active equipment");
    require(guests
                .change_equipment(token, "release", equipment_operation::unequip_to_inventory,
                                  {{5, 5, 0}})
                .committed,
            "Cannot release reserve craft material");
    const auto failure = guests.craft(token, "failure", 5, 0, 5, 5, fixed_craft_roll(0.99, 3));
    require(failure.committed && !failure.success && failure.consumed == 3 &&
                failure.produced == 0 && item_count(guests, token, 5, 0) == 2 &&
                item_count(guests, token, 5, 1) == 1,
            "Failed craft loses its committed material count without granting an upgrade");
    require(guests.craft(token, "bad", 5, 0, 4, 500, fixed_craft_roll(0.0, 1)).error ==
                    "invalid-craft" &&
                guests.craft(token, "basic", 1, 0, 5, 5, fixed_craft_roll(0.0, 1)).error ==
                    "invalid-craft",
            "Untrusted material counts and noncraftable Common Basic must be rejected");

    Database control(path);
    control.execute("CREATE TRIGGER fail_economy BEFORE INSERT ON economy_operations "
                    "BEGIN SELECT RAISE(ABORT,'injected economy failure'); END;");
    bool failed{};
    try {
      (void)guests.change_equipment(token, "rollback", equipment_operation::unequip_to_inventory,
                                    {{0, 1, 0}});
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.equipment(token).size() == 5,
            "Failed ledger insertion must roll back equipment changes");
    control.execute("DROP TRIGGER fail_economy;");
    version = guests.profile_version(token);
  }
  florr::store::Guests reopened(path);
  require(reopened.identify(token).restored && reopened.profile_version(token) == version &&
              reopened.equipment(token).size() == 5 && item_count(reopened, token, 5, 0) == 2 &&
              item_count(reopened, token, 5, 1) == 1 &&
              reopened.craft(token, "failure", 5, 0, 5, 5, fixed_craft_roll(0.0, 1)).replayed,
          "Equipment, crafted inventory and original operation results survive restart");
}

void batch_crafting(const std::filesystem::path& path) {
  std::string token;
  std::uint64_t version{};
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    require(guests.pickup(token, "materials", 5, 0, 24).committed &&
                guests
                    .change_equipment(token, "active", equipment_operation::equip_from_inventory,
                                      {{0, 5, 0}})
                    .committed &&
                guests
                    .change_equipment(token, "reserve", equipment_operation::equip_from_inventory,
                                      {{5, 5, 0}})
                    .committed,
            "Cannot seed protected batch materials");
    unsigned draws{};
    const auto success = [&] {
      ++draws;
      return florr::store::CraftRoll{0, 1};
    };
    const auto before = guests.profile_version(token);
    const auto partial = guests.craft(token, "partial", 5, 0, 17, 23, success);
    require(partial.committed && partial.success && partial.produced == 3 &&
                partial.consumed == 15 && draws == 3 && partial.version == before + 1 &&
                item_count(guests, token, 5, 0) == 10 && item_count(guests, token, 5, 1) == 3,
            "A partial batch uses only selected copies and commits one aggregate result");
    draws = 0;
    require(guests.craft(token, "partial", 5, 0, 17, 23, success).replayed && draws == 0 &&
                guests.profile_version(token) == partial.version &&
                guests.craft(token, "partial", 5, 0, 18, 23, success).error == "operation-conflict",
            "Batch retries must neither reroll nor accept a changed selection");
    require(guests.craft(token, "protected", 5, 0, 9, 1000, success).error ==
                    "insufficient-materials" &&
                draws == 0,
            "A stale or forged count cannot spend active or reserve equipment");
    const auto all = guests.craft(token, "all", 5, 0, 8, 8, success);
    require(all.committed && all.produced == 1 && all.consumed == 5 &&
                item_count(guests, token, 5, 0) == 5 && item_count(guests, token, 5, 1) == 4 &&
                guests.equipment(token).front() == florr::store::EquipmentEntry{0, 5, 0} &&
                guests.equipment(token).back() == florr::store::EquipmentEntry{5, 5, 0},
            "Craft-all must leave fewer than five free copies and protect both equipment rows");
    version = all.version;

    require(guests.pickup(token, "rare-air", 48, 2, 36).committed,
            "Cannot seed the Craft-All recording's nonmultiple selection");
    draws = 0;
    const auto mixed = guests.craft(token, "mixed", 48, 2, 36, 36, [&] {
      const auto index = draws++;
      return florr::store::CraftRoll{index == 1 || index == 2 ? 0.0 : 0.99, index == 0 ? 1u : 4u};
    });
    require(mixed.committed && mixed.success && mixed.produced == 2 && mixed.consumed == 35 &&
                draws == 9 && item_count(guests, token, 48, 2) == 1 &&
                item_count(guests, token, 48, 3) == 2,
            "Failed survivors must be retried, matching the recorded 36 -> 2, loss 35 aggregate");
    require(guests.pickup(token, "epic-air", 48, 3, 12).committed,
            "Cannot seed an all-failure batch");
    const auto failure = guests.craft(token, "failure", 48, 3, 14, 14, fixed_craft_roll(0.99, 4));
    require(failure.committed && !failure.success && failure.produced == 0 &&
                failure.consumed == 12 && item_count(guests, token, 48, 3) == 2 &&
                item_count(guests, token, 48, 4) == 0,
            "An all-failure batch must report zero outputs and the full material loss");

    require(guests.pickup(token, "rollback-air", 48, 2, 35).committed,
            "Cannot seed batch rollback");
    const auto rollback_version = guests.profile_version(token);
    Database control(path);
    control.execute("CREATE TRIGGER fail_batch BEFORE INSERT ON economy_operations "
                    "BEGIN SELECT RAISE(ABORT,'injected batch failure'); END;");
    bool failed{};
    try {
      (void)guests.craft(token, "rollback", 48, 2, 36, 36, success);
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.profile_version(token) == rollback_version &&
                item_count(guests, token, 48, 2) == 36 && item_count(guests, token, 48, 3) == 2,
            "A ledger failure must roll back every output and material in the batch");
    control.execute("DROP TRIGGER fail_batch;");
    draws = 0;
    const auto invalid = guests.craft(token, "invalid-roll", 48, 2, 36, 36, [&] {
      return florr::store::CraftRoll{++draws == 2 ? std::numeric_limits<double>::quiet_NaN() : 0,
                                     1};
    });
    require(invalid.error == "invalid-craft" && item_count(guests, token, 48, 2) == 36 &&
                guests.profile_version(token) == rollback_version,
            "An invalid later draw must discard the entire batch");
    require(
        guests.pickup(token, "target-limit", 48, 3, std::numeric_limits<std::uint32_t>::max() - 3LL)
            .committed,
        "Cannot seed the batch output limit");
    require(guests.craft(token, "overflow", 48, 2, 10, 36, success).error == "inventory-overflow" &&
                item_count(guests, token, 48, 2) == 36 &&
                item_count(guests, token, 48, 3) == std::numeric_limits<std::uint32_t>::max() - 1LL,
            "Overflow on a later output must not commit an earlier part of the batch");
  }
  florr::store::Guests reopened(path);
  const auto replay = reopened.craft(token, "all", 5, 0, 8, 8, []() -> florr::store::CraftRoll {
    throw std::runtime_error("A durable replay must never draw");
  });
  require(replay.replayed && replay.version == version && replay.produced == 1 &&
              replay.consumed == 5 && item_count(reopened, token, 5, 0) == 5,
          "The complete batch result must survive restart");
}

void concurrent_crafting(const std::filesystem::path& path) {
  florr::store::Guests first(path), second(path);
  const auto token = first.identify("").token;
  require(first.pickup(token, "materials", 5, 0, 24).committed, "Material fixture failed");
  std::atomic<unsigned> ready{};
  florr::store::EconomyResult results[2];
  std::exception_ptr errors[2];
  auto attempt = [&](florr::store::Guests& guests, unsigned index) {
    ++ready;
    while (ready.load() != 2) {
      std::this_thread::yield();
    }
    try {
      results[index] = guests.craft(token, "attempt-" + std::to_string(index), 5, 0, 25, 25,
                                    fixed_craft_roll(0.0, 1));
    } catch (...) {
      errors[index] = std::current_exception();
    }
  };
  std::thread one(attempt, std::ref(first), 0), two(attempt, std::ref(second), 1);
  one.join();
  two.join();
  require(!errors[0] && !errors[1] && results[0].committed != results[1].committed &&
              item_count(first, token, 5, 0) == 0 && item_count(first, token, 5, 1) == 5,
          "Concurrent batches cannot spend the same twenty-five materials twice");
}

void migrations(const std::filesystem::path& path) {
  {
    Database old(path);
    old.execute(
        "CREATE TABLE guests(token TEXT PRIMARY KEY,"
        "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
        "INSERT INTO guests(token) VALUES('preserved-v1-identity'); PRAGMA user_version=1;");
  }
  {
    florr::store::Guests migrated(path);
    require(migrated.identify("preserved-v1-identity").restored &&
                migrated.profile_version("preserved-v1-identity") == 1 &&
                migrated.inventory("preserved-v1-identity").size() == 2 &&
                migrated.pickup("preserved-v1-identity", "post-migration", 1, 1).committed,
            "Schema 1 migration retains credentials and grants the starter once on admission");
    require(migrated.experience("preserved-v1-identity") == 0,
            "Migrated accounts must start with no experience");
  }
  {
    Database future(path);
    future.execute("PRAGMA user_version=99;");
  }
  bool rejected = false;
  try {
    florr::store::Guests future(path);
  } catch (const std::runtime_error&) {
    rejected = true;
  }
  require(rejected, "Future schemas must fail instead of being silently downgraded");
  Database inspect(path);
  require(inspect.scalar("PRAGMA user_version") == 99 &&
              inspect.scalar("SELECT count(*) FROM pickup_operations") == 1,
          "Rejecting a future schema must leave committed data unchanged");
}

void mob_experience(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto account = guests.identify("").token;
  require(guests.experience(account) == 0, "A new account must start with no experience");
  guests.record_mob_defeat(account, "defeat-1", 1, 0, 9);
  require(guests.experience(account) == 9, "The defeat must increase total experience");

  Database control(path);
  control.execute("CREATE TRIGGER fail_xp BEFORE UPDATE OF experience ON profiles "
                  "BEGIN SELECT RAISE(ABORT, 'injected write failure'); END;");
  bool rejected = false;
  try {
    guests.record_mob_defeat(account, "defeat-2", 1, 0, 1);
  } catch (const std::runtime_error&) {
    rejected = true;
  }
  require(rejected && guests.mob_defeats(account).front().count == 1 &&
              guests.profile_version(account) == 2 && guests.experience(account) == 9,
          "A failed XP write must roll back the defeat count and profile version");
  control.execute("DROP TRIGGER fail_xp;");
  guests.record_mob_defeat(account, "defeat-2", 1, 0, 1);
  require(guests.experience(account) == 10 && guests.mob_defeats(account).front().count == 2,
          "A rolled-back defeat must remain retryable");

  guests.record_mob_defeat(account, "defeat-3", 1, 0, std::numeric_limits<std::uint32_t>::max());
  require(guests.experience(account) == 4'294'967'305, "Total XP must retain more than 32 bits");
  control.execute("UPDATE profiles SET experience=9007199254740990;");
  guests.record_mob_defeat(account, "defeat-4", 1, 0, 10);
  require(guests.experience(account) == 9'007'199'254'740'991 &&
              guests.mob_defeats(account).front().count == 4,
          "XP must stay exactly representable in the client while Gallery credits continue");
}
void permanent_nickname(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto first = guests.identify("").token;
  const auto second = guests.identify("").token;
  require(guests.name(first).empty() && guests.name(second).empty(),
          "Fresh profiles unexpectedly carried a nickname");
  for (const std::string invalid :
       {"", "ab", "abcdefghijklmn", "ab cd", "a__bc", "a--bc", "_-_-", "abc\n", "a-b", "___"}) {
    const auto result = guests.set_name(first, invalid);
    require(!result.committed && result.error == "invalid-name", "Invalid nickname was accepted");
  }
  require(guests.name(first).empty(), "Rejected nickname changed the stored profile");

  const auto version = guests.profile_version(first);
  const auto accepted = guests.set_name(first, "Flower_1");
  require(accepted.committed && !accepted.replayed && accepted.name == "Flower_1" &&
              accepted.version == version + 1 && guests.name(first) == "Flower_1",
          "Valid nickname was not committed once with a profile version advance");
  const auto retried = guests.set_name(first, "Flower_1");
  require(retried.committed && retried.replayed && retried.version == accepted.version,
          "An identical nickname retry must be idempotent");
  const auto changed = guests.set_name(first, "Flower_2");
  require(!changed.committed && changed.error == "name-permanent" &&
              guests.name(first) == "Flower_1",
          "A permanent nickname was replaced");
  const auto taken = guests.set_name(second, "flower_1");
  require(!taken.committed && taken.error == "name-taken" && guests.name(second).empty(),
          "Case-insensitive duplicate nickname was accepted");
  const auto other = guests.set_name(second, "Second_F");
  require(other.committed && other.name == "Second_F", "Second account could not choose a name");
  {
    florr::store::Guests reopened(path);
    require(reopened.name(first) == "Flower_1" && reopened.name(second) == "Second_F",
            "Nicknames did not survive a store restart");
  }
}
}  // namespace

void world_progress_restart(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    require(!guests.world_progress(token) && guests.visited_maps(token).empty(),
            "Fresh account has no fabricated checkpoint or visited map");
    guests.save_world_progress(token, {"desert", "garden", "garden/10/161", 10, 123, 2, true});
    const auto before = guests.profile_version(token);
    guests.save_world_progress(token, {"factory", "garden", "garden/10/161", 10, 123, 3, true});
    require(guests.profile_version(token) == before + 1 && guests.pickup_count() == 0 &&
                guests.visited_maps(token) == std::vector<std::string>{"desert", "factory"},
            "A first map visit must refresh the profile without minting an economic result");
    guests.save_world_progress(token, {"factory", "garden", "garden/10/161", 10, 124, 4, true});
    require(guests.profile_version(token) == before + 1,
            "Checkpoint updates in an already visited map must not repeatedly refresh the profile");
    Database fault(path);
    fault.execute(
        "CREATE TRIGGER fail_world_progress BEFORE UPDATE ON world_progress BEGIN SELECT RAISE(ABORT,'injected'); END;");
    bool rejected = false;
    try {
      guests.save_world_progress(token, {"ocean", "", "", 0, 0, 0, true});
    } catch (const std::exception&) {
      rejected = true;
    }
    require(rejected && guests.world_progress(token)->map_id == "factory" &&
                guests.profile_version(token) == before + 1 &&
                guests.visited_maps(token) == std::vector<std::string>{"desert", "factory"},
            "Failed progress transaction must preserve location and cannot unlock a visited map");
  }
  florr::store::Guests reopened(path);
  const auto restored = reopened.world_progress(token);
  require(restored && restored->map_id == "factory" && restored->checkpoint_map == "garden" &&
              restored->checkpoint_id == "garden/10/161" && restored->death_count == 4 &&
              reopened.visited_maps(token) == std::vector<std::string>{"desert", "factory"},
          "Map ownership and checkpoint identity must survive database restart");
}

void saved_loadouts(const std::filesystem::path& path) {
  using florr::store::EquipmentEntry;
  using florr::store::SavedLoadout;
  std::string token;
  std::uint64_t version{};
  const SavedLoadout desired{1, {{0, 5, 0}, {5, 1, 0}}, 0};
  const SavedLoadout missing{19, {{0, 118, 9}, {19, 5, 9}}, 0.75f};
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    const auto initial = guests.settings(token);
    require(initial.loadouts.empty() && initial.auto_save && !initial.selected_loadout,
            "New profiles have no fabricated saved loadouts or selected preset");
    const auto equipped = guests.equipment(token);
    const auto saved = guests.save_settings(token, "save", {missing, desired}, false);
    require(saved.committed && saved.success && guests.equipment(token) == equipped &&
                item_count(guests, token, 118, 9) == 0,
            "Saving desired presets never equips, grants or consumes their descriptors");
    auto settings = guests.settings(token);
    require(settings.loadouts == std::vector<SavedLoadout>{desired, missing} && !settings.auto_save,
            "Twenty saved slots retain desired equipment, locked indexes and each zoom value");
    require(guests.save_settings(token, "save", {desired, missing}, false).replayed &&
                guests.save_settings(token, "save", {desired}, false).error == "operation-conflict",
            "Settings replay binds all saved slots and permits canonical input order");
    auto padded = desired;
    padded.equipment.clear();
    for (std::uint32_t slot = 0; slot < 20; ++slot) padded.equipment.push_back({slot, 0, 0});
    padded.equipment[0] = desired.equipment[0];
    padded.equipment[5] = desired.equipment[1];
    require(guests.save_settings(token, "save", {padded, missing}, false).replayed,
            "Native twenty-descriptor presets normalize empty slots without conflicting with sparse saves");
    require(
        guests.change_equipment(token, "load", equipment_operation::select_loadout, {{0, 5, 0}}, 1)
                .committed &&
            guests.settings(token).selected_loadout == 1 &&
            guests.settings(token).loadouts[0] == desired && !guests.settings(token).auto_save,
        "Loading actual equipment selects the slot without replacing the desired preset");
    require(guests.change_equipment(token, "missing", equipment_operation::select_loadout,
                                    missing.equipment, 19)
                        .error == "invalid-equipment" &&
                guests.change_equipment(token, "unowned", equipment_operation::select_loadout,
                                        {{0, 118, 9}}, 19)
                        .error == "item-not-available" &&
                guests.change_equipment(token, "invalid-index", equipment_operation::select_loadout,
                                        {{0, 1, 0}}, 20)
                        .error == "invalid-equipment" &&
                guests.settings(token).selected_loadout == 1,
            "Unavailable items and invalid preset indexes cannot change the active selection");
    require(
        guests.change_equipment(token, "other", equipment_operation::select_loadout, {{0, 1, 0}}, 0)
                .committed &&
            guests
                .change_equipment(token, "load", equipment_operation::select_loadout, {{0, 5, 0}},
                                  1)
                .replayed &&
            guests.change_equipment(token, "load", equipment_operation::select_loadout, {{0, 5, 0}},
                                    2)
                    .error == "operation-conflict" &&
            guests.settings(token).selected_loadout == 0,
        "A replayed load cannot restore an old selection or acquire a different target");
    require(guests.save_settings(token, "empty", {{0, {}, 1}}).committed &&
                guests.save_settings(token, "auto", {}, true).committed &&
                guests.settings(token).loadouts.size() == 3 && guests.settings(token).auto_save,
            "Empty saved slots and the auto-save flag merge without discarding other presets");
    const auto before = guests.profile_version(token);
    require(guests.save_settings(token, "bad-index", {{20, {}, 1}}).error == "invalid-settings" &&
                guests.save_settings(token, "bad-zoom", {{0, {},
                  std::numeric_limits<float>::quiet_NaN()}}).error == "invalid-settings" &&
                guests.save_settings(token, "duplicate-index", {desired, desired}).error ==
                    "invalid-settings" &&
                guests.save_settings(token, "duplicate-slot", {{0, {{0, 1, 0}, {0, 5, 0}}, 1}}).error ==
                    "invalid-settings" && guests.profile_version(token) == before,
            "Invalid preset descriptors and zoom values cannot alter durable settings");
    Database fault(path);
    fault.execute("CREATE TRIGGER fail_settings BEFORE INSERT ON economy_operations "
                  "BEGIN SELECT RAISE(ABORT,'injected settings failure'); END;");
    bool settings_failed{}, selection_failed{};
    try {
      (void)guests.save_settings(token, "rollback-settings", {{1, {}, 2}}, false);
    } catch (const std::runtime_error&) {
      settings_failed = true;
    }
    try {
      (void)guests.change_equipment(token, "rollback-selection",
                                    equipment_operation::select_loadout, {{0, 5, 0}}, 19);
    } catch (const std::runtime_error&) {
      selection_failed = true;
    }
    settings = guests.settings(token);
    require(settings_failed && selection_failed && settings.auto_save &&
                settings.loadouts[1] == desired && settings.selected_loadout == 0 &&
                guests.equipment(token) == std::vector<EquipmentEntry>{{0, 1, 0}} &&
                guests.profile_version(token) == before,
            "Ledger failure rolls back presets, settings, selected slot and active equipment");
    fault.execute("DROP TRIGGER fail_settings;");
    version = guests.profile_version(token);
  }
  florr::store::Guests reopened(path);
  const auto settings = reopened.settings(token);
  require(settings.auto_save && settings.selected_loadout == 0 &&
              settings.loadouts == std::vector<SavedLoadout>{{0, {}, 1}, desired, missing} &&
              reopened.profile_version(token) == version &&
              reopened.save_settings(token, "save", {desired, missing}, false).replayed,
          "Saved loadouts, zoom, auto-save, selection and their request ledger survive restart");
}

void visited_maps_migration(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    guests.save_world_progress(token, {"ocean", "ocean", "ocean/checkpoint", 0, 0, 0, true});
  }
  {
    Database old(path);
    old.execute(
        "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
        "DROP TABLE world_settings; DROP TABLE starter_grant; DROP TABLE starter_grant_config;"
        "ALTER TABLE guests DROP COLUMN is_admin;"
        "DROP TABLE account_passwords; DROP TABLE account_bonus;"
        "DROP TABLE guild_invites; DROP TABLE blocked_accounts; DROP TABLE social_settings;"
        "PRAGMA defer_foreign_keys=ON; BEGIN;"
        "DROP TABLE guild_members; DROP TABLE guilds; COMMIT;"
        "DELETE FROM schema_migrations WHERE version>=12;"
        "DROP TABLE passkeys; DELETE FROM schema_migrations WHERE version=11;"
        "DROP TABLE saved_loadout_equipment; DROP TABLE saved_loadouts;"
        "DROP TABLE player_settings; DROP TABLE visited_maps;"
        "DELETE FROM schema_migrations WHERE version=10; PRAGMA user_version=9;");
  }
  florr::store::Guests migrated(path);
  require(migrated.identify(token).restored &&
              migrated.visited_maps(token) == std::vector<std::string>{"garden", "ocean"} &&
              migrated.settings(token).loadouts.empty(),
          "Schema 9 migration restores Garden and the current/checkpoint maps without inventing presets");
  Database inspect(path);
  require(inspect.scalar("PRAGMA user_version") == 21 &&
              inspect.scalar("SELECT count(*) FROM schema_migrations WHERE version=10") == 1,
          "Map and saved-loadout migration commits its schema version and checksum once");
}

void talent_transactions(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    require(guests.talents(token).empty(), "Fresh accounts have no talents");
    require(guests.change_talents(token, "no-points", 7).error == "insufficient-talent-points" &&
                guests.change_talents(token, "removed", 0).error == "invalid-talent" &&
                guests.change_talents(token, "missing-parent", 8).error == "talent-prerequisite",
            "Talent purchases validate points, current IDs and prerequisites");
    Database control(path);
    control.execute("UPDATE profiles SET experience=9007199254740991");
    require(guests
                .change_equipment(token, "reserve", equipment_operation::equip_from_inventory,
                                  {{5, 5, 0}})
                .committed,
            "Reserve fixture failed");
    require(guests.change_talents(token, "loadout6", 7).committed &&
                guests.equipment(token).back() == florr::store::EquipmentEntry{6, 5, 0} &&
                guests.change_talents(token, "loadout6", 7).replayed &&
                guests.change_talents(token, "loadout6", 12).error == "operation-conflict",
            "Talent purchases reindex reserve slots and replay without spending again");
    for (std::uint32_t id = 8; id <= 11; ++id) {
      require(guests.change_talents(token, "loadout-" + std::to_string(id), id).committed,
              "All Loadout ranks can be purchased");
    }
    require(guests.equipment(token).back() == florr::store::EquipmentEntry{10, 5, 0} &&
                guests.change_equipment(token, "unlocked-slot",
                                        equipment_operation::equip_from_inventory, {{19, 1, 0}})
                        .error == "item-not-available",
            "Ten active and ten reserve slots use their real unlocked indexes");
    require(guests.change_talents(token, "antennae", 86).committed &&
                guests.change_talents(token, "refund-loadout", 7, false).committed &&
                guests.talents(token).empty() &&
                guests.equipment(token).back() == florr::store::EquipmentEntry{5, 5, 0},
            "Refunding a parent cascades dependants and restores reserve slot indexes");
    require(guests.change_talents(token, "health", 12).committed, "Health purchase failed");
    const auto version = guests.profile_version(token);
    control.execute("CREATE TRIGGER fail_talent BEFORE INSERT ON economy_operations "
                    "BEGIN SELECT RAISE(ABORT,'injected talent failure'); END;");
    bool failed{};
    try {
      (void)guests.change_talents(token, "failed-reset", std::nullopt);
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.talents(token).contains(12) &&
                guests.profile_version(token) == version,
            "Failed reset rolls back talent state and the profile version");
    control.execute("DROP TRIGGER fail_talent");
  }
  florr::store::Guests reopened(path);
  require(reopened.talents(token).contains(12), "Talents survive process restart");
  require(reopened.change_talents(token, "reset", std::nullopt).committed &&
              reopened.talents(token).empty() &&
              reopened.change_talents(token, "reset", std::nullopt).replayed,
          "Reset is free, durable and idempotent");
}

int main() {
  try {
    TemporaryDirectory temporary;
    identities_and_restart(temporary.path / "identities.sqlite");
    permanent_nickname(temporary.path / "names.sqlite");
    concurrent_claim(temporary.path / "race.sqlite");
    failure_boundaries(temporary.path / "failure.sqlite");
    starter_for_existing_accounts(temporary.path / "starter.sqlite");
    migrations(temporary.path / "migration.sqlite");
    world_progress_restart(temporary.path / "world-progress.sqlite");
    visited_maps_migration(temporary.path / "visited-migration.sqlite");
    saved_loadouts(temporary.path / "saved-loadouts.sqlite");
    mob_experience(temporary.path / "progression.sqlite");
    equipment_and_crafting(temporary.path / "economy.sqlite");
    batch_crafting(temporary.path / "batch-craft.sqlite");
    concurrent_crafting(temporary.path / "craft-race.sqlite");
    talent_transactions(temporary.path / "talents.sqlite");
    std::cout
        << "Guest identity, pickup transactions, concurrency, rollback, restart and migrations passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
