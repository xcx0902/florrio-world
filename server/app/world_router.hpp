#pragma once

#include "app/performance.hpp"
#include "app/session_limits.hpp"
#include "core/clock.hpp"
#include "world/world_instance.hpp"

#include <array>
#include <deque>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace florr::app {

// f482's native main-map table; this selector is distinct from resource kind.
inline constexpr std::array<std::string_view, 5> main_maps{"garden", "desert", "ocean", "jungle", "hel"};

enum class TransferPhase {
  requested,
  reserved,
  detached,
  active,
  completed,
  rejected,
  rolled_back
};
enum class TransferReason : std::uint8_t {
  none,
  operation_conflict,
  transfer_capacity,
  hel_locked,
  stale_life_or_controller,
  transfer_pending,
  destination_unavailable,
  destination_point_missing,
  destination_blocked,
  source_changed,
  destination_refused,
};
struct TransferOperation {
  std::string key, source, destination, destination_point;
  core::AccountId account;
  core::LifeId source_life, destination_life;
  TransferPhase phase{TransferPhase::requested};
  TransferReason reason{TransferReason::none};
  bool replayed{};
  core::Vec2 source_position;
  std::optional<core::Vec2> source_portal;
  bool source_spin_completed{};
  bool immediate{};
  [[nodiscard]] bool committed() const {
    return phase == TransferPhase::active || phase == TransferPhase::completed;
  }
};
[[nodiscard]] const char* transfer_phase_name(TransferPhase phase);
[[nodiscard]] const char* transfer_reason_name(TransferReason reason);

// One process owns every loaded instance. Routes select resources; account
// ownership is independent of physical sockets and survives socket replacement.
class WorldRouter {
 public:
  static constexpr std::size_t transfer_history_limit = limits::maximum_reliable_commands;
  explicit WorldRouter(world::WorldInstance& primary,
                       std::shared_ptr<const world::WorldCatalog> catalog,
                       std::size_t simulation_threads = 0,
                       std::function<std::uint64_t()> seed_source = {});
  ~WorldRouter();
  // Zero selects the hardware limit; one keeps all simulation on the caller.
  [[nodiscard]] std::size_t simulation_threads() const { return simulation_threads_; }
  [[nodiscard]] std::size_t worker_threads() const;
  void load_maps(const std::filesystem::path& index);
  bool rift_destination(core::AccountId account, core::ConnectionId connection, bool victory);
  void register_map(std::shared_ptr<const world::GardenMap> map);
  void set_initializer(std::function<void(world::WorldInstance&)> initializer);
  [[nodiscard]] world::WorldInstance* find_world(std::string_view map) const;
  // Administrative mutations run between simulation steps on the host thread.
  [[nodiscard]] world::WorldInstance* admin_world(const std::string& map);
  [[nodiscard]] world::WorldInstance* world_for(core::AccountId account) const;
  [[nodiscard]] world::WorldInstance* exterior_world(world::WorldInstance* instance) const;
  [[nodiscard]] std::string persistent_map(core::AccountId account) const;
  [[nodiscard]] std::string selected_map(core::AccountId account) const;
  [[nodiscard]] const auto& worlds() const { return worlds_; }
  [[nodiscard]] const auto& maps() const { return maps_; }
  [[nodiscard]] const auto& operations() const { return operations_; }
  void remember(core::AccountId account, world::WorldInstance& world);
  bool restore_map(core::AccountId account, const std::string& map);
  void reset_document(core::AccountId account, const std::string& saved_map);
  // The authenticated start-page session checks discovery and idle state.
  bool select_start_map(core::AccountId account, const std::string& map);
  void set_mark_handler(std::function<bool(core::AccountId, double)> handler,
                        const core::WallClock* clock = nullptr);
  void set_cancel_mark_confinement(bool cancel);
  void restore_hel_until(core::AccountId account, double until);
  bool release_from_hel(core::AccountId account, bool move_to_garden,
                        core::ConnectionId connection = {}, core::LifeId expected_life = {},
                        bool playing = false);
  [[nodiscard]] double hel_until(core::AccountId account) const;
  [[nodiscard]] bool hel_locked(core::AccountId account) const;
  bool abandon_termite_mound(core::AccountId account);
  void release_private_world(core::AccountId account);
  void step(double dt);
  struct StepTiming {
    TimingWindow::Clock::time_point started, finished;
    TimingWindow::Clock::duration callback_wait{};
    TimingWindow::Clock::time_point collected{};
  };
  // Start/poll/wait and every external callback belong to the session owner.
  // Only simulation runs on the coordinator. Transfers finalize in poll/wait.
  void start_step(double dt, std::function<void()> notify = {},
                  TimingWindow::Clock::time_point not_before = TimingWindow::Clock::now());
  bool poll_step();
  // Shutdown can start a scheduled step now instead of waiting for its deadline.
  void wait_step(bool start_scheduled_now = false);
  [[nodiscard]] bool stepping() const { return stepping_; }
  [[nodiscard]] const StepTiming& last_step() const { return last_step_; }
  // Concurrent batches share a bounded pool; concurrent observers must be frozen.
  void project(std::span<const std::function<void()>> jobs, bool frozen = false);
  // Only for synchronous, read-only work within a map's capture job.
  [[nodiscard]] const world::TickTasks& capture_tasks(std::size_t concurrency);
  [[nodiscard]] const auto& map_timings() const { return map_timings_; }
  // External handlers may run while other maps are simulating. Apply their
  // level changes only after the barrier, before transfers and projection.
  void enqueue_level(core::AccountId account, std::uint32_t level);
  TransferOperation transfer(core::AccountId account, core::ConnectionId connection,
                             core::LifeId expected_life, std::string destination,
                             std::string destination_point, std::string key = {});
  TransferOperation admin_teleport(core::AccountId account, core::ConnectionId connection,
                                   core::LifeId expected_life, std::string destination,
                                   std::optional<core::Vec2> position = std::nullopt);
  // Ownership commits before delivery; only a receipt for the destination
  // baseline closes the operation. Socket replacement keeps the same owner.
  void confirm_projection(core::AccountId account, const world::WorldInstance& destination);
  // Development helpers still use authority and geometry, never browser state.
  bool position_at_warp(core::AccountId account, std::uint32_t object_id);

