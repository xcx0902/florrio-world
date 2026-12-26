#include "app/world_router.hpp"

#include "app/session_limits.hpp"
#include "core/json.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <exception>
#include <limits>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace florr::app {
namespace {
bool is_main_map(std::string_view map) {
  return std::ranges::find(main_maps, map) != main_maps.end();
}
const std::string& timing_group(const std::string& route) {
  static const std::string mound = "mound", crystal_room = "crystal_room";
  if (route.starts_with("mound-")) return mound;
  if (route.starts_with("crystal_room:")) return crystal_room;
  return route;
}
}  // namespace
class WorldRouter::Workers {
 public:
  ~Workers() {
    {
      std::lock_guard lock(mutex_);
      stopping_ = true;
    }
    work_ready_.notify_all();
    threads_.clear();
  }
  std::size_t size() const {
    std::lock_guard lock(mutex_);
    return threads_.size();
  }
  void ensure_threads(std::size_t count) {
    std::lock_guard lock(mutex_);
    while (threads_.size() < count) threads_.emplace_back([this] { work(); });
  }
  const world::TickTasks& tasks() const { return tasks_; }
  void step(const std::map<std::string, world::WorldInstance*>& worlds, double dt,
            std::size_t limit, std::map<std::string, TimingWindow>& timings,
            const world::WorldInstance::CallbackDispatcher& dispatch) {
    std::size_t concurrency = worlds.size();
    std::vector<std::unique_ptr<Job>> jobs;
    jobs.reserve(worlds.size());
    for (const auto& [name, instance] : worlds) {
      instance->map().prepare_navigation();
      const auto entities = std::as_const(*instance).bodies().size();
      concurrency =
          std::max(concurrency, 1 + entities / limits::entities_per_worker_helper);
      auto job = std::make_unique<Job>();
      job->instance = instance;
      job->timing = &timings[timing_group(name)];
      job->dt = dt;
      jobs.push_back(std::move(job));
    }
    ensure_threads(std::min(concurrency, limit));
    try {
      for (const auto& job : jobs) {
        job->instance->set_callback_dispatcher(
            [this, task = job.get()](std::function<void()> callback) {
              std::unique_lock lock(mutex_);
              task->callback = std::move(callback);
              task->waiting = true;
              state_changed_.notify_all();
              task->resumed.wait(lock, [&] { return !task->waiting; });
              if (task->callback_error) std::rethrow_exception(task->callback_error);
            });
      }
    } catch (...) {
      for (const auto& job : jobs) job->instance->set_callback_dispatcher({});
      throw;
    }
    run(jobs, false, dispatch);
    for (const auto& job : jobs) {
      job->instance->set_callback_dispatcher({});
      job->timing->record(job->elapsed);
    }
    check_errors(jobs);
  }
  void project(std::span<const std::function<void()>> tasks) {
    std::vector<std::unique_ptr<Job>> jobs;
    for (const auto& task : tasks) {
      auto job = std::make_unique<Job>();
      job->projection = task;
      jobs.push_back(std::move(job));
    }
    // The owner assists projection only. If every simulation lane waits for an
    // external callback, publication still completes before those callbacks
    // mutate session state. This also avoids a second full thread pool.
    run(jobs, true, {});
    check_errors(jobs);
  }

