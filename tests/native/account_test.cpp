#include "app/session.hpp"
#include "test_world.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "net/account_routes.hpp"
#include "store/guests.hpp"
#include "legacy_pickups.hpp"
#include "store/password.hpp"

#include <algorithm>
#include <barrier>
#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <thread>

namespace {
void require(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}
struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() /
      ("world-accounts-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};
void execute(const std::filesystem::path& path, const char* sql) {
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open account fixture");
  const auto rc = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
  const std::string message = sqlite3_errmsg(db);
  sqlite3_close(db);
  if (rc != SQLITE_OK) {
    throw std::runtime_error(message);
  }
}
std::int64_t scalar(const std::filesystem::path& path, const char* sql) {
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot inspect account fixture");
  sqlite3_stmt* query{};
  require(sqlite3_prepare_v2(db, sql, -1, &query, nullptr) == SQLITE_OK, "Invalid account query");
  require(sqlite3_step(query) == SQLITE_ROW, "Missing account result");
  const auto value = sqlite3_column_int64(query, 0);
  sqlite3_finalize(query);
  sqlite3_close(db);
  return value;
}
void passwords() {
  const auto first = florr::store::hash_password("example-password");
  const auto second = florr::store::hash_password("example-password");
  require(first.salt != second.salt && first.digest != second.digest &&
              florr::store::verify_password("example-password", first) &&
              !florr::store::verify_password("Example-password", first) &&
              !florr::store::verify_password("example-password ", first),
          "Password verifiers must be salted and preserve case and whitespace");
  require(florr::store::valid_password(std::string(128, 'a')) &&
              !florr::store::valid_password(std::string(129, 'a')) &&
              !florr::store::valid_password("short") &&
              !florr::store::valid_password(std::string("password\0tail", 13)),
          "Password bounds must reject oversized, short and NUL-containing inputs");
}
void registration(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    for (const std::string invalid :
         {"ab", "abcdefghijklmn", "a_b", "abc__def", "abc--def", "abc_-def", "abc-_def", "abc def",
          "abc!", "abc\n", "\xe8\x8a\xb1\xe6\x9c\xb5"}) {
      require(guests.register_account(invalid, "example-password").error == "invalid-name",
              "Registration must use the permanent nickname rules");
    }
    require(guests.register_account("Petal_1", "short").error == "invalid-password" &&
                scalar(path, "SELECT count(*) FROM guests") == 0,
            "Rejected registrations must not allocate accounts");
    const auto account = guests.register_account("Petal_1", "example-password");
    token = account.token;
    require(account.success && token.size() == 64 && guests.name(token) == "Petal_1" &&
                guests.has_account(token) && guests.identify(token).restored &&
                guests.inventory(token).size() == 2 && guests.equipment(token).size() == 5,
            "Registration must create an immediately playable account with the supplied name");
    const auto second = guests.register_account("_abc-def1_", "example-password");
    require(second.success && second.token != token &&
                guests.register_account("petal_1", "different-password").error == "name-taken" &&
                !guests.account_token("Petal_1", "wrong-password").success &&
                !guests.account_token("Missing", "example-password").success,
            "Names must be unique across case and credentials must not leak on failed login");
    const auto restored = guests.account_token("pEtAl_1", "example-password");
    require(restored.success && restored.token == token && restored.name == "Petal_1" &&
                !guests.set_name(token, "Changed").committed,
            "Password lookup must restore the same token and preserve the permanent name");
    const auto guest = guests.identify("").token;
    require(guests.set_name(guest, "GuestName").committed &&
                guests.register_account("guestname", "example-password").error == "name-taken" &&
                !guests.account_token("GuestName", "example-password").success,
            "Registration must neither claim nor attach a password to an existing guest");
    require(scalar(path, "SELECT count(*) FROM account_passwords WHERE scheme='scrypt/1' "
                         "AND length(salt)=32 AND length(digest)=64") == 2 &&
                scalar(path, "SELECT count(DISTINCT salt) FROM account_passwords") == 2,
            "Only salted password verifiers may be persisted");
    const auto guest_password = guests.reset_password(guest, "guest-password");
    require(guest_password.name == "GuestName" && guest_password.token != guest &&
                guests.account_for_token(guest).empty() &&
                guests.account_for_token(guest_password.token) == guest &&
                guests.account_token("guestname", "guest-password").token == guest_password.token,
            "A named guest can add a password to their existing account");
    guests.record_mob_defeat(token, "registered-progress", 1, 0, 1234);
  }
  {
    florr::store::Guests guests(path);
    require(guests.account_token("PETAL_1", "example-password").token == token &&
                guests.identify(token).restored && guests.experience(token) == 1234 &&
                guests.name(token) == "Petal_1",
            "Account credentials, token, name and progress must survive restart");
    const auto before = scalar(path, "SELECT count(*) FROM guests");
    execute(path, "CREATE TRIGGER fail_password BEFORE INSERT ON account_passwords "
                  "BEGIN SELECT RAISE(ABORT,'injected password failure'); END;");
    bool failed{};
    try {
      (void)guests.register_account("Rollback", "example-password");
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && scalar(path, "SELECT count(*) FROM guests") == before &&
                !guests.account_by_name("Rollback") &&
                !guests.account_token("Rollback", "example-password").success,
            "A credential write failure must roll back the account and nickname together");
    const auto unnamed = guests.identify("").token;
    failed = false;
    try {
      (void)guests.reset_password(unnamed, "guest-password", "NewGuest");
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && guests.name(unnamed).empty(),
            "Password failure must roll back a guest's first name");
    execute(path, "DROP TRIGGER fail_password");
    require(guests.register_account("Rollback", "example-password").success,
            "A failed transaction must not reserve the nickname");
  }
}
void token_migration(const std::filesystem::path& path) {
  std::string original, replacement;
  {
    florr::store::Guests guests(path);
    original = guests.register_account("MigratePetal", "old-password").token;
  }
  execute(path, "DROP TABLE account_tokens; DELETE FROM schema_migrations WHERE version=46; "
                "PRAGMA user_version=45;");
  {
    florr::store::Guests guests(path);
    require(guests.account_for_token(original) == original &&
                guests.account_token("MigratePetal", "old-password").token == original &&
                scalar(path, "PRAGMA user_version") == 46,
            "Schema 45 upgrade must preserve existing credentials");
    replacement = guests.reset_password(original, "new-password").token;
  }
  florr::store::Guests reopened(path);
  require(!replacement.empty() && reopened.account_for_token(original).empty() &&
              reopened.account_for_token(replacement) == original &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=46") == 1,
          "Token migration and rotation must remain durable on an idempotent reopen");
}
void password_rotation(const std::filesystem::path& path) {
  std::string account, token;
  {
    florr::store::Guests guests(path);
    account = guests.register_account("RotatePetal", "old-password").token;
    guests.record_mob_defeat(account, "saved-progress", 1, 0, 1234);
    require(guests.create_guild(account, "SavedGuild", "SG").committed &&
                guests.add_passkey({"saved-key", account, "public-key", "user-handle", -7, 0}),
            "Cannot prepare rotation fixture");
    execute(path, "UPDATE guests SET is_admin=1");
    const auto access = guests.account_access(account);
    const auto inventory = guests.inventory(account);
    const auto equipment = guests.equipment(account);
    const auto reset = guests.reset_password(account, "new-password");
    token = reset.token;
    require(reset.success && token.size() == 64 && token != account && access.revoked() &&
                !guests.has_account(account) && guests.has_account(token) &&
                guests.account_for_token(account).empty() &&
                guests.account_for_token(token) == account && guests.identify(token).restored &&
                guests.identify(token).token == account &&
                guests.account_token("RotatePetal", "new-password").token == token &&
                !guests.account_token("RotatePetal", "old-password").success &&
                guests.reset_password(account, "stale-password").error == "invalid-token",
            "Reset must rotate the bearer, revoke access and reject both old credentials");
    require(
        guests.experience(account) == 1234 &&
            std::ranges::equal(guests.inventory(account), inventory,
                               [](const auto& a, const auto& b) {
                                 return a.type == b.type && a.rarity == b.rarity &&
                                        a.count == b.count;
                               }) &&
            guests.equipment(account) == equipment && guests.is_admin(account) &&
            guests.guild(account)->leader == account &&
            guests.passkey("saved-key")->account == account &&
            scalar(path, "SELECT count(*) FROM guests") == 1 &&
            scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
        "Rotation must preserve progress, inventory, guild leadership, Passkeys and privileges");
    const auto current_access = guests.account_access(account);
    execute(path, "CREATE TRIGGER fail_rotation BEFORE UPDATE ON account_tokens "
                  "BEGIN SELECT RAISE(ABORT,'injected rotation failure'); END;");
    bool failed{};
    try {
      (void)guests.reset_password(token, "failed-password");
    } catch (const std::runtime_error&) {
      failed = true;
    }
    require(failed && !current_access.revoked() && guests.account_for_token(token) == account &&
                guests.account_token("RotatePetal", "new-password").token == token &&
                !guests.account_token("RotatePetal", "failed-password").success,
            "Token write failure must roll back the password and leave active access valid");
    execute(path, "DROP TRIGGER fail_rotation");
  }
  florr::store::Guests first(path), second(path);
  require(first.account_token("RotatePetal", "new-password").token == token &&
              first.account_for_token(account).empty(),
          "Rotated credentials and revoked tokens must survive restart");
  const auto access = first.account_access(account);
  florr::store::AccountResult a, b;
  std::exception_ptr failure_a, failure_b;
  std::barrier gate(2);
  const auto reset = [&](florr::store::Guests& guests, const char* password,
                         florr::store::AccountResult& result, std::exception_ptr& failure) {
    gate.arrive_and_wait();
    try {
      result = guests.reset_password(token, password);
    } catch (...) {
      failure = std::current_exception();
    }
  };
  std::thread left([&] { reset(first, "password-one", a, failure_a); });
  std::thread right([&] { reset(second, "password-two", b, failure_b); });
  left.join();
  right.join();
  if (failure_a) {
    std::rethrow_exception(failure_a);
  }
  if (failure_b) {
    std::rethrow_exception(failure_b);
  }
  require(
      a.success != b.success && (a.success ? b.error : a.error) == "invalid-token" &&
          first.account_for_token(token).empty() && access.revoked() &&
          first.account_token("RotatePetal", a.success ? "password-one" : "password-two").token ==
              (a.success ? a.token : b.token),
      "Concurrent resets must consume one token once and revoke access across store connections");
}
void concurrent_registration(const std::filesystem::path& path) {
  florr::store::Guests first(path), second(path);
  florr::store::AccountResult a, b;
  std::exception_ptr failure_a, failure_b;
  std::barrier gate(2);
  std::thread left([&] {
    gate.arrive_and_wait();
    try {
      a = first.register_account("RaceName", "password-one");
    } catch (...) {
      failure_a = std::current_exception();
    }
  });
  std::thread right([&] {
    gate.arrive_and_wait();
    try {
      b = second.register_account("racename", "password-two");
    } catch (...) {
      failure_b = std::current_exception();
    }
  });
  left.join();
  right.join();
  if (failure_a) {
    std::rethrow_exception(failure_a);
  }
  if (failure_b) {
    std::rethrow_exception(failure_b);
  }
  require(a.success != b.success && scalar(path, "SELECT count(*) FROM guests") == 1 &&
              scalar(path, "SELECT count(*) FROM account_passwords") == 1 &&
              (a.success ? b.error : a.error) == "name-taken" &&
              first.account_token("RACENAME", a.success ? "password-one" : "password-two").success,
          "Concurrent registrations must commit exactly one account for a case-insensitive name");
}
void migration(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    require(guests.set_name(token, "OldAccount").committed, "Cannot prepare old profile");
  }
  execute(path, legacy_pickups);
  execute(
      path,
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
      "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
      "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns; DROP TABLE world_settings; DROP TABLE starter_grant; DROP TABLE starter_grant_config;"
      "ALTER TABLE guests DROP COLUMN is_admin;"
      "DROP TABLE account_passwords; DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=15;"
      "PRAGMA user_version=14;");
  {
    florr::store::Guests guests(path);
    require(guests.identify(token).restored && guests.name(token) == "OldAccount" &&
                guests.inventory(token).size() == 2 && guests.equipment(token).size() == 5 &&
                !guests.account_token("OldAccount", "example-password").success &&
                guests.register_account("NewAccount", "example-password").success &&
                guests.world_settings().allow_guests &&
                guests.world_settings().base_drop_multiplier == 1 &&
                scalar(path, "PRAGMA user_version") == 46 &&
                scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=15") == 1,
            "Schema 14 migration must preserve existing accounts without inventing passwords");
  }
  florr::store::Guests reopened(path);
  require(reopened.has_account(token) &&
              scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0 &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=15") == 1,
          "Password migration must be durable and idempotent");
}
void drop_settings_migration(const std::filesystem::path& path) {
  std::string account;
  {
    florr::store::Guests guests(path);
    account = guests.identify("").token;
    require(guests.world_settings().base_drop_multiplier == 1 &&
                guests.admin_update_settings(account, 0, false, 5).error == "admin-required",
            "Drop settings must default to one and require an administrator");
    execute(path, "UPDATE guests SET is_admin=1");
    require(guests.admin_update_settings(account, 0, false, 5).committed &&
                guests.world_settings().base_drop_multiplier == 5 &&
                !guests.world_settings().allow_guests &&
                guests.admin_update_settings(account, 0, true, 2).error == "version-conflict",
            "Global drop settings must share the policy's atomic version check");
    for (const std::int64_t invalid : {-1LL, 0LL, 4294967296LL}) {
      require(guests.admin_update_settings(account, 1, true, invalid).error ==
                  "invalid-drop-multiplier" &&
                  guests.world_settings().version == 1 &&
                  guests.world_settings().base_drop_multiplier == 5 &&
                  !guests.world_settings().allow_guests,
              "Invalid multipliers must preserve the entire settings row");
    }
    for (const auto* invalid : {"0", "-1", "1.5", "NULL", "4294967296"}) {
      bool rejected{};
      try {
        execute(path, (std::string("UPDATE world_settings SET base_drop_multiplier=") + invalid).c_str());
      } catch (const std::runtime_error&) {
        rejected = true;
      }
      require(rejected && guests.world_settings().base_drop_multiplier == 5,
              "The database must enforce positive integer drop multipliers");
    }
  }
  execute(path, legacy_pickups);
  execute(
      path,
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
      "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
      "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns;"
      "ALTER TABLE world_settings DROP COLUMN area_per_mob; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;"
      "ALTER TABLE world_settings DROP COLUMN forge_max_seconds;"
      "ALTER TABLE world_settings DROP COLUMN forge_min_seconds;"
      "ALTER TABLE world_settings DROP COLUMN initial_level;"
      "ALTER TABLE world_settings DROP COLUMN squad_level_limit;"
      "ALTER TABLE world_settings DROP COLUMN base_drop_multiplier;"
      "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=18; PRAGMA user_version=17;");
  {
    florr::store::Guests migrated(path);
    require(migrated.has_account(account) && migrated.is_admin(account) &&
                migrated.world_settings().version == 1 && !migrated.world_settings().allow_guests &&
                migrated.world_settings().base_drop_multiplier == 1 &&
                scalar(path, "PRAGMA user_version") == 46 &&
                scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=18") == 1,
            "Schema 17 upgrades must default to 1x and preserve policy, version and accounts");
    require(migrated.admin_update_settings(account, 1, false, 4294967295LL).committed &&
                migrated.world_settings().base_drop_multiplier == 4294967295u &&
                migrated.admin_update_settings(account, 2, false, 7).committed,
            "Drop multipliers must retain their full unsigned range without truncation");
  }
  florr::store::Guests reopened(path);
  require(reopened.world_settings().base_drop_multiplier == 7 &&
              reopened.world_settings().version == 3 && !reopened.world_settings().allow_guests &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=18") == 1,
          "Drop settings must persist across an idempotent reopen");
}
void spawn_area_settings_migration(const std::filesystem::path& path) {
  using florr::store::Guests;
  std::string admin;
  {
    Guests guests(path);
    admin = guests.identify("").token;
    execute(path, ("UPDATE guests SET is_admin=1 WHERE token='" + admin + "'").c_str());
    require(guests.admin_update_settings(admin, 0, false, 5).committed, "prepare settings migration");
  }
  execute(
      path,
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
      "DROP TABLE spawn_area_overrides; ALTER TABLE world_settings DROP COLUMN area_per_mob;"
      "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=33; PRAGMA user_version=32;");
  {
    Guests guests(path);
    const auto initial = guests.world_settings(true);
    require(initial.area_per_mob == 1'000'000 && initial.area_per_mob_overrides ==
                std::map<std::string, std::uint32_t>{{"garden", 1'100'000}, {"jungle", 1'050'000}, {"pyramid", 700'000}} &&
                initial.version == 1 && !initial.allow_guests && initial.base_drop_multiplier == 5,
            "schema 33 preserves settings and the previous map population defaults");
    require(guests.admin_update_settings(admin, 1, false, 5, std::nullopt, std::nullopt,
                std::nullopt, std::nullopt, std::nullopt, std::nullopt, 2'000'000,
                std::map<std::string, std::uint32_t>{{"garden", 1'500'000}}).committed,
            "default area and map overrides save atomically");
    require(guests.admin_update_settings(admin, 2, true, 3).committed,
            "partial updates preserve area settings");
  }
  Guests reopened(path);
  const auto saved = reopened.world_settings(true);
  require(saved.area_per_mob == 2'000'000 && saved.area_per_mob_overrides ==
              std::map<std::string, std::uint32_t>{{"garden", 1'500'000}} && saved.version == 3 &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=33") == 1,
          "area settings persist and reopening never restores cleared default overrides");

  const auto map = [](const std::string& name) {
    return std::make_shared<const florr::world::GardenMap>(
        florr::world::GardenMap::load_from_text(
            R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
            "source":{"sha256":"fixture"},"grid":{"width":8,"height":8,"tileWidth":512},
            "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
            "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},"spawn":[512,512],
            "collision":[],"checkpoints":[],"warps":[],"respawnAreas":[],
            "spawnAreas":[{"id":"rock-area","points":[[2500,2500],[3500,2500],[3500,3500],[2500,3500]],
              "shape":{"kind":"rectangle","points":[[2500,2500],[3500,2500],[3500,3500],[2500,3500]]},
              "mobs":"rock","density":2,"difficulty":0,"team":0,"extraSpawnDelay":0}]})"));
  };
  const auto catalog = florr::test::current_catalog();
  florr::world::WorldInstance primary(florr::core::WorldInstanceId(1), map("garden"), 1, catalog);
  florr::app::WorldRouter router(primary, catalog, 1);
  for (const auto* name : {"jungle", "ocean", "crystal_room"}) router.register_map(map(name));
  auto* jungle = router.admin_world("jungle");
  florr::app::Sessions sessions(reopened, &primary, "test", &router);
  require(primary.spawn_area_status().front().capacity == 2 &&
              jungle->spawn_area_status().front().capacity == 1,
          "session startup applies durable settings to every loaded world");
  require(reopened.admin_update_settings(admin, 3, true, 3, std::nullopt, std::nullopt,
              std::nullopt, std::nullopt, std::nullopt, std::nullopt, 500'000,
              std::map<std::string, std::uint32_t>{{"garden", 2'000'000}}).committed,
          "prepare live spawn area settings update");
  sessions.reload_spawn_area_settings();
  require(primary.spawn_area_status().front().capacity == 1 &&
              jungle->spawn_area_status().front().capacity == 4 &&
              router.admin_world("ocean")->spawn_area_status().front().capacity == 4 &&
              router.restore_map(florr::core::AccountId(1), "crystal_room") &&
              router.world_for(florr::core::AccountId(1))->spawn_area_status().front().capacity == 4,
          "live changes update loaded maps and carry into future shared and private worlds");
}

void initial_level_settings(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto admin = guests.identify("").token;
  execute(path, "UPDATE guests SET is_admin=1");
  require(guests.experience(admin) == 0 &&
              guests.admin_update_settings(admin, 0, true, 1, std::nullopt, std::nullopt, 1).committed,
          "New accounts default to zero XP");
  const auto guest = guests.identify("").token;
  require(guests.experience(guest) == 14 &&
              guests.admin_update_settings(admin, 1, true, 1, std::nullopt, std::nullopt, 200).committed &&
              guests.admin_update_settings(admin, 2, true, 2).committed &&
              guests.world_settings().initial_level == 200,
          "Initial XP stops before promotion and partial settings updates preserve the level");
  require(guests.experience(guests.identify("").token) == 43191237795805LL &&
              guests.experience(guests.identify(guest).token) == 14 && guests.experience(admin) == 0,
          "The level cap applies only to newly created accounts");
}

void squad_settings_migration(const std::filesystem::path& path) {
  std::string account;
  {
    florr::store::Guests guests(path);
    account = guests.identify("").token;
    require(guests.world_settings().squad_level_limit == 20 && guests.squad_level_limit() == 20 &&
                guests.admin_update_settings(account, 0, true, 1, std::nullopt, 7).error ==
                    "admin-required",
            "Squad settings must retain the previous twenty-level default and require an administrator");
    execute(path, "UPDATE guests SET is_admin=1");
    require(guests.admin_update_settings(account, 0, false, 5, std::nullopt, 7).committed &&
                guests.world_settings().squad_level_limit == 7 && guests.squad_level_limit() == 7 &&
                guests.admin_update_settings(account, 0, true, 1, std::nullopt, 0).error ==
                    "version-conflict" &&
                guests.squad_level_limit() == 7,
            "Squad settings and their simulation cache must change only after a versioned commit");
    for (const std::int64_t invalid : {-1LL, 200LL, 4294967296LL}) {
      require(guests.admin_update_settings(account, 1, true, 1, std::nullopt, invalid).error ==
                  "invalid-squad-level-limit" &&
                  guests.world_settings().version == 1 && guests.squad_level_limit() == 7 &&
                  !guests.world_settings().allow_guests,
              "Invalid level differences must preserve all settings and the simulation cache");
    }
    require(guests.admin_update_settings(account, 1, false, 5, std::nullopt, 0).committed &&
                guests.squad_level_limit() == 0 &&
                guests.admin_update_settings(account, 2, false, 5).committed &&
                guests.world_settings().squad_level_limit == 0,
            "Zero must allow same-level squads and omitted updates must preserve the chosen limit");
    for (const auto* invalid : {"-1", "1.5", "NULL", "4294967296"}) {
      bool rejected{};
      try {
        execute(path, (std::string("UPDATE world_settings SET squad_level_limit=") + invalid).c_str());
      } catch (const std::runtime_error&) {
        rejected = true;
      }
      require(rejected && guests.world_settings().squad_level_limit == 0,
              "The database must reject negative, fractional and overflowing squad level limits");
    }
  }
  {
    florr::store::Guests reopened(path);
    require(reopened.squad_level_limit() == 0 && reopened.world_settings().squad_level_limit == 0,
            "The simulation cache must restore the durable limit when the host restarts");
  }
  execute(
      path,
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
      "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns;"
      "ALTER TABLE world_settings DROP COLUMN area_per_mob; ALTER TABLE world_settings DROP COLUMN super_spawn_cooldown_seconds;"
      "ALTER TABLE world_settings DROP COLUMN forge_max_seconds;"
      "ALTER TABLE world_settings DROP COLUMN forge_min_seconds;"
      "ALTER TABLE world_settings DROP COLUMN initial_level;"
      "ALTER TABLE world_settings DROP COLUMN squad_level_limit;"
      "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=26; PRAGMA user_version=25;");
  {
    florr::store::Guests migrated(path);
    require(
        migrated.has_account(account) && migrated.squad_level_limit() == 20 &&
            migrated.world_settings().squad_level_limit == 20 &&
            migrated.world_settings().version == 3 && !migrated.world_settings().allow_guests &&
            migrated.world_settings().base_drop_multiplier == 5 &&
            scalar(path, "PRAGMA user_version") == 46 &&
            scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=26") == 1 &&
            migrated.admin_update_settings(account, 3, false, 5, std::nullopt, 199).committed,
        "Schema 25 migration must seed the old limit and preserve policy, version and accounts");
  }
  florr::store::Guests reopened(path);
  require(reopened.squad_level_limit() == 199 &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=26") == 1,
          "The maximum usable level difference must persist across an idempotent reopen");
}
void routes(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto request = [&](std::string_view target, std::string_view body,
                           std::string_view method = "POST",
                           std::string_view type = "application/json") {
    return florr::net::handle_account_request(method, target, type, body, guests);
  };
  require(request("/world/accounts/register", "[]").status == 400 &&
              request("/world/accounts/register", "{}").status == 400 &&
              request("/world/accounts/register", "{").status == 400 &&
              request("/world/accounts/register", "{\"username\":1,\"password\":true}").status ==
                  400 &&
              request("/world/accounts/register", "{\"username\":\"Abc\",\"username\":\"Def\"}")
                      .status == 400 &&
              request("/world/accounts/register", std::string(4097, 'x')).status == 413 &&
              request("/world/accounts/register", "{}", "GET").status == 405 &&
              request("/world/accounts/register", "{}", "POST", "text/plain").status == 415,
          "Account HTTP routes must validate method, size, media type and JSON fields");
  const auto created =
      request("/world/accounts/register", R"({"username":"HttpUser","password":"http-password"})");
  require(created.status == 201, "Account registration route failed");
  const auto account = florr::core::parse_json(created.body);
  const auto token = account.at("token").as_string();
  require(
      account.at("username").as_string() == "HttpUser" &&
          account.at("url").as_string() == "/?token=" + token &&
          request("/world/accounts/verify", "{\"token\":\"" + token + "\"}").status == 204 &&
          request("/world/accounts/verify", R"({"token":"unknown"})").status == 401 &&
          request("/world/accounts/token", R"({"username":"httpuser","password":"http-password"})")
                  .body == created.body &&
          request("/world/accounts/token",
                  R"({"username":"httpuser","password":"incorrect-password"})")
                  .status == 401 &&
          request("/world/accounts/register",
                  R"({"username":"httpuser","password":"another-password"})")
                  .status == 409,
      "HTTP registration, credential recovery and token validation must identify one account");
  auto world = florr::test::empty_world();
  florr::app::Sessions sessions(guests, &world);
  const auto prefs = [&](std::string_view method, std::string_view auth,
                         std::string_view body = "", std::string_view type = "application/json") {
    return florr::net::handle_chat_preferences_request(method, auth, type, body, guests, sessions);
  };
  const auto bearer = "Bearer " + token;
  require(prefs("GET", "").status == 401 &&
              prefs("GET", "Bearer " + std::string(64, 'f')).status == 401 &&
              prefs("DELETE", bearer).status == 405 &&
              prefs("POST", bearer, R"({"superCraft":false})", "text/plain").status == 415 &&
              prefs("POST", bearer, R"({"superCraft":"no"})").status == 400 &&
              prefs("POST", bearer, R"({})").status == 400 &&
              prefs("POST", bearer, R"({"superCraft":true,"extra":1})").status == 400,
          "Chat preferences route must enforce auth, method, media type and strict JSON schema");
  const auto initial = prefs("GET", bearer);
  require(initial.status == 200 &&
              florr::core::parse_json(initial.body).at("superCraft").as_bool(),
          "Super Craft broadcast preference defaults to enabled");
  const auto disabled = prefs("POST", bearer, R"({"superCraft":false})");
  require(disabled.status == 200 &&
              !florr::core::parse_json(disabled.body).at("superCraft").as_bool() &&
              !guests.social_settings(token).super_craft_chat &&
              !florr::core::parse_json(prefs("GET", bearer).body).at("superCraft").as_bool(),
          "Disabling Super Craft broadcast preference must persist and be readable");
  const auto reenabled = prefs("POST", bearer, R"({"superCraft":true})");
  require(reenabled.status == 200 &&
              florr::core::parse_json(reenabled.body).at("superCraft").as_bool() &&
              guests.social_settings(token).super_craft_chat,
          "Re-enabling Super Craft broadcast preference must persist");
}
}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    passwords();
    registration(temporary.path / "registration.sqlite");
    concurrent_registration(temporary.path / "race.sqlite");
    password_rotation(temporary.path / "rotation.sqlite");
    token_migration(temporary.path / "tokens-migration.sqlite");
    migration(temporary.path / "migration.sqlite");
    drop_settings_migration(temporary.path / "drop-settings.sqlite");
    spawn_area_settings_migration(temporary.path / "spawn-area-settings.sqlite");
    initial_level_settings(temporary.path / "initial-level.sqlite");
    squad_settings_migration(temporary.path / "squad-settings.sqlite");
    routes(temporary.path / "routes.sqlite");
    std::cout << "Account registration, passwords, token lookup and migration passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
