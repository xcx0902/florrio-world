#pragma once

#include "core/id.hpp"
#include "core/rng.hpp"
#include "core/spatial.hpp"
#include "sim/authority.hpp"
#include "sim/entity_store.hpp"
#include "sim/entity_table.hpp"
#include "sim/player_input.hpp"
#include "sim/player_session.hpp"
#include "world/announcements.hpp"
#include "world/entities.hpp"
#include "world/fixture_names.hpp"
#include "world/garden_map.hpp"
#include "world/talents.hpp"
#include "world/tick_tasks.hpp"
#include "world/level_stats.hpp"
#include "world/world_limits.hpp"
#include "world/world_catalog.hpp"
#include "world/world_events.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace florr::core {
class WallClock;
}

namespace florr::world {

core::Vec2 advance_orbit_spring(core::Vec2 position, core::Vec2 target, core::Vec2& velocity,
                                double dt);
[[nodiscard]] core::Vec2 player_view_extents(double vision_delta, double camera_zoom);

struct JoinQueueEntry {
  core::AccountId account;
  core::ConnectionId connection;
};
struct LeaveQueueEntry {
  core::ConnectionId connection;
  sim::LeaveKind kind{sim::LeaveKind::disconnected};
};
struct InputQueueEntry {
  core::ConnectionId connection;
  core::LifeId life;
  sim::PlayerInput input;
};
struct RespawnQueueEntry {
  core::ConnectionId connection;
  core::LifeId life;
};

using Loadout = std::array<LoadoutPetal, 20>;
using limits::active_loadout_slots;
struct PetalSlotStatus {
  double health_fraction{1};
  double recharge_progress{1};
  // The native Live icons renderer follows up to eight copies per slot.
  std::array<core::EntityId, 8> petals{};
  // A missing counter hides the native slot label; zero is a visible value.
  std::optional<std::uint32_t> counter;
  // Native cross reserved for Super+ mob special attacks; normal disable uses recharge 0.
  bool disabled{};
  bool locked{};
};

struct PickupRequest {
  core::AccountId account;
  const DroppedItem* drop;
};

struct MobDefeat {
  core::AccountId account;
  Mob kind;
  Rarity rarity;
  std::string key;
  std::uint32_t experience;
};

struct HelScoreEntry {
  core::AccountId account;
  core::EntityId body;
  std::string name;
  std::uint64_t score{};
};
struct HelScoreboard {
  std::uint32_t alive{};
  std::vector<HelScoreEntry> leaders;
};

struct SpawnAreaStatus {
  std::size_t capacity{};
  std::size_t population{};
  double next_attempt{};
  std::uint64_t attempted_positions{};
  std::uint64_t successful_spawns{};
  std::string id;
  std::uint64_t blocked_attempts{}, unsupported_spawns{}, rare_spawns{};
};

struct RareMobPosition {
  core::EntityId id;
  Mob kind;
  Rarity rarity;
  core::Vec2 position;
};

struct CheckpointProgress {
  std::string map_id, checkpoint_id;
  int tier{};
  std::uint64_t last_touched{}, death_count{};
  bool eligible{true};
};

struct TransferPlayer {
  core::AccountId account;
  core::ConnectionId connection;
  core::LifeId life;
  core::Vec2 position;
  double health{}, max_health{};
  std::string name;
  Loadout loadout{};
  std::optional<CheckpointProgress> checkpoint;
  TalentSet talents;
  std::uint32_t level{1};
  std::size_t rift_slots{5};
  double second_chance_remaining{};
  double mana{};
  double undead_remaining{}, undead_duration{}, undead_unrevivable{};
  std::optional<std::size_t> undead_slot;
  double unrevivable_remaining{}, unrevivable_duration{};
  // Restore a refused transfer in its source instance without carrying the
  // completed Hel run's score into another map or a later return.
  core::WorldInstanceId hel_score_instance;
  std::uint64_t hel_score{};
};

// Simulation emits these only after a Mark finishes on its corpse. The owner
// drains the queue after joining all map workers, before publishing transfers.
struct MarkRequest {
  core::AccountId account;
  core::ConnectionId connection;
  core::LifeId life;
  core::AccountId source_account;
  Rarity rarity{Rarity::common};
  double confinement_seconds{};
};

// One authoritative world. Network callbacks enqueue work; step() applies the
// documented provisional phases. The pickup callback commits durable state
// synchronously before a drop is removed or a pickup event becomes visible.
class WorldInstance {
 public:
  WorldInstance(core::WorldInstanceId id, GardenMap map, std::uint64_t seed,
                std::shared_ptr<const WorldCatalog> catalog);
  WorldInstance(core::WorldInstanceId id, std::shared_ptr<const GardenMap> map,
                std::uint64_t seed, std::shared_ptr<const WorldCatalog> catalog);

