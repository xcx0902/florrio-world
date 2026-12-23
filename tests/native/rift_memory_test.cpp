#include "store/guests.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <set>
#include <stdexcept>

namespace {
using florr::store::EquipmentEntry;
using florr::store::Guests;

void require(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

std::int64_t balance(Guests& store, const std::string& token, std::uint32_t type, int rarity) {
  const auto inventory = store.inventory(token);
  const auto item = std::ranges::find_if(
      inventory, [&](const auto& value) { return value.type == type && value.rarity == rarity; });
  return item == inventory.end() ? 0 : item->count;
}

void memory_lifecycle() {
  const auto absent = std::filesystem::temp_directory_path() /
                      ("rift-memory-" + florr::store::public_account_id("no-database"));
  require(!std::filesystem::exists(absent), "Test database fixture must not exist");
  {
    Guests store(absent / "accounts.sqlite", true);
    require(store.transient(), "Rift must select transient storage");
    require(&store.simulation_store() == &store, "Memory simulation uses the same store");
    require(!store.open_account_store() && !store.open_reward_writer(),
            "Memory storage never creates SQLite connections");
    store.enable_nonblocking_writes();
    {
      auto admission = store.try_write_access();
      require(admission.owns_lock(), "Memory writer admission remains available");
    }
    const auto guest = store.identify("ignored-world-token");
    require(!guest.restored && guest.token != "ignored-world-token",
            "World bearer tokens never restore a Rift account");
    require(store.identify(guest.token).restored, "A match bearer restores its own memory account");
    const auto name = store.name(guest.token);
    require(name.size() == 12 && name.starts_with("Player #") &&
                name.find_first_not_of("0123456789", 8) == std::string::npos,
            "Native Rift anonymous name has four decimal digits");
    std::set<std::string> names{name};
    for (int i = 0; i < 200; ++i) {
      names.insert(store.name(store.identify({}).token));
    }
    require(names.size() == 201, "Every anonymous name is unique within a process");
    require(!store.set_name(guest.token, "Replacement").committed &&
                store.name(guest.token) == name,
            "Anonymous match names cannot be replaced");
    require(balance(store, guest.token, 1, 0) == 4 && balance(store, guest.token, 5, 0) == 1 &&
                store.equipment(guest.token).size() == 5 && store.equipment_slots(guest.token) == 5,
            "Rift starter is four Common Basics and one Common Rose");
    require(store.talents(guest.token).empty() && store.experience(guest.token) == 0,
            "Rift does not import world progression");
    require(store.world_settings().allow_guests && store.public_uniques().empty() &&
                store.forge_states().empty() && store.active_bonuses(0).empty() &&
                !store.ban_until(guest.token, 0) && !store.has_passkey(guest.token) &&
                !store.guild(guest.token) && store.guild_tag(guest.token).empty(),
            "Non-match profile fields have safe defaults");
    require(!store.register_account("RiftUser", "test-password").success &&
                !store.craft(guest.token, "craft", 1, 0, 5, 5, {}).committed,
            "Persistent account and crafting features are unavailable");
  }
  require(!std::filesystem::exists(absent),
          "Rift construction, transactions and destruction never create a database directory");
}

void transactions() {
  Guests store("/not-a-database/rift.sqlite", true);
  const auto token = store.identify({}).token;
  const auto other = store.identify({}).token;
  require(store
              .change_equipment(token, "reserve", florr::store::equipment_operation::swap,
                                {{0, 1, 0}, {5, 0, 0}})
              .committed,
          "Secondary loadouts use their own slot row");
  const auto initial = store.profile_version(token);
  require(store.pickup(token, "drop", 4, 3, 2).committed, "Memory pickup commits");
  require(store.pickup(token, "drop", 4, 3, 2).replayed && balance(store, token, 4, 3) == 2,
          "Retrying a pickup never duplicates it");
  require(!store.pickup(other, "drop", 4, 3, 2).committed &&
              !store.pickup(token, "drop", 4, 3, 3).committed,
          "A pickup has one owner and an immutable payload");
  require(store.highest_rarity(token) == 3 && store.equipment_slots(token) == 8,
          "Highest obtained rarity expands both loadout rows");
  require(std::ranges::any_of(store.equipment(token),
                              [](const auto& item) {
                                return item.slot == 5 && item.type == 4 && item.rarity == 3;
                              }),
          "Rift pickup is immediately visible in the native loadout");
  require(!store.pickup(token, "full", 6, 0, 10).committed,
          "A pickup that cannot fit the two native slot rows is rejected");
  const auto notices = store.pending_pickups(token);
  require(notices.size() == 1 && notices.front().key == "drop" &&
              notices.front().version == initial + 1,
          "Pickup receipt publishes the committed version");
  const auto equipped = store.change_equipment(
      token, "equip", florr::store::equipment_operation::swap, {{0, 4, 3}, {8, 1, 0}});
  require(equipped.committed &&
              store
                  .change_equipment(token, "equip",
                                    florr::store::equipment_operation::swap,
                                    {{0, 4, 3}, {8, 1, 0}})
                  .replayed,
          "Equipment changes preserve replay protection");
  require(!store
               .change_equipment(token, "overdraw",
                                 florr::store::equipment_operation::select_loadout,
                                 {{0, 4, 3}, {1, 4, 3}, {2, 4, 3}})
               .committed,
          "A loadout cannot equip more copies than the inventory owns");
  const auto lost = store.death_drop(token, "death", {{5, 4, 3}, {8, 4, 3}});
  const auto lost_retry = store.death_drop(token, "death", {{5, 4, 3}, {8, 4, 3}});
  require(lost.committed && lost.consumed == 2 && balance(store, token, 4, 3) == 0 &&
              store.equipment_slots(token) == 8 &&
              std::ranges::none_of(store.equipment(token),
                                   [](const auto& item) { return item.type == 4; }),
          "Death removes petals and excess equipment without shrinking unlocked slots");
  require(lost_retry.replayed,
          "Death drops are exactly once");
  require(!store.death_drop(token, "invalid-death", {{0, 1, 0}, {1, 4, 3}}).committed &&
              balance(store, token, 1, 0) == 4,
          "An invalid death batch never partially consumes inventory");
  store.record_mob_defeat(token, "defeat", 2, 1, 100);
  store.record_mob_defeat(token, "defeat", 2, 1, 100);
  require(store.experience(token) == 100 && store.mob_defeats(token).front().count == 1,
          "Defeat score commits once");
  store.add_score(token, 90);
  require(store.experience(token) == 190, "PvP can add authoritative score");
  store.reset_score(token);
  require(store.experience(token) == 0 && balance(store, token, 1, 0) == 4,
          "Self revive clears score but keeps remaining petals");
  const std::vector<florr::store::SavedLoadout> presets{{0, {{0, 1, 0}}, 1.5F}};
  require(
      store.save_settings(token, "settings", presets, false, std::nullopt, {{11, {1}}}).committed &&
          store.save_settings(token, "settings", presets, false, std::nullopt, {{11, {1}}})
              .replayed &&
          store.settings(token).loadouts == presets && !store.settings(token).auto_save &&
          store.settings(token).hide_other_petals,
      "Native saved loadouts and preferences are transient");
  store.save_world_progress(token, {"br/main", {}, {}, 0, 0, 0, true, "br/main"});
  require(store.world_progress(token)->map_id == "br/main" &&
              store.visited_maps(token) == std::vector<std::string>{"br/main"},
          "Map progress exists only in memory");
  store.mark_in_hel(token, 30);
  require(store.hel_until(token) == 30 && store.world_progress(token)->map_id == "br/hel",
          "Hel transfer metadata remains match-local");
}
}  // namespace

int main() {
  try {
    memory_lifecycle();
    transactions();
    std::cout << "Rift memory tests passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
