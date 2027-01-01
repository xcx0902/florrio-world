#include "store/guests.hpp"
#include "world/world_catalog.hpp"

#include <sqlite3.h>

#include <algorithm>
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
    require(
        rarities == std::array<int, 4>{2, 3, 3, 2},
        "The default mix must remain two Legendary, three Mythic, three Ultra and two Super offers");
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

void migrate_rotation(const std::filesystem::path& path, const world::WorldCatalog& catalog) {
  std::string account;
  store::ShopState original;
  {
    store::Guests guests(path);
    account = guests.identify("").token;
    original = guests.shop(account, catalog.shop_rules(), 720000);
    require(guests.lock_shop(account, "migration-lock", true, catalog.shop_rules(), 720000).success,
            "Cannot prepare a locked shop for migration");
  }
  Database fixture(path);
  fixture.execute("ALTER TABLE world_settings DROP COLUMN shop_super_count;"
                  "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
                  "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
                  "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
                  "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
                  "ALTER TABLE shop_rotation DROP COLUMN refreshed_at;"
                  "DELETE FROM schema_migrations WHERE version>=45; PRAGMA user_version=44;");
  store::Guests migrated(path);
  const auto current = migrated.shop({}, catalog.shop_rules(), 720001);
  require(current.rotation == original.rotation && current.offers == original.offers &&
              current.next_refresh_at == 792000 &&
              migrated.shop(account, catalog.shop_rules(), 792000).offers == original.offers,
          "Migrating the old schedule must preserve current offers, deadline and locked quotes");
}