  [[nodiscard]] core::WorldInstanceId id() const { return id_; }
  [[nodiscard]] const GardenMap& map() const { return *map_; }
  [[nodiscard]] const std::shared_ptr<const GardenMap>& map_resource() const { return map_; }
  [[nodiscard]] std::uint64_t map_revision() const { return map_revision_; }
  [[nodiscard]] bool pyramid_changing() const { return pyramid_reset_at_ > 0; }
  [[nodiscard]] bool pyramid_has_map(core::AccountId account) const {
    return pyramid_maps_.contains(account);
  }
  [[nodiscard]] double pyramid_light_radius(core::EntityId entity) const;
  [[nodiscard]] bool pyramid_illuminated(core::Vec2 point, double radius = 0) const;
  // The same lifecycle is used by timed shifts and development fixtures.
  void begin_pyramid_shift();
  core::EntityId spawn_map_pickup(core::Vec2 position);
  [[nodiscard]] std::uint64_t tick() const { return tick_; }
  [[nodiscard]] const sim::EntityStore& bodies() const { return store_; }
  [[nodiscard]] sim::EntityStore& bodies() {
    interest_index_state_ = InterestIndex::unavailable;
    pyramid_light_dirty_ = true;
    // Callers can mutate positions/liveness through this compatibility API.
    // Conservatively rebuild the query broad phase on its next read.
    entity_query_index_ready_ = false;
    return store_;
  }
  [[nodiscard]] const sim::PlayerRegistry& players() const { return players_; }
  [[nodiscard]] sim::PlayerRegistry& players() { return players_; }
  [[nodiscard]] const sim::LifeAuthority& authority() const { return authority_; }
  [[nodiscard]] sim::LifeAuthority& authority() { return authority_; }
  [[nodiscard]] const std::deque<WorldEvent>& events() const { return events_; }
  // Drained by the session owner after parallel simulation has joined.
  [[nodiscard]] std::vector<ChatEvent> take_chat_events() {
    return std::exchange(chat_events_, {});
  }
  [[nodiscard]] std::vector<MarkRequest> take_mark_requests() {
    return std::exchange(mark_requests_, {});
  }
  [[nodiscard]] std::deque<WorldEvent>::const_iterator events_after(std::uint64_t cursor) const;
  [[nodiscard]] const std::vector<DroppedItem>& drops() const { return drops_; }
  [[nodiscard]] std::uint64_t event_cursor() const { return event_sequence_; }
  [[nodiscard]] double elapsed() const { return elapsed_; }
  void set_wall_clock(const core::WallClock* clock) { wall_clock_ = clock; }
  [[nodiscard]] std::optional<std::int64_t> hel_daily_sacrifice_spawn_at() const {
    return hel_sacrifice_day_ ? std::optional(hel_sacrifice_spawn_at_) : std::nullopt;
  }
  void set_rift_elapsed(double elapsed);
  // A dispatcher must complete the call (or rethrow its exception) before
  // returning. The router uses it to keep external handlers on its own thread.
  using CallbackDispatcher = std::function<void(std::function<void()>)>;
  void set_callback_dispatcher(CallbackDispatcher dispatcher) {
    callback_dispatcher_ = std::move(dispatcher);
  }
  [[nodiscard]] std::vector<PetalStateView> petal_states() const;
  [[nodiscard]] HelScoreboard hel_scoreboard() const;
  [[nodiscard]] std::array<PetalSlotStatus, active_loadout_slots>
  petal_slot_status(core::LifeId life) const;
  [[nodiscard]] const CombatRules& combat_rules() const { return combat_rules_; }
  [[nodiscard]] const WorldCatalog* catalog() const { return catalog_.get(); }
  [[nodiscard]] std::optional<TransferPlayer> transfer_snapshot(core::AccountId account) const;
  [[nodiscard]] std::optional<TransferPlayer> mark_transfer_snapshot(
      core::AccountId account, core::LifeId expected_life) const;
  [[nodiscard]] std::optional<core::Vec2> available_mark_spawn(core::AccountId account);
  bool mark_respawn(core::LifeId life, std::optional<core::Vec2> reserved = {});
  [[nodiscard]] bool can_receive_transfer(core::AccountId account, core::Vec2 position) const;
  [[nodiscard]] std::optional<core::Vec2> available_transfer_point(core::AccountId account,
                                                                   core::Vec2 position) const;
  bool detach_transfer(core::AccountId account, core::LifeId expected_life);
  bool detach_mark_transfer(core::AccountId account, core::LifeId expected_life);
  bool accept_transfer(const TransferPlayer& player, core::Vec2 position);
  [[nodiscard]] const auto& termite_mound_ids() const { return termite_mound_ids_; }
  bool populate_termite_mound(Rarity rarity);
  [[nodiscard]] std::optional<core::Vec2> termite_mound_landing(core::AccountId account);
  bool evacuate_termite_mound(WorldInstance& destination, core::Vec2 position,
                              const std::map<core::LifeId, core::LifeId>& returned_lives);
  void complete_termite_mound(core::EntityId mound,
                              const std::map<core::AccountId, double>& contributions);
  void credit_diggers(const std::map<core::AccountId, double>& contributions);
  [[nodiscard]] const CheckpointProgress* checkpoint_progress(core::AccountId account) const;
  void restore_checkpoint(core::AccountId account, const CheckpointProgress& progress);
  void clear_checkpoint(core::AccountId account) { checkpoints_.erase(account); }
  void set_reentry_point(core::AccountId account, std::optional<core::Vec2> position);
  using CheckpointHandler = std::function<bool(core::AccountId, const CheckpointProgress&)>;
  void set_checkpoint_handler(CheckpointHandler handler) {
    checkpoint_handler_ = std::move(handler);
  }
  using SacrificeHandler =
      std::function<bool(core::AccountId, const std::string&, std::size_t, Rarity)>;
  void set_sacrifice_handler(SacrificeHandler handler) {
    sacrifice_handler_ = std::move(handler);
  }
  [[nodiscard]] PlayerStats player_stats(core::LifeId life) const;
  [[nodiscard]] int absorb_charges(core::LifeId life) const;
  void set_combat_rules(const CombatRules& rules);
  // nullopt keeps this batch in flight. Poll with the same defeat prefix or
  // an empty pickup span (drop pointers are valid only during submission).
  using DefeatBatch = std::function<std::optional<bool>(std::span<const MobDefeat>)>;
  using PickupBatch = std::function<std::optional<std::vector<bool>>(std::span<const PickupRequest>)>;
  [[nodiscard]] bool rewards_pending() const {
    return !pending_mob_defeats_.empty() || !pending_pickups_.empty();
  }
  // At shutdown the writer has drained and new batches execute inline.
  void finish_rewards();
  void collect_retryable_rewards(std::set<std::string>& keys) const;
  void set_reward_batches(DefeatBatch defeats, PickupBatch pickups) {
    defeat_batch_ = std::move(defeats);
    pickup_batch_ = std::move(pickups);
  }
  using MobDefeatHandler = std::function<bool(const MobDefeat&)>;
  void set_mob_defeat_handler(MobDefeatHandler handler) {
    mob_defeat_handler_ = std::move(handler);
  }
  using SquadHandler = std::function<std::vector<core::AccountId>(core::AccountId)>;
  void set_squad_handler(SquadHandler handler) {
    squad_handler_ = std::move(handler);
    squad_snapshot_ = false;
  }
  // The supplied reader must only access data frozen before the router step.
  void set_squad_snapshot_reader(SquadHandler reader) {
    squad_handler_ = std::move(reader);
    squad_snapshot_ = true;
  }
  void set_loot_squad_reader(SquadHandler reader) { loot_squad_reader_ = std::move(reader); }
  using DropMultiplierHandler = std::function<std::uint32_t(core::AccountId)>;
  void set_drop_multiplier_handler(DropMultiplierHandler handler) {
    drop_multiplier_handler_ = std::move(handler);
    use_drop_snapshot_ = false;
  }
  using BaseDropMultiplierHandler = std::function<std::uint32_t()>;
  void set_base_drop_multiplier_handler(BaseDropMultiplierHandler handler) {
    base_drop_multiplier_handler_ = std::move(handler);
    use_drop_snapshot_ = false;
  }
  struct DropRates {
    std::uint32_t base{1};
    std::map<core::AccountId, std::uint32_t> bonuses;
  };
  // The owner freezes these values for exactly one step. Standalone worlds
  // and custom callback handlers retain synchronous reads.
  void enable_drop_snapshot() { use_drop_snapshot_ = true; }
  void prepare_drop_snapshot(std::shared_ptr<const DropRates> rates) {
    if (!use_drop_snapshot_) return;
    drop_rates_ = std::move(rates);
    drop_rates_tick_ = tick_ + 1;
  }
  void set_super_spawn_cooldowns(std::uint32_t seconds,
                                 std::map<std::uint32_t, std::uint32_t> overrides) {
    super_spawn_settings_->seconds = seconds;
    super_spawn_settings_->overrides = std::move(overrides);
  }
  void set_spawn_area_settings(std::uint32_t area_per_mob,
                               std::map<std::string, std::uint32_t> overrides);
  void share_spawn_settings(const WorldInstance& primary) {
    super_spawn_settings_ = primary.super_spawn_settings_;
    spawn_area_settings_ = primary.spawn_area_settings_;
    refresh_spawn_capacities();
  }
  using PickupHandler = std::function<bool(core::AccountId, const DroppedItem&)>;
  void set_pickup_handler(PickupHandler handler) { pickup_handler_ = std::move(handler); }
  // A host supplies a fresh namespace for drop and defeat keys on each boot. Tests use the
  // deterministic constructor namespace so their replay digests are stable.
  void set_drop_epoch(std::string epoch);

