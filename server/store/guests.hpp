#pragma once

#include <sqlite3.h>

#include "core/gameplay_tuning.hpp"
#include "core/npc_rules.hpp"
#include "core/progression.hpp"
#include "core/talents.hpp"
#include "core/shop_rules.hpp"
#include "store/store_limits.hpp"

#include <algorithm>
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
#include <unordered_map>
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

struct LockedShopGroup {
  std::string signature;
  std::int64_t rotation{};
  std::vector<ShopOffer> offers;
  std::size_t account_count{};
  std::size_t half_off_count{};
  std::vector<std::string> sample_names;
  std::vector<std::string> sample_ids;
};

struct ShopUnlockResult {
  bool committed{};
  std::string error;
  std::int64_t audit_id{};
  std::size_t unlocked_accounts{};
  std::size_t matched_groups{};
  std::vector<std::string> affected_tokens;
};

struct ShopSettings {
  std::array<std::int64_t, core::shop_rarity_count> rarity_counts{0, 0, 0, 0, 2, 3, 3, 2, 0, 0};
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
  bool has_gameplay{};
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
  core::GameplayTuning gameplay_tuning;
  std::optional<std::uint32_t> level_cap;
  std::optional<std::uint32_t> tp_multiplier;
};

enum class LevelAdjustMode { set, cap, delta, scale };

struct BroadcastLevelResult {
  bool committed{};
  std::string error;
  std::size_t affected_accounts{};
  std::size_t talents_reset{};
  std::int64_t audit_id{};
  std::vector<std::string> affected_tokens;
};

