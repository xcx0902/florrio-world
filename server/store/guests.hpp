#pragma once

#include <sqlite3.h>

#include "core/talents.hpp"
#include "core/shop_rules.hpp"
#include "store/store_limits.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <span>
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

[[nodiscard]] std::string public_account_id(std::string_view token);

struct Guest {
  // Stable storage identity, which can differ from the current login token.
  std::string token;
  bool restored;
};

struct AccountResult {
  bool success{};
  std::string token, name, error;
};

struct AccountAccess {
  std::string token;
  // Shared by all documents and WAL connections for this login generation.
  std::shared_ptr<const std::atomic<bool>> valid;
  [[nodiscard]] bool revoked() const { return valid && !valid->load(); }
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
  std::string selected_map{};
};

struct InventoryEntry {
  std::uint32_t type{};
  int rarity{};
  std::int64_t count{};
};

struct InventoryDelta {
  std::uint32_t type{};
  int rarity{};
  std::int64_t delta{};
};

// Only mutations whose entire effect on the native profile is known can
// advance a cached version. Other writes leave a gap and force a fresh read.
struct ProfileChange {
  enum class Kind { equipment, pickup, defeat };
  std::uint64_t version{};
  Kind kind{};
  std::uint32_t type{};
  int rarity{};
  std::int64_t quantity{};
  std::int64_t experience{};
};

struct ShopOffer {
  std::uint32_t type{};
  int rarity{};
  std::uint8_t discount{};
  bool operator==(const ShopOffer&) const = default;
};

struct ShopSettings {
  std::array<std::int64_t, 4> rarity_counts{2, 3, 3, 2};
  std::int64_t refresh_seconds{20 * 3600};
};

struct ShopState {
  static constexpr std::int64_t rotation_seconds = 20 * 3600;
  std::int64_t rotation{};
  bool locked{};
  std::vector<ShopOffer> offers;
  double next_refresh_at{};
};

[[nodiscard]] std::uint32_t shop_price(const ShopOffer& offer, const core::ShopRules& rules);

struct AdminUser {
  std::string account, name, created_at, map_id, guild_id, guild_name, guild_tag;
  std::int64_t experience{};
  std::uint64_t version{};
  bool administrator{};
  std::int64_t ban_until{};
  std::uint64_t ban_version{};
  std::uint32_t stars{};
  double hel_until{};
};

struct StarterGrant {
  std::uint64_t version{};
  std::vector<InventoryEntry> inventory;
};

struct ForgeCooldown {
  std::int64_t min_seconds{}, max_seconds{};
};

struct WorldSettings {
  std::uint64_t version{};
  bool allow_guests{true};
  std::uint32_t base_drop_multiplier{1};
  std::vector<InventoryEntry> bug_reward_pool;
  std::uint32_t squad_level_limit{limits::default_squad_level_limit};
  std::uint32_t initial_level{};
  ForgeCooldown forge_cooldown;
  std::uint32_t super_spawn_cooldown_seconds{900};
  std::map<std::uint32_t, std::uint32_t> super_spawn_cooldowns;
  std::uint32_t area_per_mob{1'000'000};
  std::map<std::string, std::uint32_t> area_per_mob_overrides;
  std::uint32_t daily_login_stars{};
  bool cancel_mark_confinement{};
  std::map<std::uint32_t, std::uint32_t> unique_fixed_cooldowns;
  ShopSettings shop;
};

struct AdminResult {
  bool committed{};
  std::string error;
  std::int64_t audit_id{};
};

enum class BulkGrantMode { set, min, add };

struct BulkGrantResult {
  bool committed{};
  std::string error;
  std::size_t updated{};
  std::uint64_t version{};
  std::int64_t audit_id{};
};

struct UserForgedUnique {
  std::uint32_t type{};
  std::int64_t forged_at_ms{};
  std::int64_t ready_at_ms{};
};

struct AdminAuditEntry {
  std::int64_t id{};
  std::string created_at;
  std::string actor_id;
  std::string actor_name;
  std::string action;
  std::string summary;
  std::string target_id;
  std::string target_name;
  bool undoable{};
  std::string undone_at;
  std::string undone_by_id;
  std::string undone_by_name;
};

struct AdminAuditRecord : AdminAuditEntry {
  std::string undo_payload;
};

struct BroadcastRecipient {
  std::string id;
  std::string name;
};