 private:
  struct Batch {
    const world::TickTasks::Block& visit;
    const std::size_t count, helper_limit;
    std::atomic<std::size_t> next{};
    std::size_t helpers{};
    std::condition_variable joined;
    std::exception_ptr error;
    Batch(const world::TickTasks::Block& work, std::size_t size, std::size_t limit)
        : visit(work), count(size), helper_limit(limit) {}
  };
  void drain(Batch& batch) {
    try {
      for (;;) {
        const auto index = batch.next.fetch_add(1, std::memory_order_relaxed);
        if (index >= batch.count) return;
        batch.visit(index);
      }
    } catch (...) {
      batch.next.store(batch.count, std::memory_order_relaxed);
      std::lock_guard lock(mutex_);
      if (!batch.error) batch.error = std::current_exception();
    }
  }
  void parallel(std::size_t count, const world::TickTasks::Block& visit) {
    std::unique_lock lock(mutex_);
    const auto idle = threads_.size() > remaining_ ? threads_.size() - remaining_ : 0;
    if (count < 4 || threads_.size() < 2 || (!idle && count < 16)) {
      lock.unlock();
      for (std::size_t i = 0; i < count; ++i) visit(i);
      return;
    }
    // Keep the batch available while this map drains it. Once queued maps
    // finish, their workers can join the remaining large batches instead of
    // leaving the slowest map to finish alone at the barrier.
    Batch batch(visit, count, std::min(count / 2 - 1, threads_.size() - 1));
    batches_.push_back(&batch);
    lock.unlock();
    for (std::size_t i = 0; i < std::min(idle, batch.helper_limit); ++i) work_ready_.notify_one();
    drain(batch);
    lock.lock();
    std::erase(batches_, &batch);
    batch.joined.wait(lock, [&] { return batch.helpers == 0; });
    if (batch.error) std::rethrow_exception(batch.error);
  }
  Batch* available_batch() {
    Batch* best{};
    double best_load = std::numeric_limits<double>::infinity();
    for (auto* batch : batches_) {
      if (batch->helpers >= batch->helper_limit ||
          batch->next.load(std::memory_order_relaxed) >= batch->count) {
        continue;
      }
      const auto load = static_cast<double>(batch->helpers) / batch->helper_limit;
      if (load < best_load) {
        best = batch;
        best_load = load;
      }
    }
    return best;
  }
  struct Job {
    world::WorldInstance* instance{};
    TimingWindow* timing{};
    TimingWindow::Clock::duration elapsed{};
    double dt{};
    std::function<void()> projection, callback, finish;
    std::condition_variable resumed;
    std::exception_ptr callback_error, error;
    bool waiting{}, done{};
  };
  void run(const std::vector<std::unique_ptr<Job>>& jobs, bool assist,
           const world::WorldInstance::CallbackDispatcher& dispatch) {
    {
      std::lock_guard lock(mutex_);
      for (std::size_t i = assist ? 1 : 0; i < jobs.size(); ++i) queue_.push_back(jobs[i].get());
      remaining_ += jobs.size();
    }
    work_ready_.notify_all();
    // The assisting owner takes the first projection job. In particular the
    // session's SQLite connection stays on its owner while grids are prepared.
    if (assist && !jobs.empty()) execute(*jobs.front());
    // Each batch retains ownership of its own jobs and drains effects in map
    // order. Another publication may submit jobs while this batch is waiting.
    for (const auto& job : jobs) {
      std::unique_lock lock(mutex_);
      while (!job->done) {
        if (assist) {
          const auto queued = std::ranges::find_if(queue_, [](const auto* value) {
            return static_cast<bool>(value->projection);
          });
          if (queued != queue_.end()) {
            auto* task = *queued;
            queue_.erase(queued);
            lock.unlock();
            execute(*task);
            lock.lock();
            continue;
          }
        }
        if (!job->waiting) {
          state_changed_.wait(lock);
          continue;
        }
        auto callback = std::move(job->callback);
        lock.unlock();
        std::exception_ptr error;
        try {
          if (dispatch) dispatch(std::move(callback));
          else callback();
        } catch (...) { error = std::current_exception(); }
        lock.lock();
        job->callback_error = error;
        job->waiting = false;
        job->resumed.notify_one();
      }
      if (job->finish) {
        lock.unlock();
        const auto start = TimingWindow::Clock::now();
        try {
          // The original dispatcher waits for this coordinator. The worker
          // has handed off ownership, so dispatch directly to the session.
          job->instance->set_callback_dispatcher(dispatch);
          job->finish();
        } catch (...) { job->error = std::current_exception(); }
        job->elapsed += TimingWindow::Clock::now() - start;
      }
    }
  }
  static void check_errors(const std::vector<std::unique_ptr<Job>>& jobs) {
    for (const auto& job : jobs) if (job->error) std::rethrow_exception(job->error);
  }
  void execute(Job& job) {
    std::exception_ptr error;
    const auto started = TimingWindow::Clock::now();
    try {
      if (job.projection) job.projection();
      else job.finish = job.instance->step_until_rewards(job.dt, tasks_);
    } catch (...) { error = std::current_exception(); }
    const auto elapsed = TimingWindow::Clock::now() - started;
    std::lock_guard lock(mutex_);
    job.elapsed = elapsed;
    job.error = error;
    job.done = true;
    --remaining_;
    state_changed_.notify_all();
  }
  void work() {
    for (;;) {
      std::unique_lock lock(mutex_);
      Batch* batch{};
      work_ready_.wait(lock, [&] {
        if (stopping_ || !queue_.empty()) return true;
        batch = available_batch();
        return batch != nullptr;
      });
      if (stopping_) return;
      if (batch) {
        ++batch->helpers;
        lock.unlock();
        drain(*batch);
        lock.lock();
        if (--batch->helpers == 0) batch->joined.notify_one();
        continue;
      }
      auto* job = queue_.front();
      queue_.pop_front();
      lock.unlock();
      execute(*job);
    }
  }
  mutable std::mutex mutex_;
  const world::TickTasks tasks_{[this](std::size_t count, const world::TickTasks::Block& visit) {
    parallel(count, visit);
  }};
  std::vector<Batch*> batches_;
  std::condition_variable work_ready_, state_changed_;
  std::deque<Job*> queue_;
  std::size_t remaining_{};
  bool stopping_{};
  std::vector<std::jthread> threads_;
};

// One coordinator, one simulation in flight, and at most one external callback
// waiting on the session owner. Socket I/O remains on its original executor.
class WorldRouter::AsyncStep {
 public:
  explicit AsyncStep(WorldRouter& router) : router_(router), thread_([this] { work(); }) {}
  ~AsyncStep() {
    {
      std::lock_guard lock(mutex_);
      stopping_ = true;
    }
    changed_.notify_all();
  }
  void start(double dt, std::function<void()> notify, TimingWindow::Clock::time_point deadline) {
    std::lock_guard lock(mutex_);
    dt_ = dt;
    notify_ = std::move(notify);
    deadline_ = deadline;
    ready_ = false;
    error_ = {};
    timing_ = {};
    urgent_ = false;
    pending_ = true;
    changed_.notify_all();
  }
  bool poll(StepTiming& timing, std::exception_ptr& error) {
    std::unique_lock lock(mutex_);
    while (callback_) {
      auto callback = std::exchange(callback_, {});
      lock.unlock();
      std::exception_ptr callback_error;
      try { callback(); } catch (...) { callback_error = std::current_exception(); }
      lock.lock();
      callback_error_ = callback_error;
      waiting_ = false;
      changed_.notify_all();
    }
    if (!ready_) return false;
    timing = timing_;
    timing.collected = TimingWindow::Clock::now();
    error = error_;
    ready_ = false;
    return true;
  }
  void wait() {
    std::unique_lock lock(mutex_);
    changed_.wait(lock, [&] { return ready_ || static_cast<bool>(callback_); });
  }
  void start_scheduled_now() {
    std::lock_guard lock(mutex_);
    urgent_ = true;
    changed_.notify_all();
  }
 private:
  void dispatch(std::function<void()> callback) {
    std::unique_lock lock(mutex_);
    const auto started = TimingWindow::Clock::now();
    callback_ = std::move(callback);
    waiting_ = true;
    auto notify = notify_;
    lock.unlock();
    if (notify) notify();
    changed_.notify_all();
    lock.lock();
    changed_.wait(lock, [&] { return !waiting_; });
    timing_.callback_wait += TimingWindow::Clock::now() - started;
    if (callback_error_) std::rethrow_exception(callback_error_);
  }
  void work() {
    std::unique_lock lock(mutex_);
    for (;;) {
      changed_.wait(lock, [&] { return pending_ || stopping_; });
      if (stopping_) return;
      changed_.wait_until(lock, deadline_, [&] { return stopping_ || urgent_; });
      if (stopping_) return;
      urgent_ = false;
      const auto dt = dt_;
      pending_ = false;
      timing_.started = TimingWindow::Clock::now();
      lock.unlock();
      std::exception_ptr error;
      try {
        router_.simulate_step(dt, [this](auto callback) { dispatch(std::move(callback)); });
      } catch (...) { error = std::current_exception(); }
      lock.lock();
      timing_.finished = TimingWindow::Clock::now();
      error_ = error;
      ready_ = true;
      auto notify = notify_;
      lock.unlock();
      if (notify) notify();
      changed_.notify_all();
      lock.lock();
    }
  }
  WorldRouter& router_;
  std::mutex mutex_;
  std::condition_variable changed_;
  std::function<void()> notify_, callback_;
  std::exception_ptr error_, callback_error_;
  TimingWindow::Clock::time_point deadline_;
  StepTiming timing_;
  double dt_{};
  bool pending_{}, waiting_{}, ready_{}, stopping_{}, urgent_{};
  std::jthread thread_;
};

