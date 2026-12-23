#pragma once

#include "core/rng.hpp"
#include "store/operations.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <random>

namespace florr::store {

// No SQLite connection belongs to a transient match. The caller holds Guests'
// mutex; the shared operation lock publishes committed state and its notices.
struct TransientStore {
  using Item = std::pair<std::uint32_t, int>;
  struct Account {
    std::string name;
    std::uint64_t version{1};
    std::int64_t score{};
    int highest{};
    std::map<Item, std::int64_t> inventory{{{1, 0}, 4}, {{5, 0}, 1}};
    std::map<std::uint32_t, EquipmentEntry> equipment{
        {0, {0, 1, 0}}, {1, {1, 1, 0}}, {2, {2, 1, 0}}, {3, {3, 1, 0}}, {4, {4, 5, 0}}};
    std::map<Item, std::uint32_t> defeats;
    PlayerSettings settings;
    SocialSettings social;
    std::optional<WorldProgress> progress;
    std::set<std::string> visited;
    double hel_until{};

    [[nodiscard]] std::uint32_t slots() const {
      return static_cast<std::uint32_t>(std::clamp(5 + highest, 5, 10));
    }
    void observe_rarity(int rarity) {
      const auto before = slots();
      highest = std::max(highest, rarity);
      const auto after = slots();
      if (before == after) {
        return;
      }
      std::map<std::uint32_t, EquipmentEntry> remapped;
      for (auto [slot, item] : equipment) {
        if (slot >= before) {
          item.slot = slot - before + after;
        }
        remapped[item.slot] = item;
      }
      equipment = std::move(remapped);
    }
  };
  std::map<std::string, Account> accounts;
  std::vector<unsigned> numbers;

