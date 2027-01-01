#pragma once

#include "app/performance.hpp"
#include "app/session_limits.hpp"
#include "auth/passkey.hpp"
#include "core/activity_log.hpp"
#include "core/clock.hpp"
#include "core/id.hpp"
#include "sim/player_input.hpp"
#include "store/guests.hpp"
#include "wire/codec.hpp"
#include "wire/equipment_projection.hpp"
#include "wire/identity.hpp"
#include "world/world_instance.hpp"
#include "world/world_snapshot.hpp"

#include <array>
#include <chrono>
#include <deque>
#include <exception>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>

namespace florr::wire {
struct ClientRequest;
struct SocialGuildProjection;
struct SocialSquadProjection;
}

namespace florr::app {
class WorldRouter;
class Session;
class PublishViews;
struct CachedProfile;
struct GuildRoster;
enum class ChatChannel : std::uint32_t;

using Bytes = std::vector<std::uint8_t>;
struct Result {
  std::vector<Bytes> frames;
  bool close{};
  std::string reason;
  bool retry{};
  bool normal_close{};
};
struct DisconnectError : std::runtime_error {
  std::uint32_t code{wire::disconnect_reason::protocol_error};
  bool send_frame{true};
  DisconnectError(std::uint32_t reason_code, const std::string& message, bool notify = true)
      : std::runtime_error(message), code(reason_code), send_frame(notify) {}
};
struct Publication {
  Session* session;
  Result result{};
  std::exception_ptr error{};
  bool world_credit{};
};
struct PublishOptions {
  bool freeze_worlds{};
  // Runs on the session owner after control commits, input enqueue and freeze,
  // before projection. The next simulation may then start independently.
  std::function<void()> after_freeze;
};
struct SnapshotStorage {
  std::size_t worlds{}, entities{}, views{}, bytes{};
};
// A client group pools up to five physical sockets. Codec state belongs to
// each socket; request sequencing and the projected world belong to the group.
struct LogicalSession {
  const world::WorldSnapshot* publication_snapshot{};
  // Diagnostics group id for one logical client. The original client may open
  // several physical World sockets that all resume into this one world state.
  std::uint64_t group{};
  std::string identity, connection_token, name;
  store::AccountAccess access;
  std::string public_id;
  mutable std::shared_ptr<const CachedProfile> cached_profile;
  [[nodiscard]] std::string operation_key(std::uint32_t sequence) const {
    return connection_token + ":" + std::to_string(sequence);
  }
  // Social delivery belongs to the logical group, independently of the socket
  // which accepted the request. Embedded snapshot commands survive pool handoff.
  struct SocialMessage {
    Bytes command;
    std::uint32_t remaining;
  };
  std::deque<SocialMessage> social_outbox;
  std::map<std::uint32_t, Bytes> social_projection;
  struct VisibleFlower {
    core::AccountId owner;
    std::uint32_t handle;
  };
  std::vector<VisibleFlower> visible_flowers;
  std::map<std::uint32_t, std::string> guild_tag_projection;
  std::uint32_t guild_handle{}, squad_handle{};
  std::uint32_t admin_channels_handle{};
  bool administrator{};
  std::shared_ptr<const GuildRoster> projected_roster;
  std::shared_ptr<wire::SocialGuildProjection> projected_guild_value;
  std::shared_ptr<wire::SocialSquadProjection> projected_squad_value;
  std::vector<std::uint32_t> projected_guild_flowers;
  std::vector<std::uint8_t> projected_guild_flags;
  core::WorldInstanceId projected_guild_world;
  std::size_t guild_page{};
  std::size_t projected_guild_page{};
  bool projected_guild_officer{};
  bool projected_guild_leader{};
  std::vector<core::AccountId> squad_accounts, guild_accounts;
  store::SocialSettings social_settings;
  store::PlayerUiPreferences ui_preferences;
  bool hide_other_petals{};
  double chat_credit{8};
  std::chrono::steady_clock::time_point chat_refilled{std::chrono::steady_clock::now()};
  std::string client_ip;
  std::string user_agent;
  std::int64_t last_snapshot_ms{};
  bool chat_gameplay_verified{};
  std::chrono::steady_clock::time_point squad_auto_after{};
  std::uint64_t chat_messages{}, social_dropped{};
  std::uint64_t chat_spam_hits{};
  std::uint32_t social_sec_count{}, social_peak_per_sec{};
  std::uint32_t banned_request_strikes{};
  std::chrono::steady_clock::time_point social_sec_start{};
  auth::Challenge passkey_challenge;
  std::uint32_t epoch{}, world_tick{}, last_confirmed_tick{}, request_ack{}, reliable_sequence{2};
  std::uint32_t last_projection_tick{};
  // Reliable effects share the publisher's ordered stream with world ticks.
  // A receipt for a later tick on that same socket retires the preceding effects.
  struct PendingReliable {
    wire::ReliableCommand command;
    std::uint64_t connection{};
    std::uint32_t tick{};
  };
  std::deque<PendingReliable> pending_reliable;
  std::size_t pending_reliable_bytes{};
  [[nodiscard]] bool reliable_credit() const {
    return pending_reliable.size() < limits::maximum_reliable_commands &&
           pending_reliable_bytes < limits::maximum_reliable_bytes;
  }
  // The original client opens on a start page until it asks to play. This
  // session state is the server's authority over that transition; it is not
  // inferred from a view flag or written into browser memory.
  bool playing{}, spawn_pending{}, start_page_pending{}, start_page_map_pending{};
  bool restart_recovery_pending{};
  std::uint64_t restart_recovery_squad_key{};
  bool rift{}, rift_revive_used{}, rift_revive_pending{}, rift_eliminated{};
  bool rift_close{};
  double rift_dead_at{-1};
  double rift_seconds{};
  std::uint32_t rift_time_left{};
  std::optional<std::uint32_t> last_rift_time_left;
  std::shared_ptr<const world::HelScoreboard> rift_scoreboard;
  // Projection/reconnect may run before the queued join's next simulation step.
  std::optional<std::uint64_t> join_requested_at;
  std::uint64_t world_transition_tick{};
  std::uint8_t world_transitions_in_tick{};
  core::AccountId account;
  std::uint64_t control_connection{};
  // The physical socket currently elected to publish this logical group's
  // ordered world stream. Starts at the oldest socket and transfers either on
  // disconnect or when a fresh resume replaces a silent/stale publisher.
  std::uint64_t active_publisher_connection{};
  // The socket that last established the ordered world projection stream.
  // A replacement publisher must replay/rebuild before committing new ticks.
  std::uint64_t publisher_connection{};
  core::LifeId life;
  core::EntityId body;
  struct SplitPartState {
    core::AccountId account;
    core::ConnectionId connection;
    core::LifeId life;
    core::EntityId body;
    wire::Equipment equipment{};
    core::TalentSet talents;
    std::uint8_t selected_loadout{};
  };
  std::vector<SplitPartState> split_parts;
  std::size_t active_split_part{};
  std::vector<std::uint32_t> last_split_handles;
  std::uint8_t camera_glide_steps{};
  std::uint8_t last_alive_buttons{};
  bool revive_input_pending{};
  std::string language{"en_US"};
  bool language_authoritative{};
  std::optional<sim::PlayerInput> last_input;
  std::uint32_t base_player_handle{limits::first_player_entity_handle};
  [[nodiscard]] bool is_split() const { return split_parts.size() >= 2; }
  [[nodiscard]] core::AccountId active_account() const {
    return is_split() && active_split_part < split_parts.size()
               ? split_parts[active_split_part].account
               : account;
  }
  [[nodiscard]] core::ConnectionId active_connection(std::uint64_t fallback = 0) const {
    const auto base = core::ConnectionId(control_connection != 0 ? control_connection : fallback);
    if (is_split() && active_split_part > 0 && active_split_part < split_parts.size()) {
      return world::split_part_connection(base, static_cast<std::uint8_t>(active_split_part));
    }
    return base;
  }
  [[nodiscard]] bool owns_account(core::AccountId id) const {
    if (id == account) return true;
    for (const auto& part : split_parts) {
      if (part.account == id) return true;
    }
    return false;
  }
  struct PendingForge {
    std::string operation;
    std::uint32_t type{};
    core::WorldInstanceId world;
    core::EntityId npc;
    core::LifeId life;
    double ready_at{};
  };
  std::optional<PendingForge> pending_forge;
  std::optional<std::int64_t> ban_until;
  bool ban_profile_pending{};
  bool ban_applied{};
  Bytes last_npc_interaction;
  std::uint32_t hel_scoreboard_handle{};
  std::map<core::AccountId, std::uint32_t> hel_score_handles;
  Bytes last_hel_scoreboard;
  std::shared_ptr<const Bytes> unique_cooldowns, last_unique_cooldowns;
  std::shared_ptr<const Bytes> shop_projection, last_shop_projection;
  std::int64_t login_stars_day{-1};
  bool login_stars_claimed{};
  std::map<core::EntityId, std::uint32_t> wire_handles;
  wire::Equipment equipment{};
  std::uint8_t selected_loadout{};
  std::optional<std::uint32_t> last_auto_saved_loadout;
  std::chrono::steady_clock::time_point last_auto_saved_at{};
  bool deferred_equipment_resize{};
  std::map<core::EntityId, wire::Equipment> last_equipment;
  std::map<core::EntityId, wire::TalentBits> last_talents;
  struct PetalSlotProjection {
    std::uint32_t handle{};
    wire::SlotPetals petals{};
    std::uint8_t health{};
    std::uint16_t recharge{};
    std::optional<std::uint32_t> counter;
    bool disabled{};
    bool locked{};
  };
  std::array<PetalSlotProjection, world::active_loadout_slots> petal_slots{};
  float view_zoom{1};
  std::uint32_t view_flags{};
  std::uint64_t map_revision{};
  bool map_changing{};
  std::optional<std::uint32_t> pyramid_map_key;
  std::map<core::EntityId, world::WorldEntityView> last_entities;
  struct RetiringEntity {
    double expires{};
    core::EntityId pickup_target;
    std::optional<core::Vec2> pickup_position;
  };
  std::map<core::EntityId, RetiringEntity> retiring_entities;
  std::uint64_t profile_version{}, sent_profile_version{}, event_cursor{};
  bool profile_refresh_pending{};
  std::chrono::steady_clock::time_point last_profile_sent{};
  // A later profile must not postpone retirement of an earlier, acknowledged one.
  struct ProfileDelivery {
    std::uint32_t tick;
    std::uint64_t version;
  };
  std::deque<ProfileDelivery> profile_deliveries;
  void track_profile(std::uint32_t tick) {
    // Coalesce at the newest tick under prolonged backpressure. The profile is absolute.
    if (profile_deliveries.size() == limits::maximum_profile_deliveries ||
        (!profile_deliveries.empty() && profile_deliveries.back().tick == tick)) {
      profile_deliveries.pop_back();
    }
    profile_deliveries.push_back({tick, sent_profile_version});
  }
  bool follow_pending{};
  bool world_baseline{};
  bool transfer_pending{};
  std::vector<std::uint32_t> portal_handles;
  std::uint32_t transfer_source_handle{};
  std::uint32_t transfer_source_flags{};
  bool transfer_source_spin_completed{};
  core::Vec2 transfer_source_position;
  std::optional<core::Vec2> transfer_source_portal;
  double transfer_source_radius{limits::default_transfer_source_radius};
  double transfer_petal_speed{};
  struct TransferPetal {
    std::uint32_t handle{};
    core::Vec2 offset;
    double radius{};
    std::uint16_t angle{};
  };
  std::vector<TransferPetal> transfer_source_petals;
  enum class TransferAnimation { none, queued, spinning, retiring, departing };
  TransferAnimation transfer_animation{};
  std::chrono::steady_clock::time_point transfer_animation_started;
  bool world_progress_pending{};
  std::uint32_t receipt_floor{};
  std::optional<sim::PlayerInput> pending_input;
  world::WorldInstance* world{};
  std::uint32_t next_handle{limits::first_dynamic_entity_handle};
  std::vector<std::uint32_t> reusable_handles;
  std::set<std::uint32_t> allocated_handles;
  std::uint32_t allocate_handle(std::optional<std::uint8_t> card_suit = {},
                                std::optional<std::uint8_t> domino_tile = {}) {
    const auto matches = [&](std::uint32_t handle) {
      // The original Card renderer hashes the native entity handle for its suit.
      // Domino uses a separate tile hash; preserve the authoritative damage roll.
      return (!card_suit || (((handle >> 15) ^ handle) & 3u) == *card_suit) &&
             (!domino_tile ||
              (((handle & core::WireHandle::slot_mask) ^ (handle >> 15)) %
               limits::domino_tile_count) == *domino_tile);
    };
    std::uint32_t handle;
    auto reusable = reusable_handles.end();
    for (auto it = reusable_handles.end(); it != reusable_handles.begin();) {
      if (matches(*--it)) {
        reusable = it;
        break;
      }
    }
    if (reusable != reusable_handles.end()) {
      handle = *reusable;
      *reusable = reusable_handles.back();
      reusable_handles.pop_back();
    } else {
      while (next_handle <= limits::maximum_entity_handle && !matches(next_handle)) {
        reusable_handles.push_back(next_handle++);
      }
      if (next_handle > limits::maximum_entity_handle) {
        throw std::runtime_error("Projection entity slots exhausted");
      }
      handle = next_handle++;
    }
    allocated_handles.insert(handle);
    return handle;
  }
  std::vector<std::uint32_t> pending_deletions;
  std::uint32_t entity_handle{limits::first_player_entity_handle};
  // Projections committed to this world but not yet acknowledged by a client
  // receipt, in commit order. The original client keeps its retained world
  // across a physical socket close, so a resume replays exactly these records,
  // one frame per projection: re-sending a full world rebuild duplicates its
  // region/view components and crashes the original renderer, and merging the
  // frames would apply a deleted entity's sparse update after its deletion.
  struct PendingProjection {
    std::vector<Bytes> records;
    std::vector<std::uint32_t> deleted;
    std::uint32_t tick{};
    std::vector<Bytes> commands{};
    bool social{};
  };
  std::vector<PendingProjection> pending;
  float entity_x{}, entity_y{};
  std::set<std::uint64_t> connections, unsupported;
  std::map<std::uint64_t, std::chrono::steady_clock::time_point> connection_activity;
  std::string last_unsupported_payload;
  std::uint64_t accepted_requests{}, input_requests{}, renderer_state_requests{},
      scale_telemetry_requests{}, duplicate_requests{}, gap_requests{}, stale_frames{}, receipts{};
  std::uint64_t older_receipts{}, future_receipts{};
  std::uint64_t resync_count{}, full_resyncs{};
  std::chrono::steady_clock::time_point last_seen;
  std::optional<std::chrono::steady_clock::time_point> expiry_deadline;
};
struct AdminMapPlayer {
  std::string id;
  std::string name;
  core::Vec2 position;
  std::uint32_t level{};
  bool playing{};
  bool alive{};
};

struct ScheduledLifecycle {
  enum class Mode { none, restart, shutdown };
  Mode mode{Mode::none};
  std::int64_t execute_at_unix{};
  std::int64_t remaining_seconds{};
  std::string reason;
  std::string requested_by;
};

struct ServerRuntimeStatus {
  std::int64_t uptime_seconds{};
  std::size_t active_connections{};
  std::size_t online_players{};
  std::size_t active_worlds{};
  std::size_t total_mobs{};
  std::size_t total_drops{};
  ScheduledLifecycle scheduled;
  struct MapStats {
    std::string id;
    bool loaded{};
    std::uint64_t tick{};
    std::size_t players{};
    std::size_t mobs{};
    std::size_t rare_mobs{};
    std::size_t drops{};
    std::size_t entities{};
    bool pyramid_changing{};
  };
  std::vector<MapStats> maps;
};

struct ServerLifecycleHooks {
  std::function<std::int64_t()> uptime_seconds;
  std::function<std::size_t()> active_connections;
  std::function<ScheduledLifecycle()> scheduled_lifecycle;
  std::function<bool(ScheduledLifecycle::Mode, std::uint32_t delay_seconds, std::string reason,
                     std::string requested_by)>
      schedule_lifecycle;
  std::function<bool(std::string cancelled_by)> cancel_lifecycle;
  std::function<std::size_t(core::AccountId, std::string_view reason, std::uint32_t disconnect_code)>
      kick_account;
};

class Sessions {
 public:
  explicit Sessions(store::Guests& guests, world::WorldInstance* world,
                    std::string rules_version = "pickup/1", WorldRouter* router = nullptr,
                    auth::PasskeyConfig passkeys = {}, const core::WallClock* clock = nullptr)
      : guests_(guests), rewards_(guests.simulation_store()),
        rules_version_(std::move(rules_version)), world_(world), router_(router),
        passkeys_(std::move(passkeys)), clock_(clock) {
    if (!world_) throw std::invalid_argument("Sessions require a world instance");
    reload_super_spawn_cooldowns();
    reload_spawn_area_settings();
    reload_gameplay_tuning();
    configure_marks();
  }
  ~Sessions();
  void configure_marks();
  void reload_spawn_area_settings();
  void reload_gameplay_tuning();
  void reload_super_spawn_cooldowns() {
    auto settings = guests_.world_settings(true);
    world_->set_super_spawn_cooldowns(settings.super_spawn_cooldown_seconds,
                                      std::move(settings.super_spawn_cooldowns));
  }
  [[nodiscard]] world::WorldInstance* world() const { return world_; }
  [[nodiscard]] WorldRouter* router() const { return router_; }
  // Called by the world's pickup phase. SQLite commits before the world removes
  // a drop or emits its pickup event.
  bool commit_checkpoint(core::AccountId account, const world::CheckpointProgress& progress);
  using RewardTask = std::function<void(store::Guests&)>;
  using RewardExecutor = std::function<void(RewardTask)>;
  void set_reward_executor(RewardExecutor executor) { reward_executor_ = std::move(executor); }
  void configure_rewards(world::WorldInstance& instance);
  void prune_operations();
  void expire_disconnected();
  void set_stale_publisher_timeout(std::chrono::milliseconds timeout) {
    stale_publisher_timeout_ = timeout;
  }
  void set_passive_profile_interval(std::chrono::milliseconds interval) {
    passive_profile_interval_ = interval;
  }
  [[nodiscard]] std::chrono::milliseconds passive_profile_interval() const {
    return passive_profile_interval_;
  }
  void set_maximum_sessions(std::size_t limit) { maximum_sessions_ = limit; }
  void invalidate_account_sessions(core::AccountId account);
  void invalidate_session(Session& session);
  void prepare_squads();
  void publish(std::span<Publication> batch, const PublishOptions& options = {});
  [[nodiscard]] world::WorldRead read_world(const world::WorldInstance* instance) const {
    const auto found = publication_worlds_.find(instance);
    return {instance, found == publication_worlds_.end() ? nullptr : found->second.get()};
  }
  SnapshotStorage snapshot_storage;
  PhaseDurations phases;
  bool commit_pickup(core::AccountId account, const world::DroppedItem& drop);
  bool commit_mob_defeat(const world::MobDefeat& defeat);
  [[nodiscard]] std::vector<core::AccountId> reward_squad(core::AccountId account) const;
  [[nodiscard]] std::uint32_t drop_multiplier(core::AccountId account) const;
  [[nodiscard]] std::optional<std::string> online_map(const std::string& identity) const;
  [[nodiscard]] bool online_playing(const std::string& identity) const;
  [[nodiscard]] std::string online_ip(const std::string& identity) const;
  struct OnlineIpEntry {
    std::string account;
    std::string public_id;
    std::string name;
    std::string ip;
    std::string ua;
    std::string map;
    bool playing{};
  };
  [[nodiscard]] std::vector<OnlineIpEntry> online_ip_snapshot() const;
  [[nodiscard]] std::size_t count_other_playing_on_ip(
      std::string_view ip, const std::string& exclude_identity) const;
  bool try_claim_daily_stars(LogicalSession& state, double now);
  struct SkinResetOutcome {
    std::size_t cleared{};
    std::size_t worlds{};
  };
  SkinResetOutcome reset_all_custom_flower_skins();
  SkinResetOutcome reset_custom_flower_skin(const std::string& identity);
  [[nodiscard]] std::vector<std::string> online_identities() const;
  struct ChatSpamSummary {
    std::uint64_t chat_messages{};
    std::uint64_t chat_spam_hits{};
    std::uint32_t peak_social_rate{};
  };
  [[nodiscard]] ChatSpamSummary chat_spam_summary(const std::string& identity) const;
  [[nodiscard]] std::vector<AdminMapPlayer> online_players_in(
      const world::WorldInstance& instance) const;
  void refresh_admin_profile(const std::string& identity);
  void refresh_admin_ban(const std::string& identity);
  bool release_admin_hel(const std::string& identity, bool move_to_garden);
  void refresh_admin_hel(const std::string& identity);
  void notify_admin_message(const std::string& identity, std::string_view message);
  void set_server_lifecycle_hooks(ServerLifecycleHooks hooks) {
    lifecycle_hooks_ = std::move(hooks);
  }
  void set_activity_log(core::ActivityLog* log) { activity_log_ = log; }
  [[nodiscard]] core::ActivityLog* activity_log() const { return activity_log_; }
  void log_activity(const LogicalSession& state, std::string_view event,
                    std::string detail_json = "{}") const;
  void log_craft_activity(const LogicalSession& state, std::uint32_t petal_type, int rarity,
                          std::uint32_t attempts, std::uint32_t successes, std::uint32_t consumed,
                          std::uint32_t produced) const;
  void log_km_activity(core::AccountId account, std::string_view map_id, std::uint32_t mob_type,
                       int rarity, std::uint32_t xp) const;
  void log_pickup_activity(core::AccountId account, std::string_view map_id,
                           std::uint32_t petal_type, int rarity, std::int64_t count) const;
  void log_equipment_activity(const LogicalSession& state, std::uint32_t op, std::size_t items,
                              std::optional<std::size_t> loadout) const;
  void log_talents_activity(const LogicalSession& state, std::string_view action,
                            std::optional<std::uint32_t> talent) const;
  void log_raw_activity(std::string_view event, std::string_view account_pub, std::string_view name,
                        std::string_view ip, std::string_view ua, std::string_view map,
                        std::string detail_json) const;
  static constexpr double restart_recovery_ttl_seconds = 1800.0;
  enum class RestartSquadOutcome { none, waiting, joined };
  void save_restart_snapshot(const std::filesystem::path& path);
  std::size_t load_restart_snapshot(const std::filesystem::path& path);
  void consume_restart_player_recovery(const std::string& identity);
  void clear_restart_recovery(const std::string& identity);
  RestartSquadOutcome restore_restart_squad(LogicalSession& state);
  void cancel_restart_squad_member(const std::string& identity);
  [[nodiscard]] std::size_t pending_restart_player_count() const {
    return pending_restart_players_.size();
  }
  [[nodiscard]] std::size_t pending_restart_squad_count() const {
    return pending_restart_squads_.size();
  }
  [[nodiscard]] std::vector<std::string> squad_members_for(const std::string& identity) const;
  [[nodiscard]] ServerRuntimeStatus server_runtime_status() const;
  bool schedule_server_lifecycle(ScheduledLifecycle::Mode mode, std::uint32_t delay_seconds,
                                 std::string reason, std::string requested_by);
  bool cancel_server_lifecycle(std::string cancelled_by);
  struct AdminActionOutcome {
    bool ok{};
    std::string error;
    std::size_t count{};
    std::string map_id;
  };
  AdminActionOutcome kick_admin_player(
      const std::string& identity, std::string_view reason,
      std::uint32_t disconnect_code = wire::disconnect_reason::kicked);
  std::size_t kick_banned_players();
  AdminActionOutcome kill_admin_player(const std::string& identity);
  AdminActionOutcome heal_admin_player(const std::string& identity);
  AdminActionOutcome teleport_admin_player(const std::string& identity, const std::string& map_id,
                                           std::optional<core::Vec2> position = std::nullopt);
  void invalidate_forge_projection() { forge_projection_dirty_ = true; }
  void refresh_shop_projection(const world::WorldCatalog& catalog);
  void invalidate_shop_projection() { shop_projection_.reset(); }
  [[nodiscard]] double unix_seconds() const {
    const core::SystemWallClock system;
    return static_cast<double>((clock_ ? clock_ : &system)->unix_milliseconds()) / 1000;
  }
  std::size_t broadcast_notice(std::string_view message, std::array<std::uint8_t, 3> color);
  struct MultilineNoticeResult {
    std::size_t recipients{};
    std::size_t lines{};
  };
  MultilineNoticeResult broadcast_notice_lines(std::string_view message,
                                               std::array<std::uint8_t, 3> color,
                                               std::size_t wrap_columns = 46);
  bool set_super_craft_chat(const std::string& identity, bool enabled);
  struct GuildUiState {
    bool in_guild{};
    std::string name, tag, leader_name;
    std::string parent_guild_name, parent_guild_tag;
    std::size_t total_members{};
    std::size_t own_members{};
    std::size_t max_members{store::limits::maximum_guild_members};
    std::size_t page{};
    std::size_t page_count{1};
    std::size_t page_size{wire::limits::guild_capacity};
    std::size_t officer_count{};
    std::size_t max_officers{store::limits::maximum_guild_officers};
    bool is_leader{};
    bool is_officer{};
    std::vector<std::string> sub_guild_names;
    std::vector<std::string> leader_names;
    std::vector<std::string> officer_names;
    std::vector<std::string> member_names;
    std::vector<std::string> member_raw_names;
  };
  struct GuildUiMutation {
    bool ok{};
    int status{200};
    std::string error;
    GuildUiState state;
  };
  [[nodiscard]] GuildUiState guild_ui_state(const std::string& identity) const;
  GuildUiState set_guild_page(const std::string& identity, std::size_t page);
  GuildUiMutation set_guild_officer_by_name(const std::string& identity,
                                            std::string_view target_name, bool promote);
  GuildUiMutation leave_guild_ui(const std::string& identity);
  GuildUiMutation execute_guild_command(const std::string& identity, std::string_view command);
  [[nodiscard]] store::PlayerUiPreferences ui_preferences(const std::string& identity) const;
  bool set_ui_preferences(const std::string& identity, std::optional<bool> auto_switch_talents,
                          std::optional<bool> hide_low_rarity_drops);
  bool set_session_language(const std::string& identity, std::string_view language);
  [[nodiscard]] bool has_authoritative_language(const std::string& identity) const {
    return last_client_language_.contains(identity);
  }
  [[nodiscard]] static std::string normalize_client_language(std::string_view raw);
  struct TalentPresetsState {
    bool ok{true};
    int active_slot{-1};
    std::vector<store::TalentPreset> presets;
    std::string error;
  };
  [[nodiscard]] TalentPresetsState talent_presets_state(const std::string& identity) const;
  TalentPresetsState mutate_talent_preset(const std::string& identity, std::string_view action,
                                          std::uint32_t slot);
  [[nodiscard]] bool rift_mode() const { return guests_.transient(); }
  bool join_rift(LogicalSession& state);
  bool revive_rift(LogicalSession& state);
  void update_rift(double dt);
  [[nodiscard]] bool rift_shutdown_ready() const;
  void set_rift_reward_issuer(std::function<std::string(std::uint32_t, int)> issue) {
    rift_reward_issuer_ = std::move(issue);
  }
  [[nodiscard]] std::string rift_receipt(const std::string& identity) const;
  bool acknowledge_rift_receipt(const std::string& identity);

