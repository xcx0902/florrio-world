#include "store/guests.hpp"
#include "legacy_pickups.hpp"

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

constexpr char operation_tables[] =
    "SELECT count(*) FROM sqlite_master WHERE tbl_name IN "
    "('pickup_operations','pickup_outbox','mob_defeat_events','economy_operations','npc_operation_results')";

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
                reopened.pending_pickups(first).empty() && reopened.pickup_count() == 0,
            "A restart restores the full inventory without old pickup animations or claims");
  }
  Database inspect(path);
  require(inspect.scalar("PRAGMA user_version") == 59 &&
              inspect.scalar("SELECT count(*) FROM schema_migrations") == 59 &&
              inspect.scalar(operation_tables) == 0,
          "Pickup claims and notices must stay out of the save");
}

void retire_operation_tables(const std::filesystem::path& path) {
  using florr::store::Guests;
  std::string account;
  {
    Guests guests(path);
    account = guests.identify("").token;
    require(guests.pickup(account, "pending", 9, 1, 3).committed, "Cannot prepare legacy pickup");
    guests.record_mob_defeat(account, "kill", 1, 0, 42);
  }
  Database control(path);
  control.execute(legacy_pickups);
  control.execute(
      "PRAGMA foreign_keys=OFF;"
      "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
      "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
      "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
      "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
      "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
      "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
      "ALTER TABLE pickup_outbox ADD COLUMN account TEXT;"
      "ALTER TABLE pickup_outbox ADD COLUMN profile_version INTEGER;"
      "CREATE INDEX pickup_pending_account ON pickup_outbox(account,profile_version) WHERE delivered=0;"
      "INSERT INTO pickup_operations SELECT 1,account,version FROM profiles;"
      "INSERT INTO pickup_outbox SELECT id,0,account,profile_version FROM pickup_operations;"
      "INSERT INTO pickup_outbox(operation_id,delivered) VALUES(99,1);"
      "CREATE TABLE mob_defeat_events(key TEXT PRIMARY KEY,account TEXT) WITHOUT ROWID;"
      "INSERT INTO mob_defeat_events SELECT 'kill',account FROM profiles;"
      "CREATE TABLE economy_operations(account TEXT,operation_key TEXT);"
      "INSERT INTO economy_operations SELECT account,'trade' FROM profiles;"
      "CREATE TABLE npc_operation_results(account TEXT,operation_key TEXT);"
      "INSERT INTO npc_operation_results SELECT account,'trade' FROM profiles;"
      "INSERT INTO npc_accounts(account,trade_ready_at) SELECT account,12345 FROM profiles;"
      "DROP TABLE spawn_area_overrides; ALTER TABLE world_settings DROP COLUMN area_per_mob;"
      "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=31; PRAGMA user_version=30;");
  for (int attempt = 0; attempt < 2; ++attempt) {
    Guests migrated(path);
    require(control.scalar("PRAGMA user_version") == 59 &&
                control.scalar("SELECT count(*) FROM schema_migrations") == 59 &&
                control.scalar(operation_tables) == 0 &&
                control.scalar("SELECT count(*) FROM pragma_foreign_key_check") == 0,
            "Migration retires all five tables, their indexes and triggers exactly once");
    require(migrated.pending_pickups(account).empty() && migrated.experience(account) == 42 &&
                control.scalar("SELECT count FROM inventory WHERE type=9 AND rarity=1") == 3 &&
                control.scalar("SELECT count FROM mob_defeats WHERE type=1") == 1 &&
                control.scalar("SELECT trade_ready_at FROM npc_accounts") == 12345,
            "Retiring pending and orphaned notices preserves balances, kills and NPC cooldowns");
  }
}

void pickup_migration_and_batches(const std::filesystem::path& path) {
  using namespace florr::store;
  std::string first, second;
  {
    Guests guests(path);
    first = guests.identify("").token;
    second = guests.identify("").token;
    guests.pickup(first, "old", 9, 1);
    guests.acknowledge_pickup(first, "old");
    guests.pickup(first, "pending", 9, 1);
    guests.pickup(second, "other", 9, 1);
  }
  Database control(path);
  control.execute(legacy_pickups);
  control.execute(
      "INSERT INTO pickup_operations(account,profile_version) "
      "SELECT account,version FROM profiles WHERE version=3;"
      "INSERT INTO pickup_outbox(operation_id) SELECT id FROM pickup_operations;"
      "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
      "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
      "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
      "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
      "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
      "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
      "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
      "ALTER TABLE profiles DROP COLUMN equipment_slots;"
      "ALTER TABLE world_progress DROP COLUMN selected_map;"
      "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns;"
      "ALTER TABLE world_settings DROP COLUMN area_per_mob; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;"
      "ALTER TABLE world_settings DROP COLUMN forge_max_seconds;"
      "ALTER TABLE world_settings DROP COLUMN forge_min_seconds;"
      "ALTER TABLE world_settings DROP COLUMN initial_level;"
      "ALTER TABLE world_settings DROP COLUMN squad_level_limit;"
      "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=22; PRAGMA user_version=21;");
  Guests guests(path);
  require(guests.pending_pickups(first).empty() && guests.pending_pickups(second).empty() &&
              guests.pickup_count() == 0 && guests.profile_version(first) == 3,
          "Migration retains progress without restoring transient notifications");
  guests.pickup(second, "other-new", 9, 1);
  guests.acknowledge_pickup(first, "other-new");
  const auto before = guests.profile_version(first);
  const std::vector<PickupClaim> claims{{first, "a", 9, 1, 1}, {first, "b", 9, 1, 2},
                                        {second, "a", 9, 1, 1}, {first, "large", 9, 1, 4294967295}};
  control.execute("CREATE TRIGGER fail_second BEFORE UPDATE OF count ON inventory "
                  "WHEN NEW.type=9 AND NEW.count=5 BEGIN SELECT RAISE(ABORT,'second failed'); END;");
  bool failed = false;
  try {
    guests.claim_pickups(claims, "batch");
  } catch (const std::runtime_error&) {
    failed = true;
  }
  require(failed && guests.pickup_count() == 1 && guests.pending_pickups(first).empty(),
          "A failed batch must roll back every claim and notification");
  control.execute("DROP TRIGGER fail_second");
  const std::vector<bool> expected{true, true, false, false};
  require(guests.claim_pickups(claims, "batch") == expected &&
              guests.claim_pickups(claims, "batch") == expected && guests.pickup_count() == 3,
          "Batches enforce identity, replay and cumulative balance limits");
  guests.acknowledge_pickups_through(first, before + 1);
  const auto pending = guests.pending_pickups(first);
  require(pending.size() == 1 && pending.front().key == "b" &&
              guests.pending_pickups(second).size() == 1,
          "A receipt only covers the acknowledged account and profile version");
  const std::vector<DefeatReward> rewards{{first, "one", 1, 0, 11}, {first, "two", 1, 0, 12}};
  guests.record_mob_defeats(rewards);
  guests.record_mob_defeats(rewards);
  require(guests.experience(first) == 23, "A repeated defeat batch credits XP once");
}