struct BroadcastGrantResult {
  bool committed{};
  std::string error;
  std::size_t affected_accounts{};
  std::size_t updated_entries{};
  std::int64_t audit_id{};
  std::vector<std::string> affected_tokens;
  std::vector<BroadcastRecipient> recipients;
};

struct UndoResult {
  bool committed{};
  std::string error;
  std::string action;
  std::size_t restored_accounts{};
  std::vector<std::string> affected_tokens;
  bool ban_changed{};
  bool hel_changed{};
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
  bool hide_other_petals{};
  std::map<std::uint32_t, std::vector<std::uint8_t>> extra_fields;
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
  bool super_craft_chat{true};
  bool operator==(const SocialSettings&) const = default;
};

struct EconomyResult {
  bool committed{}, replayed{}, success{};
  std::uint64_t version{};
  std::uint32_t produced{}, consumed{};
  std::string error;
  // Retained with the economic receipt so retries use the original Plinko path.
  std::optional<std::uint16_t> plinko_path;
};

struct NpcResult : EconomyResult {
  std::string displaced_account;
  std::int64_t experience_gained{};
};

struct NpcStatus {
  double trade_ready_at{}, oracle_ready_at{};
  double crystal_energy{1}, crystal_updated_at{};
  std::int64_t crystal_debt{}, crystal_decayed_debt{}, crystal_capacity{1};
};

struct ForgeState {
  std::uint32_t type{};
  std::string owner;
  double forged_at{}, ready_at{};
  std::uint64_t forge_count{};
};

struct PublicUnique {
  std::uint32_t type{};
  std::string owner_name, owner_id;
  std::int64_t forged_at_ms{}, ready_at_ms{}, forge_count{};
};

struct CraftRoll {
  double value{};
  std::uint32_t failure_loss{};
};

struct PickupClaim {
  std::string token, key;
  std::uint32_t type;
  int rarity;
  std::int64_t count;
};

struct DefeatReward {
  std::string token, key;
  std::uint32_t type;
  std::uint8_t rarity;
  std::uint32_t experience;
};

