#pragma once

#include <sqlite3.h>

#include "core/talents.hpp"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace florr::store {

// Stored in equipment/1 operation fingerprints; independent of client wire IDs.
namespace equipment_operation {
inline constexpr std::uint32_t swap = 2;
inline constexpr std::uint32_t select_loadout = 10;
inline constexpr std::uint32_t equip_from_inventory = 12;
inline constexpr std::uint32_t assign_secondary = 14;
inline constexpr std::uint32_t unequip_to_inventory = 23;
}  // namespace equipment_operation

struct Guest {
  std::string token;
  bool restored;
};

struct AccountResult {
  bool success{};
  std::string token, name, error;
};

struct Passkey {
  std::string credential_id, account, public_key, user_handle;
  std::int32_t algorithm{};
  std::uint32_t sign_count{};
};
struct WorldProgress {
  std::string map_id, checkpoint_map, checkpoint_id;
  int tier{};
  std::uint64_t last_touched{}, death_count{};
  bool eligible{true};
};

struct InventoryEntry {
  std::uint32_t type{};
  int rarity{};
  std::int64_t count{};
};

struct AdminUser {
  std::string account, name, created_at, map_id, guild_id, guild_name, guild_tag;
  std::int64_t experience{};
  std::uint64_t version{};
  bool administrator{};
};

struct StarterGrant {
  std::uint64_t version{};
  std::vector<InventoryEntry> inventory;
};

struct WorldSettings {
  std::uint64_t version{};
  bool allow_guests{true};
  std::uint32_t base_drop_multiplier{1};
  std::vector<InventoryEntry> bug_reward_pool;
};

struct AdminResult {
  bool committed{};
  std::string error;
};

struct BugReward {
  std::uint32_t type{};
  int rarity{};
  std::string granted_at;
};

struct BugReport {
  std::int64_t id{};
  std::string username, title, description, status, created_at, updated_at;
  std::int64_t version{};
  std::int64_t reply_count{};
  std::optional<BugReward> reward;
};

struct BugReply {
  std::int64_t id{};
  std::string username, content, created_at;
};

struct BugReplies {
  std::vector<BugReply> replies;
  std::int64_t total{};
};

struct BugResult {
  std::int64_t id{};
  std::string error;
};

[[nodiscard]] bool valid_bug_status(std::string_view status);

struct MobDefeatCount {
  std::uint32_t type{};
  std::uint8_t rarity{};
  std::uint32_t count{};
};

struct EquipmentEntry {
  std::uint32_t slot{};
  std::uint32_t type{};
  int rarity{};
  bool operator==(const EquipmentEntry&) const = default;
};

struct SavedLoadout {
  std::uint32_t index{};
  std::vector<EquipmentEntry> equipment;
  float zoom{1};
  bool operator==(const SavedLoadout&) const = default;
};

struct PlayerSettings {
  std::vector<SavedLoadout> loadouts;
  bool auto_save{true};
  std::optional<std::uint32_t> selected_loadout;
  bool auto_activate_bonus{true};
};

struct Bonus {
  static constexpr double duration = 3600;
  static constexpr double cooldown = 82800;
  static constexpr double streak_expiry = 165600;
  std::optional<double> activated_at;
  // Completed activations in the seven-bonus cycle (1..7); zero before the first.
  std::uint32_t streak{};
  [[nodiscard]] bool available(double now) const;
  [[nodiscard]] std::uint32_t multiplier(double now) const;
};

struct SocialSettings {
  bool auto_join_squads{false};
  bool receive_squad_invites{true};
  bool local_chat{true};
  bool whispers{true};
  bool squad_chat{true};
  bool guild_chat{true};
  bool operator==(const SocialSettings&) const = default;
};

struct EconomyResult {
  bool committed{}, replayed{}, success{};
  std::uint64_t version{};
  std::uint32_t produced{}, consumed{};
  std::string error;
};

struct CraftRoll {
  double value{};
  std::uint32_t failure_loss{};
};

struct PickupResult {
  bool committed{};
  bool replayed{};
  std::uint64_t version{};
  std::int64_t count{};
  std::string error;
};