const char* transfer_phase_name(TransferPhase phase) {
  switch (phase) {
    case TransferPhase::requested:
      return "requested";
    case TransferPhase::reserved:
      return "reserved";
    case TransferPhase::detached:
      return "detached";
    case TransferPhase::active:
      return "active";
    case TransferPhase::completed:
      return "completed";
    case TransferPhase::rejected:
      return "rejected";
    case TransferPhase::rolled_back:
      return "rolled-back";
  }
  return "unknown";
}

const char* transfer_reason_name(TransferReason reason) {
  switch (reason) {
    case TransferReason::none: return "";
    case TransferReason::operation_conflict: return "operation-conflict";
    case TransferReason::transfer_capacity: return "transfer-capacity";
    case TransferReason::hel_locked: return "hel-locked";
    case TransferReason::stale_life_or_controller: return "stale-life-or-controller";
    case TransferReason::transfer_pending: return "transfer-pending";
    case TransferReason::destination_unavailable: return "destination-unavailable";
    case TransferReason::destination_point_missing: return "destination-point-missing";
    case TransferReason::destination_blocked: return "destination-blocked";
    case TransferReason::source_changed: return "source-changed";
    case TransferReason::destination_refused: return "destination-refused";
  }
  return "unknown";
}

WorldRouter::WorldRouter(world::WorldInstance& primary,
                         std::shared_ptr<const world::WorldCatalog> catalog,
                         std::size_t simulation_threads,
                         std::function<std::uint64_t()> seed_source)
    : primary_(primary), catalog_(std::move(catalog)), seed_source_(std::move(seed_source)),
      next_instance_(primary.id().value() + 1),
      simulation_threads_(simulation_threads == 0
                              ? std::clamp(std::thread::hardware_concurrency(), 1u,
                                           static_cast<unsigned>(limits::maximum_simulation_threads))
                              : simulation_threads) {
  if (!catalog_) throw std::invalid_argument("WorldRouter requires a content catalog");
  if (simulation_threads_ > limits::maximum_simulation_threads) {
    throw std::invalid_argument("World thread limit exceeds 64");
  }
  workers_ = std::make_unique<Workers>();
  worlds_.emplace(primary.map().map_id(), &primary);
}
WorldRouter::~WorldRouter() {
  if (stepping_ && async_) {
    try { wait_step(true); } catch (...) { /* Every simulation job has joined. */ }
  }
}
std::size_t WorldRouter::worker_threads() const {
  return workers_ ? workers_->size() : 0;
}
const world::TickTasks& WorldRouter::capture_tasks(std::size_t concurrency) {
  if (stepping_) throw std::logic_error("Live capture during simulation");
  if (simulation_threads_ > 1 && concurrency > 1) {
    workers_->ensure_threads(std::min(concurrency, simulation_threads_));
  }
  return workers_->tasks();
}
void WorldRouter::project(std::span<const std::function<void()>> jobs, bool frozen) {
  if (stepping_ && !frozen) throw std::logic_error("Live projection during simulation");
  if (simulation_threads_ > 1 && jobs.size() > 1) {
    if (!workers_) workers_ = std::make_unique<Workers>();
    workers_->ensure_threads(std::min(jobs.size(), simulation_threads_));
    workers_->project(jobs);
  } else {
    for (const auto& job : jobs) job();
  }
}
void WorldRouter::register_map(std::shared_ptr<const world::GardenMap> map) {
  if (!map || map->map_id().empty() || maps_.contains(map->map_id())) {
    throw std::invalid_argument("Duplicate or invalid world resource");
  }
  maps_.emplace(map->map_id(), std::move(map));
}
void WorldRouter::load_maps(const std::filesystem::path& index) {
  const auto root = core::load_json(index, 8 * 1024 * 1024);
  if (root.at("schema").as_string() != "world.map-index/1" ||
      root.at("snapshot").as_string() != catalog_->client_build().substr(0, 8)) {
    throw core::JsonError("World map index does not match the content catalog");
  }
  const auto base = std::filesystem::weakly_canonical(index.parent_path());
  for (const auto& entry : root.at("maps").items()) {
    const auto& name = entry.at("mapId").as_string();
    const bool rift = primary_.map().map_id().starts_with("br/");
    if (rift != name.starts_with("br/")) continue;
    const bool mound = name.size() == 9 && name.starts_with("ant_hole") &&
                       name.back() >= '1' && name.back() <= '5';
    if (!rift && !entry.at("enabled").as_bool() && !mound) {
      continue;
    }
    const auto path = std::filesystem::weakly_canonical(base / entry.at("compiled").as_string());
    const auto relative = path.lexically_relative(base);
    if (relative.empty() || *relative.begin() == "..") {
      throw core::JsonError("World map path leaves the package");
    }
    const auto& digest = entry.at("sha256").as_string();
    if (digest.size() != 64) throw core::JsonError("World map has no compiled digest");
    auto map = std::make_shared<world::GardenMap>(world::GardenMap::load(path, digest));
    if (map->map_id() != name || map->source_sha256() != entry.at("sourceSha256").as_string()) {
      throw core::JsonError("World map identity differs from its index");
    }
    if (mound) {
      mound_maps_.emplace(name, std::move(map));
      continue;
    }
    if (map->map_id() != primary_.map().map_id()) {
      map->prepare_navigation();
    }
    register_map(std::move(map));
  }
  if (const auto* dynamic = root.find("dynamicMaps")) {
    for (const auto& entry : dynamic->items()) {
      const auto* enabled = entry.find("enabled");
      const bool rift = primary_.map().map_id().starts_with("br/");
      if (entry.at("mapId").as_string() != (rift ? "br/pyramid" : "pyramid") ||
          (!rift && (!enabled || !enabled->as_bool()))) {
        continue;
      }
      auto pyramid = std::make_shared<world::GardenMap>(world::GardenMap::generate_pyramid(1, rift));
      pyramid->prepare_navigation();
      register_map(std::move(pyramid));
    }
  }
  primary_.map().prepare_navigation();
}
void WorldRouter::set_initializer(std::function<void(world::WorldInstance&)> initializer) {
  initializer_ = std::move(initializer);
}
bool WorldRouter::rift_destination(core::AccountId account, core::ConnectionId connection,
                                    bool victory) {
  if (stepping_ || !primary_.map().map_id().starts_with("br/")) return false;
  auto* target = ensure_world(victory ? "br/victory" : "br/hel");
  if (!target) return false;
  auto* source = world_for(account);
  confirm_projection(account, *source);
  source->expire_account(account);
  target->expire_account(account);
  remember(account, *target);
  target->enqueue_join(account, connection);
  return true;
}
world::WorldInstance* WorldRouter::find_world(std::string_view map) const {
  const auto found = worlds_.find(std::string(map));
  return found == worlds_.end() ? nullptr : found->second;
}
world::WorldInstance* WorldRouter::admin_world(const std::string& map) {
  if (stepping_) {
    throw std::logic_error("Administrative access during a simulation step");
  }
  return ensure_world(map);
}
world::WorldInstance* WorldRouter::ensure_world(const std::string& map) {
  if (map == "crystal_room" || map.starts_with("crystal_room:")) {
    return nullptr;
  }
  if (auto* found = find_world(map)) {
    return found;
  }
  const auto resource = maps_.find(map);
  if (resource == maps_.end()) {
    return nullptr;
  }
  auto instance = std::make_unique<world::WorldInstance>(core::WorldInstanceId(next_instance_++),
      resource->second, seed_source_ ? seed_source_() : 1, catalog_);
  instance->share_spawn_settings(primary_);
  if (wall_clock_) {
    instance->set_wall_clock(wall_clock_);
  }
  if (initializer_) {
    initializer_(*instance);
  }
  auto* result = instance.get();
  owned_.emplace(map, std::move(instance));
  worlds_.emplace(map, result);
  return result;
}
world::WorldInstance* WorldRouter::ensure_crystal_room(core::AccountId account) {
  if (!account.valid()) return nullptr;
  if (const auto found = crystal_rooms_.find(account); found != crystal_rooms_.end()) {
    return found->second;
  }
  const auto resource = maps_.find("crystal_room");
  if (resource == maps_.end()) return nullptr;
  auto instance = std::make_unique<world::WorldInstance>(
      core::WorldInstanceId(next_instance_++), resource->second,
      seed_source_ ? seed_source_() : account.value(), catalog_);
  instance->share_spawn_settings(primary_);
  if (initializer_) initializer_(*instance);
  auto* result = instance.get();
  const auto route = "crystal_room:" + std::to_string(account.value());
  owned_.emplace(route, std::move(instance));
  worlds_.emplace(route, result);
  crystal_rooms_.emplace(account, result);
  // A refused transfer must not retain an unowned private simulation.
  retired_crystal_rooms_.insert(account);
  return result;
}
void WorldRouter::release_private_world(core::AccountId account) {
  if (crystal_rooms_.contains(account)) retired_crystal_rooms_.insert(account);
}
void WorldRouter::prune_private_worlds() {
  std::erase_if(retired_crystal_rooms_, [&](core::AccountId account) {
    const auto found = crystal_rooms_.find(account);
    if (found == crystal_rooms_.end()) return true;
    auto* instance = found->second;
    if (world_for(account) == instance || instance->rewards_pending() || !instance->drops().empty()) {
      return false;
    }
    if (const auto active = active_transfers_.find(account); active != active_transfers_.end()) {
      const auto& operation = *active->second;
      if (operation.source == "crystal_room" || operation.destination == "crystal_room") {
        return false;
      }
    }
    const auto route = "crystal_room:" + std::to_string(account.value());
    worlds_.erase(route);
    owned_.erase(route);
    crystal_rooms_.erase(found);
    return true;
  });
}
world::WorldInstance* WorldRouter::world_for(core::AccountId account) const {
  const auto found = owners_.find(account);
  return found == owners_.end() ? &primary_ : found->second;
}
world::WorldInstance* WorldRouter::exterior_world(world::WorldInstance* instance) const {
  const auto found = mound_sources_.find(instance);
  return found == mound_sources_.end() ? instance : found->second;
}
std::string WorldRouter::persistent_map(core::AccountId account) const {
  if (const auto found = last_main_maps_.find(account); found != last_main_maps_.end()) {
    return found->second;
  }
  auto* current = world_for(account);
  if (const auto* exterior = exterior_world(current); exterior != current)
    return exterior->map().map_id();
  const auto& map = current->map().map_id();
  return is_main_map(map) ? map : primary_.map().map_id();
}

