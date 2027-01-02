#include "app/session.hpp"
#include "app/session_limits.hpp"
#include "app/world_router.hpp"
#include "app/startup.hpp"
#include "auth/rift_reward.hpp"
#include "catalog/build_info.hpp"
#include "core/hash.hpp"
#include "core/json.hpp"
#include "net/account_routes.hpp"
#include "net/admin_routes.hpp"
#include "net/bug_routes.hpp"
#include "net/dev_routes.hpp"
#include "net/suggestion_routes.hpp"
#include "net/rift_routes.hpp"
#include "world/world_event_debug.hpp"

#include <boost/asio.hpp>
#include <boost/beast.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <random>
#include <iomanip>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace asio = boost::asio;
namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
using tcp = asio::ip::tcp;

std::string environment(const char* name) {
  const auto* value = std::getenv(name);
  return value ? value : "";
}

std::string extract_client_ip(const tcp::socket& socket,
                              const http::request<http::string_body>& request) {
  beast::error_code ec;
  const auto endpoint = socket.remote_endpoint(ec);
  if (ec) return {};
  const auto addr = endpoint.address();
  if (!addr.is_loopback()) {
    return addr.to_string();
  }
  auto clean_header = [](std::string_view raw) -> std::string {
    const auto comma = raw.find(',');
    if (comma != std::string_view::npos) raw = raw.substr(0, comma);
    while (!raw.empty() && (raw.front() == ' ' || raw.front() == '\t')) raw.remove_prefix(1);
    while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\t')) raw.remove_suffix(1);
    if (raw.empty() || raw.size() > 64) return {};
    for (const unsigned char ch : raw) {
      if (ch <= 0x20 || ch >= 0x7f) return {};
    }
    beast::error_code parse_ec;
    const auto parsed = asio::ip::make_address(std::string(raw), parse_ec);
    if (parse_ec || parsed.is_loopback()) return {};
    return parsed.to_string();
  };
  if (const auto it = request.find("X-Real-IP"); it != request.end()) {
    if (auto ip = clean_header(it->value()); !ip.empty()) return ip;
  }
  if (const auto it = request.find("X-Forwarded-For"); it != request.end()) {
    if (auto ip = clean_header(it->value()); !ip.empty()) return ip;
  }
  return {};
}