  void enqueue_join(core::AccountId account, core::ConnectionId connection);
  // Display-only permanent nickname for one account. Applied at a tick
  // boundary, before joins, so a new player profile uses it immediately.
  void enqueue_name(core::AccountId account, std::string name);
  void enqueue_loadout(core::AccountId account, const Loadout& loadout);
  void enqueue_talents(core::AccountId account, const TalentSet& talents);
  void enqueue_level(core::AccountId account, std::uint32_t level);
  void set_rift_slots(core::AccountId account, std::size_t slots);
  [[nodiscard]] TalentEffects talent_stats(core::AccountId account) const;
  [[nodiscard]] std::optional<std::size_t> locked_bandage_slot(core::AccountId account) const;
  [[nodiscard]] const TalentSet& player_talents(core::AccountId account) const;
  [[nodiscard]] std::uint32_t player_level(core::AccountId account) const;
  [[nodiscard]] const Loadout* loadout(core::AccountId account) const;
  void enqueue_leave(core::ConnectionId connection, sim::LeaveKind kind);
  bool enqueue_input(core::ConnectionId connection, core::LifeId life,
                     const sim::PlayerInput& input);
  void enqueue_kill(core::LifeId life);
  void enqueue_respawn(core::ConnectionId connection, core::LifeId life);
  void enqueue_rescue(core::ConnectionId rescuer, core::LifeId rescuer_life,
                      core::LifeId target_life);
  void enqueue_expire(core::AccountId account);
  void expire_account(core::AccountId account);
  void enqueue_fixture(fixtures::Kind kind);
  void enqueue_fixture(std::string_view name);
  void step(double dt, const TickTasks& tasks = {});
  // The router runs any returned continuation in map order before publishing.
  // A worker can start another map while an earlier map is still simulating.
  [[nodiscard]] std::function<void()> step_until_rewards(double dt, const TickTasks& tasks);