void operation_lifetime(const std::filesystem::path& path) {
  using namespace florr::store;
  Guests guests(path);
  const auto account = guests.identify("").token;
  auto writer = guests.open_reward_writer();
  auto& simulation = guests.simulation_store();
  require(simulation.active_bonuses(100).empty() &&
              guests.activate_bonus(account, "bonus", 100).success &&
              simulation.active_bonuses(100).at(account) == 2 &&
              simulation.active_bonuses(100 + Bonus::duration).empty() &&
              simulation.active_bonuses(101).at(account) == 2,
          "The simulation must see newly activated bonuses, expiry and a rewound clock");
  std::vector<ProfileChange> changes;
  const auto initial = guests.profile_version(account);
  require(guests.profile_changes(account, initial, initial, changes) && changes.empty(),
          "Initial profile history must be empty");
  writer->pickup(account, "drop", 5, 0, 10);
  writer->record_mob_defeat(account, "mob", 1, 0, 7);
  require(simulation.profile_changes(account, initial, guests.profile_version(account), changes) &&
              changes.size() == 2 && changes[0].quantity == 10 && changes[1].experience == 7,
          "Committed WAL changes must reach the profile reader in version order");
  require(guests.trade(account, "trade", 5, 0, 100).success, "Trade fixture failed");
  require(!guests.profile_changes(account, initial, guests.profile_version(account), changes),
          "An untracked mutation must invalidate incremental projection");
  simulation.acknowledge_pickup(account, "drop");
  guests.prune_operations({"drop", "mob", "trade"}, {account});
  simulation.record_mob_defeat(account, "mob", 1, 0, 7);
  require(guests.experience(account) == 7 && guests.pending_pickups(account).empty() &&
              guests.pickup(account, "drop", 5, 0, 10).replayed &&
              writer->trade(account, "trade", 5, 0, 101).replayed,
          "Pruning must retain in-flight results across all connections");
  writer->pickup(account, "notice", 5, 1);
  guests.prune_operations({}, {account});
  require(guests.pickup_count() == 1 && guests.pending_pickups(account).size() == 1 &&
              simulation.trade(account, "trade", 5, 0, 101).error == "trade-cooldown",
          "Completed keys expire while pending notices and durable cooldowns remain");
  guests.prune_operations({}, {});
  require(guests.pickup_count() == 0 && guests.pending_pickups(account).empty(),
          "An expired session must release its remaining notifications");
  Database inspect(path);
  require(inspect.scalar(operation_tables) == 0,
          "Runtime operations must not accumulate in SQLite");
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
  control.execute("CREATE TABLE deferred_failure(account TEXT REFERENCES profiles(account) "
                  "DEFERRABLE INITIALLY DEFERRED);"
                  "CREATE TRIGGER fail_outbox AFTER UPDATE OF version ON profiles "
                  "BEGIN INSERT INTO deferred_failure VALUES('missing'); END;");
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
    old.execute(legacy_pickups);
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
    require(guests.pickup(token, "ultra-odds", 5, 6, 15).committed &&
                guests.pickup(token, "super-odds", 5, 7, 20).committed,
            "Cannot seed high-rarity craft odds fixtures");
    const auto ultra_fail = guests.craft(token, "ultra-fail", 5, 6, 5, 15, fixed_craft_roll(0.01, 1));
    const auto ultra_ok = guests.craft(token, "ultra-ok", 5, 6, 5, 14, fixed_craft_roll(0.0099, 1));
    const auto super_old_odds_fail =
        guests.craft(token, "super-old-odds", 5, 7, 5, 20, fixed_craft_roll(0.0049, 1));
    const auto super_edge_fail =
        guests.craft(token, "super-edge", 5, 7, 5, 19, fixed_craft_roll(0.001, 1));
    const auto super_ok = guests.craft(token, "super-ok", 5, 7, 5, 18, fixed_craft_roll(0.0009, 1));
    require(ultra_fail.committed && !ultra_fail.success && ultra_fail.consumed == 1 &&
                ultra_ok.committed && ultra_ok.success && ultra_ok.produced == 1 &&
                super_old_odds_fail.committed && !super_old_odds_fail.success &&
                super_old_odds_fail.consumed == 1 && super_edge_fail.committed &&
                !super_edge_fail.success && super_edge_fail.consumed == 1 &&
                super_ok.committed && super_ok.success && super_ok.produced == 1 &&
                item_count(guests, token, 5, 8) == 1,
            "Ultra->Super (1%) and Super->Eternal (0.1%) craft thresholds must match client odds");
    // Square (petal type 4) must always craft at 100% across every rarity.
    for (int r = 0; r <= 7; ++r) {
      require(guests.pickup(token, "sq-seed-" + std::to_string(r), 4, r, 5).committed,
              "Cannot seed Square craft materials");
      const auto sq = guests.craft(token, "sq-craft-" + std::to_string(r), 4, r, 5, 5,
                                   fixed_craft_roll(0.999999, 4));
      require(sq.committed && sq.success && sq.produced == 1 && sq.consumed == 5,
              "Square crafting must succeed 100% of the time at every rarity");
    }
    // Blood Sacrifice (petal type 108) Super -> Eternal (rarity 7) must craft at 100%,
    // while lower rarities (e.g. Ultra -> Super, rarity 6) keep standard odds.
    require(guests.pickup(token, "sac-seed-s", 108, 7, 5).committed &&
                guests.pickup(token, "sac-seed-u", 108, 6, 5).committed,
            "Cannot seed Blood Sacrifice craft materials");
    const auto sac_super =
        guests.craft(token, "sac-craft-s", 108, 7, 5, 5, fixed_craft_roll(0.999999, 4));
    const auto sac_ultra_fail =
        guests.craft(token, "sac-craft-u-fail", 108, 6, 5, 5, fixed_craft_roll(0.5, 1));
    require(sac_super.committed && sac_super.success && sac_super.produced == 1 &&
                sac_super.consumed == 5 && item_count(guests, token, 108, 8) == 1 &&
                sac_ultra_fail.committed && !sac_ultra_fail.success &&
                sac_ultra_fail.consumed == 1,
            "Super Blood Sacrifice must craft to Eternal at 100% while Ultra keeps normal odds");

    Database control(path);
    control.execute("CREATE TRIGGER fail_economy BEFORE UPDATE OF version ON profiles "
                    "BEGIN SELECT RAISE(ABORT,'injected economy failure'); END;");
    bool failed{};
    try {
      (void)guests.change_equipment(token, "rollback", equipment_operation::unequip_to_inventory,
                                    {{0, 1, 0}});
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.equipment(token).size() == 5,
            "Failed version update must roll back equipment changes");
    control.execute("DROP TRIGGER fail_economy;");
    version = guests.profile_version(token);
  }
  florr::store::Guests reopened(path);
  require(reopened.identify(token).restored && reopened.profile_version(token) == version &&
              reopened.equipment(token).size() == 5 && item_count(reopened, token, 5, 0) == 2 &&
              item_count(reopened, token, 5, 1) == 1 &&
              !reopened.craft(token, "failure", 5, 0, 5, 5, fixed_craft_roll(0.0, 1)).committed,
          "Equipment and inventory survive restart without cached craft results");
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
    control.execute("CREATE TRIGGER fail_batch BEFORE UPDATE OF version ON profiles "
                    "BEGIN SELECT RAISE(ABORT,'injected batch failure'); END;");
    bool failed{};
    try {
      (void)guests.craft(token, "rollback", 48, 2, 36, 36, success);
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.profile_version(token) == rollback_version &&
                item_count(guests, token, 48, 2) == 36 && item_count(guests, token, 48, 3) == 2,
            "A version update failure must roll back every output and material in the batch");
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
    version = guests.profile_version(token);
  }
  florr::store::Guests reopened(path);
  require(reopened.profile_version(token) == version && item_count(reopened, token, 5, 0) == 5 &&
              item_count(reopened, token, 5, 1) == 4 &&
              !reopened.craft(token, "all", 5, 0, 8, 8, fixed_craft_roll(0, 1)).committed,
          "The batch inventory survives restart and a stale selection cannot spend it twice");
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
              inspect.scalar("SELECT count FROM inventory WHERE type=1 AND rarity=1") == 1,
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
  control.execute("UPDATE profiles SET experience=9223372036854775806;");
  guests.record_mob_defeat(account, "defeat-4", 1, 0, 10);
  require(guests.experience(account) == 9'223'372'036'854'775'807LL &&
              guests.mob_defeats(account).front().count == 4,
          "XP must saturate cleanly at INT64_MAX while Gallery credits continue");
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
    guests.save_world_progress(token, {"desert", "garden", "garden/10/161", 10, 123, 2, true, "garden"});
    const auto before = guests.profile_version(token);
    guests.save_world_progress(token, {"factory", "garden", "garden/10/161", 10, 123, 3, true});
    require(guests.profile_version(token) == before + 1 && guests.pickup_count() == 0 &&
                guests.visited_maps(token) == std::vector<std::string>{"desert", "factory"},
            "A first map visit must refresh the profile without minting an economic result");
    guests.save_world_progress(token, {"factory", "garden", "garden/10/161", 10, 124, 4, true});
    require(guests.profile_version(token) == before + 1 &&
                guests.world_progress(token)->selected_map == "garden",
            "Checkpoint updates must preserve the selected main map without refreshing the profile");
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
              restored->selected_map == "garden" &&
              reopened.visited_maps(token) == std::vector<std::string>{"desert", "factory"},
          "Map ownership, selected main map and checkpoint identity must survive database restart");
}

