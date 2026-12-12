#include "app/world_router.hpp"

#include "core/json.hpp"

#include <algorithm>
#include <cmath>
#include <condition_variable>
#include <exception>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace florr::app {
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

  std::size_t size() const { return threads_.size(); }

  void step(const std::map<std::string, world::WorldInstance*>& worlds, double dt,
            std::size_t limit) {
    const auto count = std::min(worlds.size(), limit);
    while (threads_.size() < count) {
      threads_.emplace_back([this] { work(); });
    }
    std::vector<std::unique_ptr<Job>> jobs;
    jobs.reserve(worlds.size());
    for (const auto& [name, instance] : worlds) {
      (void)name;
      // Navigation is lazily mutable even through a const map reference.
      instance->map().prepare_navigation();
      auto job = std::make_unique<Job>();
      job->instance = instance;
      jobs.push_back(std::move(job));
    }
    // Install every dispatcher before waking any worker. Roll back even if a
    // function allocation fails partway through installation.
    try {
      for (const auto& job : jobs) {
        job->instance->set_callback_dispatcher(
            [this, task = job.get()](std::function<void()> callback) {
              std::unique_lock lock(mutex_);
              task->callback = std::move(callback);
              task->waiting = true;
              state_changed_.notify_one();
              callback_done_.wait(lock, [&] { return !task->waiting; });
              if (task->callback_error) {
                std::rethrow_exception(task->callback_error);
              }
            });
      }
    } catch (...) {
      for (const auto& job : jobs) {
        job->instance->set_callback_dispatcher({});
      }
      throw;
    }
    {
      std::lock_guard lock(mutex_);
      jobs_ = std::move(jobs);
      next_ = 0;
      dt_ = dt;
    }
    work_ready_.notify_all();
    std::exception_ptr error;
    // Drain in map order, including when a step fails. No worker may outlive
    // this call, and external effects keep the serial router's ordering.
    for (const auto& job : jobs_) {
      std::unique_lock lock(mutex_);
      for (;;) {
        state_changed_.wait(lock, [&] { return job->done || job->waiting; });
        if (job->done) {
          break;
        }
        auto callback = std::move(job->callback);
        lock.unlock();
        std::exception_ptr callback_error;
        try {
          callback();
        } catch (...) {
          callback_error = std::current_exception();
        }
        lock.lock();
        job->callback_error = callback_error;
        job->waiting = false;
        callback_done_.notify_all();
      }
      if (!error && job->error) {
        error = job->error;
      }
    }
    for (const auto& job : jobs_) {
      job->instance->set_callback_dispatcher({});
    }
    if (error) {
      std::rethrow_exception(error);
    }
  }

 private:
  struct Job {
    world::WorldInstance* instance{};
    std::function<void()> callback;
    std::exception_ptr callback_error, error;
    bool waiting{}, done{};
  };
  void work() {
    for (;;) {
      std::unique_lock lock(mutex_);
      work_ready_.wait(lock, [&] { return stopping_ || next_ < jobs_.size(); });
      if (stopping_) {
        return;
      }
      auto& job = *jobs_[next_++];
      const double dt = dt_;
      lock.unlock();
      std::exception_ptr error;
      try {
        job.instance->step(dt);
      } catch (...) {
        error = std::current_exception();
      }
      lock.lock();
      job.error = error;
      job.done = true;
      state_changed_.notify_one();
    }
  }

  std::mutex mutex_;
  std::condition_variable work_ready_, state_changed_, callback_done_;
  std::vector<std::unique_ptr<Job>> jobs_;
  std::size_t next_{};
  double dt_{};
  bool stopping_{};
  std::vector<std::jthread> threads_;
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
WorldRouter::WorldRouter(world::WorldInstance& primary,
                         std::shared_ptr<const world::WorldCatalog> catalog,
                         std::size_t simulation_threads)
    : primary_(primary), catalog_(std::move(catalog)), next_instance_(primary.id().value() + 1),
      simulation_threads_(simulation_threads == 0
                              ? std::clamp(std::thread::hardware_concurrency(), 1u, 64u)
                              : simulation_threads) {
  if (simulation_threads_ > 64) {
    throw std::invalid_argument("World thread limit exceeds 64");
  }
  worlds_.emplace(primary.map().map_id(), &primary);
}
WorldRouter::~WorldRouter() = default;
std::size_t WorldRouter::worker_threads() const {
  return workers_ ? workers_->size() : 0;
}
void WorldRouter::register_map(std::shared_ptr<const world::GardenMap> map) {
  if (!map || map->map_id().empty() || maps_.contains(map->map_id())) {
    throw std::invalid_argument("Duplicate or invalid world resource");
  }
  maps_.emplace(map->map_id(), std::move(map));
}
void WorldRouter::load_maps(const std::filesystem::path& index) {
  const auto root = core::load_json(index, 8 * 1024 * 1024);
  if (root.at("schema").as_string() != "world.map-index/1") {
    throw core::JsonError("Unsupported world map index");
  }
  const auto base = std::filesystem::weakly_canonical(index.parent_path());
  for (const auto& entry : root.at("maps").items()) {
    const auto& name = entry.at("mapId").as_string();
    const bool mound = name.size() == 9 && name.starts_with("ant_hole") &&
                       name.back() >= '1' && name.back() <= '5';
    if (!entry.at("enabled").as_bool() && !mound) {
      continue;
    }
    const auto path = std::filesystem::weakly_canonical(base / entry.at("compiled").as_string());
    const auto relative = path.lexically_relative(base);
    if (relative.empty() || *relative.begin() == "..") {
      throw core::JsonError("World map path leaves the package");
    }
    auto map = std::make_shared<world::GardenMap>(
        world::GardenMap::load(path, entry.at("sha256").as_string()));
    if (map->map_id() != entry.at("mapId").as_string()) {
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
  primary_.map().prepare_navigation();
}
void WorldRouter::set_initializer(std::function<void(world::WorldInstance&)> initializer) {
  initializer_ = std::move(initializer);
}
world::WorldInstance* WorldRouter::find_world(std::string_view map) const {
  const auto found = worlds_.find(std::string(map));
  return found == worlds_.end() ? nullptr : found->second;
}
world::WorldInstance* WorldRouter::ensure_world(const std::string& map) {
  if (auto* found = find_world(map)) {
    return found;
  }
  const auto resource = maps_.find(map);
  if (resource == maps_.end()) {
    return nullptr;
  }
  auto instance = std::make_unique<world::WorldInstance>(core::WorldInstanceId(next_instance_++),
                                                         resource->second, 1, catalog_);
  if (initializer_) {
    initializer_(*instance);
  }
  auto* result = instance.get();
  owned_.emplace(map, std::move(instance));
  worlds_.emplace(map, result);
  return result;
}
world::WorldInstance* WorldRouter::world_for(core::AccountId account) const {
  const auto found = owners_.find(account);
  return found == owners_.end() ? &primary_ : found->second;
}
void WorldRouter::remember(core::AccountId account, world::WorldInstance& world) {
  owners_[account] = &world;
}
bool WorldRouter::restore_map(core::AccountId account, const std::string& map) {
  if (owners_.contains(account)) {
    return true;
  }
  auto* destination = ensure_world(map);
  if (!destination) {
    return false;
  }
  remember(account, *destination);
  return true;
}
bool WorldRouter::select_start_map(core::AccountId account, const std::string& map) {
  auto* destination = ensure_world(map);
  if (!destination) return false;
  auto* source = world_for(account);
  // A committed transfer already moved ownership. Abandoning that run from
  // home closes its projection wait so a future run can use portals again.
  confirm_projection(account, *source);
  if (source != destination) {
    // A fresh document can reach the home page while its previous document's
    // player still exists. Release that life before another Ready can join.
    source->expire_account(account);
    remember(account, *destination);
    warp_armed_[account] = false;
    warp_lives_.erase(account);
    warp_ingress_.erase(account);
  }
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
                     std::move(destination_point), std::move(key), {}, false);
}
TransferOperation WorldRouter::transfer_to(core::AccountId account,
                                           core::ConnectionId connection,
                                           core::LifeId expected_life,
                                           std::string destination,
                                           std::string destination_point, std::string key,
                                           std::optional<core::Vec2> position, bool immediate) {
  if (key.empty()) {
    key = "transfer-" + std::to_string(next_operation_++);
  }
  if (key.size() > 128 || destination.size() > 64 || destination_point.size() > 128) {
    throw std::invalid_argument("Unbounded transfer identity");
  }
  const auto identity = std::make_pair(account, key);
  if (const auto previous = operations_.find(identity); previous != operations_.end()) {
    auto result = previous->second;
    result.replayed = true;
    if (result.destination != destination || result.destination_point != destination_point) {
      result.phase = TransferPhase::rejected;
      result.reason = "operation-conflict";
    }
    return result;
  }
  auto* source = world_for(account);
  TransferOperation result{key,     source->map().map_id(), destination, destination_point, "",
                           account, expected_life};
  for (const auto& [route, instance] : worlds_) {
    if (instance == source) {
      result.source = route;
      break;
    }
  }
  result.immediate = immediate;
  const auto reject = [&](std::string reason) {
    result.phase = TransferPhase::rejected;
    result.reason = std::move(reason);
    operations_.emplace(identity, result);
    return result;
  };
  // Bound the audit table without forgetting old idempotency keys and allowing
  // an expired key to become a new mutation. Capacity is an explicit rejection.
  if (operations_.size() >= 16384) {
    result.phase = TransferPhase::rejected;
    result.reason = "transfer-capacity";
    return result;
  }
  const auto snapshot = source->transfer_snapshot(account);
  if (!snapshot || snapshot->life != expected_life || snapshot->connection != connection) {
    return reject("stale-life-or-controller");
  }
  result.source_position = snapshot->position;
  for (const auto& warp : source->map().warps()) {
    if (warp.kind == "warp" && warp.map == destination &&
        warp.warp_point == destination_point && warp.contains(snapshot->position)) {
      result.source_portal = warp.position;
      break;
    }
  }
  for (const auto& [operation_id, operation] : operations_) {
    (void)operation_id;
    if (operation.account == account && operation.phase == TransferPhase::active) {
      return reject("transfer-pending");
    }
  }
  auto* target = ensure_world(destination);
  if (!target || target == source) {
    return reject("destination-unavailable");
  }
  auto origin = position.value_or(target->spawn_point());
  if (!destination_point.empty()) {
    const auto& warps = target->map().warps();
    const auto found = std::find_if(warps.begin(), warps.end(), [&](const auto& warp) {
      return warp.name == destination_point;
    });
    if (found == warps.end()) {
      return reject("destination-point-missing");
    }
    origin = found->position;
  }
  const auto map_point = safe_point(target->map(), origin);
  const auto reserved =
      map_point ? target->available_transfer_point(account, *map_point) : std::nullopt;
  if (!reserved) {
    return reject("destination-blocked");
  }
  result.phase = TransferPhase::reserved;
  if (!source->detach_transfer(account, expected_life)) {
    return reject("source-changed");
  }
  result.phase = TransferPhase::detached;
  if (!target->accept_transfer(*snapshot, *reserved)) {
    const auto fallback = source->available_transfer_point(account, snapshot->position);
    if (!fallback || !source->accept_transfer(*snapshot, *fallback)) {
      throw std::runtime_error("Transfer rollback could not restore the reserved source");
    }
    result.phase = TransferPhase::rolled_back;
    result.reason = "destination-refused";
    operations_.emplace(identity, result);
    return result;
  }
  result.phase = TransferPhase::active;
  owners_[account] = target;
  warp_armed_[account] = false;
  result.destination_life = target->players().find_account(account)->life;
  warp_lives_[account] = result.destination_life;
  operations_.emplace(identity, result);
  return result;
}
void WorldRouter::confirm_projection(core::AccountId account,
                                     const world::WorldInstance& destination) {
  if (world_for(account) != &destination) {
    return;
  }
  for (auto& [identity, operation] : operations_) {
    (void)identity;
    if (operation.account == account && find_world(operation.destination) == &destination &&
        operation.phase == TransferPhase::active) {
      operation.phase = TransferPhase::completed;
    }
  }
}
void WorldRouter::step(double dt) {
  if (!(dt > 0) || !std::isfinite(dt) || dt > 1.0 || stepping_) {
    throw std::invalid_argument("Router step requires a bounded interval and no active step");
  }
  // No observers are needed for a world's clock or ecology to keep advancing.
  stepping_ = true;
  std::exception_ptr error;
  try {
    if (simulation_threads_ > 1 && worlds_.size() > 1) {
      if (!workers_) {
        workers_ = std::make_unique<Workers>();
      }
      workers_->step(worlds_, dt, simulation_threads_);
    } else {
      for (const auto& [name, instance] : worlds_) {
        (void)name;
        instance->step(dt);
      }
    }
  } catch (...) {
    error = std::current_exception();
  }
  stepping_ = false;
  for (const auto& [account, level] : pending_levels_) {
    world_for(account)->enqueue_level(account, level);
  }
  pending_levels_.clear();
  if (error) {
    std::rethrow_exception(error);
  }
  update_termite_mounds();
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
      owners_[account] = instance;
      if (warp_lives_[account] != player.life) {
        warp_lives_[account] = player.life;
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
        if (warp.kind == "warp" && !warp.map.empty() && warp.contains(body->position)) {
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
    if (!warp.id.ends_with("/" + std::to_string(object_id)) || warp.kind != "warp") {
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