 private:
  void enter_start_map(core::AccountId account, world::WorldInstance& destination);
  class Workers;
  class AsyncStep;
  void begin_step(double dt);
  void simulate_step(double dt, const world::WorldInstance::CallbackDispatcher& dispatch);
  void finish_step(std::exception_ptr error);
  world::WorldInstance* ensure_world(const std::string& map);
  world::WorldInstance* ensure_crystal_room(core::AccountId account);
  void prune_private_worlds();
  TransferOperation transfer_to(core::AccountId account, core::ConnectionId connection,
                                core::LifeId expected_life, std::string destination,
                                std::string destination_point, std::string key,
                                std::optional<core::Vec2> position, bool immediate,
                                bool bypass_hel_lock = false);
  void update_termite_mounds();
  void update_marks();
  void retain_terminal_transfer(const TransferOperation& operation);
  struct TermiteMound {
    world::WorldInstance* source{};
    world::WorldInstance* interior{};
    core::EntityId entrance;
    core::Vec2 position;
    std::string route;
    double deadline{};
    std::uint64_t event_cursor{};
    bool closed{}, cleared{}, rewarded{}, finished{};
    std::map<core::AccountId, double> contributions;
    std::map<core::LifeId, core::AccountId> participants;
  };
  TermiteMound* open_termite_mound(world::WorldInstance& source, core::EntityId entrance);
  static std::optional<core::Vec2> safe_point(const world::GardenMap& map, core::Vec2 origin);
  world::WorldInstance& primary_;
  std::shared_ptr<const world::WorldCatalog> catalog_;
  std::function<std::uint64_t()> seed_source_;
  std::function<void(world::WorldInstance&)> initializer_;
  std::map<std::string, std::shared_ptr<const world::GardenMap>> maps_;
  std::map<std::string, world::WorldInstance*> worlds_;
  std::map<std::string, std::unique_ptr<world::WorldInstance>> owned_;
  std::map<std::string, std::shared_ptr<const world::GardenMap>> mound_maps_;
  std::map<core::EntityId, TermiteMound> termite_mounds_;
  std::map<world::WorldInstance*, world::WorldInstance*> mound_sources_;
  std::map<core::AccountId, world::WorldInstance*> owners_;
  std::map<core::AccountId, world::WorldInstance*> crystal_rooms_;
  std::set<core::AccountId> retired_crystal_rooms_;
  std::map<core::AccountId, std::string> last_main_maps_;
  std::map<core::AccountId, std::string> selected_maps_;
  std::function<bool(core::AccountId, double)> mark_handler_;
  const core::WallClock* wall_clock_{};
  std::map<core::AccountId, double> hel_deadlines_;
  bool cancel_mark_confinement_{};
  struct PendingMark {
    world::WorldInstance* source{};
    world::MarkRequest request;
    bool committed{};
    double retry_at{};
  };
  std::map<core::AccountId, PendingMark> pending_marks_;
  std::map<std::pair<core::AccountId, std::string>, TransferOperation> operations_;
  // Only terminal entries enter this bounded FIFO. Active entries keep stable
  // addresses until confirmation, independently of history insertion/eviction.
  std::deque<std::pair<core::AccountId, std::string>> terminal_transfers_;
  std::map<core::AccountId, TransferOperation*> active_transfers_;
  std::map<core::AccountId, bool> warp_armed_;
  std::map<core::AccountId, core::LifeId> warp_lives_;
  std::map<core::AccountId, std::uint64_t> warp_map_revisions_;
  struct WarpIngress {
    core::LifeId life;
    std::string portal;
    double started{};
  };
  std::map<core::AccountId, WarpIngress> warp_ingress_;
  std::uint64_t next_instance_{2}, next_operation_{1};
  std::map<std::string, TimingWindow> map_timings_;
  std::size_t simulation_threads_;
  std::unique_ptr<Workers> workers_;
  std::unique_ptr<AsyncStep> async_;
  StepTiming last_step_;
  bool stepping_{};
  std::map<core::AccountId, std::uint32_t> pending_levels_;
};

}  // namespace florr::app