void configurable_rotation(const std::filesystem::path& path, const world::WorldCatalog& catalog) {
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  const auto& rules = catalog.shop_rules();
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1;"
                  "UPDATE world_settings SET shop_legendary_count=0,shop_mythic_count=0,"
                  "shop_ultra_count=2,shop_super_count=8,shop_refresh_seconds=60;");
  const auto first = guests.shop(account, rules, 600);
  require(first.offers.size() == 10 && first.next_refresh_at == 660 &&
              std::count_if(first.offers.begin(), first.offers.end(),
                            [](const auto& offer) { return offer.rarity == 6; }) == 2 &&
              std::count_if(first.offers.begin(), first.offers.end(),
                            [](const auto& offer) { return offer.rarity == 7; }) == 8,
          "Configured rarity counts and interval must determine the native ten-offer shop");
  require(guests.lock_shop(account, "custom-lock", true, rules, 600).success,
          "Cannot lock the configured shop");
  require(guests.shop({}, rules, 659.999).rotation == first.rotation,
          "Custom rotation must not refresh before its deadline");
  const auto second = guests.shop({}, rules, 660);
  require(second.rotation == first.rotation + 1 && second.next_refresh_at == 720,
          "Custom rotation must refresh exactly at its deadline");
  require(!guests.admin_refresh_shop("unknown", rules, 665).committed &&
              guests.shop({}, rules, 665).rotation == second.rotation,
          "Manual refresh must require an administrator without changing the rotation");
  require(guests.admin_refresh_shop(account, rules, 665).committed,
          "Administrator must be able to refresh the shop immediately");
  const auto manual = guests.shop({}, rules, 665);
  require(manual.rotation == second.rotation + 1 && manual.next_refresh_at == 725 &&
              guests.shop(account, rules, 665).offers == first.offers &&
              guests.shop(account, rules, 665).locked,
          "Manual refresh must restart the custom countdown and preserve locked quotes");
  fixture.execute("UPDATE world_settings SET shop_legendary_count=10,shop_mythic_count=0,"
                  "shop_ultra_count=0,shop_super_count=0,shop_refresh_seconds=120;");
  require(guests.shop({}, rules, 725).rotation == manual.rotation &&
              guests.shop({}, rules, 725).next_refresh_at == 785,
          "Changing the interval must recalculate the deadline from the last refresh");
  require(guests.admin_refresh_shop(account, rules, 726).committed,
          "Cannot refresh after changing the rarity mix");
  const auto legendary = guests.shop({}, rules, 726);
  require(legendary.offers.size() == 10 && legendary.next_refresh_at == 846 &&
              std::all_of(legendary.offers.begin(), legendary.offers.end(),
                          [](const auto& offer) { return offer.rarity == 4; }),
          "A configured zero tier must be skipped and all ten offers may share one rarity");
  fixture.execute("CREATE TRIGGER fail_refresh BEFORE INSERT ON admin_audit_logs "
                  "BEGIN SELECT RAISE(ABORT,'injected audit failure'); END");
  bool failed{};
  try {
    (void)guests.admin_refresh_shop(account, rules, 727);
  } catch (const std::runtime_error&) {
    failed = true;
  }
  const auto rolled_back = guests.shop({}, rules, 727);
  require(failed && rolled_back.rotation == legendary.rotation &&
              rolled_back.offers == legendary.offers && rolled_back.next_refresh_at == 846,
          "A failed manual refresh must roll back the offers, deadline and rotation together");
  fixture.execute("DROP TRIGGER fail_refresh");
  store::Guests reopened(path);
  require(reopened.world_settings().shop.refresh_seconds == 120 &&
              reopened.world_settings().shop.rarity_counts ==
                  std::array<std::int64_t, 4>{10, 0, 0, 0} &&
              reopened.shop({}, rules, 845.999).offers == legendary.offers &&
              reopened.shop(account, rules, 846).offers == first.offers,
          "Settings, deadline and locked offers must survive restarting the store");
  const auto skipped = reopened.shop({}, rules, 1086);
  require(skipped.rotation == legendary.rotation + 3 && skipped.next_refresh_at == 1206 &&
              reopened.shop({}, rules, 600).rotation == skipped.rotation,
          "Missed custom periods must be skipped without rolling back on a backwards clock");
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
              store::shop_price({2, 7, 0}, rules) == 2400000,
          "Prices must combine native petal multipliers, rarity prices, discounts and inherited shoppable");
  require(store::shop_price({1, 4, 0}, rules) == 0 &&
              store::shop_price({118, 4, 0}, rules) == 0 &&
              store::shop_price({2, 10, 0}, rules) == 0 &&
              store::shop_price({2, 4, 4}, rules) == 0,
          "Unpriced, non-shoppable, unsupported rarity and unknown discount descriptors must have no price");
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
              guests.buy_shop_petal(account, "bad", {2, 10, 0}, rules, 1000).error ==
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

