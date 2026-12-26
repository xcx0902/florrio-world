#include "store/guests.hpp"

#include "core/rng.hpp"
#include "auth/rift_reward.hpp"
#include "store/sqlite.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <tuple>

namespace {
using florr::store::Guests;

void require(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

struct TemporaryDirectory {
  std::filesystem::path path =
      std::filesystem::temp_directory_path() / ("rift-reward-" + florr::core::random_token());
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path, ignored);
  }
};

std::string receipt(char number) {
  return std::string(64, 'a') + ":" + std::string(64, number);
}

std::int64_t balance(Guests& store, const std::string& token, std::uint32_t type, int rarity) {
  const auto inventory = store.inventory(token);
  const auto found = std::ranges::find_if(
      inventory, [&](const auto& item) { return item.type == type && item.rarity == rarity; });
  return found == inventory.end() ? 0 : found->count;
}

void basic_and_restart() {
  TemporaryDirectory temporary;
  const auto database = temporary.path / "accounts.sqlite";
  std::string winner, other;
  std::uint64_t version{};
  {
    Guests store(database);
    winner = store.identify({}).token;
    other = store.identify({}).token;
    const auto granted = store.redeem_rift_reward(winner, receipt('1'), 1, 7, 100);
    require(granted.committed && !granted.replayed && granted.count == 1 &&
                balance(store, winner, 1, 7) == 1,
            "A new account with no Ultra petals can redeem a Super Basic");
    version = granted.version;
    const auto notices = store.pending_pickups(winner);
    require(std::ranges::any_of(notices,
                                [&](const auto& notice) {
                                  return notice.key == "rift:" + receipt('1') &&
                                         notice.version == version && notice.type == 1 &&
                                         notice.rarity == 7 && notice.count == 1;
                                }),
            "The committed reward publishes a normal pickup notice");
    require(!store.redeem_rift_reward(other, receipt('1'), 1, 7, 100).committed &&
                !store.redeem_rift_reward(winner, receipt('1'), 118, 9, 100).committed,
            "A receipt cannot be claimed by another account or changed to another reward");
  }
  {
    Guests store(database);
    const auto replayed = store.redeem_rift_reward(winner, receipt('1'), 1, 7, 200);
    require(replayed.committed && replayed.replayed && replayed.count == 1 &&
                replayed.version == version && balance(store, winner, 1, 7) == 1,
            "The receipt remains exactly once across a process-store restart");
    require(!store.redeem_rift_reward(other, receipt('1'), 1, 7, 200).committed,
            "Restart never releases an already claimed receipt");
    require(!store.redeem_rift_reward(winner, std::string(129, 'x'), 118, 9, 200).committed &&
                !store.redeem_rift_reward(winner, receipt('2'), 5, 7, 200).committed &&
                !store.redeem_rift_reward(winner, receipt('2'), 118, 9, NAN).committed,
            "Malformed receipt identities, non-reward petals and invalid times are rejected");
  }
}

void crown_ownership() {
  TemporaryDirectory temporary;
  const auto database = temporary.path / "accounts.sqlite";
  std::string winner, other;
  std::uint64_t granted_version{};
  {
    Guests store(database);
    winner = store.identify({}).token;
    other = store.identify({}).token;
    sqlite3* db{};
    florr::store::check(sqlite3_open(database.string().c_str(), &db), db);
    florr::store::run(db, "UPDATE guests SET is_admin=1 WHERE token=?1", winner);
    sqlite3_close(db);
    require(store.admin_update_user(winner, winner, store.profile_version(winner),
                                     {{118, 9, 1}}, std::nullopt).committed,
            "Fixture has an administrator-granted Crown");
    const auto granted = store.redeem_rift_reward(winner, receipt('3'), 118, 9, 1000);
    require(granted.committed && granted.count == 2,
            "Crown has no Ultra qualification requirement");
    require(store
                .change_equipment(winner, "equip-crowns",
                                  florr::store::equipment_operation::select_loadout,
                                  {{0, 118, 9}, {1, 118, 9}})
                .committed,
            "Fixture equips both independently available Crowns");
    granted_version = store.profile_version(winner);
    const auto replayed = store.redeem_rift_reward(winner, receipt('3'), 118, 9, 11799);
    require(replayed.replayed && replayed.version == granted_version && replayed.count == 2,
            "Repeated redemption never duplicates the uniquely owned Crown");
  }
  {
    Guests store(database);
    require(balance(store, winner, 118, 9) == 2 &&
                store.profile_version(winner) == granted_version,
            "Restart and elapsed time never expire Crown ownership");
    std::vector<florr::store::ProfileChange> changes;
    require(store.profile_changes(winner, granted_version, granted_version, changes),
            "Fixture initializes the previous owner's incremental profile history");
    const auto transferred = store.redeem_rift_reward(other, receipt('4'), 118, 9, 100000);
    require(transferred.committed && transferred.displaced_account == winner &&
                transferred.count == 1 && balance(store, winner, 118, 9) == 1 &&
                store.profile_version(winner) == granted_version + 1,
            "The next redemption transfers ownership without touching administrator grants");
    require(!store.profile_changes(winner, granted_version, store.profile_version(winner), changes),
            "The displaced account must publish an absolute profile");
    const auto equipped = store.equipment(winner);
    require(equipped.size() == 1 && equipped.front().slot == 0 && equipped.front().type == 118,
            "Displacement trims only equipment exceeding the independently granted balance");
    const auto replayed = store.redeem_rift_reward(winner, receipt('3'), 118, 9, 12000);
    require(replayed.replayed && replayed.count == 1,
            "A used receipt cannot take ownership back");
    require(balance(store, other, 118, 9) == 1, "Replay leaves the latest owner unchanged");
    require(store.redeem_rift_reward(other, receipt('5'), 118, 9, 100001).count == 1 &&
                balance(store, other, 118, 9) == 1,
            "Another victory by the current owner still leaves exactly one owned Crown");
    require(store.administrative_inventory(other).empty() ||
                std::ranges::none_of(store.administrative_inventory(other), [](const auto& item) {
                  return item.type == 118 && item.rarity == 9 && item.count > 0;
                }),
            "Unique ownership is not administrator-issued inventory");
  }
}