  TransientStore() : numbers(10000) {
    std::iota(numbers.begin(), numbers.end(), 0);
    std::mt19937_64 random(core::random_seed());
    std::shuffle(numbers.begin(), numbers.end(), random);
  }
  Account* find(const std::string& token) {
    const auto found = accounts.find(token);
    return found == accounts.end() ? nullptr : &found->second;
  }
  const Account* find(const std::string& token) const {
    const auto found = accounts.find(token);
    return found == accounts.end() ? nullptr : &found->second;
  }
  Guest identify(const std::string& token) {
    if (find(token)) {
      return {token, true};
    }
    if (numbers.empty()) {
      throw std::runtime_error("Rift anonymous names exhausted");
    }
    auto identity = core::random_token();
    while (accounts.contains(identity)) {
      identity = core::random_token();
    }
    auto& account = accounts[identity];
    const auto number = std::to_string(numbers.back());
    numbers.pop_back();
    account.name = "Player #" + std::string(4 - number.size(), '0') + number;
    account.settings.auto_activate_bonus = false;
    account.social = {false, false, false, false, false, false};
    return {identity, false};
  }
  static EconomyResult rejected(std::string error) {
    EconomyResult result;
    result.error = std::move(error);
    return result;
  }
  static std::string fingerprint(const EquipmentEntry& item) {
    return ":" + std::to_string(item.slot) + "," + std::to_string(item.type) + "," +
           std::to_string(item.rarity);
  }
  static std::optional<EconomyResult> replay(OperationCache& cache, const std::string& token,
                                             const std::string& key,
                                             const std::string& fingerprint) {
    const auto found = cache.economy.find({token, key});
    if (found == cache.economy.end()) {
      return {};
    }
    if (found->second.fingerprint != fingerprint) {
      return rejected("operation-conflict");
    }
    auto result = static_cast<EconomyResult>(found->second.result);
    result.replayed = true;
    return result;
  }
  static EconomyResult commit(Account& account, OperationCache& cache, const std::string& token,
                              const std::string& key, std::string fingerprint,
                              std::uint32_t consumed = 0) {
    EconomyResult result;
    result.committed = result.success = true;
    result.version = ++account.version;
    result.consumed = consumed;
    NpcResult receipt;
    static_cast<EconomyResult&>(receipt) = result;
    cache.economy[{token, key}] = {std::move(fingerprint), std::move(receipt)};
    return result;
  }
  PickupResult pickup(const PickupClaim& claim, const std::string& rules, OperationCache& cache,
                      std::int64_t maximum) {
    const auto& [token, key, type, rarity, quantity] = claim;
    if (token.empty() || token.size() > limits::token_bytes || key.empty() ||
        key.size() > limits::drop_key_bytes || key.find('\0') != std::string::npos ||
        rules.empty() || rules.size() > limits::rules_version_bytes || type == 0 ||
        type > limits::maximum_petal_type || rarity < 0 || rarity > limits::maximum_rarity ||
        quantity <= 0) {
      return {false, false, 0, 0, "invalid-pickup"};
    }
    auto* account = find(token);
    if (!account) {
      return {false, false, 0, 0, "unknown-account"};
    }
    std::lock_guard lock(cache.mutex);
    if (const auto prior = cache.pickups.find(key); prior != cache.pickups.end()) {
      const auto& previous = prior->second;
      if (previous.account != token) {
        return {false, false, 0, 0, "drop-already-claimed"};
      }
      if (previous.type != type || previous.rarity != rarity || previous.quantity != quantity ||
          previous.rules != rules) {
        return {false, false, 0, 0, "operation-conflict"};
      }
      auto result = previous.result;
      result.replayed = true;
      return result;
    }
    const auto item = Item{type, rarity};
    const auto current = account->inventory.contains(item) ? account->inventory.at(item) : 0;
    if (quantity > maximum || current > maximum - quantity ||
        account->version == static_cast<std::uint64_t>(limits::maximum_version)) {
      return {false, false, 0, 0, "integer-overflow"};
    }
    const auto capacity = 2u * static_cast<unsigned>(std::clamp(5 + std::max(account->highest, rarity), 5, 10));
    if (account->equipment.size() > capacity ||
        static_cast<std::uint64_t>(quantity) > capacity - account->equipment.size()) {
      return {false, false, 0, 0, "rift-loadout-full"};
    }
    account->inventory[item] = current + quantity;
    account->observe_rarity(rarity);
    // The native Rift UI has no inventory panel; pickups occupy its two slot rows.
    auto remaining = quantity;
    for (std::uint32_t slot = 0; remaining && slot < capacity; ++slot) {
      if (account->equipment.contains(slot)) continue;
      account->equipment.emplace(slot, EquipmentEntry{slot, type, rarity});
      --remaining;
    }
    PickupResult result{true, false, ++account->version, current + quantity, {}};
    cache.pickups.emplace(key,
                          OperationCache::Pickup{token, rules, type, rarity, quantity, result});
    cache.notices.emplace(std::pair{token, result.version},
                          PickupOutbox{key, type, rarity, quantity, result.version});
    cache.record_change(token,
                        {result.version, ProfileChange::Kind::pickup, type, rarity, quantity});
    return result;
  }
  EconomyResult change_equipment(const std::string& token, const std::string& key,
                                 std::uint32_t operation, const std::vector<EquipmentEntry>& items,
                                 std::optional<std::uint32_t> loadout,
                                 std::optional<std::size_t> locked_slot, OperationCache& cache) {
    auto* account = find(token);
    if (!account) {
      return rejected("unknown-account");
    }
    if (key.empty() || key.size() > limits::operation_key_bytes || items.empty() ||
        items.size() > limits::maximum_inventory_slots ||
        (loadout && (operation != equipment_operation::select_loadout ||
                     *loadout >= limits::maximum_inventory_slots))) {
      return rejected("invalid-equipment");
    }
    std::string operation_fingerprint = "equipment/1:" + std::to_string(operation);
    if (loadout) {
      operation_fingerprint += ":loadout=" + std::to_string(*loadout);
    }
    for (const auto& item : items) {
      if (item.slot >= 2 * account->slots() || item.type > limits::maximum_petal_type ||
          item.rarity < 0 || item.rarity > limits::maximum_rarity) {
        return rejected("invalid-equipment");
      }
      operation_fingerprint += fingerprint(item);
    }
    std::lock_guard lock(cache.mutex);
    if (const auto prior = replay(cache, token, key, operation_fingerprint)) {
      return *prior;
    }
    auto after = account->equipment;
    std::optional<EquipmentEntry> locked;
    if (locked_slot) {
      if (*locked_slot >= account->slots() || !after.contains(*locked_slot)) {
        return rejected("bandage-locked");
      }
      locked = after.at(*locked_slot);
      if (!loadout &&
          std::ranges::any_of(items, [&](const auto& item) { return item.slot == *locked_slot; })) {
        return rejected("bandage-locked");
      }
    }
    const auto matches = [&](const EquipmentEntry& expected) {
      const auto found = after.find(expected.slot);
      return found == after.end() ? expected.type == 0 : found->second == expected;
    };
    const auto set = [&](const EquipmentEntry& item) {
      if (item.type) {
        after[item.slot] = item;
      } else {
        after.erase(item.slot);
      }
    };
    if ((operation == equipment_operation::equip_from_inventory ||
         operation == equipment_operation::assign_secondary) &&
        items.size() == 1) {
      set(items[0]);
    } else if (operation == equipment_operation::unequip_to_inventory && items.size() == 1 &&
               matches(items[0])) {
      after.erase(items[0].slot);
    } else if (operation == equipment_operation::swap && items.size() == 2 &&
               items[0].slot != items[1].slot && matches(items[0]) && matches(items[1])) {
      set({items[0].slot, items[1].type, items[1].rarity});
      set({items[1].slot, items[0].type, items[0].rarity});
    } else if (operation == equipment_operation::select_loadout) {
      after.clear();
      if (locked) {
        set(*locked);
      }
      auto spare = locked ? account->inventory[{locked->type, locked->rarity}] - 1 : 0;
      for (const auto& item : items) {
        if (locked && item.slot == locked->slot) {
          continue;
        }
        if (locked && item.type == locked->type && item.rarity == locked->rarity && spare-- <= 0) {
          continue;
        }
        set(item);
      }
    } else {
      return rejected("stale-equipment");
    }
    std::map<Item, std::int64_t> used;
    for (const auto& [slot, item] : after) {
      const Item descriptor{item.type, item.rarity};
      const auto owned = account->inventory.find(descriptor);
      if (owned == account->inventory.end() || ++used[descriptor] > owned->second) {
        return rejected("item-not-available");
      }
    }
    if (operation == equipment_operation::unequip_to_inventory && items.front().type) {
      --account->inventory[{items.front().type, items.front().rarity}];
    }
    account->equipment = std::move(after);
    if (loadout) {
      account->settings.selected_loadout = loadout;
    }
    return commit(*account, cache, token, key, std::move(operation_fingerprint));
  }
  EconomyResult consume(const std::string& token, const std::string& key,
                        const EquipmentEntry& item, OperationCache& cache) {
    if (key.empty() || key.size() > limits::operation_key_bytes) {
      return rejected("invalid-operation");
    }
    auto* account = find(token);
    if (!account) {
      return rejected("unknown-account");
    }
    const auto operation_fingerprint = "consume/1" + fingerprint(item);
    std::lock_guard lock(cache.mutex);
    if (const auto prior = replay(cache, token, key, operation_fingerprint)) {
      return *prior;
    }
    const auto equipped = account->equipment.find(item.slot);
    if (equipped == account->equipment.end() || equipped->second != item) {
      return rejected("stale-equipment");
    }
    auto owned = account->inventory.find({item.type, item.rarity});
    if (owned == account->inventory.end() || owned->second == 0) {
      return rejected("item-not-available");
    }
    --owned->second;
    account->equipment.erase(equipped);
    return commit(*account, cache, token, key, operation_fingerprint, 1);
  }
};

}  // namespace florr::store
