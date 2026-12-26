#include "core/npc_rules.hpp"
#include "store/guests.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <thread>

namespace {
using namespace florr;

void require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}

struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() /
      ("world-npc-store-" +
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
    require(sqlite3_open(path.string().c_str(), &value) == SQLITE_OK, "Cannot inspect NPC store");
  }
  ~Database() { sqlite3_close(value); }
  void execute(const std::string& sql) {
    require(sqlite3_exec(value, sql.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK,
            "Cannot install NPC store fixture");
  }
};

std::int64_t count(store::Guests& guests, const std::string& token, std::uint32_t type, int rarity,
                    bool administrative = false) {
  const auto inventory =
      administrative ? guests.administrative_inventory(token) : guests.inventory(token);
  for (const auto& item : inventory)
    if (item.type == type && item.rarity == rarity) return item.count;
  return 0;
}

void timed_exchange(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  require(guests.pickup(account, "rose-extra", 5, 0, 40).committed, "Cannot seed NPC materials");
  const auto trade = guests.trade(account, "trade", 5, 0, 100);
  require(trade.committed && trade.consumed == 1 && trade.produced == 1 &&
              count(guests, account, 74, 0) == 1 &&
              guests.npc_status(account, 100).trade_ready_at == 100 + core::trader_cooldown &&
              guests.trade(account, "trade", 5, 0, 101).replayed &&
              guests.trade(account, "trade", 6, 0, 101).error == "operation-conflict" &&
              guests.trade(account, "trade-again", 5, 0, 101).error == "trade-cooldown",
          "Trade must charge one item once and preserve its 24-hour cooldown");
  require(guests.trade(account, "trade-expired", 5, 0, 100 + core::trader_cooldown).committed,
          "Trade must be available at the exact cooldown deadline");
  const auto oracle = guests.oracle_craft(account, "oracle", 5, 0, 200);
  require(oracle.committed && oracle.produced == 1 && oracle.consumed == 7 &&
              count(guests, account, 5, 1) == 1 &&
              guests.oracle_craft(account, "oracle-again", 5, 0, 201).error == "oracle-cooldown" &&
              guests.oracle_craft(account, "oracle-retry", 5, 0,
                                   200 + core::oracle_cooldown).committed,
          "Oracle guarantees one output for the fixed material price every 28 minutes");
  require(guests.trade(account, "basic", 1, 0, 1e6).error == "invalid-trade" &&
              guests.trade(account, "coin", 74, 0, 1e6).error == "invalid-trade" &&
              guests.trade(account, "unique", 5, 9, 1e6).error == "invalid-trade" &&
              guests.change_equipment(account, "equip-rose",
                                       store::equipment_operation::equip_from_inventory,
                                       {{0, 5, 1}}).committed &&
              guests.change_equipment(account, "equip-other-rose",
                                       store::equipment_operation::equip_from_inventory,
                                       {{1, 5, 1}}).committed &&
              guests.trade(account, "equipped", 5, 1, 1e6).error == "insufficient-materials",
          "Excluded and equipped-only petals cannot be traded");
  store::Guests reopened(path);
  require(reopened.npc_status(account, 300).trade_ready_at ==
              100 + 2 * core::trader_cooldown &&
              reopened.oracle_craft(account, "oracle", 5, 0, 300).replayed,
          "Open connections share NPC cooldowns and successful request replay");
  const auto special = guests.identify("").token;
  require(guests.pickup(special, "squares", 4, 7, 5).committed &&
              guests.oracle_craft(special, "square-oracle", 4, 7, 100).consumed == 5 &&
              count(guests, special, 4, 8) == 1 &&
              guests.oracle_craft(special, "basic-oracle", 1, 1, 1e6).error ==
                  "invalid-oracle-craft" &&
              guests.pickup(special, "native-material", 111, 0, 2).committed &&
              guests.trade(special, "native-trade", 111, 0, 100).committed &&
              guests.absorb(special, "native-absorb", {{111, 0, 1}}, 100).committed &&
              guests.experience(special) == 1,
          "Native eligibility must retain Square's five-item Oracle cost and eligible type111");
}