std::string WorldRouter::selected_map(core::AccountId account) const {
  const auto found = selected_maps_.find(account);
  return found == selected_maps_.end() ? primary_.map().map_id() : found->second;
}

void WorldRouter::remember(core::AccountId account, world::WorldInstance& world) {
  owners_[account] = &world;
  if (world.map().map_id() == "crystal_room") retired_crystal_rooms_.erase(account);
  const auto& map = world.map().map_id();
  if (is_main_map(map)) {
    last_main_maps_[account] = map;
  }
}
bool WorldRouter::restore_map(core::AccountId account, const std::string& map) {
  if (owners_.contains(account)) {
    return true;
  }
  const auto route = hel_locked(account) ? std::string("hel") : map;
  auto* destination = route == "crystal_room" ? ensure_crystal_room(account) : ensure_world(route);
  if (!destination) {
    return false;
  }
  remember(account, *destination);
  return true;
}
void WorldRouter::enter_start_map(core::AccountId account, world::WorldInstance& destination) {
  remember(account, destination);
  warp_armed_[account] = false;
  warp_lives_.erase(account);
  warp_ingress_.erase(account);
}
void WorldRouter::reset_document(core::AccountId account, const std::string& saved_map) {
  const auto remembered = selected_maps_.find(account);
  const bool confined = hel_locked(account);
  const auto map = confined ? std::string("hel") :
                   remembered != selected_maps_.end() ? remembered->second : saved_map;
  auto* destination = is_main_map(map) ? ensure_world(map) : &primary_;
  if (!destination && confined) throw std::runtime_error("Hel confinement destination unavailable");
  if (!destination) destination = &primary_;
  selected_maps_[account] = destination->map().map_id();
  auto* source = world_for(account);
  confirm_projection(account, *source);
  source->expire_account(account);
  for (const auto& [name, instance] : worlds_) {
    (void)name;
    instance->clear_checkpoint(account);
    instance->set_reentry_point(account, std::nullopt);
  }
  enter_start_map(account, *destination);
  release_private_world(account);
}
bool WorldRouter::select_start_map(core::AccountId account, const std::string& map) {
  if (map != "hel" && hel_locked(account)) return false;
  auto* destination = ensure_world(map);
  if (!destination) return false;
  for (const auto& [name, instance] : worlds_) {
    (void)name;
    if (instance != destination) instance->clear_checkpoint(account);
    instance->set_reentry_point(account, std::nullopt);
  }
  selected_maps_[account] = map;
  auto* source = world_for(account);
  // A committed transfer already moved ownership. Abandoning that run from
  // home closes its projection wait so a future run can use portals again.
  confirm_projection(account, *source);
  if (source != destination) {
    // A fresh document can reach the home page while its previous document's
    // player still exists. Release that life before another Ready can join.
    source->expire_account(account);
    enter_start_map(account, *destination);
    release_private_world(account);
  }
  return true;
}
void WorldRouter::set_mark_handler(std::function<bool(core::AccountId, double)> handler,
                                    const core::WallClock* clock) {
  mark_handler_ = std::move(handler);
  wall_clock_ = clock;
  for (const auto& [route, instance] : worlds_) {
    (void)route;
    instance->set_wall_clock(wall_clock_);
  }
}
void WorldRouter::set_cancel_mark_confinement(bool cancel) {
  cancel_mark_confinement_ = cancel;
  if (cancel) hel_deadlines_.clear();
}
void WorldRouter::restore_hel_until(core::AccountId account, double until) {
  if (!account.valid() || !std::isfinite(until) || until < 0) {
    throw std::invalid_argument("Invalid Hel confinement deadline");
  }
  if (until > 0 && !cancel_mark_confinement_) hel_deadlines_[account] = until;
  else hel_deadlines_.erase(account);
}
bool WorldRouter::release_from_hel(core::AccountId account, bool move_to_garden,
                                   core::ConnectionId connection, core::LifeId expected_life,
                                   bool playing) {
  if (!account.valid()) return false;
  restore_hel_until(account, 0);
  pending_marks_.erase(account);
  if (!move_to_garden) return false;
  if (const auto selected = selected_maps_.find(account);
      selected != selected_maps_.end() && selected->second == "hel") {
    selected->second = "garden";
  }
  auto* current = world_for(account);
  if (!current || current->map().map_id() != "hel") return false;
  if (playing && connection.valid() && expected_life.valid()) {
    const auto op = admin_teleport(account, connection, expected_life, "garden", std::nullopt);
    if (op.committed()) return true;
    const auto* player = current->players().find_account(account);
    if (player && player->phase == sim::PlayerPhase::dead) {
      return select_start_map(account, "garden");
    }
    return false;
  }
  return select_start_map(account, "garden");
}
double WorldRouter::hel_until(core::AccountId account) const {
  const auto found = hel_deadlines_.find(account);
  return found == hel_deadlines_.end() ? 0 : found->second;
}
bool WorldRouter::hel_locked(core::AccountId account) const {
  const core::SystemWallClock system;
  const auto now = static_cast<double>((wall_clock_ ? wall_clock_ : &system)->unix_milliseconds()) / 1000;
  return hel_until(account) > now;
}
bool WorldRouter::abandon_termite_mound(core::AccountId account) {
  auto* source = world_for(account);
  if (!mound_sources_.contains(source)) return false;
  auto* destination = ensure_world(persistent_map(account));
  if (!destination) destination = &primary_;
  confirm_projection(account, *source);
  source->expire_account(account);
  source->set_reentry_point(account, std::nullopt);
  enter_start_map(account, *destination);
  return true;
}
std::optional<core::Vec2> WorldRouter::safe_point(const world::GardenMap& map, core::Vec2 origin) {
  if (!map.blocked(origin, 25)) {
    return origin;
  }
  constexpr double tau = 6.28318530717958647692;
  for (int ring = 1; ring <= 24; ++ring) {
    for (int angle = 0; angle < 32; ++angle) {
      const auto candidate =
          origin +
          core::Vec2{std::cos(tau * angle / 32), std::sin(tau * angle / 32)} * (ring * 32.0);
      if (!map.blocked(candidate, 25)) {
        return candidate;
      }
    }
  }
  return std::nullopt;
}
TransferOperation WorldRouter::transfer(core::AccountId account, core::ConnectionId connection,
                                        core::LifeId expected_life, std::string destination,
                                        std::string destination_point, std::string key) {
  return transfer_to(account, connection, expected_life, std::move(destination),
                     std::move(destination_point), std::move(key), {}, false, false);
}
TransferOperation WorldRouter::admin_teleport(core::AccountId account,
                                              core::ConnectionId connection,
                                              core::LifeId expected_life,
                                              std::string destination,
                                              std::optional<core::Vec2> position) {
  return transfer_to(account, connection, expected_life, std::move(destination), "", "", position,
                     true, true);
}
TransferOperation WorldRouter::transfer_to(core::AccountId account,
                                           core::ConnectionId connection,
                                           core::LifeId expected_life,
                                           std::string destination,
                                           std::string destination_point, std::string key,
                                           std::optional<core::Vec2> position, bool immediate,
                                           bool bypass_hel_lock) {
  if (stepping_) throw std::logic_error("Transfer requires a simulation boundary");
  if (key.empty()) {
    key = "transfer-" + std::to_string(next_operation_++);
  }
  if (key.size() > limits::transfer_key_bytes ||
      destination.size() > limits::transfer_destination_bytes ||
      destination_point.size() > limits::transfer_point_bytes) {
    throw std::invalid_argument("Unbounded transfer identity");
  }
  const auto identity = std::make_pair(account, key);
  if (const auto previous = operations_.find(identity); previous != operations_.end()) {
    auto result = previous->second;
    result.replayed = true;
    if (result.destination != destination || result.destination_point != destination_point) {
      result.phase = TransferPhase::rejected;
      result.reason = TransferReason::operation_conflict;
    }
    return result;
  }
  auto* source = world_for(account);
  TransferOperation result;
  result.key = key;
  result.source = source->map().map_id();
  result.destination = destination;
  result.destination_point = destination_point;
  result.account = account;
  result.source_life = expected_life;
  for (const auto& [route, instance] : worlds_) {
    if (instance == source && source->map().map_id() != "crystal_room") {
      result.source = route;
      break;
    }
  }
  result.immediate = immediate;
  const auto reject = [&](TransferReason reason) {
    result.phase = TransferPhase::rejected;
    result.reason = reason;
    operations_.emplace(identity, result);
    retain_terminal_transfer(result);
    return result;
  };
  // Historical traffic must never exhaust capacity for outstanding handoffs.
  if (active_transfers_.size() >= 16384) {
    return reject(TransferReason::transfer_capacity);
  }
  if (!bypass_hel_lock && destination != "hel" && hel_locked(account)) {
    return reject(TransferReason::hel_locked);
  }
  const auto snapshot = source->transfer_snapshot(account);
  if (!snapshot || snapshot->life != expected_life || snapshot->connection != connection) {
    return reject(TransferReason::stale_life_or_controller);
  }
  result.source_position = snapshot->position;
  for (const auto& warp : source->map().warps()) {
    if (warp.kind == world::MapWarp::Kind::portal && warp.map == destination &&
        warp.warp_point == destination_point && warp.contains(snapshot->position)) {
      result.source_portal = warp.position;
      break;
    }
  }
  if (active_transfers_.contains(account)) {
    return reject(TransferReason::transfer_pending);
  }
  auto* target = destination == "crystal_room" ? ensure_crystal_room(account)
                                                : ensure_world(destination);
  if (!target || target == source) {
    return reject(TransferReason::destination_unavailable);
  }
  auto origin = position.value_or(target->spawn_point());
  if (!destination_point.empty()) {
    const auto& warps = target->map().warps();
    const auto found = std::find_if(warps.begin(), warps.end(), [&](const auto& warp) {
      return warp.name == destination_point;
    });
    if (found == warps.end()) {
      return reject(TransferReason::destination_point_missing);
    }
    origin = found->position;
  }
  const auto map_point = safe_point(target->map(), origin);
  const auto reserved =
      map_point ? target->available_transfer_point(account, *map_point) : std::nullopt;
  if (!reserved) {
    return reject(TransferReason::destination_blocked);
  }
  result.phase = TransferPhase::reserved;
  if (!source->detach_transfer(account, expected_life)) {
    return reject(TransferReason::source_changed);
  }
  result.phase = TransferPhase::detached;
  if (!target->accept_transfer(*snapshot, *reserved)) {
    const auto fallback = source->available_transfer_point(account, snapshot->position);
    if (!fallback || !source->accept_transfer(*snapshot, *fallback)) {
      throw std::runtime_error("Transfer rollback could not restore the reserved source");
    }
    result.phase = TransferPhase::rolled_back;
    result.reason = TransferReason::destination_refused;
    operations_.emplace(identity, result);
    retain_terminal_transfer(result);
    return result;
  }
  result.phase = TransferPhase::active;
  const auto& map = target->map().map_id();
  if (is_main_map(map)) {
    for (const auto& [route, instance] : worlds_) {
      (void)route;
      if (instance != target) instance->clear_checkpoint(account);
      instance->set_reentry_point(account, std::nullopt);
    }
  }
  remember(account, *target);
  target->set_reentry_point(account, is_main_map(map) ? std::nullopt : std::optional{*reserved});
  warp_armed_[account] = false;
  result.destination_life = target->players().find_account(account)->life;
  warp_lives_[account] = result.destination_life;
  active_transfers_.emplace(account, &operations_.emplace(identity, result).first->second);
  return result;
}
void WorldRouter::confirm_projection(core::AccountId account,
                                     const world::WorldInstance& destination) {
  if (stepping_) throw std::logic_error("Projection receipts require a simulation boundary");
  const auto active = active_transfers_.find(account);
  if (active == active_transfers_.end() || world_for(account) != &destination) {
    return;
  }
  auto& operation = *active->second;
  const bool matching_destination = operation.destination == "crystal_room"
                                        ? destination.map().map_id() == "crystal_room"
                                        : find_world(operation.destination) == &destination;
  if (!matching_destination) {
    return;
  }
  operation.phase = TransferPhase::completed;
  if (operation.source == "crystal_room" && operation.destination != "crystal_room") {
    release_private_world(account);
  }
  active_transfers_.erase(active);
  retain_terminal_transfer(operation);
}
void WorldRouter::retain_terminal_transfer(const TransferOperation& operation) {
  terminal_transfers_.emplace_back(operation.account, operation.key);
  if (terminal_transfers_.size() > transfer_history_limit) {
    operations_.erase(terminal_transfers_.front());
    terminal_transfers_.pop_front();
  }
}
void WorldRouter::begin_step(double dt) {
  if (!(dt > 0) || !std::isfinite(dt) || dt > 1.0 || stepping_) {
    throw std::invalid_argument("Router step requires a bounded interval and no active step");
  }
  stepping_ = true;
}
void WorldRouter::simulate_step(double dt,
    const world::WorldInstance::CallbackDispatcher& dispatch) {
  if (simulation_threads_ > 1 &&
      (worlds_.size() > 1 ||
       std::as_const(primary_).bodies().size() >= limits::entities_per_worker_helper)) {
    workers_->step(worlds_, dt, simulation_threads_, map_timings_, dispatch);
  } else {
    for (const auto& [name, instance] : worlds_) {
      const auto started = TimingWindow::Clock::now();
      instance->set_callback_dispatcher(dispatch);
      try { instance->step(dt); }
      catch (...) { instance->set_callback_dispatcher({}); throw; }
      instance->set_callback_dispatcher({});
      map_timings_[timing_group(name)].record(TimingWindow::Clock::now() - started);
    }
  }
}
void WorldRouter::step(double dt) {
  begin_step(dt);
  const auto started = TimingWindow::Clock::now();
  std::exception_ptr error;
  try { simulate_step(dt, {}); } catch (...) { error = std::current_exception(); }
  last_step_ = {started, TimingWindow::Clock::now(), {}};
  finish_step(error);
}
void WorldRouter::start_step(double dt, std::function<void()> notify,
                             TimingWindow::Clock::time_point not_before) {
  if (!async_) async_ = std::make_unique<AsyncStep>(*this);
  begin_step(dt);
  try { async_->start(dt, std::move(notify), not_before); }
  catch (...) { stepping_ = false; throw; }
}
bool WorldRouter::poll_step() {
  if (!stepping_) return true;
  std::exception_ptr error;
  if (!async_ || !async_->poll(last_step_, error)) return false;
  finish_step(error);
  return true;
}
void WorldRouter::wait_step(bool start_scheduled_now) {
  if (stepping_ && async_ && start_scheduled_now) async_->start_scheduled_now();
  while (!poll_step()) async_->wait();
}
void WorldRouter::update_marks() {
  // Drain first: creating Hel may insert a new entry in worlds_. All workers
  // have joined, so reservations and source-life checks remain stable here.
  for (const auto& [route, instance] : worlds_) {
    (void)route;
    for (const auto& request : instance->take_mark_requests()) {
      pending_marks_.insert_or_assign(request.account, PendingMark{instance, request});
    }
  }
  for (auto entry = pending_marks_.begin(); entry != pending_marks_.end();) {
    const bool completed = [&] {
      const auto account = entry->first;
      auto& pending = entry->second;
      auto* source = pending.source;
      if (world_for(account) != source) return true;
      const auto* player = source->players().find_account(account);
      const auto life = pending.request.life;
      if (!player || player->life != life || player->phase != sim::PlayerPhase::dead) return true;
      if (!player->controller.valid() || source->elapsed() < pending.retry_at) return false;
      pending.retry_at = source->elapsed() + 1;
      const auto snapshot = source->mark_transfer_snapshot(account, life);
      if (!snapshot) return true;
      if (active_transfers_.contains(account)) return false;
      auto* target = ensure_world("hel");
      if (!target || (target != source && active_transfers_.size() >= 16384)) {
        return false;
      }
      const auto spawn = target->available_mark_spawn(account);
      if (!spawn) return false;
      if (target != source) {
        if (!target->can_receive_transfer(account, *spawn)) return false;
        const auto* controlled = target->players().find_connection(snapshot->connection);
        if (controlled && controlled->account != account) return false;
      }
      if (!pending.committed) {
        double until{};
        if (!cancel_mark_confinement_ && pending.request.confinement_seconds > 0) {
          const core::SystemWallClock system;
          const auto now = static_cast<double>(
              (wall_clock_ ? wall_clock_ : &system)->unix_milliseconds()) / 1000;
          until = now + pending.request.confinement_seconds;
        }
        if (mark_handler_ && !mark_handler_(account, until)) return false;
        pending.committed = true;
        restore_hel_until(account, until);
        selected_maps_[account] = "hel";
      }
      if (target == source) {
        if (!source->mark_respawn(life, *spawn)) return false;
        remember(account, *target);
        return true;
      }
      TransferOperation operation;
      operation.key = "mark-" + std::to_string(source->id().value()) + "-" +
                      std::to_string(life.value());
      operation.source = source->map().map_id();
      for (const auto& [route, instance] : worlds_) {
        if (instance == source) { operation.source = route; break; }
      }
      operation.destination = "hel";
      operation.account = account;
      operation.source_life = life;
      operation.source_position = snapshot->position;
      operation.immediate = true;
      // Both methods were preflighted above on this simulation boundary. A
      // durable progress already points to Hel if an invariant ever fails.
      if (!source->detach_mark_transfer(account, life) ||
          !target->accept_transfer(*snapshot, *spawn)) {
        throw std::runtime_error("Reserved Mark transfer failed after persistence");
      }
      operation.phase = TransferPhase::active;
      operation.destination_life = target->players().find_account(account)->life;
      for (const auto& [route, instance] : worlds_) {
        (void)route;
        if (instance != target) instance->clear_checkpoint(account);
        instance->set_reentry_point(account, std::nullopt);
      }
      remember(account, *target);
      target->set_reentry_point(account, std::nullopt);
      warp_armed_[account] = false;
      warp_ingress_.erase(account);
      warp_lives_[account] = operation.destination_life;
      const auto identity = std::make_pair(account, operation.key);
      active_transfers_.emplace(account, &operations_.emplace(identity, operation).first->second);
      return true;
    }();
    if (completed) entry = pending_marks_.erase(entry);
    else ++entry;
  }
}
void WorldRouter::finish_step(std::exception_ptr error) {
  stepping_ = false;
  for (const auto& [account, level] : pending_levels_) {
    world_for(account)->enqueue_level(account, level);
  }
  pending_levels_.clear();
  if (error) std::rethrow_exception(error);
  update_marks();
  update_termite_mounds();
  prune_private_worlds();
  // Keep pooled private-world samples for the window after their instances close.
  std::erase_if(map_timings_, [&](const auto& item) {
    return item.first != "mound" && item.first != "crystal_room" && !worlds_.contains(item.first);
  });
  struct Trigger {
    core::AccountId account;
    core::ConnectionId connection;
    core::LifeId life;
    std::string map, point;
  };
  std::vector<Trigger> triggers;
  for (const auto& [name, instance] : worlds_) {
    (void)name;
    for (const auto& [account, player] : instance->players().records()) {
      // Departed records remain in old instances. They must not cancel the
      // active instance's entrance timer when those maps advance together.
      if (world_for(account) != instance) continue;
      auto* profile = instance->profile(player.body);
      if (profile) {
        profile->portal_charging = false;
        profile->portal_center.reset();
      }
      if (player.phase != sim::PlayerPhase::alive || !player.controller.valid()) {
        warp_ingress_.erase(account);
        continue;
      }
      remember(account, *instance);
      if (warp_lives_[account] != player.life ||
          warp_map_revisions_[account] != instance->map_revision()) {
        warp_lives_[account] = player.life;
        warp_map_revisions_[account] = instance->map_revision();
        warp_armed_[account] = false;
        warp_ingress_.erase(account);
      }
      const auto* body = std::as_const(*instance).bodies().find(player.body);
      if (!body) {
        warp_ingress_.erase(account);
        continue;
      }
      const world::MapWarp* entered{};
      for (const auto& warp : instance->map().warps()) {
        if (warp.kind == world::MapWarp::Kind::portal && !warp.map.empty() &&
            warp.contains(body->position)) {
          entered = &warp;
          break;
        }
      }
      if (!entered) {
        warp_armed_[account] = true;
        warp_ingress_.erase(account);
        continue;
      }
      if (!warp_armed_[account]) {
        warp_ingress_.erase(account);
        continue;
      }
      // Sewers t3755198..5203 and Battery t4054988..5074 show bit32
      // clearing when the flower leaves the entrance, then starting afresh.
      // Keep movement and source authority live throughout this charge.
      const auto ingress = warp_ingress_.try_emplace(
          account, WarpIngress{player.life, entered->id, instance->elapsed()}).first;
      if (ingress->second.life != player.life || ingress->second.portal != entered->id) {
        ingress->second = {player.life, entered->id, instance->elapsed()};
      }
      if (profile) {
        profile->portal_charging = true;
        profile->portal_center = entered->position;
      }
      if (instance->elapsed() - ingress->second.started + 1e-9 < 1.0) {
        continue;
      }
      triggers.push_back(
          {account, player.controller, player.life, entered->map, entered->warp_point});
    }
  }
  for (const auto& trigger : triggers) {
    const auto operation = transfer(
        trigger.account, trigger.connection, trigger.life, trigger.map, trigger.point);
    if (operation.committed()) {
      // Session projection must start departure now, without replaying another
      // second of spin after the source's authoritative charge has finished.
      operations_.at({trigger.account, operation.key}).source_spin_completed = true;
    }
    warp_ingress_.erase(trigger.account);
    warp_armed_[trigger.account] = false;
  }
}
void WorldRouter::enqueue_level(core::AccountId account, std::uint32_t level) {
  if (!account.valid() || level < 1 || level > 200) {
    throw std::invalid_argument("Invalid player level");
  }
  if (stepping_) {
    pending_levels_[account] = level;
  } else {
    world_for(account)->enqueue_level(account, level);
  }
}
bool WorldRouter::position_at_warp(core::AccountId account, std::uint32_t object_id) {
  auto* source = world_for(account);
  const auto* player = source->players().find_account(account);
  if (!player || player->phase != sim::PlayerPhase::alive) {
    return false;
  }
  for (const auto& warp : source->map().warps()) {
    if (!warp.id.ends_with("/" + std::to_string(object_id)) ||
        warp.kind != world::MapWarp::Kind::portal) {
      continue;
    }
    if (source->map().blocked(warp.position, 25)) {
      return false;
    }
    auto* body = source->bodies().find(player->body);
    if (!body) {
      return false;
    }
    body->position = warp.position;
    // This development fixture isolates trigger coverage from the unrelated
    // ecology/contact phase that runs before routing. Use the existing spawn
    // protection duration; production movement never calls this helper.
    if (auto* profile = source->profile(player->body)) {
      profile->previous_position = warp.position;
      profile->status.invulnerable_until =
          std::max(profile->status.invulnerable_until,
                   source->elapsed() + source->combat_rules().respawn_protection);
    }
    warp_lives_[account] = player->life;
    warp_armed_[account] = true;
    warp_ingress_.erase(account);
    return true;
  }
  return false;
}
}  // namespace florr::app