 private:
  friend class Session;
  std::map<const world::WorldInstance*, std::unique_ptr<world::WorldSnapshot>> publication_worlds_;
  std::map<core::AccountId, std::vector<core::AccountId>> squad_snapshot_;
  std::map<core::AccountId, std::pair<world::WorldInstance*, std::vector<core::AccountId>>>
      loot_squad_snapshot_;
  RewardExecutor reward_executor_;
  ServerLifecycleHooks lifecycle_hooks_;
  core::ActivityLog* activity_log_{};
  std::vector<store::PickupClaim> pickup_claims(std::span<const world::PickupRequest> requests);
  std::vector<store::DefeatReward> defeat_rewards(std::span<const world::MobDefeat> defeats);
  void refresh_levels(std::span<const world::MobDefeat> defeats);
  store::Guests& guests_;
  store::Guests& rewards_;
  std::string rules_version_;
  world::WorldInstance* world_{};
  WorldRouter* router_{};
  auth::PasskeyConfig passkeys_;
  const core::WallClock* clock_{};
  std::mt19937_64 npc_random_{std::random_device{}()};
  struct RiftPlayer {
    std::string identity, receipt;
    core::LifeId death;
    double revive_at{-1}, selected_at{-1};
    bool left{}, revived{}, winner{}, receipt_ack{};
  };
  std::map<core::AccountId, RiftPlayer> rift_players_;
  bool rift_started_{}, rift_ended_{};
  double rift_elapsed_{};
  unsigned rift_ending_notice_{};
  std::function<std::string(std::uint32_t, int)> rift_reward_issuer_;
  std::vector<bool> rift_pickups(std::span<const world::PickupRequest> pickups);
  void end_rift(std::optional<core::AccountId> winner);
  void rift_death(world::WorldInstance& instance, const world::RiftDeath& event);
  std::shared_ptr<const Bytes> forge_projection_;
  std::shared_ptr<const Bytes> shop_projection_;
  double shop_next_refresh_{};
  std::vector<std::uint32_t> forged_unique_types_;
  bool forge_projection_dirty_{true};
  std::map<std::string, std::shared_ptr<LogicalSession>> sessions_;
  // One deadline per disconnected session; reconnect removes it.
  std::set<std::pair<std::chrono::steady_clock::time_point, std::string>> session_expiries_;
  std::map<std::string, std::weak_ptr<LogicalSession>> by_identity_;
  // A queued defeat can still commit after its logical session expires.
  std::map<core::AccountId, std::string> known_accounts_;
  // Remember the last reported client UI language per account so early HTTP
  // preference syncs (before WS identify) and reconnects keep the exact locale.
  std::map<std::string, std::string> last_client_language_;
  struct GuildTagCache {
    std::uint64_t tick{}, revision{};
    std::map<core::AccountId, std::string> tags;
  };
  std::map<core::WorldInstanceId, GuildTagCache> guild_tag_cache_;
  std::uint64_t publication_guild_revision_{};
  std::map<const store::Guild*, std::shared_ptr<const GuildRoster>> publication_guilds_;
  std::map<std::string, std::string> publication_offline_names_;
  using SquadCandidates = std::map<const world::WorldInstance*,
                                   std::vector<std::shared_ptr<LogicalSession>>>;
  std::optional<SquadCandidates> publication_candidates_;
  const std::shared_ptr<const GuildRoster>& guild_roster(const store::Guild& guild);
  std::uint64_t next_connection_{1}, next_group_{1};
  std::chrono::milliseconds stale_publisher_timeout_{limits::stale_publisher_timeout};
  std::chrono::milliseconds passive_profile_interval_{0};
  std::size_t maximum_sessions_{limits::maximum_sessions};
  struct Squad {
    std::uint64_t id{};
    std::vector<std::string> members;
    world::WorldInstance* scope{};
  };
  struct SquadInvite {
    std::uint64_t squad{};
    std::string inviter;
    world::WorldInstance* scope{};
    std::chrono::steady_clock::time_point expires;
  };
  std::map<std::uint64_t, Squad> squads_;
  std::map<std::string, std::uint64_t> squad_members_;
  std::map<std::string, SquadInvite> squad_invites_;
  struct RestartPlayerRecovery {
    std::string map_id;
    core::Vec2 position;
    std::uint64_t squad_key{};
    double saved_at_unix{};
  };
  struct RestartSquadRecovery {
    std::uint64_t key{};
    std::string scope;
    std::vector<std::string> members;
    double saved_at_unix{};
  };
  std::map<std::string, RestartPlayerRecovery> pending_restart_players_;
  std::map<std::uint64_t, RestartSquadRecovery> pending_restart_squads_;
  std::map<std::uint64_t, std::uint64_t> restored_squad_ids_;
  std::map<std::uint64_t, std::string> restored_squad_waiting_;
  void prune_restart_recovery(double now_unix);
  struct GuildMergeRequest {
    std::string initiator;
    std::string initiator_guild_id;
    std::string target_guild_id;
    std::chrono::steady_clock::time_point expires;
  };
  std::map<std::string, GuildMergeRequest> guild_merge_requests_;
  std::uint64_t next_squad_{1};
  struct HttpSocialBucket {
    double credit{8.0};
    std::chrono::steady_clock::time_point refilled{};
  };
  std::map<std::string, HttpSocialBucket> http_social_credits_;
  std::map<std::string, HttpSocialBucket> ip_chat_credits_;
  std::map<std::string, HttpSocialBucket> ip_low_level_chat_credits_;
  std::int64_t daily_stars_ip_day_{-1};
  std::map<std::string, std::set<std::string>> daily_stars_ip_claims_;
  struct SpamRecord {
    std::uint64_t chat_messages{};
    std::uint64_t chat_spam_hits{};
    std::uint32_t peak_social_rate{};
    std::chrono::steady_clock::time_point last_seen{};
  };
  std::map<std::string, SpamRecord> spam_records_;
  void record_social_activity(LogicalSession& state, bool spam_hit,
                              std::chrono::steady_clock::time_point now);
  bool consume_http_social_credit(const std::string& identity);
  bool consume_ip_chat_credit(const std::string& ip, bool low_level,
                              std::chrono::steady_clock::time_point now);
  std::shared_ptr<LogicalSession> online(const std::string& identity) const;
  std::shared_ptr<LogicalSession> present(const std::string& identity) const;
  std::optional<std::string> social_target(std::string_view target) const;
  void queue_social(LogicalSession& state, Bytes command, std::uint32_t copies = 1);
  void social_notice(LogicalSession& state, std::string_view message);
  void receive_social(LogicalSession& state, std::uint32_t command,
                      std::span<const std::uint8_t> payload);
  void receive_chat_command(LogicalSession& state, std::string_view raw);
  void chat_message(LogicalSession& state, std::string message, ChatChannel channel,
                    const std::string& target);
  bool handle_admin_chat_command(LogicalSession& state, std::string_view message);
  bool handle_native_admin_slash_command(LogicalSession& state, std::string_view message);
  bool handle_guild_chat_command(LogicalSession& state, std::string_view message);
  bool invite_squad(LogicalSession& state, const std::string& target);
  void join_squad(Squad& squad, LogicalSession& state);
  void accept_squad(LogicalSession& state);
  void match_squad(LogicalSession& state, const store::PublishProfiles& profiles);
  void cancel_squad_invites(const std::string& identity);
  void leave_squad(const std::string& identity);
  void reconcile_squads();
  void publish_announcements(world::WorldInstance& instance);
  void announce_craft(const LogicalSession& player, std::uint32_t type, int rarity,
                      std::uint32_t produced);
  std::size_t broadcast_chat(const Bytes& command, std::uint32_t copies = 1);
  world::WorldInstance* social_world(const LogicalSession& state) const;
  world::WorldInstance* squad_scope(world::WorldInstance* instance) const;
  bool allow_split_squads() const;
  bool split_single_squad_slot() const;
  std::size_t squad_member_slots(const std::string& identity) const;
  std::size_t squad_total_slots(const Squad& squad) const;
  bool squad_eligible(const LogicalSession& state) const;
  std::vector<std::string> squad_roster(const LogicalSession& state) const;
  std::vector<core::AccountId> squad_map_members(const LogicalSession& state) const;
  std::vector<core::AccountId> guild_map_members(const LogicalSession& state,
                                                const store::Guild* guild);
  void prepare_social_finish(std::span<Publication> batch, const store::PublishProfiles& profiles);
  LogicalSession::PendingProjection project_social(LogicalSession& state,
                                                   const store::PublishProfiles& profiles,
                                                   BandwidthCounters& bandwidth) const;
  LogicalSession::PendingProjection project_guild_tags(LogicalSession& state,
                                                       const store::PublishProfiles& profiles) const;
  void prune();
  void prune_expired(std::chrono::steady_clock::time_point now);
  void cancel_expiry(LogicalSession& state);
  void schedule_expiry(LogicalSession& state);
  void finalize_expired_session(const std::shared_ptr<LogicalSession>& state);
  void erase_session(const std::string& connection_token);
  std::shared_ptr<LogicalSession> create(const std::string& account_token,
                                         const std::string& client_ip = {});
  void bind_identity(LogicalSession& state, const std::string& identity);
  std::shared_ptr<LogicalSession> resume(const std::string& connection_token);
  bool current(const std::shared_ptr<LogicalSession>& state) const;
};
class Session {
 public:
  explicit Session(Sessions& sessions) : sessions_(sessions) {}
  ~Session() { disconnect(); }
  Session(const Session&) = delete;
  Session& operator=(const Session&) = delete;
  Result receive(std::span<const std::uint8_t> bytes,
                 std::optional<std::chrono::steady_clock::time_point> now = std::nullopt);
  Result tick();
  bool publishes() const;
  bool evicted() const;
  Result notice(std::string message);
  Result reject(std::uint32_t reason, std::string log_reason);
  void disconnect();
  void set_client_ip(std::string ip);
  void set_client_meta(std::string ip, std::string ua);
  std::string diagnostic() const;
  core::AccountId account() const { return state_ ? state_->account : core::AccountId{}; }
  std::uint64_t group() const { return state_ ? state_->group : 0; }
  world::WorldInstance* active_world() const { return state_ ? state_->world : nullptr; }
  std::string request_transfer(std::string map, std::string warp, std::string operation = {});
  bool position_at_warp(std::uint32_t object);
  bool position_at_checkpoint(std::uint32_t object);
  bool position_at_npc(std::uint32_t type);
  bool prepare_rescue(Session& target);