void absorption(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE profiles SET experience=10000");
  require(guests.pickup(account, "absorb-rose", 5, 0, 1000).committed &&
              guests.pickup(account, "absorb-iris", 7, 1, 100).committed &&
              guests.absorb(account, "too-much", {{5, 0, 501}}, 100).error ==
                  "insufficient-crystal-energy" &&
              guests.absorb(account, "excluded", {{1, 0, 1}}, 100).error == "invalid-absorb" &&
              guests.absorb(account, "high-rarity", {{5, 9, 1}}, 100).error == "invalid-absorb" &&
              !core::absorbable_petal(94, 7) && core::absorbable_petal(111, 0),
          "Absorption must enforce crystal capacity and excluded petals before spending");
  const auto absorbed = guests.absorb(account, "absorb", {{5, 0, 250}, {7, 1, 50}}, 100);
  require(absorbed.committed && absorbed.experience_gained == 500 &&
              absorbed.consumed == 300 && guests.experience(account) == 10500 &&
              count(guests, account, 5, 0) == 751 &&
              count(guests, account, 7, 1) == 50 &&
              guests.npc_status(account, 100).crystal_energy == 0 &&
              guests.npc_status(account, 100).crystal_debt == 500 &&
              guests.npc_status(account, 100 + core::crystal_recharge_half_life)
                      .crystal_decayed_debt == 250 &&
              guests.npc_status(account, 100 + core::crystal_recharge_half_life)
                      .crystal_capacity == 512,
          "Absorption must retain the original client's XP debt and 12-hour exponential decay");
  const auto replay = guests.absorb(account, "absorb", {{7, 1, 50}, {5, 0, 250}}, 101);
  require(replay.replayed && replay.experience_gained == 500 &&
              guests.experience(account) == 10500,
          "Absorb replay canonicalizes material order and cannot add XP twice");
  fixture.execute("CREATE TRIGGER reject_absorb BEFORE UPDATE OF experience ON profiles "
                  "BEGIN SELECT RAISE(ABORT,'injected failure'); END");
  bool failed{};
  try {
    (void)guests.absorb(account, "rollback", {{5, 0, 10}}, 50000);
  } catch (const std::runtime_error&) {
    failed = true;
  }
  require(failed && count(guests, account, 5, 0) == 751 && guests.experience(account) == 10500,
          "Absorption failure must roll back material, XP, energy and request receipt together");
}

void assembling(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto account = guests.identify("").token;
  require(guests.pickup(account, "battery", 69, 3, 9).committed, "Cannot seed batteries");
  const auto first = guests.assemble(account, "discharge", 14, 3, 100);
  require(first.committed && first.consumed == 3 && first.produced == 2 &&
              count(guests, account, 69, 3) == 7 && count(guests, account, 33, 3) == 1 &&
              guests.assemble(account, "discharge-again", 14, 3, 100).committed &&
              count(guests, account, 69, 3) == 5 && count(guests, account, 33, 3) == 2 &&
              guests.assemble(account, "discharge", 14, 3, 100).replayed,
          "Assembler handles overlapping input and output without a per-account cooldown");
  require(guests.assemble(account, "wrong-rarity", 14, 4, 100).error == "insufficient-materials" &&
              guests.assemble(account, "wrong-recipe", 20, 3, 100).error == "invalid-assemble" &&
              guests.assemble(account, "batch-too-many", 14, 3, 2, 100).error ==
                  "insufficient-materials" &&
              guests.pickup(account, "glass", 79, 3, 10).committed &&
              guests.assemble(account, "batch", 2, 3, 10, 100).consumed == 10 &&
              count(guests, account, 79, 3) == 0 && count(guests, account, 26, 3) == 10 &&
              guests.assemble(account, "batch", 2, 3, 9, 100).error == "operation-conflict",
          "Assembler must enforce the server-selected recipe and matching rarity");
  require(core::assembler_recipes[9].inputs[0].count == 100000 &&
              core::assembler_recipes[8].outputs[0].count == 15 &&
              core::assembler_recipes[19].inputs[0].type == 94,
          "Recipes must retain native Moon Rock quantities and ingredient type constants");
}