struct PickupResult {
  bool committed{};
  bool replayed{};
  std::uint64_t version{};
  std::int64_t count{};
  std::string error;
  std::string displaced_account{};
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
struct PublishProfile {
  std::uint64_t version{};
  std::shared_ptr<const Guild> guild;
  std::string invite_tag, invite_name;
  std::string standalone_guild_tag;
  [[nodiscard]] const std::string& guild_tag() const {
    return guild ? guild->tag : standalone_guild_tag;
  }
};
using PublishProfiles = std::map<std::string, PublishProfile>;
enum class SocialError : std::uint8_t {
  none,
  not_in_guild,
  must_be_leader,
  target_not_in_guild,
  unknown_account,
  name_required,
  already_in_guild,
  invalid_guild_name,
  invalid_guild_tag,
  guild_tag_taken,
  target_self,
  invalid_invite_lifetime,
  guild_full,
  target_not_found,
  pending_guild_invite,
  guild_invite_expired,
  leader_cannot_leave,
  guild_cannot_kick_self,
  invalid_guild_motd,
  block_list_full,
  blocked_player_not_found,
};
struct SocialResult {
  bool committed{};
  SocialError error{SocialError::none};
};

struct OperationCache;
struct TransientStore;

class Guests {
 public:
  PickupResult redeem_rift_reward(const std::string& token, const std::string& receipt_id,
                                   std::uint32_t type, int rarity, double now = -1);
  explicit Guests(const std::filesystem::path& path, bool transient = false);
  ~Guests();
  Guests(const Guests&) = delete;
  Guests& operator=(const Guests&) = delete;
  [[nodiscard]] bool transient() const { return static_cast<bool>(memory_); }
  void reset_score(const std::string& token);
  void add_score(const std::string& token, std::int64_t amount);
  [[nodiscard]] int highest_rarity(const std::string& token) const;
  EconomyResult death_drop(const std::string& token, const std::string& key,
                            const std::vector<EquipmentEntry>& items);
  // Dedicated connection for synchronous world callbacks, owned by this store.
  Guests& simulation_store();
  // A second writer must not hold the simulation reader's mutex during WAL sync.
  // Returns null for a private memory database. The owner must outlive the writer.
  std::unique_ptr<Guests> open_reward_writer();
  std::unique_ptr<Guests> open_account_store();
  // Enable once on the host connection after migration. Hold the returned
  // lock for the full request, including post-commit cache publication.
  void enable_nonblocking_writes();
  [[nodiscard]] std::unique_lock<std::mutex> try_write_access();
  [[nodiscard]] std::unique_lock<std::mutex> background_write_access();
  Guest identify(const std::string& token);
  [[nodiscard]] std::uint32_t stars(const std::string& token) const;
  // The date is computed with a fixed UTC+8 offset, independently of host TZ.
  bool claim_daily_stars(const std::string& token, double now);
  [[nodiscard]] ShopState shop(const std::string& token, const core::ShopRules& rules, double now);
  AdminResult admin_refresh_shop(const std::string& actor, const core::ShopRules& rules,
                                 double now);
  EconomyResult lock_shop(const std::string& token, const std::string& key, bool locked,
                          const core::ShopRules& rules, double now);
  EconomyResult buy_shop_petal(const std::string& token, const std::string& key,
                               const ShopOffer& offer, const core::ShopRules& rules, double now);
  AccountResult register_account(const std::string& name, const std::string& password);
  AccountResult reset_password(const std::string& token, const std::string& password,
                               const std::string& name = {});
  [[nodiscard]] AccountResult account_token(const std::string& name,
                                            const std::string& password) const;
  [[nodiscard]] bool has_account(const std::string& token) const;
  // Login credentials can rotate while the account's storage keys stay stable.
  [[nodiscard]] std::string account_for_token(const std::string& token) const;
  [[nodiscard]] AccountAccess account_access(const std::string& account);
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
  [[nodiscard]] std::optional<std::int64_t> ban_until(const std::string& account, double now) const;
  [[nodiscard]] std::optional<std::uint64_t> ban_version(const std::string& account) const;
  AdminResult admin_ban_user(const std::string& actor, const std::string& account,
                             std::uint64_t version, std::optional<std::int64_t> duration_seconds,
                             double now);
  AdminResult admin_release_hel(const std::string& actor, const std::string& account,
                                bool move_to_garden, double now, bool in_hel = false);
  [[nodiscard]] StarterGrant starter_grant() const;
  [[nodiscard]] WorldSettings world_settings(bool include_lists = false) const;
  [[nodiscard]] std::uint32_t squad_level_limit() const {
    return squad_level_limit_.load(std::memory_order_relaxed);
  }
  AdminResult admin_update_user(const std::string& actor, const std::string& account,
                                std::uint64_t version, const std::vector<InventoryEntry>& inventory,
                                std::optional<std::uint32_t> level,
                                std::optional<std::uint32_t> stars = std::nullopt);
  AdminResult admin_merge_user(const std::string& actor, const std::string& account,
                               const std::vector<InventoryDelta>& deltas,
                               std::optional<std::uint32_t> level,
                               std::optional<std::uint32_t> stars = std::nullopt,
                               std::optional<std::int64_t> stars_delta = std::nullopt);
  BulkGrantResult admin_bulk_grant_user(const std::string& actor, const std::string& account,
                                        std::optional<std::uint64_t> version,
                                        const std::vector<InventoryEntry>& items,
                                        BulkGrantMode mode,
                                        std::optional<std::uint32_t> level = std::nullopt,
                                        std::optional<std::uint32_t> stars = std::nullopt);
  BroadcastGrantResult admin_broadcast_grant(
      const std::string& actor, const std::vector<InventoryEntry>& items, std::uint32_t add_stars,
      const std::optional<std::vector<std::string>>& target_accounts, const std::string& summary,
      const std::string& scope_label, std::optional<std::size_t> random_count = std::nullopt,
      bool exclude_banned = false, double now = 0);
  AdminResult admin_record_audit(const std::string& actor, const std::string& action,
                                 const std::string& summary, const std::string& target_id,
                                 const std::string& target_name, bool undoable,
                                 const std::string& undo_payload);
  [[nodiscard]] std::vector<AdminAuditEntry> admin_audit_logs(
      std::size_t limit = 100, const std::string& action_filter = {}) const;
  [[nodiscard]] std::optional<AdminAuditRecord> admin_audit_record(std::int64_t id) const;
  UndoResult admin_undo_audit(const std::string& actor, std::int64_t id, double now);
  AdminResult admin_mark_audit_undone(const std::string& actor, std::int64_t id);
  [[nodiscard]] std::vector<UserForgedUnique> user_forged_uniques(const std::string& token) const;
  AdminResult admin_update_starter(const std::string& actor, std::uint64_t version,
                                   const std::vector<InventoryEntry>& inventory);
  AdminResult admin_update_settings(
      const std::string& actor, std::uint64_t version, bool allow_guests,
      std::int64_t base_drop_multiplier,
      const std::optional<std::vector<InventoryEntry>>& reward_pool = std::nullopt,
      std::optional<std::int64_t> squad_level_limit = std::nullopt,
      std::optional<std::int64_t> initial_level = std::nullopt,
      std::optional<ForgeCooldown> forge_cooldown = std::nullopt,
      std::optional<std::int64_t> super_spawn_cooldown_seconds = std::nullopt,
      const std::optional<std::map<std::uint32_t, std::uint32_t>>& super_spawn_cooldowns =
          std::nullopt,
      std::optional<std::int64_t> area_per_mob = std::nullopt,
      const std::optional<std::map<std::string, std::uint32_t>>& area_per_mob_overrides =
          std::nullopt,
      std::optional<std::int64_t> daily_login_stars = std::nullopt,
      std::optional<bool> cancel_mark_confinement = std::nullopt,
      const std::optional<std::map<std::uint32_t, std::uint32_t>>& unique_fixed_cooldowns =
          std::nullopt,
      const std::optional<ShopSettings>& shop = std::nullopt);
  [[nodiscard]] std::vector<PublicUnique> public_uniques() const;
  AdminResult admin_update_unique(const std::string& actor, std::int64_t type,
                                  std::uint64_t forge_count, std::int64_t ready_at_ms,
                                  std::int64_t remaining_seconds, double now);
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
  [[nodiscard]] std::uint32_t equipment_slots(const std::string& token) const;
  // End the run's temporary Bandage capacity, preserving primary/reserve positions.
  bool settle_equipment_slots(const std::string& token);
  EconomyResult consume_equipped(const std::string& token, const std::string& key,
                                 const EquipmentEntry& item);
  // Counts include equipped copies; all mutations serialize with pickup transactions.
  EconomyResult change_equipment(const std::string& token, const std::string& key,
                                 std::uint32_t operation, const std::vector<EquipmentEntry>& items,
                                 std::optional<std::uint32_t> loadout_index = std::nullopt,
                                 std::optional<std::size_t> locked_slot = std::nullopt);
  [[nodiscard]] PlayerSettings settings(const std::string& token) const;
  // Settings merge the supplied saved slots without consuming or equipping items.
  // A saved descriptor can outlive ownership; applying it still validates inventory.
  EconomyResult save_settings(const std::string& token, const std::string& key,
                              const std::vector<SavedLoadout>& loadouts,
                              std::optional<bool> auto_save = std::nullopt,
                              std::optional<bool> auto_activate_bonus = std::nullopt,
                              const std::map<std::uint32_t, std::vector<std::uint8_t>>&
                                  extra_fields = {});
  [[nodiscard]] Bonus bonus(const std::string& token) const;
  [[nodiscard]] std::map<std::string, std::uint32_t> active_bonuses(double now) const;
  EconomyResult activate_bonus(const std::string& token, const std::string& key, double now);
  [[nodiscard]] SocialSettings social_settings(const std::string& token) const;
  bool save_social_settings(const std::string& token, const SocialSettings& settings);
  EconomyResult craft(const std::string& token, const std::string& key, std::uint32_t type,
                      int rarity, std::uint32_t selected, std::uint32_t observed_count,
                      const std::function<CraftRoll()>& next_roll);
  EconomyResult plinko(const std::string& token, const std::string& key, std::uint32_t roll,
                       std::uint32_t type, int rarity,
                       const std::function<std::uint32_t()>& next_path);
  [[nodiscard]] NpcStatus npc_status(const std::string& token, double now) const;
  [[nodiscard]] std::vector<ForgeState> forge_states() const;
  NpcResult trade(const std::string& token, const std::string& key, std::uint32_t type,
                  int rarity, double now);
  NpcResult oracle_craft(const std::string& token, const std::string& key, std::uint32_t type,
                         int rarity, double now);
  NpcResult forge(const std::string& token, const std::string& key, std::uint32_t type,
                  double now);
  NpcResult absorb(const std::string& token, const std::string& key,
                   const std::vector<InventoryEntry>& items, double now);
  NpcResult assemble(const std::string& token, const std::string& key,
                     std::uint32_t recipe_index, int rarity, double now);
  NpcResult assemble(const std::string& token, const std::string& key,
                     std::uint32_t recipe_index, int rarity, std::uint32_t count, double now);