struct PickupOutbox {
  std::string key;
  std::uint32_t type{};
  int rarity{};
  std::int64_t count{};
  std::uint64_t version{};
};

struct NameResult {
  bool committed{};
  bool replayed{};
  std::uint64_t version{};
  std::string name;
  std::string error;
};

// Accounts below are internal store keys. Project public IDs before sending
// members or block lists to a client; these keys are guest bearer credentials.
struct GuildMember {
  std::string account, name;
  std::int64_t experience{};
};
struct Guild {
  std::string id, name, tag, motd, leader;
  std::vector<GuildMember> members;
};
struct SocialResult {
  bool committed{};
  std::string error;
};

class Guests {
 public:
  explicit Guests(const std::filesystem::path& path);
  ~Guests();
  Guests(const Guests&) = delete;
  Guests& operator=(const Guests&) = delete;
  Guest identify(const std::string& token);
  AccountResult register_account(const std::string& name, const std::string& password);
  [[nodiscard]] AccountResult account_token(const std::string& name,
                                            const std::string& password) const;
  [[nodiscard]] bool has_account(const std::string& token) const;
  [[nodiscard]] bool is_admin(const std::string& token) const;
  [[nodiscard]] std::vector<BugReport> bug_reports(std::int64_t before,
                                                   const std::string& status) const;
  BugResult report_bug(const std::string& actor, const std::string& title,
                       const std::string& description);
  [[nodiscard]] std::optional<BugReplies> bug_replies(std::int64_t bug, std::int64_t before) const;
  BugResult reply_to_bug(const std::string& actor, std::int64_t bug, const std::string& content);
  AdminResult reward_bug(const std::string& actor, std::int64_t bug);
  AdminResult moderate_bug(const std::string& actor, std::int64_t id, std::int64_t version,
                           const std::optional<std::string>& status);
  [[nodiscard]] std::vector<AdminUser> admin_users() const;
  [[nodiscard]] StarterGrant starter_grant() const;
  [[nodiscard]] WorldSettings world_settings(bool include_reward_pool = false) const;
  AdminResult admin_update_user(const std::string& actor, const std::string& account,
                                std::uint64_t version, const std::vector<InventoryEntry>& inventory,
                                std::optional<std::uint32_t> level);
  AdminResult admin_update_starter(const std::string& actor, std::uint64_t version,
                                   const std::vector<InventoryEntry>& inventory);
  AdminResult admin_update_settings(
      const std::string& actor, std::uint64_t version, bool allow_guests,
      std::int64_t base_drop_multiplier,
      const std::optional<std::vector<InventoryEntry>>& reward_pool = std::nullopt);
  [[nodiscard]] bool has_passkey(const std::string& token) const;
  [[nodiscard]] std::optional<Passkey> passkey(const std::string& credential_id) const;
  bool add_passkey(const Passkey& credential);
  // Compare-and-swap serializes assertion counters across sockets/processes.
  bool advance_passkey_counter(const std::string& credential_id, std::uint32_t previous,
                               std::uint32_t next);
  // Inventory counts include equipped copies. The first admission grants the
  // starter once, including for accounts created before starter grants existed.
  bool ensure_starter(const std::string& token);
  [[nodiscard]] std::vector<EquipmentEntry> equipment(const std::string& token) const;
  // Counts include equipped copies; all mutations serialize with pickup transactions.
  EconomyResult change_equipment(const std::string& token, const std::string& key,
                                 std::uint32_t operation, const std::vector<EquipmentEntry>& items,
                                 std::optional<std::uint32_t> loadout_index = std::nullopt);
  [[nodiscard]] PlayerSettings settings(const std::string& token) const;
  // Settings merge the supplied saved slots without consuming or equipping items.
  // A saved descriptor can outlive ownership; applying it still validates inventory.
  EconomyResult save_settings(const std::string& token, const std::string& key,
                              const std::vector<SavedLoadout>& loadouts,
                              std::optional<bool> auto_save = std::nullopt,
                              std::optional<bool> auto_activate_bonus = std::nullopt);
  [[nodiscard]] Bonus bonus(const std::string& token) const;
  EconomyResult activate_bonus(const std::string& token, const std::string& key, double now);
  [[nodiscard]] SocialSettings social_settings(const std::string& token) const;
  bool save_social_settings(const std::string& token, const SocialSettings& settings);
  EconomyResult craft(const std::string& token, const std::string& key, std::uint32_t type,
                      int rarity, std::uint32_t selected, std::uint32_t observed_count,
                      const std::function<CraftRoll()>& next_roll);