void transient() {
  const auto absent = std::filesystem::temp_directory_path() / ("rift-no-db-" + florr::core::random_token());
  {
    Guests rift(absent / "forbidden.sqlite", true);
    const auto token = rift.identify({}).token;
    require(!rift.redeem_rift_reward(token, receipt('6'), 118, 9, 0).committed &&
                !std::filesystem::exists(absent),
            "Rift cannot redeem rewards or open any reward database");
  }
  require(!std::filesystem::exists(absent), "Rift reward cleanup stays database-free");
}

void timestamped_receipts() {
  florr::auth::RiftRewardSigner signer;
  const auto receipt = signer.issue(118, 9, 1000000);
  const auto reward = florr::auth::RiftRewardSigner::verify(receipt, signer.public_key());
  require(reward && reward->issued_at_ms == 1000000 && reward->valid_at(1000000) &&
              reward->valid_at(1599999) && !reward->valid_at(1600000) &&
              !reward->valid_at(999999),
          "Signed receipts are valid only from issuance until the exact ten-minute boundary");
  auto tampered = receipt;
  const auto time = tampered.find(".1000000.");
  tampered[time + 1] = '2';
  require(!florr::auth::RiftRewardSigner::verify(tampered, signer.public_key()),
          "The issuance timestamp is covered by the signature");
  auto legacy = receipt;
  legacy[1] = '1';
  require(!florr::auth::RiftRewardSigner::verify(legacy, signer.public_key()),
          "Untimestamped receipt versions are not accepted");
}

void migrate_leases() {
  TemporaryDirectory temporary;
  const auto database = temporary.path / "old-leases.sqlite";
  std::string first, latest;
  {
    Guests store(database);
    first = store.identify({}).token;
    latest = store.identify({}).token;
    sqlite3* db{};
    florr::store::check(sqlite3_open(database.string().c_str(), &db), db);
    florr::store::run(db, "INSERT INTO inventory(account,type,rarity,count) VALUES(?1,118,9,3)", first);
    florr::store::run(db, "INSERT INTO inventory(account,type,rarity,count) VALUES(?1,118,9,1)", latest);
    sqlite3_close(db);
    require(store.change_equipment(first, "equip-old",
                florr::store::equipment_operation::select_loadout,
                {{0, 118, 9}, {1, 118, 9}, {2, 118, 9}}).committed,
            "Old fixture equips all leased copies");
  }
  sqlite3* db{};
  florr::store::check(sqlite3_open(database.string().c_str(), &db), db);
  {
    using namespace florr::store;
    execute(db, "ALTER TABLE world_settings DROP COLUMN shop_super_count;"
                "ALTER TABLE world_settings DROP COLUMN shop_legendary_count;"
                "ALTER TABLE world_settings DROP COLUMN shop_mythic_count;"
                "ALTER TABLE world_settings DROP COLUMN shop_ultra_count;"
                "ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
                "ALTER TABLE shop_rotation DROP COLUMN refreshed_at;"
                "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;"
                "ALTER TABLE social_settings DROP COLUMN super_craft_chat;"
                "DELETE FROM schema_migrations WHERE version>=38; PRAGMA user_version=37;"
                "CREATE TABLE rift_crown_leases(receipt TEXT PRIMARY KEY,account TEXT,expires_at REAL);");
    for (const auto& [id, owner, expiry] :
         std::vector<std::tuple<std::string, std::string, int>>{
             {receipt('7'), first, 11000}, {receipt('8'), first, 12000},
             {receipt('9'), latest, 13000}}) {
      run(db, "INSERT INTO rift_rewards(receipt,account,type,rarity) VALUES(?1,?2,118,9)", id, owner);
      run(db, "INSERT INTO rift_crown_leases VALUES(?1,?2,?3)", id, owner, expiry);
    }
  }
  sqlite3_close(db);
  {
    Guests store(database);
    require(balance(store, first, 118, 9) == 1 && balance(store, latest, 118, 9) == 1 &&
                store.equipment(first).size() == 1,
            "Migration keeps the latest owner, removes old leased copies and preserves admin grants");
    require(store.redeem_rift_reward(first, receipt('7'), 118, 9, 99999).replayed &&
                balance(store, first, 118, 9) == 1,
            "Migration preserves receipt replay protection");
  }
}
}  // namespace

int main() {
  try {
    basic_and_restart();
    crown_ownership();
    transient();
    timestamped_receipts();
    migrate_leases();
    std::cout << "Rift reward redemption and Crown ownership tests passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
