#pragma once

#include "store/guests.hpp"

namespace florr::store {

// Shared account queries run under the caller's store lock and transaction.
bool bounded_text(const std::string& value, std::size_t maximum);
bool valid_nickname(const std::string& value);
bool administrator(sqlite3* db, const std::string& token);
bool has_profile(sqlite3* db, const std::string& token);
std::int64_t owned(sqlite3* db, const std::string& token, std::int64_t type, int rarity);
std::int64_t usable_owned(sqlite3* db, const std::string& token, std::int64_t type, int rarity);
std::int64_t protected_owned(sqlite3* db, const std::string& token, std::int64_t type);
void set_protected_owned(sqlite3* db, const std::string& token, std::int64_t type,
                         std::int64_t count);
bool global_crown_type(std::uint32_t type);
bool transfer_crown_holder(sqlite3* db, std::uint32_t type, const std::string& account,
                           std::string& error);
void reconcile_crown_holders(sqlite3* db);
void set_balance(sqlite3* db, const std::string& token, std::int64_t type, int rarity,
                 std::int64_t count);
void insert_equipment(sqlite3* db, const std::string& token, std::uint32_t slot, std::int64_t type,
                      int rarity);
std::vector<EquipmentEntry> read_equipment(sqlite3* db, const std::string& token);
std::uint32_t read_equipment_slots(sqlite3* db, const std::string& token);
core::TalentSet read_talents(sqlite3* db, const std::string& token);
bool within_talent_budget(const core::TalentSet& talents, std::uint32_t level);
enum class InventoryCheck {
  required,
  already_owned
};
void remap_equipment(sqlite3* db, const std::string& token, std::uint32_t old_slots,
                     std::uint32_t new_slots, InventoryCheck check);

}  // namespace florr::store