  // `drop_key` is a server-generated persistent identity, shared by every
  // claimant. Never use a client request number or a wire handle here.
  PickupResult pickup(const std::string& token, const std::string& drop_key, std::uint32_t type,
                      int rarity, std::int64_t count = 1,
                      const std::string& rules_version = "w2-local-pickup/1");
  [[nodiscard]] std::vector<InventoryEntry> inventory(const std::string& token) const;
  void record_mob_defeat(const std::string& token, const std::string& key, std::uint32_t type,
                         std::uint8_t rarity, std::uint32_t experience);
  [[nodiscard]] std::vector<MobDefeatCount> mob_defeats(const std::string& token) const;
  [[nodiscard]] std::int64_t experience(const std::string& token) const;
  [[nodiscard]] core::TalentSet talents(const std::string& token) const;
  // An absent ID resets all talents. Individual refunds also remove dependants.
  // Uses the same durable request ledger as equipment and crafting.
  EconomyResult change_talents(const std::string& token, const std::string& key,
                              std::optional<std::uint32_t> talent, bool unlock = true);
  // The permanent nickname is empty until the original client's name dialog
  // commits once. A committed name is never replaced by a later request.
  [[nodiscard]] std::string name(const std::string& token) const;
  NameResult set_name(const std::string& token, const std::string& name);
  [[nodiscard]] std::uint64_t profile_version(const std::string& token) const;
  [[nodiscard]] std::uint64_t pickup_count() const;
  // Notifications are available only after the inventory and operation commit.
  [[nodiscard]] std::vector<PickupOutbox> pending_pickups(const std::string& token,
                                                          std::size_t limit = 128) const;
  void acknowledge_pickup(const std::string& token, const std::string& drop_key);
  [[nodiscard]] std::optional<WorldProgress> world_progress(const std::string& token) const;
  [[nodiscard]] std::vector<std::string> visited_maps(const std::string& token) const;
  void save_world_progress(const std::string& token, const WorldProgress& progress);
  [[nodiscard]] std::optional<std::string> account_by_name(const std::string& name) const;
  [[nodiscard]] std::optional<std::string> account_by_public_id(const std::string& id) const;
  [[nodiscard]] std::optional<Guild> guild(const std::string& token) const;
  [[nodiscard]] std::string guild_tag(const std::string& token) const;
  [[nodiscard]] std::uint64_t guild_revision() const;
  [[nodiscard]] std::optional<Guild> guild_invite(const std::string& token) const;
  SocialResult create_guild(const std::string& actor, const std::string& name,
                            const std::string& tag);
  // Lifetime is a server policy, independently of the persisted absolute expiry.
  SocialResult invite_guild(const std::string& actor, const std::string& target,
                            std::int64_t lifetime_seconds = 60);
  SocialResult accept_guild(const std::string& actor);
  SocialResult leave_guild(const std::string& actor);
  SocialResult kick_guild(const std::string& actor, const std::string& target);
  SocialResult transfer_guild(const std::string& actor, const std::string& target);
  SocialResult set_guild_motd(const std::string& actor, const std::string& text);
  [[nodiscard]] std::vector<std::string> blocked_accounts(const std::string& actor) const;
  SocialResult set_blocked(const std::string& actor, const std::string& target, bool blocked);
  std::size_t clear_blocks(const std::string& actor);

 private:
  sqlite3* db_{};
  mutable std::mutex mutex_;
  std::uint64_t guild_revision_{};
  bool ensure_starter_locked(const std::string& token);
};
}  // namespace florr::store