struct BatchBanResult {
  bool committed{};
  std::string error;
  std::size_t affected_accounts{};
  std::size_t skipped_admins{};
  std::int64_t audit_id{};
  std::vector<std::string> affected_tokens;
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

struct Suggestion {
  std::int64_t id{};
  std::string username, title, description, category, status, admin_note, created_at, updated_at;
  std::optional<std::int64_t> merged_into;
  std::int64_t version{};
  std::int64_t votes{};
  bool voted{};
  std::optional<BugReward> reward;
};

struct SuggestionResult {
  std::int64_t id{};
  std::string error;
};

struct SuggestionVoteResult {
  bool voted{};
  std::int64_t votes{};
  std::string error;
};

[[nodiscard]] bool valid_bug_status(std::string_view status);
[[nodiscard]] bool valid_suggestion_status(std::string_view status);
[[nodiscard]] bool valid_suggestion_category(std::string_view category);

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
  bool equip_drops{true};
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

struct PlayerUiPreferences {
  bool auto_switch_talents{false};
  bool hide_low_rarity_drops{false};
  int active_talent_preset{-1};
  bool operator==(const PlayerUiPreferences&) const = default;
};

struct TalentPreset {
  std::uint32_t slot{};
  core::TalentSet talents;
  bool operator==(const TalentPreset&) const = default;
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
  double save_roll{1.0};
};

struct PickupClaim {
  std::string token, key;
  std::uint32_t type;
  int rarity;
  std::int64_t count;
  bool auto_equip{false};
  bool stackable{true};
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
enum class GuildSquadPolicy : std::uint8_t {
  open = 0,
  outbound_only = 1,
  whitelist = 2,
  blacklist = 3,
};
enum class GuildSquadScope : std::uint8_t {
  self = 0,
  alliance = 1,
  sub_guilds = 2,
  selected = 3,
};
enum class GuildSquadListKind : std::uint8_t {
  whitelist = 0,
  blacklist = 1,
  both = 2,
};
struct GuildSquadRule {
  GuildSquadPolicy policy{GuildSquadPolicy::open};
  std::vector<std::string> whitelist_ids;
  std::vector<std::string> blacklist_ids;
  bool operator==(const GuildSquadRule&) const = default;
};
struct GuildMember {
  std::string account, name;
  std::int64_t experience{};
  bool officer{};
  std::string guild_id;
  std::string guild_name;
  std::string guild_tag;
  bool sub_guild{};
  bool guild_leader{};
  std::string public_id;
};
struct Guild {
  std::string id, name, tag, motd, leader;
  std::string leader_public_id;
  std::vector<GuildMember> members;
  std::string parent_guild_id;
  std::string parent_guild_name;
  std::string parent_guild_tag;
  std::vector<std::string> sub_guild_names;
  std::vector<std::string> sub_guild_tags;
  std::vector<GuildMember> alliance_members;
  GuildSquadPolicy squad_policy{GuildSquadPolicy::open};
  std::vector<std::string> squad_whitelist_ids;
  std::vector<std::string> squad_whitelist_labels;
  std::vector<std::string> squad_blacklist_ids;
  std::vector<std::string> squad_blacklist_labels;
  std::map<std::string, GuildSquadRule> alliance_squad_rules;
  [[nodiscard]] const std::vector<GuildMember>& roster_members() const {
    return alliance_members.empty() ? members : alliance_members;
  }
  [[nodiscard]] const std::string& root_guild_id() const {
    return parent_guild_id.empty() ? id : parent_guild_id;
  }
  [[nodiscard]] std::string display_tag() const {
    return !parent_guild_tag.empty() ? (parent_guild_tag + "/" + tag) : tag;
  }
  [[nodiscard]] bool allows_incoming_squad_from(const std::string& target_guild_id,
                                                const std::string& inviter_guild_id) const {
    if (target_guild_id.empty() || target_guild_id == inviter_guild_id) return true;
    GuildSquadPolicy policy = GuildSquadPolicy::open;
    const std::vector<std::string>* whitelist = nullptr;
    const std::vector<std::string>* blacklist = nullptr;
    if (const auto it = alliance_squad_rules.find(target_guild_id);
        it != alliance_squad_rules.end()) {
      policy = it->second.policy;
      whitelist = &it->second.whitelist_ids;
      blacklist = &it->second.blacklist_ids;
    } else if (target_guild_id == id) {
      policy = squad_policy;
      whitelist = &squad_whitelist_ids;
      blacklist = &squad_blacklist_ids;
    } else {
      return true;
    }
    if (policy == GuildSquadPolicy::open) return true;
    if (policy == GuildSquadPolicy::outbound_only) return false;
    if (policy == GuildSquadPolicy::blacklist) {
      if (inviter_guild_id.empty() || !blacklist) return true;
      return std::find(blacklist->begin(), blacklist->end(), inviter_guild_id) == blacklist->end();
    }
    if (inviter_guild_id.empty() || !whitelist) return false;
    return std::find(whitelist->begin(), whitelist->end(), inviter_guild_id) != whitelist->end();
  }
};
struct PublishProfile {
  std::uint64_t version{};
  std::uint32_t level{};
  bool administrator{};
  std::shared_ptr<const Guild> guild;
  std::string invite_tag, invite_name;
  std::string standalone_guild_tag;
  std::vector<std::string> blocked;
  [[nodiscard]] std::string guild_tag() const {
    return guild ? guild->display_tag() : standalone_guild_tag;
  }
};
using PublishProfiles = std::map<std::string, PublishProfile>;
enum class SocialError : std::uint8_t {
  none,
  not_in_guild,
  must_be_leader,
  must_be_leader_or_officer,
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
  cannot_kick_officer_or_leader,
  officer_limit_reached,
  already_officer,
  not_officer,
  invalid_guild_motd,
  block_list_full,
  blocked_player_not_found,
  guild_already_affiliated,
  guild_has_affiliates,
  guild_not_affiliated,
  sub_guild_required,
  sub_guild_not_found,
  guild_not_found,
  cannot_whitelist_own_guild,
  main_guild_required,
};
struct SocialResult {
  bool committed{};
  SocialError error{SocialError::none};
};
struct GuildSquadOverviewEntry {
  std::string guild_id, name, tag;
  bool sub_guild{};
  GuildSquadPolicy policy{GuildSquadPolicy::open};
  std::vector<std::string> whitelist_labels;
  std::vector<std::string> blacklist_labels;
};
struct GuildSquadOverviewResult {
  bool ok{};
  SocialError error{SocialError::none};
  std::string unknown_query;
  std::vector<GuildSquadOverviewEntry> entries;
};
struct GuildSquadPolicyResult {
  bool committed{};
  SocialError error{SocialError::none};
  GuildSquadPolicy policy{GuildSquadPolicy::open};
  std::string target_guild_name, target_guild_tag;
  std::vector<std::string> target_guild_labels;
  std::vector<std::string> whitelist_labels;
  std::vector<std::string> blacklist_labels;
  std::vector<std::string> affected_guild_labels;
  std::vector<std::string> affected_leader_accounts;
  std::vector<std::string> skipped_self_labels;
  std::string unknown_query;
};
struct GuildMergeResult {
  bool committed{};
  SocialError error{SocialError::none};
  std::string target_guild_name, target_guild_tag;
  std::string source_guild_name, source_guild_tag;
  std::vector<std::string> migrated_accounts;
  std::vector<std::string> alliance_accounts;
  std::vector<std::string> available_sub_guilds;
};

struct OperationCache;
struct TransientStore;

class Guests {
 public:
  PickupResult redeem_rift_reward(const std::string& token, const std::string& receipt_id,
                                   std::uint32_t type, int rarity, double now = -1);
  explicit Guests(const std::filesystem::path& path, bool transient = false,
                  core::Progression progression = {});
  [[nodiscard]] core::Progression progression() const {
    return {progression_->level_cap.load(std::memory_order_relaxed),
            progression_->tp_multiplier.load(std::memory_order_relaxed)};
  }
  [[nodiscard]] std::uint32_t level(const std::string& token) const {
    return progression().level(experience(token));
  }
  [[nodiscard]] bool within_talent_budget(const core::TalentSet& talents,
                                          std::uint32_t level) const;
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
  using WriteLock = std::unique_lock<std::recursive_mutex>;
  void enable_nonblocking_writes();
  [[nodiscard]] WriteLock try_write_access();
  [[nodiscard]] WriteLock background_write_access();
  Guest identify(const std::string& token, bool allow_create = true);
  [[nodiscard]] std::uint32_t stars(const std::string& token) const;
  // The date is computed with a fixed UTC+8 offset, independently of host TZ.
  bool claim_daily_stars(const std::string& token, double now, std::uint32_t min_level = 0);
  [[nodiscard]] ShopState shop(const std::string& token, const core::ShopRules& rules, double now);
  AdminResult admin_refresh_shop(const std::string& actor, const core::ShopRules& rules,
                                 double now);
  AdminResult admin_set_shop_offers(const std::string& actor,
                                    const std::vector<ShopOffer>& offers,
                                    const core::ShopRules& rules, double now,
                                    bool reset_timer = false);
  [[nodiscard]] std::vector<LockedShopGroup> admin_locked_shop_groups() const;
  ShopUnlockResult admin_unlock_locked_shops(const std::string& actor,
                                             const std::vector<std::string>& signatures,
                                             const std::string& note = {});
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
  [[nodiscard]] std::vector<Suggestion> suggestions(std::int64_t before, const std::string& status,
                                                    const std::string& category,
                                                    const std::string& sort,
                                                    const std::string& viewer, bool mine) const;
  SuggestionResult submit_suggestion(const std::string& actor, const std::string& title,
                                     const std::string& category,
                                     const std::string& description);
  SuggestionVoteResult vote_suggestion(const std::string& actor, std::int64_t id, bool vote);
  AdminResult reward_suggestion(const std::string& actor, std::int64_t id);
  AdminResult moderate_suggestion(const std::string& actor, std::int64_t id, std::int64_t version,
                                  const std::optional<std::string>& status,
                                  const std::optional<std::string>& admin_note, bool set_merged,
                                  std::optional<std::int64_t> merged_into);
  AdminResult delete_suggestion(const std::string& actor, std::int64_t id, std::int64_t version);
  [[nodiscard]] std::vector<AdminUser> admin_users() const;
  [[nodiscard]] std::optional<std::int64_t> ban_until(const std::string& account, double now) const;
  [[nodiscard]] std::optional<std::uint64_t> ban_version(const std::string& account) const;
  AdminResult admin_ban_user(const std::string& actor, const std::string& account,
                             std::uint64_t version, std::optional<std::int64_t> duration_seconds,
                             double now);
  BatchBanResult admin_batch_ban(const std::string& actor, const std::vector<std::string>& accounts,
                                 std::optional<std::int64_t> duration_seconds,
                                 const std::string& summary, double now);
  AdminResult admin_release_hel(const std::string& actor, const std::string& account,
                                bool move_to_garden, double now, bool in_hel = false);
  AdminResult admin_set_admin(const std::string& actor, const std::string& account, bool is_admin);
  AdminResult admin_reset_talents(const std::string& actor, const std::string& account);
  AdminResult admin_reset_crystal(const std::string& actor, const std::string& account, double now);
  AdminResult admin_reset_coin_delay(const std::string& actor, const std::string& account);
  AdminResult admin_complete_gallery(const std::string& actor, const std::string& account,
                                     const std::vector<std::pair<std::uint32_t, std::uint8_t>>& entries);
  AdminResult admin_set_name(const std::string& actor, const std::string& account,
                             const std::string& next_name);
  struct AdminPasswordResetResult {
    bool committed{};
    std::string error;
    std::uint64_t audit_id{};
    std::uint32_t cleared_passkeys{};
    std::string target_name;
  };
  AdminPasswordResetResult admin_reset_password(const std::string& actor,
                                                const std::string& account,
                                                const std::string& password,
                                                bool clear_passkeys = true,
                                                const std::string& note = {});
  struct ProfileSnapshotMeta {
    std::int64_t id{};
    std::int64_t created_at_ms{};
    std::string reason;
    std::string summary;
    std::int64_t experience{};
    std::uint32_t level{};
    std::uint32_t stars{};
    std::uint64_t total_petals{};
    std::uint32_t unique_stacks{};
    std::uint32_t high_rarity_petals{};
    std::uint32_t talent_count{};
    bool is_delta{};
    std::uint32_t stored_bytes{};
  };
  struct ProfileSnapshotDetail {
    ProfileSnapshotMeta meta;
    std::vector<InventoryEntry> inventory;
    core::TalentSet talents;
    std::vector<EquipmentEntry> equipment;
    std::uint32_t equipment_slots{5};
  };
  struct SnapshotRestoreOptions {
    bool restore_inventory{true};
    bool restore_stars{true};
    bool restore_experience{false};
    bool restore_talents{false};
  };
  struct SnapshotRestoreResult {
    bool committed{};
    std::string error;
    std::int64_t audit_id{};
    std::int64_t pre_rollback_snapshot_id{};
    std::size_t changed_stacks{};
    std::int64_t stars_delta{};
    std::int64_t exp_delta{};
  };
  struct BulkSnapshotResult {
    bool committed{};
    std::string error;
    std::int64_t audit_id{};
    std::size_t scanned{};
    std::size_t created{};
    std::size_t skipped{};
  };
  std::int64_t capture_profile_snapshot(const std::string& account, std::string_view reason,
                                        std::string_view summary = {}, std::int64_t now_ms = 0,
                                        std::int64_t min_interval_ms = 0,
                                        bool force_if_same_version = false);
  std::int64_t ensure_initial_profile_snapshot(const std::string& account,
                                               std::int64_t now_ms = 0);
  BulkSnapshotResult admin_bulk_capture_snapshots(const std::string& actor,
                                                  const std::vector<std::string>& accounts,
                                                  bool only_missing,
                                                  const std::string& scope_label,
                                                  const std::string& note = {},
                                                  std::int64_t now_ms = 0);
  [[nodiscard]] std::vector<ProfileSnapshotMeta> admin_profile_snapshots(
      const std::string& account, std::size_t limit = 40) const;
  [[nodiscard]] std::optional<ProfileSnapshotDetail> admin_profile_snapshot_detail(
      const std::string& account, std::int64_t snapshot_id) const;
  SnapshotRestoreResult admin_restore_snapshot(const std::string& actor,
                                               const std::string& account,
                                               std::int64_t snapshot_id,
                                               const SnapshotRestoreOptions& options,
                                               std::int64_t now_ms = 0,
                                               const std::string& note = {});
  AdminResult admin_lock_player_shop(const std::string& actor, const std::string& account,
                                     const std::vector<ShopOffer>& offers);
  AdminResult admin_flush(const std::string& actor);
  [[nodiscard]] StarterGrant starter_grant() const;
  struct CachedWorldSettings {
    std::uint64_t cache_id{};
    std::shared_ptr<const WorldSettings> value;
  };
  [[nodiscard]] CachedWorldSettings cached_world_settings() const;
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
  BroadcastLevelResult admin_broadcast_level(
      const std::string& actor, LevelAdjustMode mode, double value,
      const std::optional<std::vector<std::string>>& target_accounts, const std::string& summary,
      const std::string& scope_label, bool reset_talents = false, bool exclude_banned = false,
      double now = 0);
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
      const std::optional<ShopSettings>& shop = std::nullopt,
      const std::optional<core::GameplayTuning>& gameplay_tuning = std::nullopt,
      std::optional<std::uint32_t> level_cap = std::nullopt,
      std::optional<std::uint32_t> tp_multiplier = std::nullopt);
  [[nodiscard]] std::vector<PublicUnique> public_uniques() const;
  AdminResult admin_update_unique(const std::string& actor, std::int64_t type,
                                  std::uint64_t forge_count, std::int64_t ready_at_ms,
                                  std::int64_t remaining_seconds, double now);
  [[nodiscard]] bool has_passkey(const std::string& token) const;
  [[nodiscard]] std::uint32_t passkey_count(const std::string& token) const;
  [[nodiscard]] bool has_password(const std::string& token) const;
  [[nodiscard]] bool has_rotated_token(const std::string& token) const;
  [[nodiscard]] bool has_credentials(const std::string& token) const;
  [[nodiscard]] bool has_gameplay_progress(const std::string& token) const;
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
                                 const EquipmentEntry& item, bool allow_slot_fallback = false);
  // Counts include equipped copies; all mutations serialize with pickup transactions.
  EconomyResult change_equipment(const std::string& token, const std::string& key,
                                 std::uint32_t operation, const std::vector<EquipmentEntry>& items,
                                 std::optional<std::uint32_t> loadout_index,
                                 std::span<const std::size_t> locked_slots);
  EconomyResult change_equipment(const std::string& token, const std::string& key,
                                 std::uint32_t operation, const std::vector<EquipmentEntry>& items,
                                 std::optional<std::uint32_t> loadout_index = std::nullopt,
                                 std::optional<std::size_t> locked_slot = std::nullopt) {
    std::size_t single = locked_slot.value_or(0);
    return change_equipment(token, key, operation, items, loadout_index,
                            locked_slot ? std::span<const std::size_t>{&single, 1}
                                        : std::span<const std::size_t>{});
  }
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
  NpcResult assemble_custom(const std::string& token, const std::string& key,
                            const core::CustomAssemblerRecipe& recipe, std::uint32_t count,
                            double now);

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
  [[nodiscard]] PlayerUiPreferences ui_preferences(const std::string& token) const;
  bool save_ui_preferences(const std::string& token, const PlayerUiPreferences& preferences);
  [[nodiscard]] std::vector<TalentPreset> talent_presets(const std::string& token) const;
  bool save_talent_preset(const std::string& token, std::uint32_t slot,
                          std::optional<core::TalentSet> explicit_talents = std::nullopt,
                          bool set_active = true);
  bool delete_talent_preset(const std::string& token, std::uint32_t slot);
  EconomyResult apply_talent_preset(const std::string& token, std::uint32_t slot,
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
  SocialResult set_guild_officer(const std::string& actor, const std::string& target, bool officer);
  SocialResult set_guild_motd(const std::string& actor, const std::string& text);
  GuildMergeResult merge_guilds(const std::string& target_leader,
                                const std::string& source_leader);
  GuildMergeResult unmerge_guild(const std::string& actor, std::string_view sub_guild_query = {});
  GuildSquadPolicyResult set_guild_squad_policy(
      const std::string& actor, GuildSquadPolicy policy,
      GuildSquadScope scope = GuildSquadScope::self,
      const std::vector<std::string>& scope_queries = {});
  GuildSquadPolicyResult update_guild_squad_list(
      const std::string& actor, GuildSquadListKind list_kind,
      const std::vector<std::string>& target_queries, bool add, bool clear_all = false,
      GuildSquadScope scope = GuildSquadScope::self,
      const std::vector<std::string>& scope_queries = {});
  GuildSquadPolicyResult update_guild_squad_whitelist(const std::string& actor,
                                                      std::string_view target_query, bool add,
                                                      bool clear_all = false);
  [[nodiscard]] GuildSquadOverviewResult guild_squad_overview(
      const std::string& actor, GuildSquadScope scope = GuildSquadScope::self,
      const std::vector<std::string>& scope_queries = {}) const;
  [[nodiscard]] bool guild_allows_incoming_squad(const std::string& target_account,
                                                 const std::string& inviter_account) const;
  [[nodiscard]] std::vector<std::string> blocked_accounts(const std::string& actor) const;
  SocialResult set_blocked(const std::string& actor, const std::string& target, bool blocked);
  std::size_t clear_blocks(const std::string& actor);

 private:
  struct SharedProgression {
    std::atomic<std::uint32_t> level_cap{core::Progression{}.level_cap};
    std::atomic<std::uint32_t> tp_multiplier{1};
    SharedProgression(std::uint32_t cap, std::uint32_t mult)
        : level_cap(cap), tp_multiplier(mult) {}
  };
  explicit Guests(core::Progression progression);
  std::shared_ptr<SharedProgression> progression_;
  class WalCheckpointer;
  std::unique_ptr<WalCheckpointer> checkpointer_;
  std::unique_ptr<Guests> simulation_;
  std::unique_ptr<TransientStore> memory_;
  sqlite3* db_{};
  bool nonblocking_writes_{};
  mutable std::mutex mutex_;
  mutable std::int64_t public_id_indexed_rowid_{};
  mutable std::unordered_map<std::string, std::string> public_id_index_;
  mutable std::uint64_t bonus_revision_{};
  mutable double bonus_read_time_{-1};
  mutable std::map<std::string, Bonus> recent_bonuses_;
  std::atomic<std::uint32_t> squad_level_limit_{limits::default_squad_level_limit};
  std::uint64_t guild_revision_{};
  mutable std::uint64_t guild_cache_revision_{~std::uint64_t{0}};
  mutable std::map<std::string, std::shared_ptr<const Guild>> guild_cache_;
  std::shared_ptr<OperationCache> operations_;
  bool ensure_starter_locked(const std::string& token);
  NameResult set_name_locked(const std::string& token, const std::string& value);
};
}  // namespace florr::store