  [[nodiscard]] std::optional<WorldEntityView> view(core::EntityId id) const;
  [[nodiscard]] std::vector<WorldEntityView> visible_entities() const;
  // Finish lazy index writes before concurrent observers read the same world.
  void prepare_visibility() const;
  // Ordered candidates including required owners and segment leaders.
  // view() still decides whether a candidate has a visible representation.
  [[nodiscard]] std::vector<core::EntityId> interest_ids(core::Vec2 center, double radius) const;
  [[nodiscard]] std::vector<core::EntityId> interest_ids(core::Vec2 center,
      core::Vec2 half_extents, core::AccountId observer = {}) const;
  [[nodiscard]] std::vector<WorldEntityView> entities_in_interest(core::Vec2 center,
                                                                  double radius) const;
  [[nodiscard]] const EntityProfile* profile(core::EntityId id) const;
  [[nodiscard]] EntityProfile* profile(core::EntityId id);
  struct AdminSpawnBatch {
    std::vector<core::Vec2> positions;
    std::vector<core::EntityId> entities;
  };
  [[nodiscard]] std::vector<core::Vec2> spawn_mobs_at(Mob kind, Rarity rarity,
                                                    core::Vec2 position, std::size_t count);
  [[nodiscard]] AdminSpawnBatch spawn_mobs_at_tracked(Mob kind, Rarity rarity,
                                                      core::Vec2 position, std::size_t count);
  std::size_t despawn_mobs(std::span<const core::EntityId> heads);
  std::optional<core::Vec2> teleport_player(core::AccountId account, core::Vec2 destination);
  [[nodiscard]] std::optional<WorldEntityView> nearby_npc(
      core::AccountId account, std::optional<MapObjectKind> kind = std::nullopt) const;
  core::EntityId spawn_npc(MapObjectKind kind, Rarity rarity, core::Vec2 position,
                           std::uint32_t recipe = 0);
  void set_forged_unique_types(std::span<const std::uint32_t> types);
  void announce_super_craft();

  // Fixture helpers use the same bodies and combat pipeline as the production
  // world. Only the development host exposes them to external callers.
  core::EntityId spawn_entity(EntityKind kind, std::string name, core::Vec2 position, double radius,
                              double health, core::AccountId owner = {},
                              core::LifeId owner_life = {});
  core::EntityId spawn_mob(Mob kind, core::Vec2 position, double radius, double health);
  core::EntityId spawn_mob_from_catalog(Mob kind, Rarity rarity, core::Vec2 position);
  core::EntityId spawn_petal(core::LifeId owner_life, Petal kind, core::Vec2 position,
                             double radius, double health, double orbit_radius, double orbit_phase);
  core::EntityId spawn_petal_from_catalog(core::LifeId owner_life, Petal kind, Rarity rarity,
                                          core::Vec2 position, double orbit_radius,
                                          double orbit_phase);
  core::EntityId spawn_drop(Petal kind, Rarity rarity, core::Vec2 position, core::AccountId owner = {},
                            std::uint64_t count = 1);
  void spread_drops(std::size_t first_drop, core::Vec2 center);
  bool erase_entity(core::EntityId entity);

  [[nodiscard]] core::Vec2 spawn_point() const { return map_->spawn_point(); }
  [[nodiscard]] std::string digest() const;
  [[nodiscard]] std::size_t spawn_area_count() const { return spawn_slots_.size(); }
  [[nodiscard]] std::vector<SpawnAreaStatus> spawn_area_status() const;
  [[nodiscard]] std::vector<RareMobPosition> rare_mobs() const;
  [[nodiscard]] std::map<Mob, double> super_cooldowns() const;

 private:
  friend class WorldSnapshot;
  friend class InteractionRules;
  [[nodiscard]] std::vector<core::EntityId> interest_ids_impl(
      core::Vec2 center, core::Vec2 half_extents, std::optional<double> circular_radius,
      core::AccountId observer = {}) const;
  template <typename Callback>
  auto external_call(Callback&& callback) const {
    if (!callback_dispatcher_) {
      return callback();
    }
    std::optional<std::invoke_result_t<Callback>> result;
    callback_dispatcher_([&] { result.emplace(callback()); });
    return std::move(*result);
  }

  [[nodiscard]] std::uint32_t base_drop_multiplier() const;
  [[nodiscard]] std::uint32_t drop_multiplier(core::AccountId account) const;
  const PetalDefinition& petal_definition(Petal kind) const;
  const MobDefinition& mob_definition(Mob kind) const;
  [[nodiscard]] const PetalRarityRules* definition_for_rarity(Petal kind, Rarity rarity) const;

  // Per-copy state shared by player slots and the smaller NPC equipment rings.
  struct PetalInstance {
    core::EntityId entity;
    double active_seconds{};
    core::LifeId revive_target;
    double revive_seconds{};
    std::uint8_t card_suit{};

    void reset_activation() {
      active_seconds = 0;
      revive_target = {};
      revive_seconds = 0;
    }
  };

  struct PetalSlot : PetalInstance {
    core::LifeId owner_life;
    // Virtual Crown petals orbit this life, but belong to the granting Crown.
    core::EntityId crown_source;
    core::LifeId crown_life;
    std::size_t loadout_slot{20};
    unsigned copy_index{};
    unsigned copies{1};
    std::string name;
    Petal kind{Petal::none};
    Rarity rarity{Rarity::common};
    const PetalBehavior* behavior{};
    double radius{};
    double health{};
    double damage{};
    double heal{};
    double activation_seconds{};
    double phase{};
    double reload_seconds{};
    double reload_remaining{};
    double reload_duration{};
    bool pending_swap_reload{};
    // Swaps/forced suppression pause healing; breakage and Shovel preserve it.
    bool healing_ready{};
    double attack_timer{};
    double ability_timer{};
    double travel_distance{};
    core::Vec2 travel_origin;
    bool travel_origin_known{};
    int charges{};
    core::EntityId placed{};
    std::vector<core::EntityId> summons;
    // New petals and returning Egg shells cannot displace an existing phase anchor.
    bool entering_orbit{};
    bool disabled{};
    bool mimic{};

    void start_reload(double duration) {
      reload_duration = duration;
      reload_remaining = duration;
      pending_swap_reload = false;
      reset_activation();
    }
  };

