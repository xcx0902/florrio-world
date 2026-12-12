#include "core/json.hpp"
#include "net/account_routes.hpp"
#include "store/guests.hpp"
#include "store/password.hpp"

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
    execute(path, "DROP TRIGGER fail_password");
    require(guests.register_account("Rollback", "example-password").success,
            "A failed transaction must not reserve the nickname");
  }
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
  execute(
      path,
      "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
      "DROP TABLE world_settings; DROP TABLE starter_grant; DROP TABLE starter_grant_config;"
      "ALTER TABLE guests DROP COLUMN is_admin;"
      "DROP TABLE account_passwords; DELETE FROM schema_migrations WHERE version>=15;"
      "PRAGMA user_version=14;");
  {
    florr::store::Guests guests(path);
    require(guests.identify(token).restored && guests.name(token) == "OldAccount" &&
                guests.inventory(token).size() == 2 && guests.equipment(token).size() == 5 &&
                !guests.account_token("OldAccount", "example-password").success &&
                guests.register_account("NewAccount", "example-password").success &&
                guests.world_settings().allow_guests &&
                guests.world_settings().base_drop_multiplier == 1 &&
                scalar(path, "PRAGMA user_version") == 21 &&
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
  execute(
      path,
      "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
      "ALTER TABLE world_settings DROP COLUMN base_drop_multiplier;"
      "DELETE FROM schema_migrations WHERE version>=18; PRAGMA user_version=17;");
  {
    florr::store::Guests migrated(path);
    require(migrated.has_account(account) && migrated.is_admin(account) &&
                migrated.world_settings().version == 1 && !migrated.world_settings().allow_guests &&
                migrated.world_settings().base_drop_multiplier == 1 &&
                scalar(path, "PRAGMA user_version") == 21 &&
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
}
}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    passwords();
    registration(temporary.path / "registration.sqlite");
    concurrent_registration(temporary.path / "race.sqlite");
    migration(temporary.path / "migration.sqlite");
    drop_settings_migration(temporary.path / "drop-settings.sqlite");
    routes(temporary.path / "routes.sqlite");
    std::cout << "Account registration, passwords, token lookup and migration passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
