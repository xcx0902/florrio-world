#include "store/guests.hpp"

#include "core/rng.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>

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

void crown_leases() {
  TemporaryDirectory temporary;
  const auto database = temporary.path / "accounts.sqlite";
  std::string winner;
  std::uint64_t granted_version{};
  {
    Guests store(database);
    winner = store.identify({}).token;
    require(store.expire_rift_crowns(0).empty(),
            "An ordinary world save needs no Rift tables before its first reward");
    require(store.pickup(winner, "preexisting-crown", 118, 9).committed,
            "Fixture has a non-leased Crown");
    const auto granted = store.redeem_rift_reward(winner, receipt('3'), 118, 9, 1000);
    require(granted.committed && granted.count == 2,
            "Crown has no Ultra qualification requirement");
    require(store
                .change_equipment(winner, "equip-crowns",
                                  florr::store::equipment_operation::select_loadout,
                                  {{0, 118, 9}, {1, 118, 9}})
                .committed,
            "Fixture equips both available Crowns");
    granted_version = store.profile_version(winner);
    // The retained wiki gives only approximately 2-4 hours. A deterministic
    // three-hour lease is the midpoint policy, not a claim of an extracted timer.
    require(Guests::rift_crown_lease_seconds == 10800 &&
                store.expire_rift_crowns(11799.999).empty(),
            "The explicit three-hour lease remains valid just before the boundary");
    const auto replayed = store.redeem_rift_reward(winner, receipt('3'), 118, 9, 11799);
    require(replayed.replayed && replayed.version == granted_version && replayed.count == 2,
            "Repeated redemption never restarts a Crown lease");
  }
  {
    Guests store(database);
    const auto changed = store.expire_rift_crowns(11800);
    require(changed == std::vector<std::string>{winner} && balance(store, winner, 118, 9) == 1 &&
                store.profile_version(winner) == granted_version + 1,
            "Persisted leases expire exactly on their boundary and keep non-leased copies");
    const auto equipped = store.equipment(winner);
    require(equipped.size() == 1 && equipped.front().slot == 0 && equipped.front().type == 118,
            "Expiration trims only equipment exceeding the remaining Crown balance");
    require(store.expire_rift_crowns(11801).empty(), "An expired lease is never consumed twice");
    const auto replayed = store.redeem_rift_reward(winner, receipt('3'), 118, 9, 12000);
    require(replayed.replayed && replayed.count == 1,
            "A used receipt cannot recreate an expired Crown");
    const auto notices = store.pending_pickups(winner);
    require(std::ranges::none_of(
                notices, [&](const auto& notice) { return notice.key == "rift:" + receipt('3'); }),
            "Expiration discards stale unacknowledged lease grant notices");
  }
}

void independent_leases_and_transient() {
  Guests store(":memory:");
  const auto winner = store.identify({}).token;
  require(store.redeem_rift_reward(winner, receipt('4'), 118, 9, 0).committed &&
              store.redeem_rift_reward(winner, receipt('5'), 118, 9, 100).committed,
          "Each victory Crown has an independent lease");
  const auto before = store.profile_version(winner);
  std::vector<florr::store::ProfileChange> changes;
  require(store.profile_changes(winner, before, before, changes),
          "Fixture has an initialized incremental profile history");
  require(store.expire_rift_crowns(10800) == std::vector<std::string>{winner} &&
              balance(store, winner, 118, 9) == 1 &&
              !store.profile_changes(winner, before, store.profile_version(winner), changes),
          "Removal forces a complete profile and leaves the later lease valid");
  require(store.expire_rift_crowns(10900) == std::vector<std::string>{winner} &&
              balance(store, winner, 118, 9) == 0,
          "The final lease removes only its remaining Crown");
  const auto absent = std::filesystem::temp_directory_path() / ("rift-no-db-" + winner);
  {
    Guests rift(absent / "forbidden.sqlite", true);
    const auto token = rift.identify({}).token;
    require(!rift.redeem_rift_reward(token, receipt('6'), 118, 9, 0).committed &&
                rift.expire_rift_crowns(20000).empty() && !std::filesystem::exists(absent),
            "Rift cannot redeem rewards or open any reward database");
  }
  require(!std::filesystem::exists(absent), "Rift reward cleanup stays database-free");
}
}  // namespace

int main() {
  try {
  basic_and_restart();
    crown_leases();
    independent_leases_and_transient();
    std::cout << "Rift reward redemption and Crown lease tests passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