  [[nodiscard]] PetalSlot* active_root(core::LifeId life);
  [[nodiscard]] const PetalSlot* active_root(core::LifeId life) const;
  [[nodiscard]] bool petal_enabled(const PetalSlot& slot) const;
  [[nodiscard]] bool petals_disabled(core::LifeId life, Petal kind = Petal::none) const;
  [[nodiscard]] double petal_rotation_speed(core::LifeId life) const;
  void apply_join(const JoinQueueEntry& entry);
  void apply_leave(const LeaveQueueEntry& entry);
  void apply_death(core::LifeId life);
  void try_sacrifice(const sim::PlayerRecord& player, const PetalSlot& slot,
                     std::size_t slots, core::Vec2 position);
  void apply_respawn(const RespawnQueueEntry& entry);
  bool apply_input(const InputQueueEntry& entry, double dt, bool continuing = false);
  void equip_initial_petals(core::LifeId life);
  void sync_champion_petals();
  void recharge_petals(core::LifeId life);
  EntityProfile new_player_profile(core::AccountId account, core::LifeId life) const;
  void start_hel_second_chance_cooldown(core::AccountId account);
  Loadout initial_loadout(core::AccountId account) const;
  void resize_loadout(core::AccountId account, std::size_t before, std::size_t after);
  void apply_pending_talents();
  void apply_pending_loadouts();
  void equip_slot(core::LifeId life, std::size_t index, const LoadoutPetal& item, bool swapped);
  unsigned orbit_copies(core::LifeId life, Petal kind, Rarity rarity, std::size_t index) const;
  [[nodiscard]] bool has_orbit_copy(core::LifeId life, std::size_t index, unsigned copy) const;
  PetalSlot make_slot(core::LifeId life, std::size_t index, const LoadoutPetal& item, unsigned copy,
                      unsigned copies);
  [[nodiscard]] unsigned petal_copies(core::LifeId life, Petal kind, Rarity rarity,
                                      std::size_t slot) const;
  void space_equipped_petals(core::LifeId life, double phase, bool preserve_phase = false);
  struct PetalSpawn;
  EntityProfile& spawn_equipped_petal(PetalInstance& slot, LoadoutPetal item,
                                      const PetalSpawn& spawn);
  void roll_card_suit(PetalInstance& slot);
  core::EntityId materialize_petal(PetalSlot& slot);
  void break_petal(core::EntityId entity, PetalBreakCause cause);
  void remove_petal_summons(PetalSlot& slot);
  void remove_owned_entities(core::LifeId life);
  void release_petal_effects(core::EntityId entity);
  void remove_orphans();
  void update_petals(double dt, const TickTasks& tasks);
  void update_mobs(double dt, const TickTasks& tasks);
  void update_projectiles(double dt);
  void update_statuses(double dt, const TickTasks& tasks);
  // Placement and targeting share a lazy broad phase across ticks. Spawns,
  // erasures and tracked movement maintain it even outside an EntityQuery.
  // Queries retain EntityStore's slot order.
  class EntityQuery {
   public:
    explicit EntityQuery(WorldInstance& world);
    ~EntityQuery();
    EntityQuery(const EntityQuery&) = delete;
    EntityQuery& operator=(const EntityQuery&) = delete;
    [[nodiscard]] const core::QuadTree& index();
    void query(const core::Aabb& area, std::vector<std::size_t>& out);
    void refresh(core::EntityId entity);
    [[nodiscard]] double maximum_radius();
    struct Track {
      EntityQuery& query;
      core::EntityId entity;
      ~Track() { query.refresh(entity); }
    };