  // `drop_key` is a server-generated world identity, shared by every
  // claimant. Never use a client request number or a wire handle here.
  PickupResult pickup(const std::string& token, const std::string& drop_key, std::uint32_t type,
                      int rarity, std::int64_t count = 1,
                      const std::string& rules_version = "pickup/1");
  std::vector<bool> claim_pickups(std::span<const PickupClaim> claims,
                                  const std::string& rules_version);
  void record_mob_defeats(std::span<const DefeatReward> rewards);
  [[nodiscard]] std::vector<InventoryEntry> inventory(const std::string& token) const;
  // Administrative balances exclude Titan-owned uniques.
  [[nodiscard]] std::vector<InventoryEntry> administrative_inventory(
      const std::string& token) const;
  void record_mob_defeat(const std::string& token, const std::string& key, std::uint32_t type,
                         std::uint8_t rarity, std::uint32_t experience);
  [[nodiscard]] std::vector<MobDefeatCount> mob_defeats(const std::string& token) const;
  [[nodiscard]] bool profile_changes(const std::string& token, std::uint64_t from,
                                     std::uint64_t through, std::vector<ProfileChange>& out) const;
  [[nodiscard]] std::int64_t experience(const std::string& token) const;
  [[nodiscard]] core::TalentSet talents(const std::string& token) const;
  // An absent ID resets all talents. Individual refunds also remove dependants.
  // Uses the same in-memory replay cache as equipment and crafting.
  EconomyResult change_talents(const std::string& token, const std::string& key,
                              std::optional<std::uint32_t> talent, bool unlock = true,
                              std::uint32_t minimum_slots = 0);
  // The permanent nickname is empty until the original client's name dialog
  // commits once. A committed name is never replaced by a later request.
  [[nodiscard]] std::string name(const std::string& token) const;
  NameResult set_name(const std::string& token, const std::string& name);
  [[nodiscard]] std::uint64_t profile_version(const std::string& token) const;
  // Tag-only accounts share the read transaction but do not load profiles or rosters.
  [[nodiscard]] PublishProfiles publish_profiles(
      std::span<const std::string> accounts,
      std::span<const std::string> guild_tag_accounts = {}) const;
  [[nodiscard]] std::uint64_t pickup_count() const;
  // Called between world steps with all keys that can still be resubmitted.
  void prune_operations(const std::set<std::string>& retryable,
                        const std::set<std::string>& recipients);
  // Notifications are available only after the inventory and operation commit.
  [[nodiscard]] std::vector<PickupOutbox> pending_pickups(const std::string& token,
                                                          std::size_t limit =
                                                              limits::maximum_progress_notice_batch,
                                                          std::uint64_t after_version = 0) const;
  [[nodiscard]] std::optional<std::vector<PickupOutbox>> try_pickup_range(
      const std::string& token, std::uint64_t after, std::uint64_t through) const;
  // A busy cache or a full page leaves work for a subsequent receipt.
  bool acknowledge_pickups_through(const std::string& token, std::uint64_t version);
  void acknowledge_pickup(const std::string& token, const std::string& drop_key);
  [[nodiscard]] std::optional<WorldProgress> world_progress(const std::string& token) const;
  [[nodiscard]] std::vector<std::string> visited_maps(const std::string& token) const;
  void save_world_progress(const std::string& token, const WorldProgress& progress);
  [[nodiscard]] double hel_until(const std::string& token) const;
  // Commit discovery, home selection and the absolute Mark deadline together.
  void mark_in_hel(const std::string& token, double until);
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
  Guests() = default;
  class WalCheckpointer;
  std::unique_ptr<WalCheckpointer> checkpointer_;
  std::unique_ptr<Guests> simulation_;
  std::unique_ptr<TransientStore> memory_;
  sqlite3* db_{};
  bool nonblocking_writes_{};
  mutable std::mutex mutex_;
  mutable std::uint64_t bonus_revision_{};
  mutable double bonus_read_time_{-1};
  mutable std::map<std::string, Bonus> recent_bonuses_;
  std::atomic<std::uint32_t> squad_level_limit_{limits::default_squad_level_limit};
  std::uint64_t guild_revision_{};
  std::shared_ptr<OperationCache> operations_;
  bool ensure_starter_locked(const std::string& token);
  NameResult set_name_locked(const std::string& token, const std::string& value);
};
}  // namespace florr::store