void forged_ownership(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto first = guests.identify("").token;
  const auto second = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1");
  require(guests.pickup(first, "first-supers", 5, 7, 5).committed &&
              guests.pickup(second, "second-supers", 5, 7, 5).committed &&
              guests.pickup(first, "admin-unique", 5, 9, 1).committed,
          "Cannot seed forge fixtures");
  const auto forged = guests.forge(first, "forge", 5, 100);
  require(forged.committed && forged.consumed == 5 && count(guests, first, 5, 7) == 0 &&
              count(guests, first, 5, 9) == 2 && count(guests, first, 5, 9, true) == 1 &&
              guests.forge(first, "forge", 5, 101).replayed &&
              guests.forge(second, "early", 5, 101).error == "forge-cooldown",
          "Titan must hold one global Unique separately from all admin-issued copies");
  require(guests.change_equipment(first, "equip-both",
                                   store::equipment_operation::equip_from_inventory,
                                   {{0, 5, 9}}).committed &&
              guests.change_equipment(first, "equip-second",
                                       store::equipment_operation::equip_from_inventory,
                                       {{1, 5, 9}}).committed &&
              guests.admin_update_user(first, first, guests.profile_version(first), {{5, 9, 0}},
                                        std::nullopt).committed &&
              count(guests, first, 5, 9) == 1 && count(guests, first, 5, 9, true) == 0 &&
              guests.equipment(first).size() == 4,
          "Admin edits may remove granted copies while preserving the forged Unique and equipment");
  require(!guests.consume_equipped(first, "consume-forged", {0, 5, 9}).committed &&
              count(guests, first, 5, 9) == 1,
          "Generic consumption cannot destroy Titan's provenance-protected copy");
  const auto transfer_time = guests.forge_states().front().ready_at;
  fixture.execute("CREATE TRIGGER fail_refund BEFORE UPDATE ON inventory WHEN NEW.rarity=7 "
                  "AND NEW.count=4 BEGIN SELECT RAISE(ABORT,'injected failure'); END");
  bool failed{};
  try {
    (void)guests.forge(second, "transfer", 5, transfer_time);
  } catch (const std::runtime_error&) {
    failed = true;
  }
  require(failed && count(guests, second, 5, 7) == 5 &&
              guests.forge_states().front().owner == first,
          "A failed displaced-owner refund must roll back both owners and global ownership");
  fixture.execute("DROP TRIGGER fail_refund");
  const auto displaced = guests.forge(second, "transfer", 5, transfer_time);
  require(displaced.committed && displaced.displaced_account == first &&
              count(guests, first, 5, 7) == 4 && count(guests, first, 5, 9) == 0 &&
              count(guests, second, 5, 7) == 0 && count(guests, second, 5, 9) == 1 &&
              std::ranges::none_of(guests.equipment(first), [](const auto& item) {
                return item.type == 5 && item.rarity == 9;
              }) &&
              guests.forge(second, "transfer", 5, transfer_time).replayed,
          "Stealing removes only the previous forged Unique, unequips it and refunds four Supers");
  store::Guests reopened(path);
  require(reopened.forge_states().front().owner == second && count(reopened, second, 5, 9) == 1,
          "Titan ownership must survive restart");
}

void forge_cooldowns(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto first = guests.identify("").token;
  const auto second = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1");
  require(guests.admin_update_settings(first, 0, true, 1, std::nullopt, std::nullopt,
                                       std::nullopt, store::ForgeCooldown{15, 90}).committed &&
              guests.pickup(first, "first-supers", 5, 7, 5).committed &&
              guests.pickup(second, "second-supers", 5, 7, 5).committed,
          "Cannot seed configured forge cooldowns");
  require(guests.forge(first, "forge", 5, 100).committed &&
              guests.forge_states().front().ready_at == 190,
          "First forge must use the configured maximum");
  require(guests.admin_update_settings(first, 1, true, 1, std::nullopt, std::nullopt,
                                       std::nullopt, store::ForgeCooldown{8, 30}).committed &&
              guests.admin_update_settings(first, 2, true, 2).committed &&
              guests.world_settings().forge_cooldown.max_seconds == 30 &&
              guests.forge_states().front().ready_at == 190,
          "Settings updates must preserve existing deadlines and omitted bounds");
  require(guests.admin_update_unique(first, 5, 1, 190000, 0, 102).committed &&
              guests.forge(second, "reforge", 5, 102).committed &&
              guests.forge_states().front().ready_at == 110 &&
              guests.admin_update_unique(first, 5, 1, 110000, 0, 103).error == "version-conflict",
          "Clearing permits immediate reforge with the new minimum and rejects stale edits");
}