void custom_pricing_and_live_offers(const std::filesystem::path& path,
                                    const world::WorldCatalog& catalog) {
  const auto default_rules = catalog.effective_shop_rules(florr::core::GameplayTuning{});
  for (const std::uint32_t unpriced : {1u, 4u, 74u, 75u, 104u, 108u, 115u, 118u}) {
    for (int rarity = 4; rarity <= 7; ++rarity) {
      require(store::shop_price({unpriced, rarity, 0}, catalog.shop_rules()) == 0 &&
                  store::shop_price({unpriced, rarity, 0}, default_rules) == 0 &&
                  !catalog.shop_rules().at(unpriced).random_eligible[rarity - 4] &&
                  !default_rules.at(unpriced).random_eligible[rarity - 4],
              "Unpriced petals must default to unpurchasable (price 0) instead of 1x base price");
    }
  }
  florr::core::GameplayTuning tuning;
  tuning.shop_rarity_base_prices = {1, 2, 5, 10, 30, 500, 15000, 750000, 30000000, 100000000};
  tuning.shop_petal_multipliers = {
      {1, 0.0},    // Basic disabled
      {4, 50.0},   // Square custom priced (unpriced in original client.wasm)
      {74, 10.0},  // Coin custom priced (unpriced in original client.wasm)
      {80, 15.0},  // Corruption custom priced (enables Ultra tier manually)
  };
  tuning.custom_priced_petals_in_random_shop = false;
  const auto rules_manual = catalog.effective_shop_rules(tuning);
  require(store::shop_price({1, 4, 0}, rules_manual) == 0 &&
              store::shop_price({1, 7, 0}, rules_manual) == 0,
          "Multiplier 0 must disable a petal across all shop rarities");
  require(store::shop_price({4, 4, 0}, rules_manual) == 1500 &&
              store::shop_price({4, 7, 0}, rules_manual) == 37500000 &&
              store::shop_price({74, 4, 0}, rules_manual) == 300 &&
              store::shop_price({74, 5, 0}, rules_manual) == 5000 &&
              store::shop_price({80, 6, 0}, rules_manual) == 225000 &&
              store::shop_price({80, 6, 3}, rules_manual) == 112500 &&
              store::shop_price({2, 4, 0}, rules_manual) == 120,
          "Custom base prices and petal multipliers must compute exact Stars prices");
  require(!rules_manual.at(80).random_eligible[2] && rules_manual.at(80).random_eligible[3] &&
              !rules_manual.at(4).random_eligible[0] && !rules_manual.at(74).random_eligible[0],
          "Non-native or unpriced custom-priced petals must stay out of random shop until explicitly enabled");
  tuning.custom_priced_petals_in_random_shop = true;
  const auto rules_random = catalog.effective_shop_rules(tuning);
  require(rules_random.at(80).random_eligible[2] && rules_random.at(4).random_eligible[0] &&
              rules_random.at(74).random_eligible[0],
          "Enabling customPricedPetalsInRandomShop must admit custom-priced non-native tiers");

  store::Guests guests(path);
  const auto admin = guests.identify("").token;
  const auto buyer = guests.identify("").token;
  const auto initial = guests.shop(buyer, rules_manual, 10000);
  std::vector<store::ShopOffer> custom_offers = {
      {4, 4, 0},   // Legendary Square (1500 Stars)
      {74, 4, 0},  // Legendary Coin (300 Stars)
      {80, 6, 3},  // Ultra Corruption -50% (112500 Stars)
      {2, 4, 0},   {3, 5, 0},   {5, 5, 1},   {6, 6, 0},   {7, 6, 2},   {8, 7, 0},   {9, 7, 0},
  };
  require(guests.admin_set_shop_offers(buyer, custom_offers, rules_manual, 10050).error ==
              "admin-required",
          "Non-admins must not be allowed to edit live shop offers");
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1 WHERE token='" + admin + "'");
  std::vector<store::ShopOffer> short_offers(custom_offers.begin(), custom_offers.begin() + 9);
  require(guests.admin_set_shop_offers(admin, short_offers, rules_manual, 10050).error ==
              "invalid-shop-offers",
          "Live shop edits must require exactly 10 offers");
  auto disabled_offers = custom_offers;
  disabled_offers[0] = {1, 4, 0};  // Disabled Basic
  require(guests.admin_set_shop_offers(admin, disabled_offers, rules_manual, 10050).error ==
              "invalid-shop-offers",
          "Live shop edits must reject disabled/unpriced petals");
  const auto saved = guests.admin_set_shop_offers(admin, custom_offers, rules_manual, 10050, false);
  require(saved.committed && saved.audit_id > 0, "Admin live shop edit must commit and audit");
  const auto after_edit = guests.shop(buyer, rules_manual, 10050);
  require(after_edit.rotation == initial.rotation + 1 &&
              after_edit.next_refresh_at == initial.next_refresh_at &&
              after_edit.offers == custom_offers,
          "Live shop edit without resetTimer must preserve deadline and update all 10 offers");
  const auto saved_reset =
      guests.admin_set_shop_offers(admin, custom_offers, rules_manual, 10500, true);
  require(saved_reset.committed &&
              guests.shop(buyer, rules_manual, 10500).next_refresh_at == 10500 + 72000,
          "Live shop edit with resetTimer must reset the refresh countdown");

  fixture.execute("UPDATE profiles SET stars=2000 WHERE account='" + buyer + "'");
  const auto sq_before = count(guests, buyer, {4, 4, 0});
  const auto coin_before = count(guests, buyer, {74, 4, 0});
  const auto bought_sq =
      guests.buy_shop_petal(buyer, "buy-square", {4, 4, 0}, rules_manual, 10500);
  const auto bought_coin =
      guests.buy_shop_petal(buyer, "buy-coin", {74, 4, 0}, rules_manual, 10500);
  require(bought_sq.success && bought_sq.consumed == 1500 &&
              bought_coin.success && bought_coin.consumed == 300 &&
              guests.stars(buyer) == 200 &&
              count(guests, buyer, {4, 4, 0}) == sq_before + 1 &&
              count(guests, buyer, {74, 4, 0}) == coin_before + 1,
          "Buying custom-priced Square and Coin must deduct exact Stars and grant petals");
}

