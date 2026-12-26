#include "store/guests.hpp"
#include "world/world_catalog.hpp"

#include <sqlite3.h>

#include <barrier>
#include <array>
#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <thread>

namespace {
namespace store = florr::store;
namespace world = florr::world;

void require(bool condition, const std::string& message) {
  if (!condition) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("florrio-shop-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directories(path); }
  ~TemporaryDirectory() { std::filesystem::remove_all(path); }
};

struct Database {
  sqlite3* value{};
  explicit Database(const std::filesystem::path& path) {
    require(sqlite3_open(path.string().c_str(), &value) == SQLITE_OK, "Cannot open shop fixture");
  }
  ~Database() { sqlite3_close(value); }
  void execute(const std::string& sql) {
    const auto result = sqlite3_exec(value, sql.c_str(), nullptr, nullptr, nullptr);
    require(result == SQLITE_OK, "Shop fixture: " + std::string(sqlite3_errmsg(value)));
  }
};

std::int64_t count(store::Guests& guests, const std::string& account, const store::ShopOffer& offer) {
  for (const auto& item : guests.inventory(account)) {
    if (item.type == offer.type && item.rarity == offer.rarity) return item.count;
  }
  return 0;
}

void set_offer(Database& fixture, const store::ShopOffer& offer) {
  fixture.execute("UPDATE shop_offers SET type=" + std::to_string(offer.type) +
                  ",rarity=" + std::to_string(offer.rarity) +
                  ",discount=" + std::to_string(offer.discount) + " WHERE slot=0");
}

void rotation_and_lock(const std::filesystem::path& path, const world::WorldCatalog& catalog) {
  const auto& rules = catalog.shop_rules();
  constexpr double started = 10 * store::ShopState::rotation_seconds;
  std::string account;
  store::ShopState original;
  {
    store::Guests guests(path);
    account = guests.identify("").token;
    const auto second = guests.identify("").token;
    original = guests.shop(account, rules, started);
    require(original.rotation == 10 && !original.locked && original.offers.size() == 10 &&
                guests.shop(second, rules, started + 1).offers == original.offers &&
                guests.shop("", rules, started + 1).offers == original.offers,
            "Every unlocked account must share ten offers for the current twenty-hour period");
    std::array<int, 4> rarities{};
    std::set<std::pair<std::uint32_t, int>> seen;
    for (const auto& offer : original.offers) {
      require(offer.rarity >= 4 && offer.rarity <= 7 &&
                  seen.emplace(offer.type, offer.rarity).second &&
                  store::shop_price(offer, rules) > 0,
              "Rotation offers must be eligible, priced and distinct within each rarity");
      ++rarities[offer.rarity - 4];
    }
    require(rarities == std::array<int, 4>{0, 0, 2, 8},
            "Each rotation must contain two Ultra and eight Super offers");
    require(guests.shop(account, rules, started + store::ShopState::rotation_seconds - .001).rotation == 10,
            "The rotation must remain valid until immediately before its deadline");
    require(guests.lock_shop(account, "lock", true, rules, started).success,
            "The native lock must save the current offer");
    const auto version = guests.profile_version(account);
    require(guests.lock_shop(account, "lock", true, rules, started + 1).replayed &&
                guests.profile_version(account) == version &&
                guests.lock_shop(account, "lock", false, rules, started + 1).error == "operation-conflict",
            "A lock retry must be idempotent and cannot change operation semantics");
    const auto rotated = guests.shop(second, rules, started + store::ShopState::rotation_seconds);
    const auto locked = guests.shop(account, rules, started + store::ShopState::rotation_seconds);
    require(rotated.rotation == 11 && !rotated.locked && locked.locked && locked.rotation == 10 &&
                locked.offers == original.offers,
            "The shop rotates at twenty hours while a locked account preserves its full offer");
    Database fixture(path);
    fixture.execute("UPDATE profiles SET stars=4294967295");
    require(guests.pickup(account, "locked-mana-orb", 81, 0, 1).committed,
            "Cannot prepare eligibility for a possibly magical locked offer");
    const auto item_count = count(guests, account, original.offers.front());
    require(guests.buy_shop_petal(account, "locked-purchase", original.offers.front(), rules,
                                  started + 72000).success &&
                count(guests, account, original.offers.front()) == item_count + 1 &&
                guests.stars(account) == std::numeric_limits<std::uint32_t>::max() -
                                            store::shop_price(original.offers.front(), rules),
            "A locked offer must remain purchasable for its saved price after the global rotation");
    require(guests.shop(second, rules, started).rotation == 11,
            "A backwards clock must not roll the global shop back");
    require(guests.lock_shop(account, "lock-again", true, rules, started + 72000).success &&
                guests.shop(account, rules, started + 72000).offers == original.offers,
            "Locking an already locked shop must not replace its saved offer");
  }
  {
    store::Guests reopened(path);
    const auto locked = reopened.shop(account, rules, started + 3 * 72000);
    require(locked.locked && locked.rotation == 10 && locked.offers == original.offers,
            "Restart and missed rotations must preserve locked offers");
    require(reopened.lock_shop(account, "unlock", false, rules, started + 3 * 72000).success,
            "An offer can be unlocked after restart");
    const auto unlocked = reopened.shop(account, rules, started + 3 * 72000);
    require(!unlocked.locked && unlocked.rotation == 13 &&
                unlocked.offers == reopened.shop("", rules, started + 3 * 72000).offers,
            "Unlock must immediately expose the current global offer");
  }
}

void prices_and_atomic_purchase(const std::filesystem::path& path, const world::WorldCatalog& catalog) {
  const auto& rules = catalog.shop_rules();
  const store::ShopOffer light{2, 4, 0};
  require(store::shop_price(light, rules) == 80 &&
              store::shop_price({2, 4, 1}, rules) == 72 &&
              store::shop_price({2, 4, 2}, rules) == 64 &&
              store::shop_price({2, 4, 3}, rules) == 40 &&
              store::shop_price({2, 5, 0}, rules) == 1600 &&
              store::shop_price({2, 6, 0}, rules) == 48000 &&
              store::shop_price({2, 7, 0}, rules) == 2400000 &&
              store::shop_price({1, 4, 0}, rules) == 20,
          "Prices must combine native petal multipliers, rarity prices, discounts and inherited shoppable");
  require(store::shop_price({118, 4, 0}, rules) == 0 &&
              store::shop_price({2, 9, 0}, rules) == 0 &&
              store::shop_price({2, 4, 4}, rules) == 0,
          "Non-shoppable, unsupported rarity and unknown discount descriptors must have no price");
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  (void)guests.shop(account, rules, 1000);
  Database fixture(path);
  set_offer(fixture, light);
  const auto version = guests.profile_version(account);
  const auto before = count(guests, account, light);
  require(guests.buy_shop_petal(account, "poor", light, rules, 1000).error == "insufficient-stars" &&
              guests.stars(account) == 0 && count(guests, account, light) == before &&
              guests.profile_version(account) == version,
          "Insufficient funds must preserve Stars, inventory and profile version");
  fixture.execute("UPDATE profiles SET stars=160");
  require(guests.buy_shop_petal(account, "forged-discount", {2, 4, 3}, rules, 1000).error ==
              "stale-shop-offer" &&
              guests.buy_shop_petal(account, "bad", {2, 9, 0}, rules, 1000).error ==
                  "invalid-shop-purchase" &&
              guests.buy_shop_petal("unknown-account", "unknown", light, rules, 1000).error ==
                  "unknown-account" && guests.stars(account) == 160,
          "The server must validate the exact offer and account before charging");
  const auto bought = guests.buy_shop_petal(account, "purchase", light, rules, 1000);
  require(bought.committed && bought.success && bought.produced == 1 && bought.consumed == 80 &&
              guests.stars(account) == 80 && count(guests, account, light) == before + 1 &&
              guests.profile_version(account) == version + 1,
          "A successful purchase atomically charges its authoritative price and grants one petal");
  require(guests.buy_shop_petal(account, "purchase", light, rules, 80000).replayed &&
              guests.stars(account) == 80 && count(guests, account, light) == before + 1 &&
              guests.profile_version(account) == version + 1 &&
              guests.buy_shop_petal(account, "purchase", {2, 4, 1}, rules, 1000).error ==
                  "operation-conflict",
          "A successful purchase replay cannot charge again or change its descriptor");
  fixture.execute("CREATE TRIGGER fail_purchase BEFORE UPDATE OF version ON profiles "
                  "BEGIN SELECT RAISE(ABORT,'injected purchase failure'); END");
  bool failed{};
  try { (void)guests.buy_shop_petal(account, "rollback", light, rules, 1000); }
  catch (const std::runtime_error&) { failed = true; }
  require(failed && guests.stars(account) == 80 && count(guests, account, light) == before + 1 &&
              guests.profile_version(account) == version + 1,
          "Failed profile persistence must roll back both the charge and the granted petal");
  fixture.execute("DROP TRIGGER fail_purchase");
  require(guests.buy_shop_petal(account, "rollback", light, rules, 1000).success &&
              guests.stars(account) == 0 && count(guests, account, light) == before + 2,
          "A rolled-back purchase remains retryable");
  fixture.execute("UPDATE profiles SET stars=1000");
  fixture.execute("UPDATE inventory SET count=4294967295 WHERE type=2 AND rarity=4");
  require(guests.buy_shop_petal(account, "overflow", light, rules, 1000).error ==
              "inventory-overflow" && guests.stars(account) == 1000,
          "Inventory overflow must be rejected before Stars are charged");

  store::ShopOffer magic;
  for (const auto& petal : catalog.petals()) {
    const store::ShopOffer candidate{world::client_petal(petal.kind), 4, 0};
    if (petal.magic && store::shop_price(candidate, rules)) { magic = candidate; break; }
  }
  require(magic.type != 0, "The authoritative catalog must expose a shoppable magic petal");
  set_offer(fixture, magic);
  fixture.execute("UPDATE profiles SET stars=4294967295");
  const auto balance = guests.stars(account);
  require(guests.buy_shop_petal(account, "no-mana", magic, rules, 1000).error == "mana-orb-required" &&
              guests.stars(account) == balance,
          "Magic petals require a Mana Orb without charging an ineligible account");
  require(guests.pickup(account, "mana-orb", 81, 0, 1).committed &&
              guests.buy_shop_petal(account, "with-mana", magic, rules, 1000).success &&
              guests.stars(account) == balance - store::shop_price(magic, rules),
          "Owning a Mana Orb must permit a magic-petal purchase");
  store::Guests reopened(path);
  require(reopened.stars(account) == guests.stars(account) &&
              count(reopened, account, magic) == count(guests, account, magic),
          "Committed shop charges and purchased inventory must survive database reopen");
}

void concurrent_purchases(const std::filesystem::path& path, const world::WorldCatalog& catalog) {
  const auto& rules = catalog.shop_rules();
  store::Guests first(path), second(path);
  const auto account = first.identify("").token;
  (void)first.shop(account, rules, 1000);
  Database fixture(path);
  const store::ShopOffer light{2, 4, 0};
  set_offer(fixture, light);
  fixture.execute("UPDATE profiles SET stars=80");
  const auto before = count(first, account, light);
  std::barrier gate(3);
  store::EconomyResult left, right;
  std::exception_ptr left_error, right_error;
  std::thread a([&] {
    gate.arrive_and_wait();
    try { left = first.buy_shop_petal(account, "left", light, rules, 1000); }
    catch (...) { left_error = std::current_exception(); }
  });
  std::thread b([&] {
    gate.arrive_and_wait();
    try { right = second.buy_shop_petal(account, "right", light, rules, 1000); }
    catch (...) { right_error = std::current_exception(); }
  });
  gate.arrive_and_wait();
  a.join();
  b.join();
  if (left_error) std::rethrow_exception(left_error);
  if (right_error) std::rethrow_exception(right_error);
  require(left.success != right.success && first.stars(account) == 0 &&
              count(first, account, light) == before + 1 &&
              (left.success ? right.error : left.error) == "insufficient-stars",
          "Concurrent connections must not overspend the account or duplicate a single affordable petal");
}

void daily_boundaries_and_persistence(const std::filesystem::path& path) {
  std::string account;
  constexpr double first_day = 100 * 86400;
  constexpr double midnight = first_day + 16 * 3600;
  {
    store::Guests guests(path);
    account = guests.identify("").token;
    require(guests.stars(account) == 0 && guests.world_settings().daily_login_stars == 0,
            "Stars and the configurable daily gift must start at zero");
    require(guests.claim_daily_stars(account, first_day), "First login date must be recorded");
    Database fixture(path);
    fixture.execute("UPDATE world_settings SET daily_login_stars=75 WHERE id=1");
    const auto before = guests.profile_version(account);
    require(!guests.claim_daily_stars(account, first_day + 1) &&
                !guests.claim_daily_stars(account, midnight - .001) &&
                guests.stars(account) == 0 && guests.profile_version(account) == before,
            "A zero gift must still claim the date, including the instant before UTC+8 midnight");
    require(guests.claim_daily_stars(account, midnight) && guests.stars(account) == 75 &&
                guests.profile_version(account) == before + 1,
            "The gift becomes available exactly at UTC+8 midnight and updates the profile");
    require(!guests.claim_daily_stars(account, midnight + 3600) &&
                !guests.claim_daily_stars(account, first_day) && guests.stars(account) == 75,
            "Same-date logins and a backwards clock cannot produce another gift");
  }
  {
    store::Guests restored(path);
    require(restored.identify(account).restored && restored.stars(account) == 75 &&
                !restored.claim_daily_stars(account, midnight + 7200),
            "Stars and the claimed UTC+8 date must survive database reopen");
    require(restored.claim_daily_stars(account, midnight + 4 * 86400) &&
                restored.stars(account) == 150,
            "A later login awards one gift without backfilling missed dates");
  }
}

void daily_limits_and_rollback(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE world_settings SET daily_login_stars=4294967295 WHERE id=1");
  const auto before = guests.profile_version(account);
  for (const auto now : {-1., std::numeric_limits<double>::quiet_NaN(),
                         std::numeric_limits<double>::infinity(), 1e12}) {
    require(!guests.claim_daily_stars(account, now), "Invalid wall clocks must not claim Stars");
  }
  require(!guests.claim_daily_stars("unknown-account", 1000) &&
              guests.stars("unknown-account") == 0 && guests.profile_version(account) == before,
          "Invalid claims cannot change an existing account");
  fixture.execute("UPDATE profiles SET stars=4294967290");
  require(guests.claim_daily_stars(account, 1000) &&
              guests.stars(account) == std::numeric_limits<std::uint32_t>::max(),
          "A daily gift must saturate the native uint32 Stars balance");
  fixture.execute("UPDATE profiles SET stars=100");
  fixture.execute("CREATE TRIGGER fail_daily BEFORE UPDATE OF version ON profiles "
                  "BEGIN SELECT RAISE(ABORT,'injected daily failure'); END");
  const auto version = guests.profile_version(account);
  bool failed{};
  try {
    (void)guests.claim_daily_stars(account, 1000 + 86400);
  } catch (const std::runtime_error&) {
    failed = true;
  }
  require(failed && guests.stars(account) == 100 && guests.profile_version(account) == version,
          "A failed profile update must roll back both the gift and claim date");
  fixture.execute("DROP TRIGGER fail_daily");
  require(guests.claim_daily_stars(account, 1000 + 86400) &&
              guests.stars(account) == std::numeric_limits<std::uint32_t>::max(),
          "A rolled-back gift must remain available for retry");
}

void daily_concurrent_connections(const std::filesystem::path& path) {
  store::Guests first(path), second(path);
  const auto account = first.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE world_settings SET daily_login_stars=123 WHERE id=1");
  const auto version = first.profile_version(account);
  std::barrier gate(3);
  bool left{}, right{};
  std::exception_ptr left_error, right_error;
  std::thread a([&] {
    gate.arrive_and_wait();
    try { left = first.claim_daily_stars(account, 500000); }
    catch (...) { left_error = std::current_exception(); }
  });
  std::thread b([&] {
    gate.arrive_and_wait();
    try { right = second.claim_daily_stars(account, 500000); }
    catch (...) { right_error = std::current_exception(); }
  });
  gate.arrive_and_wait();
  a.join();
  b.join();
  if (left_error) std::rethrow_exception(left_error);
  if (right_error) std::rethrow_exception(right_error);
  require(left != right && first.stars(account) == 123 && second.stars(account) == 123 &&
              first.profile_version(account) == version + 1,
          "Independent database connections must grant exactly one daily gift atomically");
}
}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    daily_boundaries_and_persistence(temporary.path / "boundaries.sqlite");
    daily_limits_and_rollback(temporary.path / "limits.sqlite");
    daily_concurrent_connections(temporary.path / "concurrent.sqlite");
    const auto catalog = world::WorldCatalog::load(std::filesystem::path(WORLD_SOURCE_ROOT) /
                                                  "data/catalog/catalog.json");
    rotation_and_lock(temporary.path / "rotation.sqlite", catalog);
    prices_and_atomic_purchase(temporary.path / "purchase.sqlite", catalog);
    concurrent_purchases(temporary.path / "purchase-concurrent.sqlite", catalog);
    std::cout << "shop tests passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "shop test failed: " << error.what() << '\n';
    return 1;
  }
}