void fixed_unique_cooldowns(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto first = guests.identify("").token;
  const auto second = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1");
  require(guests.admin_update_settings(first, 0, true, 1, std::nullopt, std::nullopt,
                                       std::nullopt, store::ForgeCooldown{15, 90}).committed,
          "Cannot configure the global cooldown fallback");
  for (const auto& account : {first, second})
    require(guests.pickup(account, account + "-mjolnir", 94, 7, 20).committed,
            "Cannot seed Mjolnir materials");
  const auto ready_at = [&](std::uint32_t type) {
    for (const auto& state : guests.forge_states())
      if (state.type == type) return state.ready_at;
    throw std::runtime_error("Missing forge state");
  };
  require(guests.forge(first, "mjolnir-default", 94, 100).committed && ready_at(94) == 190,
          "Mjolnir without an override must use global settings rather than three hours");
  const auto configure = [&](const std::map<std::uint32_t, std::uint32_t>& values) {
    return guests.admin_update_settings(
        first, guests.world_settings().version, true, 1,
        std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
        std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, values).committed;
  };
  require(configure({{5, 0}, {94, 17}}) && ready_at(94) == 190,
          "Setting fixed cooldowns must preserve existing deadlines");
  {
    store::Guests reopened(path);
    require(reopened.world_settings(true).unique_fixed_cooldowns ==
                std::map<std::uint32_t, std::uint32_t>{{5, 0}, {94, 17}},
            "Fixed cooldowns must survive reopening the database");
  }
  require(guests.forge(second, "mjolnir-reforge", 94, 190).committed && ready_at(94) == 207 &&
              guests.forge(first, "mjolnir-reforge-again", 94, 207).committed &&
              ready_at(94) == 224,
          "Each reforge must use the configured fixed cooldown");
  require(guests.pickup(first, "zero-supers", 5, 7, 5).committed &&
              guests.forge(first, "zero-forge", 5, 100).committed && ready_at(5) == 100 &&
              guests.pickup(first, "fallback-supers", 6, 7, 5).committed &&
              guests.forge(first, "fallback-forge", 6, 100).committed && ready_at(6) == 190,
          "Zero is a valid fixed cooldown and other types retain the global fallback");
  require(configure({}) && guests.forge(second, "mjolnir-fallback", 94, 224).committed &&
              ready_at(94) == 239 && guests.world_settings(true).unique_fixed_cooldowns.empty(),
          "Removing an override must restore the bounded dynamic cooldown");
}

void migrate_main_cooldown(const std::filesystem::path& path) {
  {
    store::Guests guests(path);
    const auto account = guests.identify("").token;
    require(guests.pickup(account, "migration-supers", 94, 7, 5).committed &&
                guests.forge(account, "migration-forge", 94, 100).committed,
            "Cannot seed the main-branch migration fixture");
  }
  {
    Database fixture(path);
    fixture.execute(
        "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
        "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
        "ALTER TABLE shop_rotation DROP COLUMN refreshed_at;"
        "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;"
        "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
        "UPDATE forged_uniques SET ready_at=12345 WHERE type=94;"
        "DELETE FROM schema_migrations WHERE version>=39; PRAGMA user_version=38;");
  }
  store::Guests migrated(path);
  require(migrated.forge_states().front().ready_at == 12345 &&
              migrated.world_settings(true).unique_fixed_cooldowns.empty(),
          "Upgrading main must preserve Mjolnir's existing deadline without forcing three hours");
}