void selected_map_migration(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    guests.save_world_progress(token, {"desert", "", "", 0, 0, 0, true, "garden"});
  }
  {
    Database old(path);
    old.execute(
        "ALTER TABLE world_progress DROP COLUMN selected_map;"
        "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
        "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
        "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
        "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
        "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
        "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
        "ALTER TABLE profiles DROP COLUMN equipment_slots;"
        "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns;"
        "ALTER TABLE world_settings DROP COLUMN area_per_mob; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;"
        "ALTER TABLE world_settings DROP COLUMN forge_max_seconds;"
        "ALTER TABLE world_settings DROP COLUMN forge_min_seconds;"
        "ALTER TABLE world_settings DROP COLUMN initial_level;"
        "ALTER TABLE world_settings DROP COLUMN squad_level_limit;"
        "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=24; PRAGMA user_version=23;");
  }
  florr::store::Guests migrated(path);
  require(migrated.world_progress(token)->selected_map == "desert" &&
              migrated.visited_maps(token) == std::vector<std::string>{"desert"},
          "Existing map progress must seed the initial home selection without unlocking maps");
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
    fault.execute("CREATE TRIGGER fail_settings BEFORE UPDATE OF version ON profiles "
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
            "Version update failure rolls back presets, settings, selected slot and active equipment");
    fault.execute("DROP TRIGGER fail_settings;");
    version = guests.profile_version(token);
  }
  florr::store::Guests reopened(path);
  const auto settings = reopened.settings(token);
  require(settings.auto_save && settings.selected_loadout == 0 &&
              settings.loadouts == std::vector<SavedLoadout>{{0, {}, 1}, desired, missing} &&
              reopened.profile_version(token) == version,
          "Saved loadouts, zoom, auto-save and selection survive restart");
}