void custom_discounts_and_per_rarity_prices(const std::filesystem::path& path,
                                            const world::WorldCatalog& catalog) {
  require(store::limits::encode_shop_discount_percent(0) == 0 &&
              store::limits::encode_shop_discount_percent(10) == 1 &&
              store::limits::encode_shop_discount_percent(20) == 2 &&
              store::limits::encode_shop_discount_percent(50) == 3 &&
              store::limits::encode_shop_discount_percent(35) == 135 &&
              store::limits::encode_shop_discount_percent(75) == 175 &&
              store::limits::encode_shop_discount_percent(99) == 199 &&
              store::limits::shop_discount_percent(135) == 35 &&
              store::limits::shop_discount_percent(175) == 75 &&
              store::limits::shop_discount_percent(199) == 99 &&
              !store::limits::is_valid_shop_discount(4) &&
              !store::limits::is_valid_shop_discount(100) &&
              !store::limits::is_valid_shop_discount(200),
          "Custom shop discount codes must encode/decode 1%..99% while preserving vanilla 0..3");

  florr::core::GameplayTuning tuning;
  tuning.shop_petal_rarity_prices[3] = {
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::uint32_t{0}, std::uint32_t{50000}, std::uint32_t{1000000}, std::nullopt,
      std::nullopt};  // Leaf: L fallback, M disabled, U=50k, S=1M
  tuning.shop_petal_rarity_prices[4] = {
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::uint32_t{77777}, std::nullopt, std::nullopt,
      std::nullopt};  // Square: only Ultra=77777 enabled
  const auto rules = catalog.effective_shop_rules(tuning);
  require(store::shop_price({3, 4, 0}, rules) > 0 &&
              store::shop_price({3, 5, 0}, rules) == 0 &&
              store::shop_price({3, 6, 0}, rules) == 50000 &&
              store::shop_price({3, 7, 0}, rules) == 1000000 &&
              store::shop_price({3, 6, 135}, rules) == 32500 &&
              store::shop_price({3, 7, 175}, rules) == 250000 &&
              store::shop_price({3, 6, 199}, rules) == 500 &&
              store::shop_price({4, 4, 0}, rules) == 0 &&
              store::shop_price({4, 6, 0}, rules) == 77777 &&
              store::shop_price({4, 6, 199}, rules) == 777 &&
              store::shop_price({4, 7, 0}, rules) == 0,
          "Per-(petal, rarity) exact prices, tier-0 disables, and custom discounts must compute accurately");

  // Minimum discounted price clamp: 1 Star base at -99% stays 1 Star (never 0).
  florr::core::GameplayTuning tiny_tuning;
  tiny_tuning.shop_petal_rarity_prices[3] = {
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::uint32_t{1},
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt};
  const auto tiny_rules = catalog.effective_shop_rules(tiny_tuning);
  require(store::shop_price({3, 4, 199}, tiny_rules) == 1,
          "Discounting a 1-Star base price must clamp to at least 1 Star");

  store::Guests guests(path);
  const auto admin = guests.identify("").token;
  const auto buyer = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1 WHERE token='" + admin + "'");

  std::vector<store::ShopOffer> offers = {
      {3, 6, 135},  // Ultra Leaf -35% -> 32500
      {3, 7, 175},  // Super Leaf -75% -> 250000
      {4, 6, 199},  // Ultra Square -99% -> 777
      {2, 4, 0},    {2, 5, 1}, {5, 5, 2}, {6, 6, 3}, {7, 6, 115}, {8, 7, 160}, {9, 7, 0},
  };
  auto disabled_tier = offers;
  disabled_tier[0] = {3, 5, 0};  // Mythic Leaf explicitly disabled via 0
  require(guests.admin_set_shop_offers(admin, disabled_tier, rules, 20000).error ==
              "invalid-shop-offers",
          "Explicitly disabled rarity tier (0) must be rejected when setting live shop offers");
  auto bad_discount = offers;
  bad_discount[0] = {3, 6, 100};  // invalid code 100
  require(guests.admin_set_shop_offers(admin, bad_discount, rules, 20000).error ==
              "invalid-shop-offers",
          "Invalid custom discount code must be rejected");

  const auto saved = guests.admin_set_shop_offers(admin, offers, rules, 20000, false);
  require(saved.committed, "Custom discount live shop offers must persist in schema v55");
  require(guests.lock_shop(buyer, "lock-custom-disc", true, rules, 20000).success,
          "Player must be able to lock a shop containing custom discount codes 101..199");
  const auto locked_groups = guests.admin_locked_shop_groups();
  require(locked_groups.size() == 1 && locked_groups[0].half_off_count == 4,
          "half_off_count must count all offers with discount >= 50% (codes 3, 160, 175, 199)");

  fixture.execute("UPDATE profiles SET stars=300000 WHERE account='" + buyer + "'");
  const auto buy_u_leaf =
      guests.buy_shop_petal(buyer, "buy-u-leaf", {3, 6, 135}, rules, 20000);
  const auto buy_s_leaf =
      guests.buy_shop_petal(buyer, "buy-s-leaf", {3, 7, 175}, rules, 20000);
  const auto buy_u_sq =
      guests.buy_shop_petal(buyer, "buy-u-sq", {4, 6, 199}, rules, 20000);
  require(buy_u_leaf.success && buy_u_leaf.consumed == 32500 &&
              buy_s_leaf.success && buy_s_leaf.consumed == 250000 &&
              buy_u_sq.success && buy_u_sq.consumed == 777 &&
              guests.stars(buyer) == 300000 - 32500 - 250000 - 777,
          "Purchases with custom discounts and independent rarity prices must deduct exact Stars");

  // Reopen & verify locked shop unlock + undo round-trip preserves custom discounts.
  const auto unlocked =
      guests.admin_unlock_locked_shops(admin, {locked_groups[0].signature}, "test-custom-disc");
  require(unlocked.committed && unlocked.unlocked_accounts == 1 &&
              guests.admin_locked_shop_groups().empty(),
          "Unlocking locked shops with custom discounts must clear them");
  const auto undone = guests.admin_undo_audit(admin, unlocked.audit_id, 20001);
  require(undone.committed && guests.shop(buyer, rules, 20001).locked &&
              guests.shop(buyer, rules, 20001).offers == offers,
          "Undoing locked shop unlock must restore custom discount codes verbatim");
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
    configurable_rotation(temporary.path / "configured.sqlite", catalog);
    migrate_rotation(temporary.path / "migration.sqlite", catalog);
    prices_and_atomic_purchase(temporary.path / "purchase.sqlite", catalog);
    concurrent_purchases(temporary.path / "purchase-concurrent.sqlite", catalog);
    custom_pricing_and_live_offers(temporary.path / "custom-pricing.sqlite", catalog);
    custom_discounts_and_per_rarity_prices(temporary.path / "custom-discounts.sqlite", catalog);
    std::cout << "shop tests passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "shop test failed: " << error.what() << '\n';
    return 1;
  }
}