   private:
    WorldInstance& world_;
    EntityQuery* previous_;
  };
  void refresh_entity_query(core::EntityId entity);
  void rebuild_entity_query_index();
  [[nodiscard]] const core::QuadTree& live_index();
  void refresh_entity_query_entry(core::EntityId entity);
  void refresh_entity_query_maximum_radius();
  struct MobTargets;
  struct MobMotion;
  struct MobAttack;
  void collect_mob_targets(MobTargets& candidates);
  const sim::Body* select_mob_target(MobTargets& candidates, core::EntityId entity,
                                     EntityProfile& mob, MobBrain& brain, sim::Body* body,
                                     double mob_dt);
  void move_mob(MobTargets& candidates, core::EntityId entity, EntityProfile& mob, MobBrain& brain,
                sim::Body* body, const sim::Body* target_body, double mob_dt);
  void position_mob(MobTargets& candidates, sim::Body& body, core::Vec2 position);
  void update_mob_attack(core::EntityId entity, EntityProfile& mob, MobBrain& brain, double dt);
  void update_mecha_cogwheels(core::EntityId entity, EntityProfile& mob, MobBrain& brain,
                              double dt);
  void mob_summon(core::EntityId entity, EntityProfile& mob, MobBrain& brain);
  core::EntityId spawn_mob_projectile(core::EntityId source, const EntityProfile& mob,
                                      const MobAbility& ability, core::Vec2 direction,
                                      core::EntityId reuse = {}, bool barrage = false);
  bool spawn_lightning(core::EntityId source, core::AccountId owner, core::LifeId life,
                       core::Vec2 position, double damage, int bounces, double radius,
                       double shock_seconds, core::EntityId first_target = {});
  void apply_damage(const DamageEvent& event);
  core::EntityId spawn_ground_petal(Petal kind, Rarity rarity, core::Vec2 position, double radius,
                                    double lifetime, double damage, core::LifeId owner_life = {});
  core::EntityId spawn_effect_petal(Petal kind, Rarity rarity, std::string name,
                                    core::Vec2 position, double radius, core::Vec2 velocity,
                                    double lifetime, core::LifeId owner_life,
                                    core::AccountId owner);
  void recompute_player_stats(core::LifeId life);
  void update_mana(double dt);
  [[nodiscard]] Petal mimic_target(Petal preceding, Rarity rarity) const;
  void resolve_mimics(core::LifeId life, bool swapped = false);
  [[nodiscard]] double mana_cost(const PetalSlot& slot) const;
  bool spend_mana(const PetalSlot& slot, double cost, ManaUse cause);
  void configure_petal(PetalSlot& slot, Petal kind, Rarity rarity);
  struct PetalPass;
  struct PetalAction;
  struct SupportAction;
  void disable_slot(PetalSlot& slot, bool retain_healing = false);
  void prepare_petals(PetalPass& pass, double dt, const TickTasks& tasks);
  void consume_petal(PetalAction& action, PetalBreakCause cause);
  void apply_ability(PetalAction& action);
  std::optional<PetalBreakCause> approach_corpse(SupportAction& action);
  std::optional<PetalBreakCause> update_support_petal(SupportAction action);
  void launch_petal(PetalAction& action);
  void summon_from_petal(PetalAction& action);
  void corrupt_summoned_beetles(core::LifeId life);
  void update_contact_petal(PetalAction& action);
  void apply_lasers(const std::vector<core::EntityId>& laser_sources, double dt);
  void apply_monstera_healing(std::vector<core::EntityId>& monstera_sources, double dt);
  struct MonsteraAura;
  void collect_monstera_heals(const MonsteraAura& aura, double dt,
                              std::map<core::EntityId, DamageEvent>& best_heals);
  void apply_radiation(std::vector<core::EntityId>& radiation_sources, double dt);
  void teleport_to_ankh(core::LifeId life, core::Vec2 destination);
  void apply_petal_on_death(core::LifeId life);
  void apply_petal_on_hit(core::LifeId life);
  void explode_petal(core::EntityId entity, EntityProfile& petal, core::Vec2 position);
  EntityProfile& health_owner(EntityProfile& part);
  void update_ground_petals(double dt);
  void refresh_web_slow(const TickTasks& tasks);
  [[nodiscard]] const MobBehavior& behavior(Mob kind) const;
  [[nodiscard]] const PetalBehavior& petal_behavior(Petal kind) const;
  [[nodiscard]] PlayerStats& stats(core::LifeId life);
  [[nodiscard]] double mob_speed_for(const MobBrain& brain, const EntityProfile& mob) const;
  bool hatch_ant_egg(core::EntityId egg);
  void initialize_dandelion_missiles(core::EntityId entity, EntityProfile& mob, MobBrain& brain);
  void initialize_mounted_missile(core::EntityId entity, EntityProfile& mob, MobBrain& brain);
  core::EntityId spawn_mounted_missile(core::EntityId entity, const EntityProfile& mob,
                                     Rarity rarity, bool barrage = false);
  void release_dandelion_missiles(core::EntityId entity, EntityProfile& mob, MobBrain& brain,
                                  bool all);
  [[nodiscard]] bool aggro_protected(const EntityProfile& target) const;
  bool provoke_target(MobBrain& brain, core::EntityId mob, core::EntityId attacker);
  void provoke_mobs(core::EntityId source, core::AccountId owner, core::LifeId life, core::Vec2 pos,
                    double radius, bool force);
  void update_knockback(double dt, const TickTasks& tasks);
  void resolve_contacts(double dt, const TickTasks& tasks);
  struct HealthPass;
  void apply_health_changes();
  void settle_deaths(const TickTasks& tasks = {});
  void commit_mob_defeats();
  void finish_step();
  void update_drops(double dt, const TickTasks& tasks);
  bool erase_entity_impl(core::EntityId entity, bool compact_drops);
  void erase_drops(std::span<const core::EntityId> entities);
  void collect_drops(const TickTasks& tasks);
  void commit_pickups();
  void update_spawn_areas();
  void update_hel_daily_sacrifice();
  void update_checkpoints();
  void update_pyramid();
  void reset_pyramid();
  void rebuild_spawn_slots();
  void refresh_spawn_capacities();
  void balance_super_spawns();
  [[nodiscard]] std::uint32_t super_cooldown_seconds(Mob kind) const;
  [[nodiscard]] bool super_spawn_blocked(Mob kind) const;
  void remove_rare_mob(core::EntityId id, const EntityProfile& value);
  void rebuild_pyramid_lights() const;
  bool rescue_player(core::LifeId rescuer, core::LifeId target, double protection = 5,
                     double cooldown = 600, bool attached = false);
  void resolve_body_collisions(double dt, const TickTasks& tasks);
  [[nodiscard]] bool mob_underground(core::EntityId entity) const;
  // An optional index must reflect all currently live solid bodies.
  [[nodiscard]] bool position_available(core::Vec2 position, double radius,
                                        core::EntityId ignore = {},
                                        const core::QuadTree* index = nullptr,
                                        bool underground_worm = false) const;
  [[nodiscard]] std::optional<core::Vec2> free_near(core::Vec2 position, double radius,
                                                    core::EntityId ignore = {},
                                                    const core::QuadTree* index = nullptr,
                                                    bool underground_worm = false) const;
  [[nodiscard]] double sample_mob_radius(Mob kind, Rarity rarity, double scale = 1.0);
  void announce_spawn(Mob kind, Rarity rarity);
  void queue_chat(ChatEvent event);
  core::EntityId spawn_mob_with_radius(Mob kind, Rarity rarity, core::Vec2 position, double radius);
  struct MobPlacement {
    core::Vec2 position;
    double radius;
  };
  std::optional<MobPlacement> plan_mob_spawn(Mob kind, Rarity rarity, core::Vec2 position,
                                              double radius_scale);
  core::EntityId spawn_mob_near(Mob kind, Rarity rarity, core::Vec2 position,
                                double radius_scale = 1.0);
  [[nodiscard]] std::uint32_t flower_appearance(core::LifeId life) const;
  void apply_fixture(fixtures::Kind kind);
  void rebuild_snapshot();
  std::optional<core::Vec2> available_spawn(core::AccountId account = {});
  std::optional<TransferPlayer> transfer_snapshot_impl(core::AccountId account,
      core::LifeId expected_life, bool marked) const;
  bool detach_transfer_impl(core::AccountId account, core::LifeId expected_life, bool marked);
  std::optional<core::Vec2> safe_near(core::Vec2 center, double radius,
                                      const MapShape* region = nullptr,
                                      core::EntityId ignore = {}) const;
  void record(WorldEventPayload payload, core::EntityId entity, core::LifeId life,
              core::Vec2 position);