void native_preferences(const std::filesystem::path& path) {
  using Fields = std::map<std::uint32_t, std::vector<std::uint8_t>>;
  const Fields original{{3, {1}}, {4, {5, 'e', 'n', '_', 'U', 'S'}},
                        {11, {1}}, {12, {0}}, {26, {0, 255, 0, 128}}, {27, {}}};
  auto expected = original;
  expected[11] = {0};
  expected[12] = {1};
  std::string token;
  std::uint64_t version{};
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    const auto other = guests.identify("").token;
    require(guests.settings(token).extra_fields.empty() &&
                !guests.settings(token).hide_other_petals,
            "New accounts have no fabricated native preferences");
    require(guests.save_settings(token, "native", {}, std::nullopt, std::nullopt, original)
                    .committed &&
                guests.settings(token).extra_fields == original &&
                guests.settings(token).hide_other_petals &&
                guests.settings(other).extra_fields.empty(),
            "Native flags, language, binary and empty fields save to their own account");
    auto changed = original;
    changed[11] = {0};
    require(guests.save_settings(token, "native", {}, std::nullopt, std::nullopt, original)
                    .replayed &&
                guests.save_settings(token, "native", {}, std::nullopt, std::nullopt, changed)
                        .error == "operation-conflict",
            "Native preference replays bind the exact bytes, including false");
    require(guests.save_settings(token, "native-change", {}, std::nullopt, std::nullopt,
                                {{11, {0}}, {12, {1}}}).committed &&
                guests.settings(token).extra_fields == expected &&
                !guests.settings(token).hide_other_petals,
            "Sparse native preference updates retain prior fields and persist a disabled toggle");
    const auto before = guests.profile_version(token);
    for (const Fields invalid : {Fields{{0, {0}}}, Fields{{2, {0}}}, Fields{{256, {0}}},
                                 Fields{{11, {2}}}, Fields{{11, {}}},
                                 Fields{{26, std::vector<std::uint8_t>(4097)}}}) {
      require(guests.save_settings(token, "invalid-native", {}, std::nullopt, std::nullopt,
                                  invalid).error == "invalid-settings",
              "Invalid native fields must be rejected before mutation");
    }
    require(guests.profile_version(token) == before &&
                guests.settings(token).extra_fields == expected &&
                guests.save_settings("unknown", "native", {}, std::nullopt, std::nullopt,
                                     original).error == "unknown-account",
            "Invalid or unknown-account saves cannot change existing preferences");
    Database fault(path);
    fault.execute("CREATE TRIGGER fail_native_settings BEFORE UPDATE OF version ON profiles "
                  "BEGIN SELECT RAISE(ABORT,'injected native settings failure'); END;");
    bool failed{};
    try {
      (void)guests.save_settings(token, "native-rollback", {{0, {}, 2}}, false, false, original);
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.settings(token).extra_fields == expected &&
                guests.settings(token).auto_save && guests.settings(token).loadouts.empty() &&
                guests.profile_version(token) == before,
            "Version update failure rolls back raw preferences, flags, presets and profile version");
    fault.execute("DROP TRIGGER fail_native_settings;");
    const auto bounded = guests.identify("").token;
    require(guests.save_settings(bounded, "large-a", {}, std::nullopt, std::nullopt,
                                {{30, std::vector<std::uint8_t>(4096)}}).committed &&
                guests.save_settings(bounded, "large-b", {}, std::nullopt, std::nullopt,
                                     {{31, std::vector<std::uint8_t>(4096)}}).committed &&
                guests.save_settings(bounded, "too-large", {}, false, std::nullopt,
                                     {{32, {1}}}).error == "invalid-settings" &&
                guests.settings(bounded).extra_fields.size() == 2 &&
                guests.settings(bounded).auto_save,
            "Merged native settings enforce the aggregate byte bound and roll back other changes");
    Fields many;
    for (std::uint32_t tag = 40; tag < 104; ++tag) many[tag] = {};
    const auto counted = guests.identify("").token;
    require(guests.save_settings(counted, "many", {}, std::nullopt, std::nullopt, many).committed &&
                guests.save_settings(counted, "too-many", {}, std::nullopt, std::nullopt,
                                     {{104, {}}}).error == "invalid-settings" &&
                guests.settings(counted).extra_fields == many,
            "Sparse native settings cannot exceed the merged field-count bound");
    require(fault.scalar("SELECT count(*) FROM player_setting_fields "
                         "WHERE tag=27 AND typeof(value)='blob' AND length(value)=0") == 1,
            "Empty native values remain BLOBs rather than SQL NULL");
    version = guests.profile_version(token);
  }
  florr::store::Guests reopened(path);
  require(reopened.settings(token).extra_fields == expected &&
              !reopened.settings(token).hide_other_petals &&
              reopened.profile_version(token) == version,
          "Native preferences survive reopening the database");
}