 private:
  friend class Sessions;
  Sessions& sessions_;
  wire::Codec codec_;
  std::shared_ptr<LogicalSession> state_;
  std::string client_ip_;
  std::string user_agent_;
  std::uint64_t connection_{};
  bool identified_{}, closed_{};
  std::uint64_t received_{}, sent_{};
  Result identify(const Bytes& frame);
  Result receive_receipt(const Bytes& frame);
  Result receive_reliable(const Bytes& frame);
  void queue_reliable(std::span<const wire::ReliableCommand> commands);
  void flush_reliable(std::vector<Bytes>& frames);
  void mark_reliable(std::uint32_t tick);
  struct Feedback;
  void handle_request(const wire::ClientRequest& request, Feedback& feedback);
  void handle_input(const wire::ClientRequest& request);
  void handle_passkey(const wire::ClientRequest& request, Feedback& feedback);
  void handle_settings(const wire::ClientRequest& request, Feedback& feedback);
  void handle_equipment(const wire::ClientRequest& request, Feedback& feedback);
  void begin_split(std::uint8_t splitter_rarity);
  void sync_split_world();
  void cycle_split_part();
  void unsplit_session(bool preserve_active_position = true);
  bool handle_split_equipment(const wire::ClientRequest& request,
                              const std::vector<store::EquipmentEntry>& items,
                              std::optional<std::uint32_t> loadout_index, Feedback& feedback);
  bool handle_split_talents(const wire::ClientRequest& request,
                            std::optional<std::uint32_t> talent, Feedback& feedback);
  void handle_npc(const wire::ClientRequest& request, Feedback& feedback);
  void finish_forge();
  Result unsupported(std::uint64_t code, std::string reason);
  void leave_world();
  bool update_ban();
  Bytes encode_snapshot(std::uint32_t tick, std::span<const std::uint32_t> deleted,
                        std::span<const Bytes> records, std::span<const Bytes> commands = {},
                        PhaseDurations* phases = nullptr);
  void prepare_world_input();
  void tick_world(Publication& publication, PhaseDurations& phases, PublishViews& views);
  Result tick_projection(const store::PublishProfiles& profiles, bool& needs_world);
  void finish_tick(Result& result, const store::PublishProfiles& profiles,
                   PhaseDurations& phases, bool parallel = false);
  Result resume_world();
  bool append_profile_commands(std::vector<wire::ReliableCommand>& commands, std::uint32_t tick,
                               std::optional<std::uint64_t> known_version = std::nullopt);
  void append_profile_update(std::vector<Bytes>& frames, std::uint32_t tick,
                             bool allow_throttle = false,
                             std::optional<std::uint64_t> known_version = std::nullopt);
  void refresh_equipment();
  std::string select_start_map(std::uint32_t selector);
  void sync_world(bool force_home_reset = false);
  void settle_equipment_slots();
  void persist_world_progress();
};
}  // namespace florr::app
