#include "app/session.hpp"
#include "auth/rift_reward.hpp"
#include "test_world.hpp"
#include "app/world_router.hpp"
#include "core/json.hpp"
#include "net/account_routes.hpp"
#include "net/admin_routes.hpp"
#include "net/bug_routes.hpp"
#include "net/rift_routes.hpp"
#include "store/guests.hpp"
#include "legacy_pickups.hpp"
#include "store/password.hpp"
#include "wire/identity.hpp"

#include <algorithm>
#include <atomic>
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
  execute(path, "DROP TABLE account_tokens; DELETE FROM schema_migrations WHERE version>=46; "
                "PRAGMA user_version=45;");
  {
    florr::store::Guests guests(path);
    require(guests.account_for_token(original) == original &&
                guests.account_token("MigratePetal", "old-password").token == original &&
                scalar(path, "PRAGMA user_version") == 59,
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
                scalar(path, "PRAGMA user_version") == 59 &&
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
                scalar(path, "PRAGMA user_version") == 59 &&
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
  // Verify GameplayTuning & per-zone SpawnZoneOverride persistence + live multi-map reload.
  auto tuning = reopened.world_settings(false).gameplay_tuning;
  tuning.crown_summon_rarity = 7;
  tuning.player_restitution = 0.15;
  tuning.spawn_zone_overrides["rock-area"] = {std::nullopt, 9u, 12.0, 5.0};
  require(reopened.admin_update_settings(
              admin, reopened.world_settings(false).version, true, 3, std::nullopt, std::nullopt,
              std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
              std::nullopt, std::nullopt, std::nullopt, std::nullopt, tuning)
              .committed,
          "GameplayTuning with spawn_zone_overrides must save");
  sessions.reload_gameplay_tuning();
  require(primary.spawn_area_status().front().capacity == 9 &&
              jungle->spawn_area_status().front().capacity == 9 &&
              router.admin_world("ocean")->spawn_area_status().front().capacity == 9,
          "per-zone spawn overrides propagate live across all worlds on reload");
  florr::store::Guests reloaded(path);
  const auto loaded_gt = reloaded.world_settings(false).gameplay_tuning;
  require(loaded_gt.crown_summon_rarity == 7 &&
              std::abs(loaded_gt.player_restitution - 0.15) < 1e-9 &&
              loaded_gt.spawn_zone_overrides.contains("rock-area") &&
              loaded_gt.spawn_zone_overrides.at("rock-area").capacity_override == 9u &&
              loaded_gt.spawn_zone_overrides.at("rock-area").extra_spawn_delay == 12.0 &&
              loaded_gt.spawn_zone_overrides.at("rock-area").difficulty_offset == 5.0,
          "GameplayTuning and per-zone spawn overrides must survive SQLite reopen");
}

void initial_level_settings(const std::filesystem::path& path) {
  florr::store::Guests guests(path, false, {.level_cap = 320});
  const auto admin = guests.identify("").token;
  execute(path, "UPDATE guests SET is_admin=1");
  require(guests.experience(admin) == 0 &&
              guests.admin_update_settings(admin, 0, true, 1, std::nullopt, std::nullopt, 1).committed,
          "New accounts default to zero XP");
  const auto guest = guests.identify("").token;
  require(guests.experience(guest) == 14 &&
              guests.admin_update_settings(admin, 1, true, 1, std::nullopt, std::nullopt, 250).committed &&
              guests.admin_update_settings(admin, 2, true, 2).committed &&
              guests.world_settings().initial_level == 250,
          "Initial XP stops before promotion and partial settings updates preserve levels past 200");
  const auto guest250 = guests.identify("").token;
  require(florr::core::level_from_experience(guests.experience(guest250)) == 250 &&
              guests.experience(guest250) == florr::core::level_experience_thresholds.at(250) - 1 &&
              guests.experience(guests.identify(guest).token) == 14 && guests.experience(admin) == 0,
          "Initial level past 200 applies only to newly created accounts");
  require(guests.admin_update_settings(admin, 3, true, 2, std::nullopt, std::nullopt, 320).committed &&
              guests.world_settings().initial_level == 320 &&
              guests.experience(guests.identify("").token) ==
                  florr::core::level_experience_thresholds.back(),
          "Initial level supports up to the int64 ceiling (level 320)");

  // Reopen the same database under a lower cap without losing XP or changing stored settings.
  florr::store::Guests capped(path, false, {.level_cap = 3, .tp_multiplier = 2});
  auto writer = capped.open_account_store();
  const auto fresh = writer->identify("").token;
  require(capped.level(guest250) == 3 && capped.experience(guest250) == guests.experience(guest250) &&
              capped.world_settings().initial_level == 3 && capped.squad_level_limit() == 2 &&
              capped.experience(fresh) == florr::core::level_experience_thresholds.at(2) &&
              capped.simulation_store().level(guest250) == 3 &&
              !capped.admin_merge_user(admin, fresh, {}, 4).committed,
          "Progression must be shared by account, simulation and administration connections");
  require(writer->change_talents(guest250, "first", 12).committed &&
              capped.change_talents(guest250, "second", 32).committed &&
              capped.change_talents(guest250, "third", 17).error == "insufficient-talent-points" &&
              capped.change_talents(guest250, "refund", 12, false).committed &&
              capped.change_talents(guest250, "replacement", 17).committed,
          "Double the capped level grant, not the cost of buying and refunding nodes");
  require(guests.world_settings().initial_level == 320 && guests.level(guest250) == 250,
          "Opening a capped host must not rewrite saved progression");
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
    for (const std::int64_t invalid : {-1LL, 320LL, 4294967296LL}) {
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
    florr::store::Guests migrated(path, false, {.level_cap = 320});
    require(
        migrated.has_account(account) && migrated.squad_level_limit() == 20 &&
            migrated.world_settings().squad_level_limit == 20 &&
            migrated.world_settings().version == 3 && !migrated.world_settings().allow_guests &&
            migrated.world_settings().base_drop_multiplier == 5 &&
            scalar(path, "PRAGMA user_version") == 59 &&
            scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=26") == 1 &&
            migrated.admin_update_settings(account, 3, false, 5, std::nullopt, 319).committed,
        "Schema 25 migration must seed the old limit and preserve policy, version and accounts");
  }
  florr::store::Guests reopened(path, false, {.level_cap = 320});
  require(reopened.squad_level_limit() == 319 &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=26") == 1,
          "The maximum usable level difference must persist across an idempotent reopen");
}
void routes(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  unsigned char entropy = 0;
  florr::net::RegistrationGuard guard([&](std::span<unsigned char> bytes) {
    std::ranges::fill(bytes, entropy++);
  });
  const auto request = [&](std::string_view target, std::string_view body,
                           std::string_view method = "POST",
                           std::string_view type = "application/json") {
    return florr::net::handle_account_request(method, target, type, body, guests, guard);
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
  const auto captcha = florr::core::parse_json(guard.challenge().body);
  const auto created = request("/world/accounts/register",
      R"({"username":"HttpUser","password":"http-password","captchaAnswer":"22222","captchaId":)" +
      florr::core::quote_json(captcha.at("id").as_string()) + "}");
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
                  .status == 400,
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

  // Admin Console live progression (levelCap + tpMultiplier), batch level adjustment + Undo,
  // and aggregate All-Maps / Mounds map operations.
  execute(path, ("UPDATE guests SET is_admin=1 WHERE token='" + token + "'").c_str());
  require(guests.is_admin(token), "Promote HttpUser to admin for route checks");
  const auto p2 = guests.identify("").token;
  require(guests.set_name(p2, "PlayerTwo").committed, "Name second account");
  const auto p3 = guests.identify("").token;
  require(guests.set_name(p3, "PlayerThree").committed, "Name third account");
  // Raise HttpUser & PlayerTwo to level 200, PlayerThree stays at level 50.
  require(guests.admin_update_user(token, token, guests.profile_version(token), {}, 200).committed &&
              guests.admin_update_user(token, p2, guests.profile_version(p2), {}, 200).committed &&
              guests.admin_update_user(token, p3, guests.profile_version(p3), {}, 50).committed,
          "Seed test player levels");
  // Spend talents on PlayerTwo that fit within 100-level x2 TP (398 TP), e.g., slots + health.
  require(guests.change_talents(p2, "p2-t7", 7, true).committed &&
              guests.change_talents(p2, "p2-t12", 12, true).committed,
          "Seed PlayerTwo talents");
  const auto catalog = world.catalog();
  const auto admin_req = [&](std::string_view method, std::string_view target,
                             std::string_view body = "") {
    return florr::net::handle_admin_request(method, target, bearer, "application/json", body,
                                            guests, sessions, *catalog, {});
  };
  const auto s0 = florr::core::parse_json(admin_req("GET", "/world/admin/settings").body);
  require(s0.at("levelCap").as_integer() == 200 && s0.at("tpMultiplier").as_integer() == 1,
          "Admin settings must expose default levelCap and tpMultiplier");
  const auto account_store = guests.open_account_store();
  require(account_store && account_store->progression().tp_multiplier == 1,
          "Sibling account store must start with initial tpMultiplier");
  const auto upd = admin_req(
      "PUT", "/world/admin/settings",
      "{\"version\":\"" + s0.at("version").as_string() +
          "\",\"allowGuests\":true,\"baseDropMultiplier\":1,\"levelCap\":200,\"tpMultiplier\":2}");
  require(upd.status == 200 && guests.progression().level_cap == 200 &&
              guests.progression().tp_multiplier == 2 &&
              account_store->progression().level_cap == 200 &&
              account_store->progression().tp_multiplier == 2,
          "Admin settings PUT must update levelCap and tpMultiplier immediately across sibling stores");
  // Cap all players above level 100 down to level 100 (PlayerThree stays at 50, PlayerTwo keeps talents!).
  const auto capped = admin_req(
      "POST", "/world/admin/broadcast-level",
      R"({"scope":"all","mode":"cap","value":100,"resetTalents":false,"note":"halve cap test"})");
  require(capped.status == 200, "Admin broadcast-level cap must succeed");
  const auto capped_json = florr::core::parse_json(capped.body);
  require(capped_json.at("affectedAccounts").as_integer() == 2 &&
              capped_json.at("talentsReset").as_integer() == 0 &&
              guests.progression().level(guests.experience(token)) == 100 &&
              guests.progression().level(guests.experience(p2)) == 100 &&
              guests.progression().level(guests.experience(p3)) == 50 &&
              guests.talents(p2) == florr::core::TalentSet{7, 12},
          "Cap-to-100 with 2x TP must lower level-200 players to 100, leave level-50 untouched, and keep talents");
  // Undo must restore everyone back to level 200.
  const auto undo_resp = admin_req(
      "POST",
      "/world/admin/audit/" + std::to_string(capped_json.at("auditId").as_integer()) + "/undo",
      "{}");
  require(undo_resp.status == 200 &&
              guests.progression().level(guests.experience(token)) == 200 &&
              guests.progression().level(guests.experience(p2)) == 200,
          "Undoing broadcast-level must restore previous player levels");
  // Targeted users by nickname with delta -50.
  const auto targeted = admin_req(
      "POST", "/world/admin/broadcast-level",
      R"({"scope":"users","userIds":["PlayerTwo"],"mode":"delta","value":-50})");
  require(targeted.status == 200 &&
              guests.progression().level(guests.experience(p2)) == 150 &&
              guests.progression().level(guests.experience(token)) == 200,
          "Targeted broadcast-level by nickname must adjust only the specified player");
  // A bulk downgrade that wipes over-budget primary talents must also clear persisted
  // Soul Splitter clone talents for that account.
  require(guests.save_split_talents(p2, 1, florr::core::TalentSet{7}),
          "Seed a clone talent for PlayerTwo before the downgrade");
  const auto downgraded = admin_req(
      "POST", "/world/admin/broadcast-level",
      R"({"scope":"users","userIds":["PlayerTwo"],"mode":"set","value":1,"resetTalents":false})");
  const auto downgraded_json = florr::core::parse_json(downgraded.body);
  require(downgraded.status == 200 && downgraded_json.at("talentsReset").as_integer() == 1 &&
              guests.talents(p2).empty() && guests.split_talents(p2).empty(),
          "A bulk downgrade wiping primary talents must clear clone talents too");
  // A profile with no primary talents but persisted Soul Splitter clone talents must still
  // be reset by broadcast-level resetTalents and by admin_reset_talents.
  require(guests.save_split_talents(p3, 1, florr::core::TalentSet{7}),
          "Seed a clone-only talent for PlayerThree");
  const auto reset_split_only = admin_req(
      "POST", "/world/admin/broadcast-level",
      R"({"scope":"users","userIds":["PlayerThree"],"mode":"set","value":50,"resetTalents":true})");
  require(reset_split_only.status == 200,
          "Broadcast-level resetTalents must accept a clone-only target");
  const auto reset_split_only_json = florr::core::parse_json(reset_split_only.body);
  require(reset_split_only_json.at("talentsReset").as_integer() == 1 &&
              guests.split_talents(p3).empty() && guests.talents(p3).empty(),
          "Broadcast-level resetTalents must clear clone-only talents too");
  require(guests.save_split_talents(p3, 1, florr::core::TalentSet{7}),
          "Seed a clone-only talent for admin_reset_talents");
  const auto direct_reset = guests.admin_reset_talents(token, p3);
  require(direct_reset.committed && guests.split_talents(p3).empty() &&
              guests.talents(p3).empty(),
          "admin_reset_talents must clear clone-only talents instead of reporting empty-update");
  // Aggregate All-Maps and Mounds clear-mobs endpoints.
  world.spawn_mob(florr::world::Mob::rock, {1000, 1000}, 20, 100);
  const auto clear_all = admin_req("POST", "/world/admin/maps/all/clear-mobs", R"({"includeRare":false})");
  const auto clear_mounds = admin_req("POST", "/world/admin/maps/mounds/clear-mobs", R"({"includeRare":false})");
  require(clear_all.status == 200 &&
              florr::core::parse_json(clear_all.body).at("cleared").as_integer() >= 1 &&
              clear_mounds.status == 200 &&
              florr::core::parse_json(clear_mounds.body).at("cleared").as_integer() == 0,
          "Aggregate all-maps and mounds admin clear-mobs endpoints must succeed");
}
void registration_guard() {
  using Guard = florr::net::RegistrationGuard;
  auto now = Guard::Clock::time_point{} + std::chrono::hours(1);
  unsigned char entropy = 0;
  Guard guard([&](std::span<unsigned char> bytes) { std::ranges::fill(bytes, entropy++); });
  const auto issue = [&] {
    const auto response = guard.challenge(now);
    require(response.status == 200, "Cannot issue CAPTCHA");
    const auto data = florr::core::parse_json(response.body);
    require(data.at("image").as_string().starts_with("data:") &&
                data.at("expiresIn").as_number() == 300 &&
                !data.find("answer"),
            "CAPTCHA response must contain only a raster image, opaque ID and expiry");
    return data.at("id").as_string();
  };
  const auto first = issue();
  const auto second = issue();
  require(first != second && !guard.consume(first, "22222", now) &&
              !guard.consume(second, "33333", now),
          "Independent challenges must coexist without IP quotas or refresh cooldowns");
  require(guard.consume(first, "22222", now)->status == 400,
          "A successful CAPTCHA must be single-use");
  const auto third = issue();
  const auto fourth = issue();
  require(guard.consume(third, "00000", now)->status == 400 &&
              guard.consume(third, "44444", now)->status == 400 &&
              guard.consume("unknown", "55555", now)->status == 400 &&
              !guard.consume(fourth, "55555", now),
          "Wrong answers must consume only their own challenge and never affect another client");
  const auto fifth = issue();
  const auto sixth = issue();
  require(!guard.consume(fifth, "66666", now + std::chrono::minutes(5) -
                                             std::chrono::milliseconds(1)) &&
              guard.consume(sixth, "77777", now + std::chrono::minutes(5))->status == 400,
          "CAPTCHA must remain valid until, but not at, the five-minute expiry");

  Guard concurrent([](std::span<unsigned char> bytes) { std::ranges::fill(bytes, 0); });
  const auto challenge = florr::core::parse_json(concurrent.challenge(now).body);
  const auto id = challenge.at("id").as_string();
  std::barrier gate(2);
  std::atomic<unsigned> accepted{};
  const auto attempt = [&] {
    gate.arrive_and_wait();
    if (!concurrent.consume(id, "22222", now)) ++accepted;
  };
  std::thread left(attempt), right(attempt);
  left.join();
  right.join();
  require(accepted == 1, "Only one concurrent request may consume a CAPTCHA");

  unsigned sequence = 0;
  Guard bounded([&](std::span<unsigned char> bytes) {
    std::ranges::fill(bytes, 0);
    bytes[0] = sequence & 255;
    bytes[1] = sequence >> 8;
    ++sequence;
  });
  for (unsigned i = 0; i < 16384; ++i)
    require(bounded.challenge(now).status == 200, "Cannot fill CAPTCHA store");
  require(bounded.challenge(now).status == 503 &&
              bounded.challenge(now + std::chrono::minutes(5)).status == 200,
          "CAPTCHA storage must be bounded and reclaim expired challenges");
}
void guest_policy_handshakes(const std::filesystem::path& path) {
  namespace wire = florr::wire;
  namespace transport = wire::protocol::transport;
  florr::store::Guests guests(path);
  const auto admin = guests.register_account("PolicyAdmin", "admin-password").token;
  const auto registered = guests.register_account("PolicyUser", "user-password").token;
  const auto existing_guest = guests.identify("").token;
  const auto rotated = guests.reset_password(registered, "replacement-password").token;
  execute(path, "UPDATE guests SET is_admin=1 WHERE token=(SELECT account FROM profiles "
                "WHERE name='PolicyAdmin')");
  require(!rotated.empty() && guests.admin_update_settings(admin, 0, false, 1).committed,
          "Cannot disable guest creation");
  auto world = florr::test::empty_world();
  florr::app::Sessions sessions(guests, &world);
  const auto accounts = scalar(path, "SELECT count(*) FROM guests");
  const auto handshake = [&](const std::string& token, bool allowed) {
    florr::app::Session session(sessions);
    wire::Codec codec;
    const auto hello = wire::Writer{}.u8(transport::guest_hello)
        .cstring(wire::identity_build).cstring(token).cstring(wire::identity_build).bytes;
    const auto result = session.receive(codec.encode_client(hello));
    if (allowed) {
      require(!result.close && !result.retry && session.account().valid() &&
                  result.frames.size() == 3,
              "Guest policy must preserve valid account restoration");
    } else {
      require(result.close && !result.retry && !session.account().valid() &&
                  session.group() == 0 && result.frames.size() == 1 &&
                  codec.decode_server(result.frames.front()) == wire::rejection_frame(),
              "Direct native hello bypassed the disabled guest policy");
    }
  };
  for (const auto& token : {std::string{}, std::string(64, 'f'), registered}) {
    handshake(token, false);
    bool rejected{};
    try {
      (void)guests.identify(token, false);
    } catch (const std::runtime_error&) {
      rejected = true;
    }
    require(rejected && scalar(path, "SELECT count(*) FROM guests") == accounts &&
                scalar(path, "SELECT count(*) FROM profiles") == accounts,
            "Rejected guest admission must not allocate an account or profile");
  }
  for (const auto& token : {admin, rotated, existing_guest}) handshake(token, true);
  const auto registration = guests.register_account("PolicyNew", "new-password");
  require(registration.success,
          "Disabling guests must not disable registered account creation");
  handshake(registration.token, true);
  require(guests.admin_update_settings(admin, 1, true, 1).committed,
          "Cannot reopen guest creation");
  handshake("", true);
  require(scalar(path, "SELECT count(*) FROM guests") == accounts + 2,
          "Reopening guest access must allow a fresh native hello");
}

void http_ban_rate_limit_and_public_id_index(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto admin = guests.register_account("SecAdmin", "admin-password").token;
  const auto leader = guests.register_account("SecLeader", "leader-password").token;
  const auto member = guests.register_account("SecMember", "member-password").token;
  execute(path,
          "UPDATE guests SET is_admin=1 WHERE token=(SELECT account FROM profiles WHERE name='SecAdmin')");
  require(guests.create_guild(leader, "SecurityGuild", "SG").committed, "Create guild fixture");
  require(guests.invite_guild(leader, member).committed && guests.accept_guild(member).committed,
          "Join member to guild fixture");
  const auto catalog = florr::world::WorldCatalog::load(
      std::filesystem::path(WORLD_SOURCE_ROOT) / "data/catalog/catalog.json");
  auto world = florr::test::empty_world();
  florr::app::Sessions sessions(guests, &world);
  florr::net::RegistrationGuard reg_guard;
  florr::net::AccountRateLimiter bug_limiter(6.0, 0.1);
  const auto bearer = [](const std::string& tok) { return "Bearer " + tok; };

  // 1. Seed a bug report while unbanned so we can test reply/moderate while banned.
  const auto seed_bug = florr::net::handle_bug_request(
      "POST", "/world/bugs", bearer(leader), "application/json",
      R"({"title":"Seed Bug","description":"Initial description"})", guests, catalog, &bug_limiter);
  require(seed_bug.status == 201, "Unbanned user must be able to create a bug report");
  const auto bug_id = florr::core::parse_json(seed_bug.body).at("id").as_string();

  // 2. Ban leader and verify EVERY authenticated HTTP mutation rejects with 403 account-banned.
  const auto leader_ban_ver = guests.ban_version(leader);
  require(leader_ban_ver &&
              guests.admin_ban_user(admin, leader, *leader_ban_ver, 3600, sessions.unix_seconds())
                  .committed,
          "Ban leader account");
  const auto banned_bug = florr::net::handle_bug_request(
      "POST", "/world/bugs", bearer(leader), "application/json",
      R"({"title":"Spam","description":"Banned post"})", guests, catalog, &bug_limiter);
  require(banned_bug.status == 403 &&
              florr::core::parse_json(banned_bug.body).at("error").as_string() == "account-banned",
          "Banned account must not create bug reports");
  const auto banned_reply = florr::net::handle_bug_request(
      "POST", "/world/bugs/" + bug_id + "/replies", bearer(leader), "application/json",
      R"({"content":"Banned reply"})", guests, catalog, &bug_limiter);
  require(banned_reply.status == 403 &&
              florr::core::parse_json(banned_reply.body).at("error").as_string() == "account-banned",
          "Banned account must not reply to bug reports");
  const auto banned_guild_officer = florr::net::handle_guild_ui_request(
      "POST", bearer(leader), "application/json",
      R"({"action":"set-officer","name":"SecMember","officer":true})", guests, sessions);
  require(banned_guild_officer.status == 403 &&
              florr::core::parse_json(banned_guild_officer.body).at("error").as_string() ==
                  "account-banned",
          "Banned guild leader must not promote officers via HTTP");
  const auto banned_guild_cmd = florr::net::handle_guild_ui_request(
      "POST", bearer(leader), "application/json",
      R"({"action":"command","command":"/gkick SecMember"})", guests, sessions);
  require(banned_guild_cmd.status == 403, "Banned account must not run guild commands via HTTP");
  const auto banned_prefs = florr::net::handle_preferences_request(
      "POST", bearer(leader), "application/json", R"({"autoSwitchTalents":true})", guests, sessions);
  require(banned_prefs.status == 403, "Banned account must not mutate UI preferences");
  const auto banned_chat_prefs = florr::net::handle_chat_preferences_request(
      "POST", bearer(leader), "application/json", R"({"superCraft":false})", guests, sessions);
  require(banned_chat_prefs.status == 403, "Banned account must not mutate chat preferences");
  const auto banned_presets = florr::net::handle_talent_presets_request(
      "POST", bearer(leader), "application/json", R"({"action":"save","slot":0})", guests, sessions);
  require(banned_presets.status == 403, "Banned account must not mutate talent presets");
  const auto banned_reset = florr::net::handle_account_request(
      "POST", "/world/accounts/reset-password", "application/json",
      std::string("{\"token\":") + florr::core::quote_json(leader) +
          R"(,"password":"new-password-123"})",
      guests, reg_guard, &catalog);
  require(banned_reset.status == 403 &&
              florr::core::parse_json(banned_reset.body).at("error").as_string() == "account-banned",
          "Banned account must not reset password via HTTP");
  florr::auth::RiftRewardSigner signer;
  const auto receipt =
      signer.issue(1, 7, static_cast<std::int64_t>(sessions.unix_seconds() * 1000));
  const auto banned_rift = florr::net::handle_rift_reward_request(
      "POST", "/world/rift/redeem", bearer(leader), "application/json",
      std::string("{\"receipt\":") + florr::core::quote_json(receipt) + "}", guests, sessions,
      signer.public_key());
  require(banned_rift.status == 403 &&
              florr::core::parse_json(banned_rift.body).at("error").as_string() == "account-banned",
          "Banned account must not redeem Rift rewards");

  // 3. Ban admin temporarily and verify admin HTTP endpoints reject a banned admin.
  const auto admin_ban_ver = guests.ban_version(admin);
  require(admin_ban_ver &&
              guests.admin_ban_user(admin, admin, *admin_ban_ver, 3600, sessions.unix_seconds())
                  .committed,
          "Ban admin account");
  const auto banned_admin_req = florr::net::handle_admin_request(
      "GET", "/world/admin/settings", bearer(admin), "application/json", "", guests, sessions,
      catalog, [] { return "{}"; });
  require(banned_admin_req.status == 403 &&
              florr::core::parse_json(banned_admin_req.body).at("error").as_string() ==
                  "account-banned",
          "Banned admin must not access admin HTTP routes");
  const auto unban_admin_ver = guests.ban_version(admin);
  require(unban_admin_ver &&
              guests.admin_ban_user(admin, admin, *unban_admin_ver, 0, sessions.unix_seconds())
                  .committed,
          "Unban admin account");
  const auto unban_leader_ver = guests.ban_version(leader);
  require(unban_leader_ver &&
              guests.admin_ban_user(admin, leader, *unban_leader_ver, 0, sessions.unix_seconds())
                  .committed,
          "Unban leader account");
  // Receipt was never consumed while banned, so redeeming after unban succeeds cleanly.
  const auto unbanned_rift = florr::net::handle_rift_reward_request(
      "POST", "/world/rift/redeem", bearer(leader), "application/json",
      std::string("{\"receipt\":") + florr::core::quote_json(receipt) + "}", guests, sessions,
      signer.public_key());
  require(unbanned_rift.status == 200, "Unbanned account must be able to redeem preserved Rift receipt");

  // 4. Bug report/reply rate limiting: invalid 400s do not consume quota; 7th valid post gets 429.
  for (int i = 0; i < 10; ++i) {
    const auto bad = florr::net::handle_bug_request(
        "POST", "/world/bugs", bearer(member), "application/json",
        R"({"title":"","description":"invalid"})", guests, catalog, &bug_limiter);
    require(bad.status == 400, "Invalid bug submission must return 400 without draining quota");
  }
  for (int i = 0; i < 6; ++i) {
    const auto ok = florr::net::handle_bug_request(
        "POST", "/world/bugs/" + bug_id + "/replies", bearer(member), "application/json",
        std::string(R"({"content":"Reply )") + std::to_string(i) + R"("})", guests, catalog,
        &bug_limiter);
    require(ok.status == 201, "Member burst within bug rate limit must succeed");
  }
  const auto throttled_bug = florr::net::handle_bug_request(
      "POST", "/world/bugs/" + bug_id + "/replies", bearer(member), "application/json",
      R"({"content":"Flood reply"})", guests, catalog, &bug_limiter);
  require(throttled_bug.status == 429 &&
              florr::core::parse_json(throttled_bug.body).at("error").as_string() ==
                  "too-many-requests",
          "7th consecutive bug post/reply must be rate-limited with 429");
  // Non-banned admin is exempt from player bug reply throttling.
  for (int i = 0; i < 8; ++i) {
    const auto admin_reply = florr::net::handle_bug_request(
        "POST", "/world/bugs/" + bug_id + "/replies", bearer(admin), "application/json",
        std::string(R"({"content":"Admin reply )") + std::to_string(i) + R"("})", guests, catalog,
        &bug_limiter);
    require(admin_reply.status == 201, "Active admin must not be throttled on bug replies");
  }

  // 5. Guild UI HTTP mutation rate limiting: burst of 8 succeeds, 9th returns 429.
  for (int i = 0; i < 8; ++i) {
    const auto r = florr::net::handle_guild_ui_request(
        "POST", bearer(leader), "application/json",
        std::string(R"({"action":"set-officer","name":"SecMember","officer":)") +
            (i % 2 == 0 ? "true" : "false") + "}",
        guests, sessions);
    require(r.status == 200, "Guild officer toggle within burst limit must succeed");
  }
  const auto throttled_guild = florr::net::handle_guild_ui_request(
      "POST", bearer(leader), "application/json",
      R"({"action":"set-officer","name":"SecMember","officer":true})", guests, sessions);
  require(throttled_guild.status == 429 &&
              florr::core::parse_json(throttled_guild.body).at("error").as_string() ==
                  "too-many-requests",
          "9th burst guild-ui mutation must be rate-limited with 429");

  // 6. account_by_public_id incremental cache: existing hit, cross-connection insert, miss, delete.
  const auto member_pub = florr::store::public_account_id(member);
  require(guests.account_by_public_id(member_pub) == member,
          "Existing account must resolve via public ID");
  require(!guests.account_by_public_id(std::string(64, 'a')).has_value(),
          "Unknown 64-hex public ID must miss cleanly");
  auto external = guests.open_account_store();
  const auto late = external->register_account("LateJoiner", "late-password").token;
  const auto late_pub = florr::store::public_account_id(late);
  require(guests.account_by_public_id(late_pub) == late,
          "Account registered through a separate store connection must be discovered incrementally");
  execute(path,
          "DELETE FROM account_passwords WHERE account=(SELECT account FROM profiles WHERE name='LateJoiner');"
          "DELETE FROM account_tokens WHERE account=(SELECT account FROM profiles WHERE name='LateJoiner');"
          "DELETE FROM inventory WHERE account=(SELECT account FROM profiles WHERE name='LateJoiner');"
          "DELETE FROM equipment WHERE account=(SELECT account FROM profiles WHERE name='LateJoiner');"
          "DELETE FROM profiles WHERE name='LateJoiner';");
  require(!guests.account_by_public_id(late_pub).has_value(),
          "Externally deleted profile must be evicted from public ID cache");

  // 7. Issue #65: configurable craft_chances persisted in gameplay_tuning and applied live.
  require(guests.pickup(member, "craft-cfg-seed", 2, 0, 20).committed, "Seed common Light petals");
  auto settings = guests.world_settings(false);
  auto tuning = settings.gameplay_tuning;
  tuning.craft_chances[0] = 0.0;
  require(guests.admin_update_settings(admin, settings.version, settings.allow_guests,
                                       settings.base_drop_multiplier, std::nullopt, std::nullopt,
                                       std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                                       std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                                       std::nullopt, std::nullopt, tuning)
              .committed,
          "Save 0% craft probability for Common->Unusual");
  const auto zero_craft = guests.craft(member, "craft-zero-1", 2, 0, 5, 20,
                                       [] { return florr::store::CraftRoll{0.0001, 1}; });
  require(zero_craft.committed && !zero_craft.success && zero_craft.produced == 0,
          "0% configured craft chance must fail even on a tiny roll");
  settings = guests.world_settings(false);
  tuning = settings.gameplay_tuning;
  tuning.craft_chances[0] = 1.0;
  require(guests.admin_update_settings(admin, settings.version, settings.allow_guests,
                                       settings.base_drop_multiplier, std::nullopt, std::nullopt,
                                       std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                                       std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                                       std::nullopt, std::nullopt, tuning)
              .committed,
          "Save 100% craft probability for Common->Unusual");
  const auto guaranteed_craft = guests.craft(member, "craft-full-1", 2, 0, 5, 19,
                                             [] { return florr::store::CraftRoll{0.9999, 1}; });
  require(guaranteed_craft.committed && guaranteed_craft.success && guaranteed_craft.produced == 1,
          "100% configured craft chance must succeed even on a 0.9999 roll");
  tuning.craft_chances[0] = 1.5;
  require(!tuning.valid(), "Craft probabilities above 1.0 must be rejected");

  // 8. Admin forced password reset (token rotation + passkey cleanup + audit secrecy) & login brute-force throttle.
  const auto member_public_id = florr::store::public_account_id(member);
  const auto member_initial_login =
      guests.account_token("SecMember", "member-password");
  require(member_initial_login.success && !member_initial_login.token.empty(),
          "Member initial password login must succeed before admin reset");
  require(guests.add_passkey({"cred-reset-test-1", member, "pk-reset-test-1", member_public_id,
                              -7, 0}),
          "Bind passkey to member before admin password reset");
  const auto detail_before = florr::net::handle_admin_request(
      "GET", "/world/admin/users/" + member_public_id, bearer(admin), "application/json", "",
      guests, sessions, catalog, [] { return "{}"; });
  require(detail_before.status == 200, "Admin user detail GET must succeed");
  const auto detail_before_json = florr::core::parse_json(detail_before.body);
  require(detail_before_json.at("hasPassword").as_bool() &&
              detail_before_json.at("passkeyCount").as_integer() == 1,
          "Admin user detail must report hasPassword=true and passkeyCount=1");

  const auto self_reset = florr::net::handle_admin_request(
      "POST", "/world/admin/users/" + florr::store::public_account_id(admin) + "/reset-password",
      bearer(admin), "application/json", R"({"password":"SelfReset#2027"})", guests, sessions,
      catalog, [] { return "{}"; });
  require(self_reset.status == 400 &&
              florr::core::parse_json(self_reset.body).at("error").as_string() ==
                  "cannot-reset-self-password",
          "Admin must not force-reset own password via admin endpoint");

  const auto short_reset = florr::net::handle_admin_request(
      "POST", "/world/admin/users/" + member_public_id + "/reset-password", bearer(admin),
      "application/json", R"({"password":"short"})", guests, sessions, catalog,
      [] { return "{}"; });
  require(short_reset.status == 400 &&
              florr::core::parse_json(short_reset.body).at("error").as_string() ==
                  "invalid-password",
          "Admin password reset must enforce password length");

  const auto member_access = guests.account_access(member);
  require(!member_access.revoked(), "Account access must start active");
  const auto forced_reset = florr::net::handle_admin_request(
      "POST", "/world/admin/users/" + member_public_id + "/reset-password", bearer(admin),
      "application/json",
      R"({"password":"AdminReset#2027","clearPasskeys":true,"note":"victim recovery"})", guests,
      sessions, catalog, [] { return "{}"; });
  require(forced_reset.status == 200, "Admin forced password reset must succeed");
  const auto forced_json = florr::core::parse_json(forced_reset.body);
  require(forced_json.at("saved").as_bool() && forced_json.at("clearedPasskeys").as_integer() == 1 &&
              forced_json.at("auditId").as_integer() > 0,
          "Admin forced password reset must report cleared passkeys and auditId");
  require(member_access.revoked(), "Admin forced password reset must revoke active account access");
  require(guests.account_for_token(member_initial_login.token).empty(),
          "Admin forced password reset must invalidate previous login token");
  require(guests.passkey_count(member) == 0,
          "Admin forced password reset with clearPasskeys must delete bound passkeys");
  require(!guests.account_token("SecMember", "member-password").success,
          "Old password must stop working after admin forced reset");
  const auto member_new_login = guests.account_token("SecMember", "AdminReset#2027");
  require(member_new_login.success && member_new_login.token != member_initial_login.token,
          "New password must log in and issue a rotated token");
  const auto reset_audit = guests.admin_audit_record(forced_json.at("auditId").as_integer());
  require(reset_audit && reset_audit->action == "reset_password" && !reset_audit->undoable &&
              reset_audit->summary.find("AdminReset#2027") == std::string::npos &&
              reset_audit->undo_payload.empty(),
          "Admin password reset audit must never store plaintext password");

  // 9. Login brute-force throttle: 6 failures per (ip, user) -> 429; valid login from another IP works;
  //    15 failures across IPs for same username -> 429.
  florr::net::RegistrationGuard login_guard;
  for (int i = 0; i < 6; ++i) {
    const auto fail = florr::net::handle_account_request(
        "POST", "/world/accounts/token", "application/json",
        R"({"username":"SecMember","password":"wrong-password-1"})", guests, login_guard, &catalog,
        "203.0.113.10");
    require(fail.status == 401, "First 6 wrong-password attempts return 401");
  }
  const auto throttled = florr::net::handle_account_request(
      "POST", "/world/accounts/token", "application/json",
      R"({"username":"secmember","password":"AdminReset#2027"})", guests, login_guard, &catalog,
      "203.0.113.10");
  require(throttled.status == 429 &&
              florr::core::parse_json(throttled.body).at("error").as_string() ==
                  "too-many-requests" &&
              florr::core::parse_json(throttled.body).at("retryAfter").as_integer() >= 1,
          "7th login attempt from same IP for same username must be throttled with 429");
  const auto clean_ip_ok = florr::net::handle_account_request(
      "POST", "/world/accounts/token", "application/json",
      R"({"username":"SecMember","password":"AdminReset#2027"})", guests, login_guard, &catalog,
      "203.0.113.11");
  require(clean_ip_ok.status == 200,
          "Legitimate login from another IP must still succeed below global user threshold");
  for (int i = 0; i < 9; ++i) {
    const std::string ip = "203.0.113." + std::to_string(20 + i);
    const auto fail = florr::net::handle_account_request(
        "POST", "/world/accounts/token", "application/json",
        R"({"username":"SecMember","password":"wrong-password-2"})", guests, login_guard, &catalog,
        ip);
    require(fail.status == 401, "Failures below cross-IP threshold return 401");
  }
  const auto cross_ip_throttled = florr::net::handle_account_request(
      "POST", "/world/accounts/token", "application/json",
      R"({"username":"SecMember","password":"AdminReset#2027"})", guests, login_guard, &catalog,
      "203.0.113.99");
  require(cross_ip_throttled.status == 429,
          "15 failed attempts across IPs for same username must throttle distributed brute force");

  // 10. Automatic profile snapshots, diff API, undoable rollback, and forensic activity query.
  require(guests.admin_bulk_grant_user(
              admin, member, std::nullopt, {{2, 7, 12}, {5, 3, 8}},
              florr::store::BulkGrantMode::add, 80, 5000000)
              .committed,
          "Seed member with Super/Epic petals and Stars before snapshot test");
  const auto snap_before = guests.capture_profile_snapshot(
      member, "manual", "盗号前测试基线", 1700000000000LL, 0, true);
  require(snap_before > 0, "Manual profile snapshot must succeed");
  // Simulate theft: drain Super petals via failed high-rarity craft, then absorb Epic petals
  // (at the incremented profile version so pre_absorb is captured without version-dedup).
  const auto crafted = guests.craft(member, "snap-craft-1", 2, 7, 10, 12, [] {
    return florr::store::CraftRoll{0.99, 4};
  });
  require(crafted.committed && crafted.consumed > 0, "High-rarity craft should consume Super petals");
  const auto absorbed = guests.absorb(member, "snap-absorb-1", {{5, 3, 5}}, 1700000100.0);
  require(absorbed.committed && absorbed.success, "Absorb should succeed and trigger pre_absorb snapshot");
  require(guests.admin_merge_user(admin, member, {}, std::nullopt, 100000, std::nullopt).committed,
          "Drain member stars to simulate shop spending");
  const auto snap_list_res = florr::net::handle_admin_request(
      "GET", "/world/admin/users/" + member_public_id + "/snapshots", bearer(admin),
      "application/json", "", guests, sessions, catalog, [] { return "{}"; });
  require(snap_list_res.status == 200, "GET user snapshots must succeed");
  const auto snap_list_json = florr::core::parse_json(snap_list_res.body);
  require(snap_list_json.at("snapshots").size() >= 3,
          "Snapshots list must include manual, pre_absorb, and pre_admin_edit snapshots");
  bool saw_pre_absorb = false;
  for (const auto& s : snap_list_json.at("snapshots").items()) {
    if (s.at("reason").as_string() == "pre_absorb") saw_pre_absorb = true;
  }
  require(saw_pre_absorb, "Automatic pre_absorb snapshot must be present");
  const auto snap_diff_res = florr::net::handle_admin_request(
      "GET",
      "/world/admin/users/" + member_public_id + "/snapshots/" + std::to_string(snap_before),
      bearer(admin), "application/json", "", guests, sessions, catalog, [] { return "{}"; });
  require(snap_diff_res.status == 200, "GET snapshot diff must succeed");
  const auto snap_diff_json = florr::core::parse_json(snap_diff_res.body);
  require(snap_diff_json.at("diff").at("starsDelta").as_integer() == 4900000 &&
              !snap_diff_json.at("diff").at("inventory").items().empty(),
          "Snapshot diff must report exact stars delta and lost petals");
  const auto restore_res = florr::net::handle_admin_request(
      "POST",
      "/world/admin/users/" + member_public_id + "/snapshots/" + std::to_string(snap_before) +
          "/restore",
      bearer(admin), "application/json",
      R"({"restoreInventory":true,"restoreStars":true,"restoreExperience":false,"restoreTalents":false,"note":"recover theft"})",
      guests, sessions, catalog, [] { return "{}"; });
  require(restore_res.status == 200, "Snapshot restore must succeed");
  const auto restore_json = florr::core::parse_json(restore_res.body);
  const auto restore_audit_id = restore_json.at("auditId").as_integer();
  require(restore_json.at("saved").as_bool() &&
              restore_json.at("preRollbackSnapshotId").as_integer() > 0 && restore_audit_id > 0,
          "Snapshot restore must return auditId and preRollbackSnapshotId");
  require(guests.stars(member) == 5000000, "Snapshot restore must restore Stars");
  const auto restored_inv = guests.administrative_inventory(member);
  const auto found_super = std::find_if(restored_inv.begin(), restored_inv.end(), [](const auto& e) {
    return e.type == 2 && e.rarity == 7;
  });
  require(found_super != restored_inv.end() && found_super->count == 12,
          "Snapshot restore must restore lost Super petals");
  // Undo the snapshot restore via standard audit undo!
  const auto undo_restore = florr::net::handle_admin_request(
      "POST", "/world/admin/audit/" + std::to_string(restore_audit_id) + "/undo", bearer(admin),
      "application/json", "{}", guests, sessions, catalog, [] { return "{}"; });
  require(undo_restore.status == 200 && guests.stars(member) == 100000,
          "Audit undo must cleanly reverse snapshot restore");

  // 10b. Verify incremental delta storage (keyframe + delta) and lossless keyframe promotion on >40 prune.
  {
    std::vector<florr::store::InventoryEntry> wide_inv;
    for (std::uint32_t t = 2; t <= 41; ++t) wide_inv.push_back({t, 6, 100});
    require(guests.admin_bulk_grant_user(admin, member, std::nullopt, wide_inv,
                                         florr::store::BulkGrantMode::add, std::nullopt,
                                         std::nullopt)
                .committed,
            "Seed 40 distinct stacks for delta storage test");
    const auto kf_id = guests.capture_profile_snapshot(
        member, "manual", "delta-base", 1700001000000LL, 0, true);
    require(kf_id > 0, "Keyframe snapshot must succeed");
    // Modify just 1 stack and capture 42 more snapshots to exercise delta chains + rolling prune (>40).
    std::vector<std::pair<std::int64_t, std::int64_t>> expected_counts;
    for (int step = 1; step <= 42; ++step) {
      require(guests.admin_bulk_grant_user(admin, member, std::nullopt, {{2, 6, 1}},
                                           florr::store::BulkGrantMode::add, std::nullopt,
                                           std::nullopt)
                  .committed,
              "Increment single stack before delta snapshot");
      const auto sid = guests.capture_profile_snapshot(
          member, "periodic", "step-" + std::to_string(step), 1700001000000LL + step * 1000, 0,
          true);
      require(sid > 0, "Incremental snapshot must succeed");
      expected_counts.push_back({sid, 100 + step});
    }
    const auto retained = guests.admin_profile_snapshots(member, 100);
    require(retained.size() == 40, "Rolling retention must keep exactly 40 newest snapshots");
    bool saw_delta = false;
    bool saw_keyframe = false;
    for (const auto& m : retained) {
      if (m.is_delta) {
        saw_delta = true;
        require(m.stored_bytes < 64, "Single-stack delta snapshot must stay tiny (<64 bytes)");
      } else {
        saw_keyframe = true;
      }
    }
    require(saw_delta && saw_keyframe, "Retained set must contain both keyframes and tiny deltas");
    // Oldest surviving snapshot must have been promoted to a self-contained keyframe and reconstruct cleanly.
    const auto oldest_kept_id = retained.back().id;
    require(!retained.back().is_delta,
            "Oldest surviving snapshot after prune must be promoted to a full keyframe");
    const auto oldest_detail = guests.admin_profile_snapshot_detail(member, oldest_kept_id);
    const auto newest_detail = guests.admin_profile_snapshot_detail(member, retained.front().id);
    require(oldest_detail.has_value() && newest_detail.has_value(),
            "Both oldest promoted keyframe and newest delta must reconstruct cleanly");
    const auto find_t2 = [](const auto& inv) -> std::int64_t {
      for (const auto& e : inv) {
        if (e.type == 2 && e.rarity == 6) return e.count;
      }
      return 0;
    };
    const auto expected_oldest = expected_counts[expected_counts.size() - 40].second;
    const auto expected_newest = expected_counts.back().second;
    require(find_t2(oldest_detail->inventory) == expected_oldest &&
                find_t2(newest_detail->inventory) == expected_newest &&
                newest_detail->inventory.size() >= 40,
            "Reconstructed promoted keyframe and delta snapshots must match exact stack counts");
  }

  // 11. Disk-backed activity log query + forensic IP/linked-account analysis + suspect brute-force IPs.
  const auto log_dir = path.parent_path() / "activity-logs-test";
  florr::core::ActivityLog::Config log_cfg;
  log_cfg.directory = log_dir;
  log_cfg.write_files = true;
  log_cfg.aggregation_window_ms = 60000;
  florr::core::ActivityLog activity_log(log_cfg);
  const auto leader_pub = florr::store::public_account_id(leader);
  const std::int64_t base_ts = 1798780800000LL;
  for (int i = 0; i < 6; ++i) {
    florr::core::ActivityLog::Event ev;
    ev.ts_ms = base_ts + i * 1000;
    ev.event = "enter_map";
    ev.account = member_public_id;
    ev.name = "SecMember";
    ev.ip = "198.51.100.10";
    ev.ua = "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) Safari/537.36";
    ev.map = "garden";
    ev.detail_json = "{}";
    activity_log.record(std::move(ev));
  }
  {
    florr::core::ActivityLog::Event thief_fail;
    thief_fail.ts_ms = base_ts + 20000;
    thief_fail.event = "account_login_failed";
    thief_fail.account = member_public_id;
    thief_fail.name = "SecMember";
    thief_fail.ip = "203.0.113.77";
    thief_fail.ua = "Mozilla/5.0 (Linux; Android 10) Chrome/120.0";
    thief_fail.detail_json = R"({"path":"/world/accounts/token","status":401})";
    activity_log.record(std::move(thief_fail));

    florr::core::ActivityLog::Event thief_shop;
    thief_shop.ts_ms = base_ts + 25000;
    thief_shop.event = "shop_buy";
    thief_shop.account = member_public_id;
    thief_shop.name = "SecMember";
    thief_shop.ip = "203.0.113.77";
    thief_shop.ua = "Mozilla/5.0 (Linux; Android 10) Chrome/120.0";
    thief_shop.map = "jungle";
    thief_shop.detail_json = R"({"petalType":81,"rarity":7,"discount":3})";
    activity_log.record(std::move(thief_shop));

    florr::core::ActivityLog::Event thief_main;
    thief_main.ts_ms = base_ts + 26000;
    thief_main.event = "login";
    thief_main.account = leader_pub;
    thief_main.name = "SecLeader";
    thief_main.ip = "203.0.113.77";
    thief_main.ua = "Mozilla/5.0 (Linux; Android 10) Chrome/120.0";
    thief_main.map = "garden";
    thief_main.detail_json = R"({"resuming":false,"admin":false})";
    activity_log.record(std::move(thief_main));
  }
  activity_log.flush(true);

  const auto fore_res = florr::net::handle_admin_activity_request(
      "/world/admin/activity?user=SecMember&limit=50", bearer(admin), guests, &activity_log);
  require(fore_res.status == 200, "Admin activity forensic query must succeed");
  const auto fore_json = florr::core::parse_json(fore_res.body);
  require(fore_json.at("resolvedUser").at("name").as_string() == "SecMember" &&
              fore_json.at("forensics").at("residentIp").as_string() == "198.51.100.10" &&
              fore_json.at("entries").size() >= 8,
          "Forensic query must identify resident IP and return matching events");
  bool found_linked_thief = false;
  for (const auto& dev : fore_json.at("forensics").at("ipDevices").items()) {
    if (dev.at("ip").as_string() == "203.0.113.77" && dev.at("isSuspicious").as_bool()) {
      for (const auto& linked : dev.at("linkedAccounts").items()) {
        if (linked.at("name").as_string() == "SecLeader") found_linked_thief = true;
      }
    }
  }
  require(found_linked_thief,
          "Forensic IP analysis must flag thief IP as suspicious and link thief main account");

  const auto suspects_res = florr::net::handle_admin_activity_request(
      "/world/admin/activity?mode=suspects", bearer(admin), guests, &activity_log);
  require(suspects_res.status == 200, "Admin suspect IPs query must succeed");
  const auto suspects_json = florr::core::parse_json(suspects_res.body);
  require(!suspects_json.at("ips").items().empty() &&
              suspects_json.at("ips").items().front().at("ip").as_string() == "203.0.113.77",
          "Suspects mode must surface brute-force IP");

  // 12. Multi-slice resumable cursor scan (small slice forces multiple cursors, zero dropped lines).
  {
    std::vector<std::string> sliced_entries;
    std::string cursor;
    int slices = 0;
    bool done = false;
    while (!done && slices < 32) {
      florr::core::ActivityLog::Query q;
      q.account = member_public_id;
      q.limit = 50;
      q.max_scan_bytes = 512;
      q.cursor = cursor;
      const auto part = activity_log.query(q);
      for (const auto& line : part.entries) sliced_entries.push_back(line);
      done = part.done;
      cursor = part.next_cursor;
      ++slices;
    }
    require(done && slices >= 2 && sliced_entries.size() == fore_json.at("entries").size(),
            "Resumable sliced activity query must match full-scan entry count without loss");

    // Multi-slice forensics (Pass 1 + Pass 2 cursors).
    std::string fcur;
    std::vector<std::string> fips;
    bool fdone = false;
    int fslices = 0;
    bool saw_resident = false;
    bool saw_linked = false;
    while (!fdone && fslices < 32) {
      const auto fp = activity_log.forensic_account(member_public_id, "SecMember", "", "", fcur,
                                                    fips, 512);
      for (const auto& ipd : fp.ip_devices) {
        if (ipd.ip == "198.51.100.10") saw_resident = true;
        if (std::find(fips.begin(), fips.end(), ipd.ip) == fips.end()) fips.push_back(ipd.ip);
      }
      if (const auto lit = fp.linked_accounts.find("203.0.113.77");
          lit != fp.linked_accounts.end()) {
        for (const auto& [pub, nm] : lit->second) {
          if (nm == "SecLeader") saw_linked = true;
        }
      }
      fdone = fp.done;
      fcur = fp.next_cursor;
      ++fslices;
    }
    require(fdone && fslices >= 2 && saw_resident && saw_linked,
            "Multi-slice forensic scan must complete both passes and link thief account");
  }

  // 13. Auto initial snapshot + one-click bulk snapshots (missing / online / all).
  {
    const auto fresh_user = guests.register_account("SnapFreshUser", "FreshSnapPass99").token;
    require(guests.admin_profile_snapshots(fresh_user, 10).empty(),
            "Fresh user starts with 0 snapshots");
    const auto bulk_missing = florr::net::handle_admin_bulk_snapshots_request(
        bearer(admin), "application/json", R"({"scope":"missing","note":"batch-init"})", guests,
        {});
    require(bulk_missing.status == 200, "Bulk missing snapshots must succeed");
    const auto bm_json = florr::core::parse_json(bulk_missing.body);
    require(bm_json.at("created").as_integer() >= 1,
            "Bulk missing snapshot must create baseline for 0-snapshot account");
    require(!guests.admin_profile_snapshots(fresh_user, 10).empty(),
            "Fresh user must now have a baseline snapshot");

    // Second run with scope=missing skips already-backed-up accounts.
    const auto bulk_missing2 = florr::net::handle_admin_bulk_snapshots_request(
        bearer(admin), "application/json", R"({"scope":"missing"})", guests, {});
    require(bulk_missing2.status == 200 &&
                florr::core::parse_json(bulk_missing2.body).at("created").as_integer() == 0,
            "Second bulk missing snapshot must create 0 new snapshots");

    // Auto initial snapshot helper for brand-new account.
    const auto auto_user = guests.register_account("AutoInitUser", "AutoInitPass99").token;
    require(guests.ensure_initial_profile_snapshot(auto_user, 1798780900000LL) > 0,
            "ensure_initial_profile_snapshot must create initial snapshot when none exists");
    require(guests.ensure_initial_profile_snapshot(auto_user, 1798780901000LL) == 0,
            "ensure_initial_profile_snapshot must short-circuit when snapshot already exists");
  }

  // 14. Multi-line + auto-wrapping system notice via HTTP admin route.
  {
    const auto long_notice_res = florr::net::handle_admin_request(
        "POST", "/world/admin/notices", bearer(admin), "application/json",
        R"({"message":"第一行公告内容：服务器维护通知\n第二行非常长的内容测试自动按游戏聊天栏宽度拆行，避免在玩家原版客户端界面超出屏幕边界导致无法阅读！","color":"#ffd278"})",
        guests, sessions, catalog, [] { return "{}"; });
    require(long_notice_res.status == 200, "Multi-line notice must succeed");
    const auto ln_json = florr::core::parse_json(long_notice_res.body);
    require(ln_json.at("lines").as_integer() >= 3,
            "Multi-line + long CJK notice must wrap into multiple lines");

    const std::string too_long(2050, 'a');
    const auto over_res = florr::net::handle_admin_request(
        "POST", "/world/admin/notices", bearer(admin), "application/json",
        "{\"message\":" + florr::core::quote_json(too_long) + ",\"color\":\"#ffffff\"}", guests,
        sessions, catalog, [] { return "{}"; });
    require(over_res.status == 400, "Over-2048-byte notice must be rejected");
  }

  // 15. Full-rarity (0..9) shop pricing, listing, and purchase (Common + Eternal).
  {
    const auto pricing_res = florr::net::handle_admin_request(
        "PUT", "/world/admin/shop/pricing", bearer(admin), "application/json",
        R"({"allRarityBasePrices":[1,2,5,10,20,400,12000,600000,30000000,100000000],"petalRarityPrices":{"2":[5,null,null,null,null,null,null,null,8888,null]}})",
        guests, sessions, catalog, [] { return "{}"; });
    require(pricing_res.status == 200, "10-rarity shop pricing update must succeed");
    const auto pr_json = florr::core::parse_json(pricing_res.body);
    require(pr_json.at("allRarityBasePrices").items().size() == 10,
            "Shop JSON must expose 10-element allRarityBasePrices");

    const auto set_offers_res = florr::net::handle_admin_request(
        "PUT", "/world/admin/shop", bearer(admin), "application/json",
        R"({"offers":[{"type":2,"rarity":0,"discount":0},{"type":2,"rarity":1,"discount":0},{"type":2,"rarity":2,"discount":0},{"type":2,"rarity":3,"discount":0},{"type":2,"rarity":4,"discount":0},{"type":2,"rarity":5,"discount":0},{"type":2,"rarity":6,"discount":0},{"type":2,"rarity":7,"discount":0},{"type":2,"rarity":8,"discount":0},{"type":3,"rarity":4,"discount":0}]})",
        guests, sessions, catalog, [] { return "{}"; });
    require(set_offers_res.status == 200,
            "PUT /world/admin/shop must accept Common (0) through Eternal (8) rarities");
    const auto so_json = florr::core::parse_json(set_offers_res.body);
    require(so_json.at("offers").items()[0].at("rarity").as_integer() == 0 &&
                so_json.at("offers").items()[0].at("price").as_integer() == 5 &&
                so_json.at("offers").items()[8].at("rarity").as_integer() == 8 &&
                so_json.at("offers").items()[8].at("price").as_integer() == 8888,
            "Custom Common and Eternal petal prices must apply accurately");

    // Buy both Common (slot 0, 5 Stars) and Eternal (slot 8, 8888 Stars) petals.
    const auto buyer = guests.register_account("RarityBuyer", "AllRarityPass99").token;
    require(!buyer.empty(), "Buyer registration must succeed");
    require(guests.admin_merge_user(admin, buyer, {}, std::nullopt, 20000, std::nullopt).committed,
            "Seed buyer with 20000 Stars");
    const auto rules =
        catalog.effective_shop_rules(guests.world_settings(false).gameplay_tuning);
    const auto buy_c = guests.buy_shop_petal(buyer, "buy-c-1", {2, 0, 0}, rules, 1000.0);
    const auto buy_et = guests.buy_shop_petal(buyer, "buy-et-1", {2, 8, 0}, rules, 1000.0);
    require(buy_c.committed && buy_c.success && buy_et.committed && buy_et.success &&
                guests.stars(buyer) == 20000 - 5 - 8888,
            "Players must be able to buy Common and Eternal shop offers");
  }

  // 16. Non-blocking write admission: re-entrant lock on same thread succeeds and
  //     concurrent background lock causes logout snapshot to skip gracefully without throwing.
  {
    guests.enable_nonblocking_writes();
    {
      auto outer = guests.try_write_access();
      require(static_cast<bool>(outer), "Initial try_write_access must succeed");
      auto inner = guests.try_write_access();
      require(static_cast<bool>(inner),
              "Same-thread re-entrant try_write_access must succeed without deadlocking");
    }
    auto bg_store = guests.open_account_store();
    require(static_cast<bool>(bg_store), "Account store must open for background contention test");
    std::atomic<bool> holding{false};
    std::atomic<bool> release{false};
    std::thread holder([&] {
      auto bg_lock = bg_store->background_write_access();
      holding.store(true, std::memory_order_release);
      while (!release.load(std::memory_order_acquire)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
      }
    });
    while (!holding.load(std::memory_order_acquire)) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    require(!guests.try_write_access(),
            "Main-thread try_write_access must return empty while background writer holds lock");
    // Session expiry during background writer contention must NEVER throw WriterBusy.
    sessions.expire_disconnected();
    release.store(true, std::memory_order_release);
    holder.join();
  }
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
    registration_guard();
    guest_policy_handshakes(temporary.path / "guest-policy.sqlite");
    http_ban_rate_limit_and_public_id_index(temporary.path / "http-security.sqlite");
    std::cout << "Account registration, passwords, token lookup and migration passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
