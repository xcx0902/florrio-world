#pragma once

#include "store/guests.hpp"

#include <array>

namespace florr::store {

// One cache per open save. BEGIN IMMEDIATE serializes writers across connections.
// Prepare nodes before COMMIT and publish them under the cache lock so a reader
// observing a new profile version can also see its notifications.
struct OperationCache {
  struct Pickup {
    std::string account, rules;
    std::uint32_t type;
    int rarity;
    std::int64_t quantity;
    PickupResult result;
  };
  struct Economy {
    std::string fingerprint;
    NpcResult result;
  };
  using Pickups = std::map<std::string, Pickup>;
  using Notices = std::map<std::pair<std::string, std::uint64_t>, PickupOutbox>;
  using EconomyLog = std::map<std::pair<std::string, std::string>, Economy>;

  // Background writers can wait here. A game frame must acquire admission
  // before changing any session state, even if it spans several transactions.
  std::mutex writer;
  std::mutex mutex;
  Pickups pickups;
  Notices notices;
  std::set<std::string> defeats;
  EconomyLog economy;
  std::atomic<std::uint64_t> bonus_revision{};
  std::map<std::string, std::weak_ptr<std::atomic<bool>>> account_access;
  // Allocate on first profile read, never after a writer has committed. The
  // ring is independent of pickup acknowledgements and shared by WAL writers.
  std::map<std::string, std::array<ProfileChange, 32>> profile_history;

  void record_change(const std::string& account, ProfileChange change) {
    const auto found = profile_history.find(account);
    if (found == profile_history.end()) return;
    auto& history = found->second;
    history[change.version % history.size()] = change;
  }
};

}  // namespace florr::store