void native_preferences_migration(const std::filesystem::path& path) {
  std::string token;
  std::uint64_t version{};
  const florr::store::SavedLoadout preset{1, {{0, 5, 0}}, .75f};
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    require(guests.save_settings(token, "old-preset", {preset}, false, true).committed,
            "Cannot prepare pre-migration loadout");
    auto social = guests.social_settings(token);
    social.auto_join_squads = false;
    require(guests.save_social_settings(token, social), "Cannot prepare pre-migration social settings");
    version = guests.profile_version(token);
  }
  {
    Database old(path);
    old.execute(
        "DROP TABLE player_setting_fields;"
        "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
        "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
        "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
        "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
        "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
        "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
        "ALTER TABLE profiles DROP COLUMN equipment_slots;"
        "ALTER TABLE world_progress DROP COLUMN selected_map;"
        "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns;"
        "ALTER TABLE world_settings DROP COLUMN area_per_mob; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;"
        "ALTER TABLE world_settings DROP COLUMN forge_max_seconds;"
        "ALTER TABLE world_settings DROP COLUMN forge_min_seconds;"
        "ALTER TABLE world_settings DROP COLUMN initial_level;"
        "ALTER TABLE world_settings DROP COLUMN squad_level_limit;"
        "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=23; PRAGMA user_version=22;");
  }
  florr::store::Guests migrated(path);
  const auto settings = migrated.settings(token);
  require(migrated.identify(token).restored && migrated.profile_version(token) == version &&
              settings.loadouts == std::vector<florr::store::SavedLoadout>{preset} &&
              !settings.auto_save && settings.auto_activate_bonus &&
              settings.extra_fields.empty() && !settings.hide_other_petals &&
              !migrated.social_settings(token).auto_join_squads &&
              migrated.save_settings(token, "native-after-upgrade", {}, std::nullopt,
                                     std::nullopt, {{11, {1}}}).committed &&
              migrated.settings(token).hide_other_petals,
          "Schema 22 upgrades preserve old preferences and enable raw native settings");
  Database inspect(path);
  require(inspect.scalar("PRAGMA user_version") == 59 &&
              inspect.scalar("SELECT count(*) FROM schema_migrations WHERE version=23") == 1,
          "Native settings migration commits its version and checksum once");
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
    old.execute(legacy_pickups);
    old.execute(
        "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
        "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
        "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
        "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
        "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
        "ALTER TABLE profiles DROP COLUMN equipment_slots;"
        "ALTER TABLE world_progress DROP COLUMN selected_map;"
        "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
        "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns; DROP TABLE world_settings; DROP TABLE starter_grant; DROP TABLE starter_grant_config;"
        "ALTER TABLE guests DROP COLUMN is_admin;"
        "DROP TABLE account_passwords; DROP TABLE account_bonus;"
        "DROP TABLE guild_invites; DROP TABLE blocked_accounts; DROP TABLE social_settings;"
        "PRAGMA defer_foreign_keys=ON; BEGIN;"
        "DROP TABLE IF EXISTS guild_squad_blacklist; DROP TABLE IF EXISTS guild_squad_whitelist; "
        "DROP TABLE IF EXISTS guild_squad_policies; DROP TABLE IF EXISTS guild_affiliations; "
        "DROP TABLE IF EXISTS guild_officers; DROP TABLE guild_members; DROP TABLE guilds; COMMIT;"
        "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=12;"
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
  require(inspect.scalar("PRAGMA user_version") == 59 &&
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
    control.execute("CREATE TRIGGER fail_talent BEFORE UPDATE OF version ON profiles "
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
  // Verify Craftsmanship (44, 45) reduces failed craft petal loss by 1 (min 1 lost) in single & batch crafts.
  {
    require(reopened.pickup(token, "craft-save-seed", 5, 0, 50).committed,
            "Cannot seed craftsmanship test materials");
    for (std::uint32_t id : {17u, 18u, 19u, 60u, 94u, 95u, 96u, 44u}) {
      require(reopened.change_talents(token, "craft-talent-" + std::to_string(id), id).committed,
              "Cannot unlock craftsmanship1 chain");
    }
    const auto saved1 = reopened.craft(token, "craft-save-hit1", 5, 0, 5, 50, [] {
      return florr::store::CraftRoll{0.99, 3, 0.10};
    });
    const auto missed1 = reopened.craft(token, "craft-save-miss1", 5, 0, 5, 48, [] {
      return florr::store::CraftRoll{0.99, 3, 0.30};
    });
    const auto floor1 = reopened.craft(token, "craft-save-floor1", 5, 0, 5, 45, [] {
      return florr::store::CraftRoll{0.99, 1, 0.0};
    });
    require(saved1.committed && !saved1.success && saved1.consumed == 2 &&
                missed1.committed && !missed1.success && missed1.consumed == 3 &&
                floor1.committed && !floor1.success && floor1.consumed == 1,
            "Craftsmanship1 saves 1 petal at 25% roll chance with a minimum loss of 1");
    require(reopened.change_talents(token, "craft-talent-45", 45).committed,
            "Cannot unlock craftsmanship2");
    const auto saved2 = reopened.craft(token, "craft-save-hit2", 5, 0, 5, 44, [] {
      return florr::store::CraftRoll{0.99, 4, 0.40};
    });
    const auto batch_save = reopened.craft(token, "craft-save-batch", 5, 0, 10, 41, [] {
      return florr::store::CraftRoll{0.99, 4, 0.49};
    });
    require(saved2.committed && !saved2.success && saved2.consumed == 3 &&
                batch_save.committed && !batch_save.success && batch_save.consumed == 6,
            "Craftsmanship2 saves 1 petal at 50% roll chance in single and Craft All batches");
  }
}

void deferred_equipment_slots(const std::filesystem::path& path) {
  using namespace florr::store;
  std::string token;
  {
    Guests guests(path);
    token = guests.identify("").token;
    Database control(path);
    control.execute("UPDATE profiles SET experience=9007199254740991");
    for (std::uint32_t id = 7; id <= 11; ++id) {
      require(guests.change_talents(token, "slots-" + std::to_string(id), id).committed,
              "Cannot prepare Bandage layout");
    }
    require(guests.pickup(token, "bandage", 103, 4).committed &&
                guests.change_equipment(token, "free-basic",
                                        equipment_operation::unequip_to_inventory,
                                        {{0, 1, 0}}).committed &&
                guests.change_equipment(token, "bandage-slot",
                                        equipment_operation::equip_from_inventory,
                                        {{7, 103, 4}}).committed &&
                guests.change_equipment(token, "reserve-rose",
                                        equipment_operation::assign_secondary,
                                        {{10, 5, 0}}).committed,
            "Cannot prepare locked primary and reserve slots");
    require(guests.change_talents(token, "locked-reset", std::nullopt, true, 8).committed &&
                guests.talents(token).empty() && guests.equipment_slots(token) == 8 &&
                guests.equipment(token).back() == EquipmentEntry{8, 5, 0} &&
                std::ranges::any_of(guests.equipment(token), [](const auto& item) {
                  return item == EquipmentEntry{7, 103, 4};
                }),
            "Refunds must retain the locked slot and correctly reindex reserves");
    require(guests.change_talents(token, "locked-again", std::nullopt, true, 8).committed &&
                guests.equipment(token).back() == EquipmentEntry{8, 5, 0} &&
                guests.change_equipment(token, "remaining-reserve",
                                        equipment_operation::assign_secondary,
                                        {{9, 1, 0}}).committed,
            "Repeated refunds and reserve edits must use the effective layout width");
  }
  Guests reopened(path);
  require(reopened.equipment_slots(token) == 8 &&
              reopened.equipment(token).back() == EquipmentEntry{9, 1, 0},
          "A restart must retain the deferred layout's unambiguous reserve indexes");
  const auto before = reopened.profile_version(token);
  require(reopened.settle_equipment_slots(token) && reopened.equipment_slots(token) == 5 &&
              reopened.equipment(token).back() == EquipmentEntry{6, 1, 0} &&
              std::ranges::any_of(reopened.equipment(token), [](const auto& item) {
                return item == EquipmentEntry{5, 5, 0};
              }) &&
              !reopened.settle_equipment_slots(token) &&
              reopened.profile_version(token) == before + 1,
          "Ending the run completes the shrink once without moving reserves into primary slots");
}

void equipment_slots_migration(const std::filesystem::path& path) {
  using namespace florr::store;
  std::string token;
  {
    Guests guests(path);
    token = guests.identify("").token;
    Database control(path);
    control.execute("UPDATE profiles SET experience=9007199254740991");
    require(guests.change_talents(token, "slot-six", 7).committed &&
                guests.change_equipment(token, "reserve",
                                        equipment_operation::assign_secondary, {{6, 5, 0}}).committed,
            "Cannot prepare pre-layout migration");
    control.execute(
        "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
        "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
        "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
        "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
        "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
        "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
        "ALTER TABLE profiles DROP COLUMN equipment_slots;"
        "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns;"
        "ALTER TABLE world_settings DROP COLUMN area_per_mob; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;"
        "ALTER TABLE world_settings DROP COLUMN forge_max_seconds;"
        "ALTER TABLE world_settings DROP COLUMN forge_min_seconds;"
        "ALTER TABLE world_settings DROP COLUMN initial_level;"
        "ALTER TABLE world_settings DROP COLUMN squad_level_limit;"
        "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=25; PRAGMA user_version=24;");
  }
  Guests migrated(path);
  require(migrated.equipment_slots(token) == 6 &&
              migrated.equipment(token).back() == EquipmentEntry{6, 5, 0} &&
              !migrated.settle_equipment_slots(token),
          "Migration must infer existing layout widths without changing saved equipment");
}

void talent_presets_and_ui_preferences(const std::filesystem::path& path) {
  using florr::store::Guests;
  using florr::store::PlayerUiPreferences;
  std::string token;
  {
    Guests guests(path);
    token = guests.identify("").token;
    // Give enough XP for ~60 TP (level 60+ -> 1e7 XP).
    guests.record_mob_defeat(token, "xp-seed", 1, 0, 50000000);
    // Default UI preferences are false / -1.
    require(guests.ui_preferences(token) == PlayerUiPreferences{} &&
                guests.talent_presets(token).empty(),
            "New accounts must default to disabled toggles and empty talent presets");
    require(guests.save_ui_preferences(token, {true, true, -1}) &&
                guests.ui_preferences(token) == PlayerUiPreferences{true, true, -1},
            "UI preferences must save and read back cleanly");
    // Build preset 0: Health 1 + 2 (ids 12, 13) + Inventory 6 (id 7).
    require(guests.change_talents(token, "buy-7", 7, true).committed &&
                guests.change_talents(token, "buy-12", 12, true).committed &&
                guests.change_talents(token, "buy-13", 13, true).committed,
            "Cannot buy initial talents");
    require(guests.save_talent_preset(token, 0), "Save current talents into preset 0");
    // Build preset 1: Reload 1 + 2 (ids 32, 33), reset first.
    require(guests.change_talents(token, "reset-1", std::nullopt, true).committed &&
                guests.change_talents(token, "buy-32", 32, true).committed &&
                guests.change_talents(token, "buy-33", 33, true).committed,
            "Cannot buy second talent build");
    require(guests.save_talent_preset(token, 1), "Save current talents into preset 1");
    // Preset 2: intentionally saved empty build.
    require(guests.save_talent_preset(token, 2, florr::core::TalentSet{}, false),
            "Save empty talent preset into slot 2");
    // Invalid dependencies must be rejected.
    require(!guests.save_talent_preset(token, 3, florr::core::TalentSet{13}, false),
            "Saving a preset with missing prerequisite must fail");
    // Apply preset 0 -> unlocks 6 equipment slots and bumps profile version.
    const auto v0 = guests.profile_version(token);
    const auto applied0 = guests.apply_talent_preset(token, 0);
    require(applied0.committed && applied0.version == v0 + 1 &&
                guests.talents(token) == florr::core::TalentSet{7, 12, 13} &&
                guests.equipment_slots(token) == 6 &&
                guests.ui_preferences(token).active_talent_preset == 0,
            "Applying preset 0 must restore talents, expand slots to 6, and advance profile version");
    // Apply preset 1 with minimum_slots=6 (Bandage lock) keeps 6 slots while changing talents.
    const auto applied1 = guests.apply_talent_preset(token, 1, 6);
    require(applied1.committed && guests.talents(token) == florr::core::TalentSet{32, 33} &&
                guests.equipment_slots(token) == 6 &&
                guests.ui_preferences(token).active_talent_preset == 1,
            "Applying preset 1 must respect Bandage minimum_slots lock");
    // Apply preset 2 (empty) with no Bandage lock shrinks back to 5 slots.
    const auto applied2 = guests.apply_talent_preset(token, 2, 0);
    require(applied2.committed && guests.talents(token).empty() &&
                guests.equipment_slots(token) == 5 &&
                guests.ui_preferences(token).active_talent_preset == 2,
            "Applying saved empty preset 2 must clear talents and restore 5 slots");
    // Missing preset 4 returns preset-not-found.
    require(guests.apply_talent_preset(token, 4).error == "preset-not-found",
            "Applying unsaved preset must return preset-not-found");
    // Delete preset 2 clears active slot.
    require(guests.delete_talent_preset(token, 2) &&
                guests.ui_preferences(token).active_talent_preset == -1 &&
                guests.talent_presets(token).size() == 2,
            "Deleting active preset must remove row and reset active slot");
    // Second-bank loadouts (slots 10..19) must save, load, and reject out-of-range slot 20.
    require(guests.save_talent_preset(token, 14, florr::core::TalentSet{32, 33}, false) &&
                guests.save_talent_preset(token, 19, florr::core::TalentSet{7, 12}, true) &&
                !guests.save_talent_preset(token, 20, florr::core::TalentSet{}, false) &&
                guests.ui_preferences(token).active_talent_preset == 19 &&
                guests.apply_talent_preset(token, 14).committed &&
                guests.talents(token) == florr::core::TalentSet{32, 33} &&
                guests.ui_preferences(token).active_talent_preset == 14 &&
                guests.delete_talent_preset(token, 14) &&
                guests.delete_talent_preset(token, 19) &&
                guests.ui_preferences(token).active_talent_preset == -1,
            "Talent presets must support all 20 native loadout slots (0..19) and reject >=20");
  }
  {
    Guests reopened(path);
    require(reopened.ui_preferences(token) == PlayerUiPreferences{true, true, -1} &&
                reopened.talent_presets(token).size() == 2 &&
                reopened.apply_talent_preset(token, 0).committed &&
                reopened.talents(token) == florr::core::TalentSet{7, 12, 13},
            "Talent presets and UI preferences must persist across database reopen");
  }
  Database inspect(path);
  require(inspect.scalar("SELECT count(*) FROM pragma_foreign_key_check") == 0,
          "Talent presets and UI preferences must maintain foreign key integrity");
}

void locked_shop_selective_unlock_and_daily_stars_gate(const std::filesystem::path& path) {
  using florr::store::Guests;
  using florr::store::ShopOffer;
  Guests guests(path);
  const auto admin = guests.identify("").token;
  guests.set_name(admin, "Admin");
  const auto p1 = guests.identify("").token;
  guests.set_name(p1, "AltOne");
  const auto p2 = guests.identify("").token;
  guests.set_name(p2, "AltTwo");
  const auto p3 = guests.identify("").token;
  guests.set_name(p3, "NormalThree");
  {
    Database db(path);
    const std::string sql = "UPDATE guests SET is_admin=1 WHERE token='" + admin +
                            "'; UPDATE world_settings SET daily_login_stars=500 WHERE id=1;";
    db.execute(sql.c_str());
  }
  const double now = 1'750'000'000.0;
  // Daily Stars min-level gate must reject Lv 1 without burning last_stars_day.
  require(!guests.claim_daily_stars(p1, now, 20) && guests.stars(p1) == 0,
          "Lv 1 account must not claim daily Stars when min_level=20");
  // Once leveled up to Lv 20, the same day claim must succeed once.
  guests.record_mob_defeat(p1, "xp-lv20", 1, 0, 60000);
  require(guests.claim_daily_stars(p1, now, 20) && guests.stars(p1) == 500,
          "Leveled-up account must claim daily Stars once meeting min_level");
  require(!guests.claim_daily_stars(p1, now, 20) && guests.stars(p1) == 500,
          "Account must not claim daily Stars twice on the same UTC+8 day");

  // Lock p1 & p2 on a 10x -50% shop, and p3 on a different full-price shop.
  std::vector<ShopOffer> half_off_offers;
  std::vector<ShopOffer> normal_offers;
  for (std::uint32_t i = 0; i < 10; ++i) {
    half_off_offers.push_back({1u + i, 6, 3});
    normal_offers.push_back({20u + i, 5, 0});
  }
  require(guests.admin_lock_player_shop(admin, p1, half_off_offers).committed &&
              guests.admin_lock_player_shop(admin, p2, half_off_offers).committed &&
              guests.admin_lock_player_shop(admin, p3, normal_offers).committed,
          "Admin must be able to seed distinct locked shops");
  const auto groups = guests.admin_locked_shop_groups();
  require(groups.size() == 2 && groups[0].account_count == 2 && groups[0].half_off_count == 10 &&
              groups[1].account_count == 1 && groups[1].half_off_count == 0,
          "Locked shops must group by exact layout sorted by account count");

  // Selectively unlock only the -50% group; p3 must stay locked.
  const auto unlock =
      guests.admin_unlock_locked_shops(admin, {groups[0].signature}, "clean -50% event");
  require(unlock.committed && unlock.unlocked_accounts == 2 && unlock.matched_groups == 1 &&
              unlock.audit_id > 0 && unlock.affected_tokens.size() == 2,
          "Selective locked shop unlock must affect only matched group");
  const auto after_unlock = guests.admin_locked_shop_groups();
  require(after_unlock.size() == 1 && after_unlock[0].signature == groups[1].signature &&
              after_unlock[0].account_count == 1,
          "Unmatched locked shop must remain intact after selective unlock");

  // Undo must restore both unlocked players' locked shops.
  const auto undone = guests.admin_undo_audit(admin, unlock.audit_id, now);
  require(undone.committed && undone.action == "shop_unlock" && undone.restored_accounts == 2 &&
              undone.affected_tokens.size() == 2,
          "Undoing shop_unlock must restore unlocked accounts");
  const auto after_undo = guests.admin_locked_shop_groups();
  require(after_undo.size() == 2 && after_undo[0].account_count == 2 &&
              after_undo[0].half_off_count == 10,
          "Restored locked shops must match pre-unlock layout and counts");
}

int main() {
  try {
    TemporaryDirectory temporary;
    identities_and_restart(temporary.path / "identities.sqlite");
    operation_lifetime(temporary.path / "operation-lifetime.sqlite");
    retire_operation_tables(temporary.path / "retire-operations.sqlite");
    permanent_nickname(temporary.path / "names.sqlite");
    pickup_migration_and_batches(temporary.path / "batch-rewards.sqlite");
    concurrent_claim(temporary.path / "race.sqlite");
    failure_boundaries(temporary.path / "failure.sqlite");
    starter_for_existing_accounts(temporary.path / "starter.sqlite");
    migrations(temporary.path / "migration.sqlite");
    world_progress_restart(temporary.path / "world-progress.sqlite");
    selected_map_migration(temporary.path / "selected-map-migration.sqlite");
    visited_maps_migration(temporary.path / "visited-migration.sqlite");
    saved_loadouts(temporary.path / "saved-loadouts.sqlite");
    native_preferences(temporary.path / "native-settings.sqlite");
    native_preferences_migration(temporary.path / "native-settings-migration.sqlite");
    mob_experience(temporary.path / "progression.sqlite");
    equipment_and_crafting(temporary.path / "economy.sqlite");
    batch_crafting(temporary.path / "batch-craft.sqlite");
    concurrent_crafting(temporary.path / "craft-race.sqlite");
    talent_transactions(temporary.path / "talents.sqlite");
    deferred_equipment_slots(temporary.path / "deferred-slots.sqlite");
    equipment_slots_migration(temporary.path / "slot-migration.sqlite");
    talent_presets_and_ui_preferences(temporary.path / "talent-presets.sqlite");
    locked_shop_selective_unlock_and_daily_stars_gate(temporary.path / "locked-shop-unlock.sqlite");
    std::cout
        << "Guest identity, pickup transactions, concurrency, rollback, restart and migrations passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