struct Host;
struct Connection : std::enable_shared_from_this<Connection> {
  websocket::stream<beast::tcp_stream> ws;
  beast::flat_buffer buffer;
  http::request_parser<http::string_body> parser;
  http::request<http::string_body> request;
  asio::steady_timer timer;
  asio::steady_timer write_deadline;
  florr::app::Session app;
  Host& host;
  std::deque<florr::app::Bytes> outgoing;
  std::vector<florr::app::Result> pending_paced;
  std::size_t queued_bytes{};
  std::size_t deferred_frames{}, deferred_bytes{};
  bool stopped{}, closing{}, latency{}, upgraded{};
  websocket::close_code close_code{websocket::close_code::protocol_error};
  std::uint64_t id;
  Connection(tcp::socket socket, Host& host, std::uint64_t id);
  void start();
  void respond(unsigned status, std::string body);
  void dispatch_request(std::chrono::steady_clock::time_point retry_until);
  void read();
  void receive_frame(florr::app::Bytes bytes, bool paused,
                     std::optional<std::chrono::steady_clock::time_point> now = std::nullopt);
  void enqueue_paced(florr::app::Result result);
  void flush_paced();
  void deliver(florr::app::Result result);
  void deliver_now(florr::app::Result result);
  void write();
  void close();
  void stop();
};
struct Host {
  asio::io_context io{1};
  tcp::acceptor listener;
  florr::store::Guests guests;
  std::unique_ptr<florr::core::ActivityLog> activity_log;
  florr::world::WorldInstance world;
  florr::app::WorldRouter router;
  florr::app::Sessions sessions;
  asio::steady_timer world_timer;
  asio::steady_timer cpu_timer;
  asio::steady_timer lifecycle_timer;
  asio::steady_timer pace_timer;
  std::array<std::vector<std::weak_ptr<Connection>>, 4> paced_slices;
  std::size_t paced_next_slice{4};
  std::chrono::steady_clock::time_point started_at{std::chrono::steady_clock::now()};
  florr::app::ScheduledLifecycle::Mode lifecycle_mode{florr::app::ScheduledLifecycle::Mode::none};
  std::chrono::steady_clock::time_point lifecycle_deadline{};
  std::int64_t lifecycle_execute_at_unix{};
  std::int64_t lifecycle_last_announced{-1};
  std::string lifecycle_reason, lifecycle_requested_by;
  int exit_code{0};
  std::chrono::steady_clock::time_point next_operation_cleanup{
      std::chrono::steady_clock::now() + std::chrono::seconds(10)};
  florr::app::CpuUsageSampler cpu_usage;
  florr::app::HostNetworkSampler host_network;
  florr::app::TimingWindow tick_timings, publish_timings;
  florr::app::LoopTimings loop_timings;
  florr::app::TimingWindow database_timings, aoi_timings, encoding_timings;
  florr::app::TimingWindow profile_read_timings, world_projection_timings, delivery_timings;
  florr::app::TimingWindow freeze_timings, control_timings, callback_wait_timings;
  florr::app::TimingWindow snapshot_release_timings;
  florr::app::TimingWindow boundary_wait_timings;
  florr::app::TimingWindow social_finish_timings, boundary_drain_timings;
  florr::app::BandwidthWindow bandwidth_window;
  std::uint64_t pending_delivered_bytes{}, pending_delivered_frames{};
  std::deque<florr::app::OverBudgetSpike> recent_spikes;
  double last_drain_ms{}, last_max_boundary_wait_ms{};
  std::size_t last_drain_actions{};
  double last_publish_ms{}, last_control_ms{}, last_freeze_ms{};
  std::size_t boundary_queue_peak{};
  const florr::app::StartupIdentity& startup;
  florr::core::Intervals intervals;
  florr::net::DevAccess dev;
  std::set<std::shared_ptr<Connection>> connections;
  std::uint64_t next_id{1}, accepted{}, closed{}, websocket_accepted{}, websocket_closed{};
  std::string origin;
  bool manual_clock{}, pipeline_enabled{true}, finishing{};
  std::uint64_t simulation_generation{};
  asio::steady_timer::time_point simulation_deadline;
  struct BoundaryEntry {
    std::chrono::steady_clock::time_point queued;
    std::shared_ptr<Connection> connection;
    florr::app::Bytes bytes;
    std::function<void()> action;
    bool paused{};
  };
  std::deque<BoundaryEntry> boundary_actions;
  struct PendingFrame {
    std::shared_ptr<Connection> connection;
    florr::app::Bytes bytes;
    bool paused;
  };
  std::deque<PendingFrame> pending_frames;
  std::set<std::uint64_t> blocked_groups, blocked_handshakes;
  std::int64_t publish_elapsed{};
  std::uint64_t queue_overflows{}, projection_failures{};
  std::size_t maximum_queued_bytes{}, maximum_queued_frames{};
  std::size_t account_requests{};
  florr::net::RegistrationGuard registration_guard;
  florr::net::AccountRateLimiter bug_rate_limiter{6.0, 0.1};
  florr::net::AccountRateLimiter suggestion_rate_limiter{6.0, 0.1};
  std::unique_ptr<florr::store::Guests> account_store;
  asio::thread_pool account_workers{2};
  std::unique_ptr<florr::store::Guests> reward_writer;
  asio::thread_pool reward_worker{1};
  std::unique_ptr<florr::auth::RiftRewardSigner> rift_signer;
  std::string rift_trusted_keys = environment("WORLD_RIFT_PUBLIC_KEYS");
  std::string rift_main_url = environment("WORLD_RIFT_MAIN_URL");
  std::filesystem::path restart_snapshot_path;
  Host(const asio::ip::address& address, unsigned short port, std::filesystem::path database,
       std::string origin, const florr::app::StartupIdentity& startup,
       std::size_t world_threads = 0, bool pipeline = true)
      : listener(io, {address, port}), guests(database, startup.rift, startup.progression),
        world(florr::core::WorldInstanceId(1), startup.garden, florr::core::random_seed(),
              startup.content),
        router(world, startup.content, world_threads, florr::core::random_seed),
        sessions(guests, &world, "pickup/1:" + startup.rules.identity().sha256, &router,
                 florr::auth::PasskeyConfig::for_origin(origin)),
        world_timer(io), cpu_timer(io), lifecycle_timer(io), pace_timer(io), startup(startup),
        intervals(startup.intervals), origin(std::move(origin)) {
    pipeline_enabled = pipeline;
    sessions.set_passive_profile_interval(std::chrono::milliseconds(1000));
    if (!startup.rift && !database.empty() && database != ":memory:") {
      florr::core::ActivityLog::Config log_cfg;
      log_cfg.directory = database.parent_path() / "activity-logs";
      log_cfg.retention_days = 14;
      log_cfg.aggregation_window_ms = 10000;
      activity_log = std::make_unique<florr::core::ActivityLog>(std::move(log_cfg));
      sessions.set_activity_log(activity_log.get());
    }
    if (startup.rift) {
      rift_signer = std::make_unique<florr::auth::RiftRewardSigner>(
          environment("WORLD_RIFT_PRIVATE_KEY"));
      sessions.set_rift_reward_issuer([this](auto type, auto rarity) {
        return rift_signer->issue(type, rarity);
      });
      std::cout << "{\"event\":\"rift-rewards\",\"publicKey\":"
                << florr::core::quote_json(rift_signer->public_key()) << "}" << std::endl;
    }
    florr::world::CombatRules combat_rules;
    combat_rules.orbit_speed = startup.rules.numeric_parameter("combat.orbit_speed");
    combat_rules.neutral_radius = startup.rules.numeric_parameter("combat.neutral_radius");
    combat_rules.attack_radius = startup.rules.numeric_parameter("combat.attack_radius");
    combat_rules.defend_radius = startup.rules.numeric_parameter("combat.defend_radius");
    combat_rules.pickup_radius = startup.rules.numeric_parameter("combat.pickup_radius");
    combat_rules.mob_speed = startup.rules.numeric_parameter("combat.mob_speed");
    combat_rules.mob_aggro_radius = startup.rules.numeric_parameter("combat.mob_aggro_radius");
    combat_rules.projectile_speed = startup.rules.numeric_parameter("combat.projectile_speed");
    combat_rules.projectile_lifetime =
        startup.rules.numeric_parameter("combat.projectile_lifetime");
    combat_rules.respawn_protection = startup.rules.numeric_parameter("combat.respawn_protection");
    router.load_maps(startup.world_index_path);
    account_store = guests.open_account_store();
    guests.enable_nonblocking_writes();
    reward_writer = guests.open_reward_writer();
    if (reward_writer) {
      sessions.set_reward_executor([this](florr::app::Sessions::RewardTask task) {
        asio::post(reward_worker, [this, task = std::move(task)] {
          auto admission = reward_writer->background_write_access();
          task(*reward_writer);
        });
      });
    }
    router.set_initializer([this, combat_rules](florr::world::WorldInstance& instance) {
      configure_instance(instance, combat_rules);
    });
    configure_instance(world, combat_rules);
    if (!startup.rift && !database.empty() && database != ":memory:") {
      restart_snapshot_path = database.string() + ".restart-recovery.json";
      sessions.load_restart_snapshot(restart_snapshot_path);
    }
    configure_dev_access();
    configure_server_lifecycle();
    cpu_usage.sample();
    host_network.sample();
    schedule_cpu();
    schedule_world(asio::steady_timer::clock_type::now() +
                   std::chrono::nanoseconds(intervals.simulation_step));
  }
  void configure_instance(florr::world::WorldInstance& instance,
                          const florr::world::CombatRules& combat_rules) {
    instance.set_combat_rules(combat_rules);
    instance.set_publication_interval(1 + (intervals.publish - 1) / intervals.simulation_step);
    std::random_device entropy;
    std::ostringstream epoch;
    for (int i = 0; i < 4; ++i) {
      epoch << std::hex << std::setw(8) << std::setfill('0') << entropy();
    }
    instance.set_drop_epoch(epoch.str());
    sessions.configure_rewards(instance);
  }
  void configure_dev_access();
  void configure_server_lifecycle();
  void schedule_lifecycle_tick();
  ~Host() {
    try { finish(); } catch (const std::exception& error) { std::cerr << error.what() << '\n'; }
  }
  void at_boundary(std::function<void()> action) {
    if (!router.stepping()) {
      action();
      return;
    }
    boundary_actions.push_back(
        {std::chrono::steady_clock::now(), {}, {}, std::move(action), false});
    boundary_queue_peak = std::max(boundary_queue_peak, boundary_actions.size());
  }
  void enqueue_inbound_frame(std::shared_ptr<Connection> connection, florr::app::Bytes bytes,
                             bool paused) {
    if (!router.stepping()) {
      connection->receive_frame(std::move(bytes), paused);
      return;
    }
    boundary_actions.push_back(
        {std::chrono::steady_clock::now(), std::move(connection), std::move(bytes), {}, paused});
    boundary_queue_peak = std::max(boundary_queue_peak, boundary_actions.size());
  }
  void retry_frames(std::optional<std::chrono::steady_clock::time_point> now = std::nullopt) {
    if (pending_frames.empty()) return;
    blocked_groups.clear();
    blocked_handshakes.clear();
    auto retry = std::exchange(pending_frames, {});
    for (auto& frame : retry) {
      frame.connection->receive_frame(std::move(frame.bytes), frame.paused, now);
    }
  }
  void drain_boundary() {
    const auto drain_start = std::chrono::steady_clock::now();
    last_max_boundary_wait_ms = 0;
    const std::size_t action_count = boundary_actions.size() + pending_frames.size();
    retry_frames(drain_start);
    while (!boundary_actions.empty()) {
      auto entry = std::move(boundary_actions.front());
      boundary_actions.pop_front();
      const auto waited = drain_start > entry.queued
                              ? (drain_start - entry.queued)
                              : std::chrono::steady_clock::duration::zero();
      boundary_wait_timings.record(waited, drain_start);
      const double wait_ms = std::chrono::duration<double, std::milli>(waited).count();
      if (wait_ms > last_max_boundary_wait_ms) last_max_boundary_wait_ms = wait_ms;
      if (entry.action) {
        entry.action();
      } else if (entry.connection) {
        entry.connection->receive_frame(std::move(entry.bytes), entry.paused, drain_start);
      }
    }
    const auto drain_end = std::chrono::steady_clock::now();
    last_drain_actions = action_count;
    last_drain_ms = std::chrono::duration<double, std::milli>(drain_end - drain_start).count();
    if (action_count > 0) {
      boundary_drain_timings.record(drain_end - drain_start, drain_end);
    }
  }
  void finish() {
    if (finishing) return;
    finishing = true;
    world_timer.cancel();
    lifecycle_timer.cancel();
    pace_timer.cancel();
    for (auto& slice : paced_slices) slice.clear();
    paced_next_slice = paced_slices.size();
    std::exception_ptr simulation_error;
    try { router.wait_step(true); } catch (...) { simulation_error = std::current_exception(); }
    if (!startup.rift && !restart_snapshot_path.empty()) {
      try {
        sessions.save_restart_snapshot(restart_snapshot_path);
      } catch (const std::exception& error) {
        std::cerr << "Restart recovery snapshot save failed: " << error.what() << '\n';
      }
    }
    const auto remaining_connections = connections;
    for (const auto& connection : remaining_connections) connection->stop();
    drain_boundary();
    reward_worker.join();
    account_workers.join();
    if (!reward_writer) {
      if (simulation_error) std::rethrow_exception(simulation_error);
      return;
    }
    // A slow batch can have later contacts queued behind it in the world.
    sessions.set_reward_executor([this](auto task) { task(*reward_writer); });
    for (const auto& [map, instance] : router.worlds()) {
      if (instance->rewards_pending()) instance->finish_rewards();
    }
    if (simulation_error) std::rethrow_exception(simulation_error);
  }
  void schedule_cpu() {
    cpu_timer.expires_after(std::chrono::seconds(1));
    cpu_timer.async_wait([this](beast::error_code error) {
      if (error) {
        return;
      }
      cpu_usage.sample();
      host_network.sample();
      const auto now = std::chrono::steady_clock::now();
      if (now >= next_operation_cleanup) {
        at_boundary([this] { sessions.prune_operations(); });
        next_operation_cleanup = now + std::chrono::seconds(10);
      }
      schedule_cpu();
    });
  }
  void deliver_paced_slice(std::size_t slice) {
    auto items = std::exchange(paced_slices[slice], {});
    for (auto& weak : items) {
      if (auto connection = weak.lock()) {
        connection->flush_paced();
      }
    }
  }
  void flush_paced_deliveries() {
    pace_timer.cancel();
    for (std::size_t s = 0; s < paced_slices.size(); ++s) {
      if (!paced_slices[s].empty()) {
        deliver_paced_slice(s);
      }
    }
    paced_next_slice = paced_slices.size();
  }
  void schedule_paced_delivery(std::chrono::nanoseconds interval) {
    while (paced_next_slice < paced_slices.size() && paced_slices[paced_next_slice].empty()) {
      ++paced_next_slice;
    }
    if (paced_next_slice >= paced_slices.size() || finishing) return;
    pace_timer.expires_after(interval);
    pace_timer.async_wait([this, interval](beast::error_code error) {
      if (error || finishing) return;
      if (paced_next_slice < paced_slices.size()) {
        deliver_paced_slice(paced_next_slice++);
      }
      schedule_paced_delivery(interval);
    });
  }
  void schedule_world(asio::steady_timer::time_point deadline) {
    world_timer.expires_at(deadline);
    world_timer.async_wait([this, deadline](beast::error_code error) {
      if (error) {
        return;
      }
      if (!manual_clock) {
        if (pipeline_enabled) {
          sessions.phases = {};
          launch_simulation(deadline);
          return;
        }
        retry_frames();
        loop_timings.record_dispatch(std::chrono::steady_clock::now(), deadline);
        advance_world(1);
      } else {
        retry_frames();
        loop_timings.reset_dispatch();
      }
      const auto interval = std::chrono::nanoseconds(intervals.simulation_step);
      const auto next = deadline + interval;
      const auto now = asio::steady_timer::clock_type::now();
      // Rebase a missed deadline and let the event loop dispatch the next
      // step. A late step does not need another full interval of idle time.
      schedule_world(std::max(next, now));
    });
  }
  void publish_world_tick(const florr::app::PublishOptions& options = {}) {
    flush_paced_deliveries();
    const auto publish_start = std::chrono::steady_clock::now();
    std::vector<std::shared_ptr<Connection>> publishers;
    std::vector<florr::app::Publication> batch;
    for (const auto& connection : connections) {
      if (!connection->upgraded || connection->latency || connection->stopped ||
          connection->closing ||
          (!connection->app.publishes() && !connection->app.evicted())) {
        continue;
      }
      publishers.push_back(connection);
      batch.push_back({&connection->app});
    }
    sessions.publish(batch, options);
    const auto delivery_start = std::chrono::steady_clock::now();
    // Spread socket writes across 4 stable per-client slices within the publish
    // interval so 800+ simultaneous snapshots do not create 110ms TCP microbursts.
    const bool pace =
        publishers.size() >= 16 && !manual_clock && intervals.publish >= 20'000'000;
    const std::size_t slices = pace ? paced_slices.size() : 1;
    bool has_paced = false;
    for (std::size_t i = 0; i < batch.size(); ++i) {
      const auto& connection = publishers[i];
      try {
        if (batch[i].error) {
          std::rethrow_exception(batch[i].error);
        }
        const std::size_t slice =
            pace ? ((connection->app.group() ? connection->app.group() : connection->id) % slices)
                 : 0;
        if (slice == 0 || batch[i].result.close || !batch[i].result.reason.empty()) {
          connection->deliver(std::move(batch[i].result));
        } else if (!batch[i].result.frames.empty()) {
          connection->enqueue_paced(std::move(batch[i].result));
          paced_slices[slice].push_back(connection);
          has_paced = true;
        }
      } catch (const std::exception& error) {
        ++projection_failures;
        auto rejection = connection->app.reject(
            florr::wire::disconnect_reason::server_error,
            std::string("World projection failed: ") + error.what());
        sessions.invalidate_session(connection->app);
        connection->deliver(std::move(rejection));
      }
    }
    if (has_paced) {
      paced_next_slice = 1;
      const auto slice_interval = std::chrono::nanoseconds(
          std::max<std::int64_t>(5'000'000, intervals.publish / static_cast<std::int64_t>(slices)));
      schedule_paced_delivery(slice_interval);
    }
    const auto publish_end = std::chrono::steady_clock::now();
    publish_timings.record(publish_end - publish_start, publish_end);
    profile_read_timings.record(sessions.phases.profile_read, publish_end);
    world_projection_timings.record(sessions.phases.world_projection, publish_end);
    delivery_timings.record(publish_end - delivery_start, publish_end);
    aoi_timings.record(sessions.phases.aoi, publish_end);
    encoding_timings.record(sessions.phases.encoding, publish_end);
    freeze_timings.record(sessions.phases.freeze, publish_end);
    snapshot_release_timings.record(sessions.phases.snapshot_release, publish_end);
    social_finish_timings.record(sessions.phases.social_finish, publish_end);
    control_timings.record(sessions.phases.publish_control, publish_end);
    auto bw = sessions.phases.bandwidth;
    bw.total_bytes = std::exchange(pending_delivered_bytes, 0);
    bw.total_frames = std::exchange(pending_delivered_frames, 0);
    sessions.phases.bandwidth = {};
    bandwidth_window.record(bw, publish_end);
    last_publish_ms = std::chrono::duration<double, std::milli>(publish_end - publish_start).count();
    last_control_ms = std::chrono::duration<double, std::milli>(sessions.phases.publish_control).count();
    last_freeze_ms = std::chrono::duration<double, std::milli>(sessions.phases.freeze).count();
  }
  void launch_simulation(asio::steady_timer::time_point deadline) {
    if (finishing) return;
    // start_step takes ownership of the worlds immediately, even when its
    // worker sleeps until a future deadline. Keep that idle time on the I/O
    // timer so requests can still use the completed simulation boundary.
    if (deadline > asio::steady_timer::clock_type::now()) {
      schedule_world(deadline);
      return;
    }
    sessions.prepare_squads();
    simulation_deadline = deadline;
    const auto generation = ++simulation_generation;
    router.start_step(static_cast<double>(intervals.simulation_step) / 1e9,
                      [this, generation] {
                        asio::post(io, [this, generation] { simulation_ready(generation); });
                      }, deadline);
  }
  bool update_mode() {
    if (startup.rift) {
      sessions.update_rift(static_cast<double>(intervals.simulation_step) / 1e9);
      if (sessions.rift_shutdown_ready()) {
        std::cout << "{\"event\":\"rift-complete\"}" << std::endl;
        io.stop();
        return false;
      }
    }
    return true;
  }
  void simulation_ready(std::uint64_t generation) {
    if (finishing || generation != simulation_generation || !router.stepping()) return;
    if (!router.poll_step()) return;
    const auto timing = router.last_step();
    const auto tick_end = std::chrono::steady_clock::now();
    const auto completed_deadline = simulation_deadline;
    loop_timings.record_dispatch(timing.started, completed_deadline);
    tick_timings.record(tick_end - timing.started, tick_end);
    database_timings.record(sessions.phases.database, tick_end);
    callback_wait_timings.record(timing.callback_wait, tick_end);
    // Receipts, authority handoffs, admin requests and disconnects see one
    // completed simulation. In particular, no old receipt is reinterpreted by
    // a newly committed destination baseline while projection is in flight.
    drain_boundary();
    if (!update_mode()) return;
    const auto drained = std::chrono::steady_clock::now();
    publish_elapsed += intervals.simulation_step;
    const auto next_deadline = [this, completed_deadline] {
      return florr::core::next_step_deadline(completed_deadline, std::chrono::steady_clock::now(),
                                             intervals.simulation_step, startup.max_catch_up_steps);
    };
    bool scheduled{};
    if (publish_elapsed >= intervals.publish) {
      publish_elapsed %= intervals.publish;
      publish_world_tick({true, [this, next_deadline, &scheduled] {
        if (!manual_clock && !finishing) {
          launch_simulation(next_deadline());
          scheduled = true;
        }
      }});
    }
    const auto cycle_end = std::chrono::steady_clock::now();
    loop_timings.record_pipeline_cycle({timing.started, timing.finished, timing.collected, tick_end,
                                        drained, cycle_end,
                                        timing.callback_wait, pending_frames.size()});
    const double step_budget_ms = static_cast<double>(intervals.simulation_step) / 1e6;
    const double cycle_ms = std::chrono::duration<double, std::milli>(cycle_end - timing.started).count();
    const double tick_ms = std::chrono::duration<double, std::milli>(tick_end - timing.started).count();
    if (cycle_ms > step_budget_ms || tick_ms > step_budget_ms ||
        last_max_boundary_wait_ms > step_budget_ms || last_drain_ms > 8.0) {
      florr::app::OverBudgetSpike spike;
      spike.ts_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
      spike.trigger = tick_ms > step_budget_ms                     ? "tick"
                      : last_max_boundary_wait_ms > step_budget_ms ? "boundary_wait"
                      : last_drain_ms > 8.0                        ? "boundary_drain"
                                                                   : "cycle";
      spike.cycle_ms = cycle_ms;
      spike.tick_ms = tick_ms;
      spike.publish_ms = last_publish_ms;
      spike.control_ms = last_control_ms;
      spike.freeze_ms = last_freeze_ms;
      spike.boundary_drain_ms = last_drain_ms;
      spike.max_boundary_wait_ms = last_max_boundary_wait_ms;
      spike.callback_wait_ms =
          std::chrono::duration<double, std::milli>(timing.callback_wait).count();
      spike.database_ms =
          std::chrono::duration<double, std::milli>(sessions.phases.database).count();
      spike.boundary_actions = last_drain_actions;
      spike.deferred_frames = pending_frames.size();
      spike.online_players = sessions.online_identities().size();
      for (const auto& [route, instance] : router.worlds()) {
        if (!instance) continue;
        if (route.starts_with("mound-")) ++spike.active_mounds;
        const auto& bd = instance->last_step_breakdown();
        spike.total_entities += bd.entities;
        spike.total_mobs += bd.wild_mobs;
        spike.total_drops += bd.drops;
        if (bd.total_ms > spike.slowest_map_ms) {
          spike.slowest_map = route;
          spike.slowest_map_ms = bd.total_ms;
          const std::array<std::pair<const char*, double>, 8> sub{{
              {"inputs", bd.inputs_ms},
              {"petals", bd.petals_ms},
              {"mobs", bd.mobs_ms},
              {"projectiles", bd.projectiles_ms},
              {"ground_petals", bd.ground_petals_ms},
              {"contacts", bd.contacts_ms},
              {"drops", bd.drops_ms},
              {"spawning", bd.spawning_ms},
          }};
          const auto best = std::max_element(
              sub.begin(), sub.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
          spike.slowest_map_phase = best->first;
          spike.slowest_map_phase_ms = best->second;
        }
      }
      if (recent_spikes.size() >= 30) recent_spikes.pop_front();
      recent_spikes.push_back(std::move(spike));
    }
    last_publish_ms = last_control_ms = last_freeze_ms = 0;
    sessions.phases = {};
    if (!scheduled) {
      if (manual_clock) schedule_world(std::max(next_deadline(), std::chrono::steady_clock::now()));
      else launch_simulation(next_deadline());
    }
  }
  void advance_world(std::size_t steps) {
    for (std::size_t step = 0; step < steps; ++step) {
      const auto tick_start = std::chrono::steady_clock::now();
      sessions.phases = {};
      sessions.prepare_squads();
      router.step(static_cast<double>(intervals.simulation_step) / 1e9);
      if (!update_mode()) break;
      const auto tick_end = std::chrono::steady_clock::now();
      tick_timings.record(tick_end - tick_start, tick_end);
      database_timings.record(sessions.phases.database, tick_end);
      publish_elapsed += intervals.simulation_step;
      if (publish_elapsed >= intervals.publish) {
        publish_elapsed %= intervals.publish;
        publish_world_tick();
      }
      loop_timings.record_cycle(tick_start, std::chrono::steady_clock::now());
    }
  }
  void accept() {
    listener.async_accept([this](beast::error_code error, tcp::socket socket) {
      if (!error) {
        auto connection = std::make_shared<Connection>(std::move(socket), *this, next_id++);
        connections.insert(connection);
        ++accepted;
        connection->start();
      }
      if (listener.is_open()) {
        accept();
      }
    });
  }
  std::string diagnostic_world(const florr::world::WorldInstance& world) {
    std::string value = "{\"mapId\":\"" + world.map().map_id() +
                        "\",\"worldInstance\":" + std::to_string(world.id().value()) +
                        ",\"tick\":" + std::to_string(world.tick()) + ",\"digest\":\"" +
                        florr::core::sha256_hex(world.digest()) +
                        "\",\"manualClock\":" + (manual_clock ? "true" : "false") +
                        ",\"eventCursor\":" + std::to_string(world.event_cursor()) +
                        ",\"feedbackOverflows\":" + std::to_string(world.feedback_overflows()) +
                        ",\"committedPickups\":" + std::to_string(guests.pickup_count()) +
                        ",\"entities\":[";
    bool first = true;
    for (const auto& entity : world.visible_entities()) {
      if (!first) {
        value += ',';
      }
      first = false;
      const bool blocked = entity.kind == florr::world::EntityKind::mob
                               ? world.map().mob_blocked(entity.position, entity.collision_radius)
                               : world.map().blocked(entity.position, entity.collision_radius);
      value +=
          "{\"slot\":" + std::to_string(entity.id.slot) +
          ",\"generation\":" + std::to_string(entity.id.generation) +
          ",\"life\":" + std::to_string(entity.life.value()) + ",\"kind\":\"" +
          florr::world::entity_kind_name(entity.kind) + "\",\"type\":" +
          std::to_string(florr::world::client_entity_type(entity.kind, entity.petal, entity.mob,
                                                          entity.map_object)) +
          ",\"rarity\":" + std::to_string(florr::world::client_rarity(entity.rarity)) +
          ",\"x\":" + std::to_string(entity.position.x) +
          ",\"y\":" + std::to_string(entity.position.y) + ",\"blocked\":" +
          std::string(blocked ? "true" : "false") +
          ",\"collisionRadius\":" + std::to_string(entity.collision_radius) +
          ",\"radius\":" + std::to_string(entity.radius) +
          ",\"health\":" + std::to_string(entity.health) +
          ",\"maxHealth\":" + std::to_string(entity.max_health) +
          ",\"ownerLife\":" + std::to_string(entity.owner_life.value()) + "}";
    }
    value += "],\"petals\":[";
    first = true;
    for (const auto& petal : world.petal_states()) {
      if (!first) {
        value += ',';
      }
      first = false;
      value += "{\"ownerLife\":" + std::to_string(petal.owner_life.value()) +
               ",\"slot\":" + std::to_string(petal.entity.slot) +
               ",\"generation\":" + std::to_string(petal.entity.generation) +
               ",\"type\":" + std::to_string(florr::world::client_petal(petal.kind)) +
               ",\"phase\":" + std::to_string(petal.phase) +
               ",\"reloadRemaining\":" + std::to_string(petal.reload_remaining) + "}";
    }
    value += "],\"spawnAreas\":[";
    first = true;
    for (const auto& area : world.spawn_area_status()) {
      if (!first) {
        value += ',';
      }
      first = false;
      value += "{\"id\":\"" + area.id + "\",\"capacity\":" + std::to_string(area.capacity) +
               ",\"population\":" + std::to_string(area.population) +
               ",\"nextAttempt\":" + std::to_string(area.next_attempt) +
               ",\"successfulSpawns\":" + std::to_string(area.successful_spawns) +
               ",\"attemptedPositions\":" + std::to_string(area.attempted_positions) +
               ",\"blockedAttempts\":" + std::to_string(area.blocked_attempts) +
               ",\"unsupportedSpawns\":" + std::to_string(area.unsupported_spawns) +
               ",\"rareSpawns\":" + std::to_string(area.rare_spawns) + ",\"blockedPositions\":" +
               std::to_string(area.attempted_positions - area.successful_spawns) + "}";
    }
    value += "],\"events\":[";
    first = true;
    for (const auto& event : world.events()) {
      if (!first) {
        value += ',';
      }
      first = false;
      const auto detail = florr::world::describe_world_event(event);
      value += "{\"sequence\":" + std::to_string(event.sequence) +
               ",\"tick\":" + std::to_string(event.tick) +
               ",\"type\":" + florr::core::quote_json(florr::world::world_event_name(event)) +
               ",\"cause\":" + florr::core::quote_json(detail.cause) +
               ",\"slot\":" + std::to_string(event.entity.slot) +
               ",\"generation\":" + std::to_string(event.entity.generation) +
               ",\"life\":" + std::to_string(event.life.value()) +
               ",\"attackerSlot\":" + std::to_string(detail.source.entity.slot) +
               ",\"attackerLife\":" + std::to_string(detail.source.life.value()) +
               ",\"value\":" + std::to_string(detail.value) +
               ",\"healthAfter\":" + std::to_string(event.health_after) + "}";
    }
    return value + "]}";
  }
  std::string diagnostic() {
    std::string value =
        "{\"accepted\":" + std::to_string(accepted) + ",\"closed\":" + std::to_string(closed) +
        ",\"websocketAccepted\":" + std::to_string(websocket_accepted) +
        ",\"websocketClosed\":" + std::to_string(websocket_closed) + ",\"connections\":[";
    bool first = true;
    for (const auto& connection : connections) {
      if (!connection->upgraded) {
        continue;
      }
      if (!first) {
        value += ',';
      }
      first = false;
      value += "{\"id\":" + std::to_string(connection->id) + ",\"kind\":\"" +
               (connection->latency ? "latency" : "game") +
               "\",\"session\":" + connection->app.diagnostic() + "}";
    }
    value += "],\"world\":" + diagnostic_world(world) + ",\"worlds\":[";
    bool first_world = true;
    for (const auto& [name, instance] : router.worlds()) {
      (void)name;
      if (!first_world) {
        value += ',';
      }
      first_world = false;
      value += diagnostic_world(*instance);
    }
    value += "],\"transfers\":[";
    bool first_transfer = true;
    for (const auto& [identity, operation] : router.operations()) {
      (void)identity;
      if (!first_transfer) {
        value += ',';
      }
      first_transfer = false;
      value += "{\"operation\":\"" + operation.key + "\",\"source\":\"" + operation.source +
               "\",\"destination\":\"" + operation.destination + "\",\"status\":\"" +
               florr::app::transfer_phase_name(operation.phase) +
               "\",\"sourceLife\":" + std::to_string(operation.source_life.value()) +
               ",\"destinationLife\":" + std::to_string(operation.destination_life.value()) + "}";
    }
    value += "]";
    return value + ",\"transport\":{\"queueOverflows\":" + std::to_string(queue_overflows) +
           ",\"projectionFailures\":" + std::to_string(projection_failures) +
           ",\"maximumQueuedBytes\":" + std::to_string(maximum_queued_bytes) +
           ",\"maximumQueuedFrames\":" + std::to_string(maximum_queued_frames) + "}}";
  }
};
Connection::Connection(tcp::socket socket, Host& owner, std::uint64_t connection_id)
    : ws(std::move(socket)), timer(ws.get_executor()), write_deadline(ws.get_executor()),
      app(owner.sessions), host(owner), id(connection_id) {}
void Host::configure_dev_access() {
  dev.diagnostic = [this] { return diagnostic(); };
  dev.each_game_session = [this](const std::function<bool(florr::net::DevSession&)>& action) {
    const auto snapshot = connections;
    for (const auto& connection : snapshot) {
      if (!connection->upgraded || connection->latency || connection->closing ||
          connection->stopped || !connection->app.publishes()) {
        continue;
      }
      florr::net::DevSession session{connection->app, [connection](florr::app::Result result) {
                                       connection->deliver(std::move(result));
                                     }};
      if (!action(session)) {
        break;
      }
    }
  };
  dev.saturate_output = [this]() {
    const auto snapshot = connections;
    for (const auto& connection : snapshot) {
      if (!connection->app.publishes() || connection->latency || connection->stopped) {
        continue;
      }
      for (std::size_t count = 0; count < 130 && !connection->stopped; ++count) {
        connection->deliver(connection->app.notice("Local transport capacity test"));
      }
    }
    return diagnostic();
  };
  dev.clock_control = [this](florr::net::ClockMode mode, std::size_t steps) {
    switch (mode) {
      case florr::net::ClockMode::manual:
        manual_clock = true;
        loop_timings.reset_dispatch();
        break;
      case florr::net::ClockMode::realtime:
        manual_clock = false;
        loop_timings.reset_dispatch();
        break;
      case florr::net::ClockMode::step:
        if (!manual_clock) return std::string("{\"error\":\"clock-is-realtime\"}");
        advance_world(steps);
        break;
    }
    return diagnostic();
  };
  dev.kill_world_player = [this]() {
    for (const auto& [account, record] : world.players().records()) {
      (void)account;
      if (record.phase == florr::sim::PlayerPhase::alive) {
        world.enqueue_kill(record.life);
        return std::string("{\"life\":") + std::to_string(record.life.value()) + "}";
      }
    }
    return std::string("{\"error\":\"no-live-player\"}");
  };
  dev.respawn_world_player = [this]() {
    for (const auto& [account, record] : world.players().records()) {
      (void)account;
      if (record.phase == florr::sim::PlayerPhase::dead && record.controller.valid()) {
        world.enqueue_respawn(record.controller, record.life);
        return std::string("{\"life\":") + std::to_string(record.life.value()) + "}";
      }
    }
    return std::string("{\"error\":\"no-dead-player\"}");
  };
  dev.close_game_sockets = [this](std::string_view reason) -> std::size_t {
    const auto snapshot = connections;
    std::size_t count = 0;
    for (const auto& connection : snapshot) {
      if (!connection->upgraded || connection->latency || connection->closing ||
          connection->stopped) {
        continue;
      }
      connection->close_code = websocket::close_code::normal;
      connection->deliver({{}, true, std::string(reason)});
      ++count;
    }
    return count;
  };
  dev.expire_disconnected_sessions = [this]() {
    sessions.expire_disconnected();
    return std::string("{\"expired\":true}");
  };
}
void Host::schedule_lifecycle_tick() {
  if (lifecycle_mode == florr::app::ScheduledLifecycle::Mode::none || finishing) return;
  const auto now = std::chrono::steady_clock::now();
  if (now >= lifecycle_deadline) {
    const bool is_restart = lifecycle_mode == florr::app::ScheduledLifecycle::Mode::restart;
    exit_code = is_restart ? 42 : 0;
    std::cout << "{\"event\":"
              << florr::core::quote_json(is_restart ? "server-restart" : "server-shutdown")
              << ",\"exitCode\":" << exit_code
              << ",\"requestedBy\":" << florr::core::quote_json(lifecycle_requested_by)
              << ",\"reason\":" << florr::core::quote_json(lifecycle_reason) << "}" << std::endl;
    lifecycle_mode = florr::app::ScheduledLifecycle::Mode::none;
    io.stop();
    return;
  }
  const auto remaining =
      std::chrono::duration_cast<std::chrono::seconds>(lifecycle_deadline - now).count() + 1;
  const bool milestone =
      remaining == 60 || remaining == 30 || remaining == 10 || (remaining >= 1 && remaining <= 5);
  if (milestone && remaining != lifecycle_last_announced) {
    lifecycle_last_announced = remaining;
    const std::string action =
        lifecycle_mode == florr::app::ScheduledLifecycle::Mode::restart ? "重启" : "关闭";
    sessions.broadcast_notice("[系统] 服务器将在 " + std::to_string(remaining) + " 秒后" +
                                  action + "。",
                              {255, 80, 80});
  }
  const auto wait = std::min<std::chrono::milliseconds>(
      std::chrono::milliseconds(500),
      std::chrono::duration_cast<std::chrono::milliseconds>(lifecycle_deadline - now));
  lifecycle_timer.expires_after(std::max(std::chrono::milliseconds(50), wait));
  lifecycle_timer.async_wait([this](beast::error_code error) {
    if (!error) schedule_lifecycle_tick();
  });
}
void Host::configure_server_lifecycle() {
  florr::app::ServerLifecycleHooks hooks;
  hooks.uptime_seconds = [this] {
    return std::chrono::duration_cast<std::chrono::seconds>(
               std::chrono::steady_clock::now() - started_at)
        .count();
  };
  hooks.active_connections = [this] {
    std::size_t count = 0;
    for (const auto& connection : connections) {
      if (connection->upgraded && !connection->latency && !connection->stopped &&
          !connection->closing) {
        ++count;
      }
    }
    return count;
  };
  hooks.scheduled_lifecycle = [this] {
    florr::app::ScheduledLifecycle info;
    info.mode = lifecycle_mode;
    if (lifecycle_mode != florr::app::ScheduledLifecycle::Mode::none) {
      const auto now = std::chrono::steady_clock::now();
      const auto rem = lifecycle_deadline > now
                           ? std::chrono::duration_cast<std::chrono::seconds>(
                                 lifecycle_deadline - now)
                                 .count()
                           : 0;
      info.remaining_seconds = rem;
      info.execute_at_unix = lifecycle_execute_at_unix;
      info.reason = lifecycle_reason;
      info.requested_by = lifecycle_requested_by;
    }
    return info;
  };
  hooks.schedule_lifecycle = [this](florr::app::ScheduledLifecycle::Mode mode,
                                    std::uint32_t delay_seconds, std::string reason,
                                    std::string requested_by) {
    if (mode == florr::app::ScheduledLifecycle::Mode::none || finishing) return false;
    lifecycle_timer.cancel();
    lifecycle_mode = mode;
    lifecycle_reason = std::move(reason);
    lifecycle_requested_by = std::move(requested_by);
    lifecycle_last_announced = -1;
    const auto now = std::chrono::steady_clock::now();
    // Allow 150ms when delay_seconds == 0 so the HTTP response and broadcast flush cleanly.
    lifecycle_deadline =
        delay_seconds == 0 ? (now + std::chrono::milliseconds(150))
                           : (now + std::chrono::seconds(delay_seconds));
    lifecycle_execute_at_unix =
        static_cast<std::int64_t>(std::llround(sessions.unix_seconds())) +
        static_cast<std::int64_t>(delay_seconds);
    const std::string action =
        mode == florr::app::ScheduledLifecycle::Mode::restart ? "重启" : "关闭";
    std::string notice = delay_seconds == 0
                             ? "[系统] 服务器即将立即" + action + "，请稍候重连。"
                             : "[系统] 服务器将在 " + std::to_string(delay_seconds) + " 秒后" +
                                   action + "，请及时保存进度。";
    if (!lifecycle_reason.empty()) {
      notice += "（原因：" + lifecycle_reason + "）";
    }
    sessions.broadcast_notice(notice, {255, 64, 64});
    lifecycle_last_announced = static_cast<std::int64_t>(delay_seconds);
    schedule_lifecycle_tick();
    return true;
  };
  hooks.cancel_lifecycle = [this](std::string cancelled_by) {
    (void)cancelled_by;
    if (lifecycle_mode == florr::app::ScheduledLifecycle::Mode::none) return false;
    const std::string action =
        lifecycle_mode == florr::app::ScheduledLifecycle::Mode::restart ? "重启" : "关闭";
    lifecycle_timer.cancel();
    lifecycle_mode = florr::app::ScheduledLifecycle::Mode::none;
    lifecycle_reason.clear();
    lifecycle_requested_by.clear();
    lifecycle_execute_at_unix = 0;
    lifecycle_last_announced = -1;
    sessions.broadcast_notice("[系统] 计划中的服务器" + action + "已被管理员取消。", {100, 230, 120});
    return true;
  };
  hooks.kick_account = [this](florr::core::AccountId account, std::string_view reason,
                              std::uint32_t disconnect_code) -> std::size_t {
    const auto snapshot = connections;
    std::vector<std::shared_ptr<Connection>> targets;
    std::shared_ptr<Connection> primary;
    for (const auto& connection : snapshot) {
      if (!connection->upgraded || connection->latency || connection->closing ||
          connection->stopped || connection->app.account() != account) {
        continue;
      }
      if (!primary && connection->app.publishes()) primary = connection;
      targets.push_back(connection);
    }
    if (!primary && !targets.empty()) primary = targets.front();
    for (const auto& connection : targets) {
      connection->close_code = websocket::close_code::normal;
      if (connection == primary) {
        connection->deliver(connection->app.reject(disconnect_code, std::string(reason)));
      } else {
        connection->deliver({{}, true, std::string(reason), false, true});
      }
    }
    sessions.invalidate_account_sessions(account);
    return targets.size();
  };
  sessions.set_server_lifecycle_hooks(std::move(hooks));
}
void Connection::start() {
  beast::get_lowest_layer(ws).expires_after(std::chrono::seconds(10));
  parser.body_limit(131072);
  parser.header_limit(16384);
  http::async_read(
      ws.next_layer(), buffer, parser,
      [self = shared_from_this()](beast::error_code error, std::size_t) {
        if (error) {
          if (error == http::error::body_limit) {
            self->respond(413, "{\"error\":\"request-too-large\"}");
          } else {
            self->stop();
          }
          return;
        }
        self->request = self->parser.release();
        auto& request = self->request;
        const bool latency = request.target() == "/world/socket/world-latency";
        if (websocket::is_upgrade(request) &&
            (request.target() == "/world/socket/world-map-0" || latency) &&
            (self->host.origin.empty() || request[http::field::origin] == self->host.origin)) {
          self->latency = latency;
          const auto client_ip = extract_client_ip(beast::get_lowest_layer(self->ws).socket(), request);
          const std::string client_ua(request[http::field::user_agent]);
          if (!latency) {
            self->app.set_client_meta(client_ip, client_ua);
          }
          beast::get_lowest_layer(self->ws).expires_never();
          // Enable WebSocket keepalive pings with a short idle timeout so
          // half-open mobile/background sockets close promptly instead of
          // occupying the publisher slot for Beast's 300s default.
          self->ws.set_option(websocket::stream_base::timeout{
              std::chrono::seconds(15),
              std::chrono::seconds(15),
              true,
          });
          self->ws.read_message_max(florr::app::limits::maximum_websocket_frame_bytes);
          self->ws.binary(true);
          // HTTP may have consumed the first WebSocket frame into buffer. Feed
          // the parsed header and every retained byte through Beast's buffered
          // handshake overload so that no early client message is discarded.
          std::ostringstream header;
          header << request;
          const auto retained = header.str() + beast::buffers_to_string(self->buffer.data());
          self->buffer.consume(self->buffer.size());
          self->ws.async_accept(asio::buffer(retained), [self, client_ip](beast::error_code error) {
            if (error) {
              self->stop();
              return;
            }
            self->upgraded = true;
            ++self->host.websocket_accepted;
            std::cout << "{\"event\":\"socket-open\",\"connection\":" << self->id << ",\"kind\":\""
                      << (self->latency ? "latency" : "game") << "\""
                      << (client_ip.empty() ? "" : ",\"ip\":" + florr::core::quote_json(client_ip))
                      << "}" << std::endl;
            self->read();
          });
          return;
        }
        self->host.at_boundary([self] {
          if (!self->stopped) {
            self->dispatch_request(std::chrono::steady_clock::now() + std::chrono::milliseconds(250));
          }
        });
      });
}
void Connection::dispatch_request(std::chrono::steady_clock::time_point retry_until) {
  const auto self = shared_from_this();
  auto& request = self->request;
  const std::string_view method = request.method_string();
  const std::string_view target = request.target();
  const std::string_view authorization = request[http::field::authorization];
  const std::string_view type = request[http::field::content_type];
  const auto path = florr::net::route_path(target);
  if (self->host.startup.rift && path == "/world/accounts/policy") {
    respond(method == "GET" ? 200 : 405,
            method == "GET"
                ? "{\"allowGuests\":true,\"rift\":true,\"rewardPublicKey\":" +
                      florr::core::quote_json(host.rift_signer->public_key()) + ",\"mainUrl\":" +
                      florr::core::quote_json(host.rift_main_url) +
                      ",\"levelCap\":" + std::to_string(host.guests.progression().level_cap) +
                      ",\"tpMultiplier\":" + std::to_string(host.guests.progression().tp_multiplier) +
                      ",\"crownSummonRarity\":" +
                      std::to_string(host.guests.cached_world_settings().value->gameplay_tuning.crown_summon_rarity) +
                      ",\"catalog\":" +
                      host.startup.content->json() + "}"
                : "{\"error\":\"method-not-allowed\"}");
    return;
  }
  const bool guild_ui_route = path == "/world/accounts/guild-ui";
  const bool chat_preferences_route = path == "/world/accounts/chat-preferences";
  const bool preferences_route = path == "/world/accounts/preferences";
  const bool talent_presets_route = path == "/world/accounts/talent-presets";
  if (self->host.startup.rift &&
      (florr::net::is_account_route(target) || florr::net::is_admin_route(target) ||
       florr::net::is_bug_route(target) || florr::net::is_suggestion_route(target) ||
       guild_ui_route || chat_preferences_route ||
       preferences_route || talent_presets_route || path == "/world/unique" ||
       path == "/world/shop/pricing" || path.starts_with("/world/mobs"))) {
    respond(404, "{\"error\":\"unknown-route\"}");
    return;
  }
  if (path.starts_with("/world/rift/")) {
    try {
      auto result = florr::net::handle_rift_reward_request(
          method, path, authorization, type, request.body(), host.guests, host.sessions,
          host.rift_trusted_keys);
      respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      respond(503, "{\"error\":\"reward-unavailable\"}");
    }
    return;
  }
  if (path == "/world/mobs" || path.starts_with("/world/mobs/")) {
    try {
      auto result = method == "GET"
                        ? florr::net::public_mobs(path, self->host.sessions,
                                                 *self->host.startup.content)
                        : florr::net::error(405, "method-not-allowed");
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"mobs-unavailable\"}");
    }
    return;
  }
  if (path == "/world/unique") {
    try {
      auto result = method == "GET"
                        ? florr::net::unique_list(authorization, self->host.guests,
                                                  self->host.sessions, *self->host.startup.content)
                        : florr::net::error(405, "method-not-allowed");
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"unique-unavailable\"}");
    }
    return;
  }
  if (path == "/world/shop/pricing") {
    try {
      auto result = method == "GET"
                        ? florr::net::public_shop_pricing(self->host.guests,
                                                          *self->host.startup.content)
                        : florr::net::error(405, "method-not-allowed");
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"shop-pricing-unavailable\"}");
    }
    return;
  }
  const bool bug_route = florr::net::is_bug_route(target);
  const bool suggestion_route = florr::net::is_suggestion_route(target);
  const bool admin_route = florr::net::is_admin_route(target);
  const bool background_admin_write =
      admin_route && method == "POST" && path == "/world/admin/snapshots/bulk";
  florr::store::Guests::WriteLock admission;
  if ((bug_route || suggestion_route || (admin_route && !background_admin_write) ||
       guild_ui_route || chat_preferences_route || preferences_route || talent_presets_route) &&
      method != "GET" && method != "HEAD") {
    // Preserve the previous writer timeout without sleeping on the I/O loop.
    try {
      admission = host.guests.try_write_access();
    } catch (const std::exception&) {
      respond(503, "{\"error\":\"database-unavailable\"}");
      return;
    }
    if (!admission) {
      if (std::chrono::steady_clock::now() >= retry_until) {
        respond(503, "{\"error\":\"database-busy\"}");
        return;
      }
      timer.expires_after(std::chrono::milliseconds(10));
      timer.async_wait([self, retry_until](beast::error_code error) {
        if (!error) self->host.at_boundary([self, retry_until] {
          if (!self->stopped) self->dispatch_request(retry_until);
        });
      });
      return;
    }
  }
  if (guild_ui_route) {
    try {
      auto result = florr::net::handle_guild_ui_request(
          method, authorization, type, request.body(), self->host.guests, self->host.sessions);
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"guild-ui-unavailable\"}");
    }
    return;
  }
  if (chat_preferences_route) {
    try {
      auto result = florr::net::handle_chat_preferences_request(
          method, authorization, type, request.body(), self->host.guests, self->host.sessions);
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"chat-preferences-unavailable\"}");
    }
    return;
  }
  if (preferences_route) {
    try {
      auto result = florr::net::handle_preferences_request(
          method, authorization, type, request.body(), self->host.guests, self->host.sessions);
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"preferences-unavailable\"}");
    }
    return;
  }
  if (talent_presets_route) {
    try {
      auto result = florr::net::handle_talent_presets_request(
          method, authorization, type, request.body(), self->host.guests, self->host.sessions);
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"talent-presets-unavailable\"}");
    }
    return;
  }
  if (bug_route) {
    try {
      auto result = florr::net::handle_bug_request(
          method, target, authorization, type, request.body(), self->host.guests,
          *self->host.startup.content, &self->host.bug_rate_limiter);
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"bugs-unavailable\"}");
    }
    return;
  }
  if (suggestion_route) {
    try {
      auto result = florr::net::handle_suggestion_request(
          method, target, authorization, type, request.body(), self->host.guests,
          *self->host.startup.content, &self->host.suggestion_rate_limiter);
      self->respond(result.status, std::move(result.body));
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"suggestions-unavailable\"}");
    }
    return;
  }
  if (admin_route && method == "POST" && path == "/world/admin/snapshots/bulk") {
    if (self->host.account_requests >= 8) {
      self->respond(429, "{\"error\":\"too-many-requests\"}");
      return;
    }
    ++self->host.account_requests;
    const std::string auth_copy(authorization);
    const std::string type_copy(type);
    const std::string body_copy(request.body());
    auto online_ids = self->host.sessions.online_identities();
    asio::post(self->host.account_workers,
               [self, auth_copy, type_copy, body_copy, online_ids = std::move(online_ids)]() {
      florr::net::AccountResponse result;
      try {
        auto& host = self->host;
        auto& store = host.account_store ? *host.account_store : host.guests;
        result = florr::net::handle_admin_bulk_snapshots_request(
            auth_copy, type_copy, body_copy, store, online_ids);
      } catch (const std::exception&) {
        result = {503, "{\"error\":\"admin-unavailable\"}"};
      }
      asio::post(self->host.io, [self, result = std::move(result)]() mutable {
        --self->host.account_requests;
        if (!self->stopped) {
          self->respond(result.status, std::move(result.body));
        }
      });
    });
    return;
  }
  if (admin_route && method == "GET" && path == "/world/admin/activity") {
    if (self->host.account_requests >= 8) {
      self->respond(429, "{\"error\":\"too-many-requests\"}");
      return;
    }
    ++self->host.account_requests;
    const std::string target_copy(target);
    const std::string auth_copy(authorization);
    // Historical activity log scans read disk JSONL files; run off the simulation loop.
    asio::post(self->host.account_workers, [self, target_copy, auth_copy]() {
      florr::net::AccountResponse result;
      try {
        auto& host = self->host;
        auto& store = host.account_store ? *host.account_store : host.guests;
        result = florr::net::handle_admin_activity_request(target_copy, auth_copy, store,
                                                           host.activity_log.get());
      } catch (const std::exception&) {
        result = {503, "{\"error\":\"admin-unavailable\"}"};
      }
      asio::post(self->host.io, [self, result = std::move(result)]() mutable {
        --self->host.account_requests;
        if (!self->stopped) {
          self->respond(result.status, std::move(result.body));
        }
      });
    });
    return;
  }
  if (admin_route) {
    try {
      auto result = florr::net::handle_admin_request(
          method, target, authorization, type, request.body(), self->host.guests,
          self->host.sessions, *self->host.startup.content, [&host = self->host] {
            const auto now = std::chrono::steady_clock::now();
            const auto step = std::chrono::nanoseconds(host.intervals.simulation_step);
            const auto publish = std::chrono::nanoseconds(host.intervals.publish);
            florr::app::PhaseSummary phases{
                host.database_timings.summarize(step, now),
                host.aoi_timings.summarize(publish, now),
                host.encoding_timings.summarize(publish, now),
                {},
                host.profile_read_timings.summarize(publish, now),
                host.world_projection_timings.summarize(publish, now),
                host.delivery_timings.summarize(publish, now)};
            for (const auto& [route, timing] : host.router.map_timings()) {
              phases.maps.emplace(route, timing.summarize(step, now));
            }
            phases.publish_control = host.control_timings.summarize(publish, now);
            phases.freeze = host.freeze_timings.summarize(publish, now);
            phases.snapshot_release = host.snapshot_release_timings.summarize(publish, now);
            phases.social_finish = host.social_finish_timings.summarize(publish, now);
            phases.boundary_drain = host.boundary_drain_timings.summarize(step, now);
            phases.callback_wait = host.callback_wait_timings.summarize(step, now);
            phases.boundary_wait = host.boundary_wait_timings.summarize(step, now);
            phases.snapshot_worlds = host.sessions.snapshot_storage.worlds;
            phases.snapshot_entities = host.sessions.snapshot_storage.entities;
            phases.snapshot_bytes = host.sessions.snapshot_storage.bytes;
            phases.boundary_queue_peak = host.boundary_queue_peak;
            phases.world_tick = host.world.tick();
            std::size_t playing_sessions = 0;
            for (const auto& [route, instance] : host.router.worlds()) {
              if (!instance) continue;
              if (route.starts_with("mound-")) ++phases.active_mounds;
              const auto& bd = instance->last_step_breakdown();
              playing_sessions += bd.players;
              phases.map_diagnostics.push_back(
                  {route, instance->tick(), bd.inputs_ms, bd.petals_ms, bd.mobs_ms,
                   bd.projectiles_ms, bd.ground_petals_ms, bd.contacts_ms, bd.drops_ms,
                   bd.spawning_ms, bd.total_ms, bd.players, bd.wild_mobs, bd.drops,
                   bd.projectiles, bd.ground_petals, bd.entities});
            }
            phases.bandwidth =
                host.bandwidth_window.summarize(host.connections.size(), playing_sessions, now);
            phases.host_network = host.host_network.usage();
            phases.recent_spikes.assign(host.recent_spikes.rbegin(), host.recent_spikes.rend());
            return florr::app::performance_record(
                {host.router.simulation_threads(), host.router.worker_threads(),
                 host.cpu_usage.usage(), host.pipeline_enabled && !host.manual_clock},
                host.tick_timings.summarize(step, now),
                host.publish_timings.summarize(publish, now),
                host.loop_timings.summarize(step, now), phases);
          });
      self->respond(result.status, std::move(result.body));
      if (method != "GET" && method != "HEAD" && result.status < 400) {
        const auto client_ip = extract_client_ip(beast::get_lowest_layer(self->ws).socket(), request);
        const std::string_view client_ua = request[http::field::user_agent];
        std::string actor_pub, actor_name;
        const std::string_view auth_hdr = request[http::field::authorization];
        if (auth_hdr.starts_with("Bearer ")) {
          const auto acct = self->host.guests.account_for_token(std::string(auth_hdr.substr(7)));
          if (!acct.empty()) {
            actor_pub = florr::store::public_account_id(acct);
            actor_name = self->host.guests.name(acct);
          }
        }
        self->host.sessions.log_raw_activity(
            "admin_api", actor_pub, actor_name, client_ip, client_ua, {},
            "{\"method\":" + florr::core::quote_json(method) +
                ",\"path\":" + florr::core::quote_json(path) +
                ",\"status\":" + std::to_string(result.status) + "}");
      }
    } catch (const std::exception&) {
      self->respond(503, "{\"error\":\"admin-unavailable\"}");
    }
    return;
  }
  if (florr::net::is_account_route(target)) {
    if (self->host.account_requests >= 8) {
      self->respond(429, "{\"error\":\"too-many-requests\"}");
      return;
    }
    ++self->host.account_requests;
    const auto client_ip = extract_client_ip(beast::get_lowest_layer(self->ws).socket(), request);
    const std::string client_ua(request[http::field::user_agent]);
    const std::string route_copy(path);
    // Password derivation must never block world simulation or socket I/O.
    asio::post(self->host.account_workers, [self, method, target, type, client_ip, client_ua,
                                            route_copy]() {
      florr::net::AccountResponse result;
      std::string log_account_pub;
      std::string log_username;
      try {
        auto& host = self->host;
        auto& store = host.account_store ? *host.account_store : host.guests;
        result = florr::net::handle_account_request(
            method, target, type, self->request.body(), store, host.registration_guard,
            host.startup.content.get(), client_ip);
        if (result.status < 400 &&
            (route_copy == "/world/accounts/register" || route_copy == "/world/accounts/token" ||
             route_copy == "/world/accounts/reset-password")) {
          try {
            const auto resp = florr::core::parse_json(result.body);
            if (resp.is_object()) {
              if (const auto* u = resp.find("username"); u && u->is_string()) {
                log_username = u->as_string().substr(0, 64);
              }
              if (const auto* t = resp.find("token"); t && t->is_string()) {
                const auto acc = store.account_for_token(t->as_string());
                if (!acc.empty()) log_account_pub = florr::store::public_account_id(acc);
              }
            }
          } catch (const std::exception&) {
          }
        } else if (route_copy == "/world/accounts/token" &&
                   (result.status == 401 || result.status == 429)) {
          try {
            const auto parsed = florr::core::parse_json(self->request.body());
            if (parsed.is_object()) {
              if (const auto* u = parsed.find("username"); u && u->is_string()) {
                log_username = u->as_string().substr(0, 64);
                if (const auto acc = store.account_by_name(log_username)) {
                  log_account_pub = florr::store::public_account_id(*acc);
                }
              }
            }
          } catch (const std::exception&) {
          }
        }
      } catch (const std::exception&) {
        result = {503, "{\"error\":\"account-unavailable\"}"};
      }
      asio::post(self->host.io, [self, result = std::move(result), client_ip, client_ua,
                                 route_copy, log_account_pub = std::move(log_account_pub),
                                 log_username = std::move(log_username)]() mutable {
        --self->host.account_requests;
        if (result.status < 400 &&
            (route_copy == "/world/accounts/register" || route_copy == "/world/accounts/token" ||
             route_copy == "/world/accounts/reset-password")) {
          self->host.sessions.log_raw_activity(
              route_copy == "/world/accounts/register"        ? "register"
              : route_copy == "/world/accounts/token"         ? "account_login"
                                                              : "reset_password",
              log_account_pub, log_username, client_ip, client_ua, {},
              "{\"path\":" + florr::core::quote_json(route_copy) +
                  ",\"status\":" + std::to_string(result.status) + "}");
        } else if (route_copy == "/world/accounts/token" &&
                   (result.status == 401 || result.status == 429)) {
          self->host.sessions.log_raw_activity(
              "account_login_failed", log_account_pub, log_username, client_ip, client_ua, {},
              "{\"path\":" + florr::core::quote_json(route_copy) +
                  ",\"status\":" + std::to_string(result.status) + "}");
        }
        if (!self->stopped) {
          self->respond(result.status, std::move(result.body));
        }
      });
    });
    return;
  }
  unsigned status = 404;
  std::string body = "{\"error\":\"Unknown local World route\"}";
  if (request.target() == "/world/health" && request.method() == http::verb::get) {
    status = 200;
    body =
        florr::app::health_record(self->host.startup, {self->host.router.simulation_threads(),
                                                       self->host.router.worker_threads(),
                                                       self->host.cpu_usage.usage()});
  }
  const auto dev = florr::net::handle_dev_request({method, target}, self->host.dev);
  if (dev.handled) {
    status = dev.status;
    body = dev.body;
  }
  self->respond(status, std::move(body));
}
void Connection::respond(unsigned status, std::string body) {
  auto response =
      std::make_shared<http::response<http::string_body>>(http::status(status), request.version());
  response->set(http::field::content_type, "application/json");
  response->set(http::field::cache_control, "no-store");
  response->set("Referrer-Policy", "no-referrer");
  response->set("X-Content-Type-Options", "nosniff");
  response->keep_alive(false);
  response->body() = std::move(body);
  response->prepare_payload();
  http::async_write(
      ws.next_layer(), *response,
      [self = shared_from_this(), response](beast::error_code, std::size_t) { self->stop(); });
}
void Connection::read() {
  ws.async_read(buffer, [self = shared_from_this()](beast::error_code error, std::size_t length) {
    if (self->stopped || self->closing) return;
    if (error) {
      if (self->deferred_frames) self->host.at_boundary([self] { self->stop(); });
      else self->stop();
      return;
    }
    if (!self->ws.got_binary()) {
      self->host.at_boundary([self] {
        if (!self->stopped && !self->closing)
          self->deliver({{}, true, "World requires binary frames"});
      });
      return;
    }
    florr::app::Bytes bytes(length);
    asio::buffer_copy(asio::buffer(bytes), self->buffer.data());
    self->buffer.consume(length);
    if (self->latency) {
      // Region probes are a separate protocol, never a game identification.
      if (bytes.size() == 1 && bytes[0] == 0) {
        self->deliver({{std::move(bytes)}, false, {}});
      } else {
        self->deliver({{}, true, "Unsupported latency probe"});
      }
    } else {
      // Drain small bursts of receipts and inputs in wire order. Pause
      // before starting another read once either per-socket limit is hit.
      ++self->deferred_frames;
      self->deferred_bytes += length;
      const bool paused =
          self->deferred_frames >= florr::app::limits::maximum_deferred_frames ||
          self->deferred_bytes >= florr::app::limits::maximum_deferred_bytes;
      self->host.enqueue_inbound_frame(self, std::move(bytes), paused);
      if (paused) return;
    }
    if (!self->stopped && !self->closing) self->read();
  });
}
void Connection::receive_frame(florr::app::Bytes bytes, bool paused,
                               std::optional<std::chrono::steady_clock::time_point> now) {
  if (stopped || closing) return;
  // Pooled sockets share one request sequence. Keep the blocked group's
  // frames in arrival order and charged to the original socket's read cap.
  const auto group = app.group();
  auto& blocked = group ? host.blocked_groups : host.blocked_handshakes;
  const auto key = group ? group : id;
  if (!blocked.contains(key)) {
    auto result = app.receive(bytes, now);
    if (!result.retry) {
      --deferred_frames;
      deferred_bytes -= bytes.size();
      deliver(std::move(result));
      if (paused && !stopped && !closing) read();
      return;
    }
    blocked.insert(key);
  }
  host.pending_frames.push_back({shared_from_this(), std::move(bytes), paused});
}
void Connection::enqueue_paced(florr::app::Result result) {
  if (stopped || closing) {
    return;
  }
  if (result.close || !result.reason.empty()) {
    deliver(std::move(result));
    return;
  }
  if (result.frames.empty()) {
    return;
  }
  pending_paced.push_back(std::move(result));
}
void Connection::flush_paced() {
  if (pending_paced.empty()) {
    return;
  }
  auto queued = std::exchange(pending_paced, {});
  for (auto& item : queued) {
    if (stopped || closing) {
      break;
    }
    deliver_now(std::move(item));
  }
}
void Connection::deliver(florr::app::Result result) {
  if (stopped || closing) {
    return;
  }
  if (result.frames.empty() && !result.close && result.reason.empty()) {
    return;
  }
  flush_paced();
  deliver_now(std::move(result));
}
void Connection::deliver_now(florr::app::Result result) {
  if (stopped || closing) {
    return;
  }
  if (!result.reason.empty()) {
    // Protocol reasons contain static descriptions and numeric IDs, never
    // credentials or the caller's raw strings.
    std::cout << "{\"event\":\"protocol-result\",\"connection\":" << id
              << ",\"close\":" << (result.close ? "true" : "false") << ",\"reason\":\"";
    for (const auto ch : result.reason) {
      if (ch == '"' || ch == '\\') {
        std::cout << '\\' << ch;
      } else if (static_cast<unsigned char>(ch) >= 32) {
        std::cout << ch;
      }
    }
    std::cout << "\"}" << std::endl;
  }
  const bool idle = outgoing.empty();
  constexpr std::size_t maximum_frame = florr::app::limits::maximum_websocket_frame_bytes;
  constexpr std::size_t maximum_queue = florr::app::limits::maximum_outgoing_queue_bytes;
  constexpr std::size_t maximum_frames = florr::app::limits::maximum_outgoing_frames;
  if (result.frames.size() > maximum_frames - outgoing.size()) {
    ++host.queue_overflows;
    stop();
    return;
  }
  auto total = queued_bytes;
  for (const auto& frame : result.frames) {
    if (frame.size() > maximum_frame || frame.size() > maximum_queue - total) {
      ++host.queue_overflows;
      stop();
      return;
    }
    total += frame.size();
  }
  for (auto& frame : result.frames) {
    host.pending_delivered_bytes += frame.size();
    ++host.pending_delivered_frames;
    outgoing.push_back(std::move(frame));
  }
  queued_bytes = total;
  host.maximum_queued_bytes = std::max(host.maximum_queued_bytes, queued_bytes);
  host.maximum_queued_frames = std::max(host.maximum_queued_frames, outgoing.size());
  if (result.close) {
    if (result.normal_close) close_code = websocket::close_code::normal;
    closing = true;
    timer.cancel();
  }
  if (idle && !outgoing.empty()) {
    write();
  } else if (idle && closing) {
    close();
  }
}
void Connection::write() {
  write_deadline.expires_after(std::chrono::seconds(5));
  const auto expires = write_deadline.expiry();
  write_deadline.async_wait([self = shared_from_this(), expires](beast::error_code error) {
    if (!error && self->write_deadline.expiry() == expires) {
      self->stop();
    }
  });
  ws.async_write(asio::buffer(outgoing.front()),
                 [self = shared_from_this()](beast::error_code error, std::size_t) {
                   if (self->stopped) {
                     return;
                   }
                   // Changing the expiry also disarms a handler already queued to run.
                   self->write_deadline.expires_at(std::chrono::steady_clock::time_point::max());
                   if (error) {
                     self->stop();
                     return;
                   }
                   self->queued_bytes -= self->outgoing.front().size();
                   self->outgoing.pop_front();
                   if (!self->outgoing.empty()) {
                     self->write();
                   } else if (self->closing) {
                     self->close();
                   }
                 });
}
void Connection::close() {
  // A non-cooperating peer cannot retain the connection indefinitely.
  timer.expires_after(std::chrono::seconds(2));
  timer.async_wait([self = shared_from_this()](beast::error_code error) {
    if (!error) {
      self->stop();
    }
  });
  ws.async_close(close_code, [self = shared_from_this()](beast::error_code) { self->stop(); });
}
void Connection::stop() {
  if (stopped) {
    return;
  }
  stopped = true;
  pending_paced.clear();
  timer.cancel();
  write_deadline.cancel();
  host.at_boundary([self = shared_from_this()] { self->app.disconnect(); });
  beast::error_code ignored;
  beast::get_lowest_layer(ws).socket().shutdown(tcp::socket::shutdown_both, ignored);
  beast::get_lowest_layer(ws).socket().close(ignored);
  ++host.closed;
  if (upgraded) {
    ++host.websocket_closed;
    std::cout << "{\"event\":\"socket-close\",\"connection\":" << id << "}" << std::endl;
  }
  host.connections.erase(shared_from_this());
}
int main(int argc, char** argv) {
#ifdef WORLD_DEVELOPMENT
  florr::world::WorldInstance::enable_event_diagnostics();
#endif
  try {
    std::string listen_ip = "127.0.0.1";
    unsigned port = 8491;
    std::string database;
    std::string data = "data";
    std::string world_catalog;
    std::string origin;
    std::size_t world_threads{};
    florr::core::Progression progression;
    std::optional<std::int64_t> tick_ms, publish_ms;
    bool manual_clock{};
    bool pipeline = true;
    bool rift{};
    std::int64_t publish_elapsed{};
    std::uint64_t queue_overflows{}, projection_failures{};
    std::size_t maximum_queued_bytes{}, maximum_queued_frames{};
    for (int i = 1; i < argc; ++i) {
      const std::string argument = argv[i];
      if (argument == "--rift") {
        rift = true;
        continue;
      }
      if (i + 1 >= argc) {
        throw std::runtime_error("Missing option value");
      }
      if (argument == "--host") {
        listen_ip = argv[++i];
      } else if (argument == "--port") {
        port = std::stoul(argv[++i]);
      } else if (argument == "--database") {
        database = argv[++i];
      } else if (argument == "--data") {
        data = argv[++i];
      } else if (argument == "--catalog") {
        world_catalog = argv[++i];
        if (world_catalog.empty()) {
          throw std::runtime_error("--catalog requires a non-empty path");
        }
      } else if (argument == "--origin") {
        origin = argv[++i];
      } else if (argument == "--level-cap" || argument == "--tp-multiplier") {
        const std::string_view value = argv[++i];
        const bool cap = argument == "--level-cap";
        const auto maximum = cap ? progression.max_level : progression.max_multiplier;
        auto& parsed = cap ? progression.level_cap : progression.tp_multiplier;
        const auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), parsed);
        if (error != std::errc{} || end != value.data() + value.size() || !parsed || parsed > maximum) {
          throw std::runtime_error(argument + " must be an integer in 1.." + std::to_string(maximum));
        }
      } else if (argument == "--tick-ms" || argument == "--publish-ms") {
        const std::string_view value = argv[++i];
        std::int64_t parsed{};
        const auto [end, error] =
            std::from_chars(value.data(), value.data() + value.size(), parsed);
        if (error != std::errc{} || end != value.data() + value.size() || parsed < 1 ||
            parsed > 86'400'000) {
          throw std::runtime_error(argument + " must be a whole millisecond value in 1..86400000");
        }
        (argument == "--tick-ms" ? tick_ms : publish_ms) = parsed;
      } else if (argument == "--tick-publish-pipeline") {
        const std::string value = argv[++i];
        if (value != "on" && value != "off") {
          throw std::runtime_error("Tick/publish pipeline must be on or off");
        }
        pipeline = value == "on";
      } else if (argument == "--world-threads") {
        const std::string value = argv[++i];
        std::size_t end{};
        world_threads = std::stoul(value, &end);
        if (end != value.size() || world_threads > 64) {
          throw std::runtime_error("World threads must be in 0..64");
        }
      } else {
        throw std::runtime_error("Unknown host option");
      }
    }
    if (port > 65535) {
      throw std::runtime_error("Invalid port");
    }
    beast::error_code address_error;
    const auto address = asio::ip::make_address(listen_ip, address_error);
    if (address_error) {
      throw std::runtime_error("Invalid listen IP address");
    }
    const std::filesystem::path data_root = data;
    auto identity = florr::app::load_identity(data_root, rift, world_catalog);
    identity.progression = progression;
    if (tick_ms) {
      identity.intervals.simulation_step = florr::core::milliseconds(*tick_ms);
    }
    if (publish_ms) {
      identity.intervals.publish = florr::core::milliseconds(*publish_ms);
    }
    (void)florr::core::FixedScheduler(identity.intervals, identity.max_catch_up_steps);
    if (rift && !database.empty()) {
      throw std::runtime_error("--database cannot be used with --rift");
    }
    if (!rift && database.empty()) {
      database = (data_root / "local" / "guests.sqlite").string();
    }
    std::cout << florr::app::startup_record(identity) << std::endl;
    Host host(address, static_cast<unsigned short>(port), database, origin, identity,
              world_threads, pipeline);
    asio::signal_set signals(host.io, SIGINT, SIGTERM);
    signals.async_wait([&host](beast::error_code, int) { host.io.stop(); });
    host.accept();
    std::cout << "{\"event\":\"listening\",\"host\":\""
              << host.listener.local_endpoint().address().to_string()
              << "\",\"port\":" << host.listener.local_endpoint().port() << ",\"build\":\""
              << identity.client.build << "\",\"revision\":\""
              << florr::catalog::build_info().revision
              << "\",\"worldThreads\":" << host.router.simulation_threads() << ",\"tickPublishPipeline\":"
              << (pipeline ? "true" : "false") << "}" << std::endl;
    host.io.run();
    host.finish();
    return host.exit_code;
  } catch (const std::exception& error) {
    std::cerr << "[world_host] Fatal uncaught exception: " << error.what() << std::endl;
    return 1;
  }
}