  core::WorldInstanceId id_;
  std::shared_ptr<const GardenMap> map_;
  std::uint64_t map_revision_{1};
  double pyramid_next_shift_{limits::pyramid_shift_interval};
  double pyramid_reset_at_{};
  double pyramid_next_map_{limits::pyramid_map_spawn_interval};
  // Discoveries belong to this maze generation, across lives and visits.
  std::set<core::AccountId> pyramid_maps_;
  struct PyramidLight {
    core::Vec2 position;
    double radius{};
  };
  mutable std::vector<PyramidLight> pyramid_lights_;
  mutable sim::EntityTable<double> pyramid_light_radii_;
  mutable std::optional<core::QuadTree> pyramid_light_index_;
  mutable bool pyramid_light_dirty_{true};
  std::shared_ptr<const WorldCatalog> catalog_;
  core::IdSequence<core::LifeTag> lives_;
  sim::EntityStore store_;
  sim::LifeAuthority authority_;
  sim::PlayerRegistry players_;
  std::vector<core::EntityId> orphaned_entities_;
  core::RngStreams rng_;
  CallbackDispatcher callback_dispatcher_;
  CombatRules combat_rules_;
  sim::EntityTable<EntityProfile> profiles_;
  std::set<core::EntityId> termite_mound_ids_;
  sim::EntityTable<MobBrain> mob_brains_;
  EntityQuery* entity_query_{};
  std::map<core::LifeId, PlayerStats> stats_;
  std::map<core::LifeId, double> mana_;
  std::vector<PetalSlot> petal_slots_;
  // Keep the global orbit order, with a smaller ordered range for each life.
  // Offsets survive vector growth. Compaction must rebuild them before use.
  std::map<core::LifeId, std::vector<std::size_t>> petal_indices_;
  [[nodiscard]] std::span<const std::size_t> petal_indices(core::LifeId life) const;
  void append_petal_slot(PetalSlot slot);
  void rebuild_petal_indices();
  template <class Predicate>
  void erase_petal_slots(Predicate remove) {
    if (std::erase_if(petal_slots_, remove)) rebuild_petal_indices();
  }
  struct DisabledSlot {
    std::size_t index;
    double until;
  };
  std::map<core::LifeId, DisabledSlot> psionic_slots_;
  std::map<core::AccountId, Loadout> loadouts_, pending_loadouts_;
  struct ActiveTalents {
    // A publication can retain this version while the next tick replaces it.
    std::shared_ptr<const TalentSet> nodes;
    TalentEffects effects;
    explicit ActiveTalents(const TalentSet& value)
        : nodes(std::make_shared<const TalentSet>(value)), effects(talent_effects(value)) {}
  };
  std::map<core::AccountId, ActiveTalents> talents_;
  std::map<core::AccountId, TalentSet> pending_talents_;
  std::map<core::AccountId, std::uint32_t> levels_, pending_levels_;
  std::map<core::AccountId, std::size_t> rift_slots_;
  double rift_elapsed_{};
  std::map<core::AccountId, double> second_chance_ready_;
  std::map<core::AccountId, std::string> names_, pending_names_;
  std::map<core::AccountId, CheckpointProgress> checkpoints_;
  std::map<core::AccountId, core::Vec2> reentry_points_;
  CheckpointHandler checkpoint_handler_;
  SacrificeHandler sacrifice_handler_;
  std::string sacrifice_key(core::LifeId life) const {
    return drop_epoch_ + ":sacrifice:" + std::to_string(life.value());
  }
  struct RescueRequest {
    core::ConnectionId rescuer;
    core::LifeId rescuer_life, target_life;
    double cooldown{600};
    bool attached{};
    core::EntityId petal;
  };
  std::deque<RescueRequest> rescue_queue_;
  std::map<core::LifeId, core::EntityId> sacrifice_mobs_;
  std::set<core::LifeId> marked_lives_;
  std::vector<MarkRequest> mark_requests_;
  std::map<core::AccountId, double> unrevivable_until_;
  std::map<core::AccountId, double> unrevivable_duration_;
  void prevent_revival(core::AccountId account, double duration);
  std::deque<JoinQueueEntry> join_queue_;
  std::deque<LeaveQueueEntry> leave_queue_;
  std::map<core::ConnectionId, InputQueueEntry> input_queue_;
  std::deque<core::LifeId> kill_queue_;
  std::map<core::ConnectionId, core::LifeId> respawn_queue_;
  std::deque<core::AccountId> expire_queue_;
  std::vector<DroppedItem> drops_;
  std::deque<WorldEvent> events_;
  std::vector<ChatEvent> chat_events_;
  std::vector<DamageEvent> pending_health_;
  std::map<core::EntityId, std::map<core::AccountId, double>> contributions_;
  // Loot credit can include resisted damage and credit inherited from another mob.
  std::map<core::EntityId, std::map<core::AccountId, double>> super_damage_;
  std::map<core::EntityId, DamageEvent> last_damage_;
  DefeatBatch defeat_batch_;
  PickupBatch pickup_batch_;
  PickupHandler pickup_handler_;
  MobDefeatHandler mob_defeat_handler_;
  SquadHandler squad_handler_;
  SquadHandler loot_squad_reader_;
  bool squad_snapshot_{};
  std::vector<core::AccountId> squad_for(core::AccountId account) const {
    if (squad_snapshot_) {
      return squad_handler_(account);
    }
    return external_call([&] { return squad_handler_(account); });
  }
  DropMultiplierHandler drop_multiplier_handler_;
  BaseDropMultiplierHandler base_drop_multiplier_handler_;
  bool use_drop_snapshot_{};
  std::shared_ptr<const DropRates> drop_rates_;
  std::uint64_t drop_rates_tick_{};
  std::deque<MobDefeat> pending_mob_defeats_;
  std::vector<MobDefeat> submitted_defeats_;
  struct PendingPickup {
    DroppedItem drop;
    core::AccountId account;
    core::LifeId life;
    core::EntityId body;
  };
  std::deque<PendingPickup> pending_pickups_;
  std::size_t submitted_pickups_{};
  double next_defeat_commit_{};
  std::string drop_epoch_;
  std::uint64_t drop_sequence_{};
  std::uint64_t event_sequence_{};
  double elapsed_{};
  enum class InterestIndex {
    unavailable,
    pending,
    current
  };
  core::QuadTree entity_query_index_;
  double entity_query_maximum_radius_{};
  std::vector<double> entity_query_radii_;
  bool entity_query_maximum_radius_dirty_{};
  bool entity_query_index_ready_{};
  core::SnapshotGrid snapshot_grid_;
  // Post-step AOI is read-only until the next mutation. Store each center once,
  // including off-map bodies clamped into the outer cells.
  struct InterestGrid {
    static constexpr std::size_t width = limits::interest_grid_width;
    struct Entry {
      core::EntityId id;
      const EntityProfile* profile;
      core::AccountId private_owner;
    };
    std::vector<std::vector<Entry>> cells{width * width};
    double padding{};
    void rebuild(const WorldInstance& world);
    static std::size_t cell(double value, double low, double high);
  };
  mutable std::optional<InterestGrid> interest_grid_;
  mutable InterestIndex interest_index_state_{InterestIndex::unavailable};
  struct SpawnSlot {
    const MapSpawnArea* area{};
    double next_spawn{};
    std::size_t capacity{};
    std::size_t population{};
    std::uint64_t attempted_positions{};
    std::uint64_t successful_spawns{};
    std::uint64_t blocked_attempts{}, unsupported_spawns{}, rare_spawns{};
    std::array<double, client_rarity(Rarity::super) + 1> rarity_weights{};
  };
  std::vector<MapSpawnArea> extra_spawn_areas_;
  std::vector<SpawnSlot> spawn_slots_;
  const core::WallClock* wall_clock_{};
  std::optional<std::int64_t> hel_sacrifice_day_;
  std::int64_t hel_sacrifice_spawn_at_{};
  bool hel_sacrifice_spawned_{};
  double super_scale_{};
  struct SpawnAreaSettings {
    std::uint32_t area_per_mob{limits::default_area_per_mob};
    std::map<std::string, std::uint32_t> overrides{
        {"garden", limits::garden_area_per_mob},
        {"jungle", limits::jungle_area_per_mob},
        {"pyramid", limits::pyramid_area_per_mob}};
  };
  std::shared_ptr<SpawnAreaSettings> spawn_area_settings_ = std::make_shared<SpawnAreaSettings>();
  struct SuperSpawnSettings {
    std::uint32_t seconds{900};
    std::map<std::uint32_t, std::uint32_t> overrides;
  };
  std::shared_ptr<SuperSpawnSettings> super_spawn_settings_ = std::make_shared<SuperSpawnSettings>();
  // A Pyramid shift can reassign spawn areas even to manually placed mobs.
  // Track natural origin by entity identity across those changes.
  std::set<core::EntityId> rare_mob_ids_;
  struct NaturalSuperState {
    std::set<core::EntityId> living;
    std::optional<double> last_death;
    [[nodiscard]] double remaining(double now, std::uint32_t duration) const {
      return last_death ? std::max(0.0, *last_death + duration - now) : 0;
    }
  };
  std::map<Mob, NaturalSuperState> natural_supers_;
  std::vector<core::EntityId> npc_ids_;
  struct DummyChat {
    double damage{};
    unsigned next_line{};
  };
  std::map<core::EntityId, DummyChat> dummy_chat_;
  struct NpcPetal : PetalInstance {
    double ready_at{}, phase_offset{};

    void start_reload(double now, double duration) {
      entity = {};
      ready_at = now + duration;
      reset_activation();
    }
  };
  struct NpcState {
    NpcEquipment effective_equipment{};
    std::array<std::vector<NpcPetal>, 10> petals;
    double phase{}, rotation_speed{2.5}, speed_multiplier{1};
  };
  sim::EntityTable<NpcState> npc_states_;
  std::set<Petal> forged_unique_types_;
  void configure_npc_equipment(core::EntityId entity);
  void update_npc_equipment(core::EntityId entity, double dt);
  void update_npc_chat(core::EntityId entity);
  void update_npcs(double dt);
  std::uint64_t tick_{};
  bool fixture_spawned_{};
  bool ecology_started_{};
  std::optional<fixtures::Kind> fixture_requested_;
};

}  // namespace florr::world