void concurrent_forge(const std::filesystem::path& path) {
  store::Guests first(path), second(path);
  const auto one = first.identify("").token, two = first.identify("").token;
  require(first.pickup(one, "one-supers", 6, 7, 5).committed &&
              first.pickup(two, "two-supers", 6, 7, 5).committed,
          "Cannot seed concurrent forge");
  std::array<store::NpcResult, 2> results;
  std::array<std::exception_ptr, 2> errors;
  const auto attempt = [&](store::Guests& store, const std::string& account, int index) {
    try {
      results[index] = store.forge(account, "race", 6, 100);
    } catch (...) {
      errors[index] = std::current_exception();
    }
  };
  std::thread a(attempt, std::ref(first), std::cref(one), 0);
  std::thread b(attempt, std::ref(second), std::cref(two), 1);
  a.join();
  b.join();
  require(!errors[0] && !errors[1] && results[0].committed != results[1].committed &&
              count(first, one, 6, 9) + count(first, two, 6, 9) == 1 &&
              count(first, one, 6, 7) + count(first, two, 6, 7) == 5,
          "Concurrent forge attempts must create exactly one protected Unique");
}

void forged_balance_limits(const std::filesystem::path& path) {
  store::Guests guests(path);
  const auto first = guests.identify("").token;
  const auto second = guests.identify("").token;
  Database fixture(path);
  fixture.execute("UPDATE guests SET is_admin=1");
  constexpr std::int64_t maximum = 4'294'967'295;
  require(guests.pickup(first, "first-supers", 5, 7, 5).committed &&
              guests.pickup(second, "second-supers", 5, 7, 5).committed &&
              guests.forge(first, "forge", 5, 100).committed &&
              guests.admin_update_user(first, first, guests.profile_version(first),
                                        {{5, 9, maximum - 1}}, std::nullopt).committed &&
              count(guests, first, 5, 9) == maximum &&
              count(guests, first, 5, 9, true) == maximum - 1,
          "Ordinary and forged copies must share the native client's count ceiling");
  const auto version = guests.profile_version(first);
  require(guests.admin_update_user(first, first, version, {{5, 9, maximum}},
                                   std::nullopt).error == "inventory-overflow",
          "Admin grants must account for the separate forged copy");
  const std::array<store::PickupClaim, 1> claims{{{first, "overflow-pickup", 5, 9, 1}}};
  require(guests.claim_pickups(claims, "npc-limits") == std::vector<bool>{false},
          "Pickups must account for the separate forged copy");
  require(guests.admin_update_settings(
              first, guests.world_settings().version, true, 1,
              std::vector<store::InventoryEntry>{{5, 9, 1}}).committed,
          "Cannot seed the forged Unique bug reward pool");
  const auto report = guests.report_bug(first, "Unique count overflow", "Native balance limit");
  require(report.id > 0 && guests.reward_bug(first, report.id).error == "integer-overflow" &&
              guests.profile_version(first) == version &&
              guests.forge_states().front().owner == first,
          "Bug rewards must not overflow the native balance or mutate Titan ownership");
  require(guests.admin_update_user(first, first, version, {{5, 7, maximum - 3}},
                                   std::nullopt).committed,
          "Cannot seed forge refund overflow");
  const auto deadline = guests.forge_states().front().ready_at;
  require(guests.forge(second, "refund-overflow", 5, deadline).error == "refund-overflow" &&
              guests.forge_states().front().owner == first &&
              count(guests, first, 5, 9) == maximum && count(guests, second, 5, 7) == 5 &&
              count(guests, second, 5, 9) == 0,
          "A refund overflow must leave both inventories and forged ownership unchanged");
}
}  // namespace

int main() {
  try {
    TemporaryDirectory temporary;
    timed_exchange(temporary.path / "exchange.sqlite");
    absorption(temporary.path / "absorb.sqlite");
    assembling(temporary.path / "assembler.sqlite");
    forged_ownership(temporary.path / "forge.sqlite");
    forge_cooldowns(temporary.path / "cooldowns.sqlite");
    fixed_unique_cooldowns(temporary.path / "fixed-cooldowns.sqlite");
    migrate_main_cooldown(temporary.path / "main-cooldown.sqlite");
    concurrent_forge(temporary.path / "race.sqlite");
    forged_balance_limits(temporary.path / "limits.sqlite");
    std::cout << "NPC economy, cooldowns, energy, provenance, rollback and concurrency passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
