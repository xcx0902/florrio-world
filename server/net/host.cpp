#include "app/session.hpp"
#include "app/world_router.hpp"
#include "app/startup.hpp"
#include "catalog/build_info.hpp"
#include "core/hash.hpp"
#include "net/account_routes.hpp"
#include "net/admin_routes.hpp"
#include "net/bug_routes.hpp"
#include "net/dev_routes.hpp"

#include <boost/asio.hpp>
#include <boost/beast.hpp>

#include <algorithm>
#include <charconv>
#include <chrono>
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
  std::size_t queued_bytes{};
  bool stopped{}, closing{}, latency{}, upgraded{};
  websocket::close_code close_code{websocket::close_code::protocol_error};
  std::uint64_t id;
  Connection(tcp::socket socket, Host& host, std::uint64_t id);
  void start();
  void respond(unsigned status, std::string body);
  void read();
  void schedule();
  void deliver(florr::app::Result result);
  void write();
  void close();
  void stop();
};
struct Host {
  asio::io_context io{1};
  tcp::acceptor listener;
  florr::store::Guests guests;
  florr::world::WorldInstance world;
  florr::app::WorldRouter router;
  florr::app::Sessions sessions;
  asio::steady_timer world_timer;
  asio::steady_timer cpu_timer;
  florr::app::CpuUsageSampler cpu_usage;
  florr::app::TimingWindow tick_timings, publish_timings;
  florr::app::LoopTimings loop_timings;
  const florr::app::StartupIdentity& startup;
  florr::core::Intervals intervals;
  florr::net::DevAccess dev;
  std::set<std::shared_ptr<Connection>> connections;
  std::uint64_t next_id{1}, accepted{}, closed{}, websocket_accepted{}, websocket_closed{};
  std::string origin;
  bool manual_clock{};
  std::int64_t publish_elapsed{};
  std::uint64_t queue_overflows{}, projection_failures{};
  std::size_t maximum_queued_bytes{}, maximum_queued_frames{};
  std::size_t account_requests{};
  asio::thread_pool account_workers{2};
  Host(const asio::ip::address& address, unsigned short port, std::filesystem::path database,
       std::string origin, const florr::app::StartupIdentity& startup,
       std::size_t world_threads = 0)
      : listener(io, {address, port}), guests(database),
        world(florr::core::WorldInstanceId(1), startup.garden, 1, startup.content),
        router(world, startup.content, world_threads),
        sessions(guests, &world, "w2-local-pickup/1:" + startup.rules.identity().sha256, &router,
                 florr::auth::PasskeyConfig::for_origin(origin)),
        world_timer(io), cpu_timer(io), startup(startup), intervals(startup.intervals),
        origin(std::move(origin)) {
    if (!startup.garden) {
      throw std::runtime_error("The host requires a compiled Garden map");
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
    combat_rules.missile_activation = startup.rules.numeric_parameter("combat.missile_activation");
    combat_rules.rose_activation = startup.rules.numeric_parameter("combat.rose_activation");
    combat_rules.rose_heal = startup.rules.numeric_parameter("combat.rose_heal");
    combat_rules.respawn_protection = startup.rules.numeric_parameter("combat.respawn_protection");
    const auto world_index = startup.map_path.parent_path() / "index.json";
    if (!std::filesystem::exists(world_index)) {
      throw std::runtime_error("The world map index is missing");
    }
    router.load_maps(world_index);
    router.set_initializer([this, combat_rules](florr::world::WorldInstance& instance) {
      configure_instance(instance, combat_rules);
    });
    configure_instance(world, combat_rules);
    configure_dev_access();
    cpu_usage.sample();
    schedule_cpu();
    schedule_world(asio::steady_timer::clock_type::now() +
                   std::chrono::nanoseconds(intervals.simulation_step));
  }
  void configure_instance(florr::world::WorldInstance& instance,
                          const florr::world::CombatRules& combat_rules) {
    instance.set_combat_rules(combat_rules);
    std::random_device entropy;
    std::ostringstream epoch;
    for (int i = 0; i < 4; ++i) {
      epoch << std::hex << std::setw(8) << std::setfill('0') << entropy();
    }
    instance.set_drop_epoch(epoch.str());
    instance.set_pickup_handler(
        [this](auto account, const auto& drop) { return sessions.commit_pickup(account, drop); });
    instance.set_mob_defeat_handler(
        [this](const auto& defeat) { return sessions.commit_mob_defeat(defeat); });
    instance.set_squad_handler([this](auto account) { return sessions.reward_squad(account); });
    instance.set_drop_multiplier_handler(
        [this](auto account) { return sessions.drop_multiplier(account); });
    instance.set_base_drop_multiplier_handler(
        [this] { return guests.world_settings().base_drop_multiplier; });
    instance.set_checkpoint_handler([this](auto account, const auto& progress) {
      return sessions.commit_checkpoint(account, progress);
    });
  }
  void configure_dev_access();
  ~Host() { account_workers.join(); }
  void schedule_cpu() {
    cpu_timer.expires_after(std::chrono::seconds(1));
    cpu_timer.async_wait([this](beast::error_code error) {
      if (error) {
        return;
      }
      cpu_usage.sample();
      schedule_cpu();
    });
  }
  void schedule_world(asio::steady_timer::time_point deadline) {
    world_timer.expires_at(deadline);
    world_timer.async_wait([this, deadline](beast::error_code error) {
      if (error) {
        return;
      }
      if (!manual_clock) {
        loop_timings.record_dispatch(std::chrono::steady_clock::now(), deadline);
        advance_world(1);
      } else {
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
  void advance_world(std::size_t steps) {
    for (std::size_t step = 0; step < steps; ++step) {
      const auto tick_start = std::chrono::steady_clock::now();
      router.step(static_cast<double>(intervals.simulation_step) / 1e9);
      const auto tick_end = std::chrono::steady_clock::now();
      tick_timings.record(tick_end - tick_start, tick_end);
      publish_elapsed += intervals.simulation_step;
      if (publish_elapsed < intervals.publish) {
        loop_timings.record_cycle(tick_start, std::chrono::steady_clock::now());
        continue;
      }
      publish_elapsed %= intervals.publish;
      const auto publish_start = std::chrono::steady_clock::now();
      const auto snapshot = connections;
      for (const auto& connection : snapshot) {
        if (!connection->upgraded || connection->latency || connection->stopped ||
            connection->closing) {
          continue;
        }
        try {
          connection->deliver(connection->app.tick());
        } catch (const std::exception&) {
          ++projection_failures;
          connection->deliver({{}, true, "World projection failed"});
        }
      }
      const auto publish_end = std::chrono::steady_clock::now();
      publish_timings.record(publish_end - publish_start, publish_end);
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
                        ",\"committedPickups\":" + std::to_string(guests.pickup_count()) +
                        ",\"entities\":[";
    bool first = true;
    for (const auto& entity : world.visible_entities()) {
      if (!first) {
        value += ',';
      }
      first = false;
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
          std::string(world.map().blocked(entity.position, entity.collision_radius) ? "true"
                                                                                    : "false") +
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
      value += "{\"sequence\":" + std::to_string(event.sequence) +
               ",\"tick\":" + std::to_string(event.tick) + ",\"type\":\"" + event.type +
               "\",\"cause\":\"" + event.cause +
               "\",\"slot\":" + std::to_string(event.entity.slot) +
               ",\"generation\":" + std::to_string(event.entity.generation) +
               ",\"life\":" + std::to_string(event.life.value()) +
               ",\"attackerSlot\":" + std::to_string(event.attacker.slot) +
               ",\"attackerLife\":" + std::to_string(event.attacker_life.value()) +
               ",\"value\":" + std::to_string(event.value) +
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
  dev.spawn_world_fixture = [this](std::string_view name) {
    world.enqueue_fixture(std::string(name));
    return std::string("{\"queued\":true}");
  };
  dev.saturate_output = [this]() {
    const auto snapshot = connections;
    for (const auto& connection : snapshot) {
      if (!connection->app.publishes() || connection->latency || connection->stopped) {
        continue;
      }
      for (std::size_t count = 0; count < 130 && !connection->stopped; ++count) {
        connection->deliver(connection->app.notice("W2 bounded transport fixture"));
      }
    }
    return diagnostic();
  };
  dev.clock_control = [this](std::string_view mode, std::size_t steps) {
    if (mode == "manual") {
      manual_clock = true;
      loop_timings.reset_dispatch();
    } else if (mode == "realtime") {
      manual_clock = false;
      loop_timings.reset_dispatch();
    } else if (manual_clock) {
      advance_world(steps);
    } else {
      return std::string("{\"error\":\"clock-is-realtime\"}");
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
          beast::get_lowest_layer(self->ws).expires_never();
          self->ws.set_option(websocket::stream_base::timeout::suggested(beast::role_type::server));
          self->ws.read_message_max(1024 * 1024);
          self->ws.binary(true);
          // HTTP may have consumed the first WebSocket frame into buffer. Feed
          // the parsed header and every retained byte through Beast's buffered
          // handshake overload so that no early client message is discarded.
          std::ostringstream header;
          header << request;
          const auto retained = header.str() + beast::buffers_to_string(self->buffer.data());
          self->buffer.consume(self->buffer.size());
          self->ws.async_accept(asio::buffer(retained), [self](beast::error_code error) {
            if (error) {
              self->stop();
              return;
            }
            self->upgraded = true;
            ++self->host.websocket_accepted;
            std::cout << "{\"event\":\"socket-open\",\"connection\":" << self->id << ",\"kind\":\""
                      << (self->latency ? "latency" : "game") << "\"}" << std::endl;
            self->read();
            if (!self->latency) {
              self->schedule();
            }
          });
          return;
        }
        if (florr::net::is_bug_route(
                std::string_view(request.target().data(), request.target().size()))) {
          try {
            const auto method = request.method_string();
            const auto target = request.target();
            const auto authorization = request[http::field::authorization];
            const auto type = request[http::field::content_type];
            auto result = florr::net::handle_bug_request(
                {method.data(), method.size()}, {target.data(), target.size()},
                {authorization.data(), authorization.size()}, {type.data(), type.size()},
                request.body(), self->host.guests, *self->host.startup.content);
            self->respond(result.status, std::move(result.body));
          } catch (const std::exception&) {
            self->respond(503, "{\"error\":\"bugs-unavailable\"}");
          }
          return;
        }
        if (florr::net::is_admin_route(
                std::string_view(request.target().data(), request.target().size()))) {
          try {
            const auto method = request.method_string();
            const auto target = request.target();
            const auto authorization = request[http::field::authorization];
            const auto type = request[http::field::content_type];
            auto result = florr::net::handle_admin_request(
                {method.data(), method.size()}, {target.data(), target.size()},
                {authorization.data(), authorization.size()}, {type.data(), type.size()},
                request.body(), self->host.guests, self->host.sessions, *self->host.startup.content,
                [&host = self->host] {
                  const auto now = std::chrono::steady_clock::now();
                  return florr::app::performance_record(
                      {host.router.simulation_threads(), host.router.worker_threads(),
                       host.cpu_usage.usage()},
                      host.tick_timings.summarize(
                          std::chrono::nanoseconds(host.intervals.simulation_step), now),
                      host.publish_timings.summarize(
                          std::chrono::nanoseconds(host.intervals.publish), now),
                      host.loop_timings.summarize(
                          std::chrono::nanoseconds(host.intervals.simulation_step), now));
                });
            self->respond(result.status, std::move(result.body));
          } catch (const std::exception&) {
            self->respond(503, "{\"error\":\"admin-unavailable\"}");
          }
          return;
        }
        if (florr::net::is_account_route(
                std::string_view(request.target().data(), request.target().size()))) {
          if (self->host.account_requests >= 8) {
            self->respond(429, "{\"error\":\"too-many-requests\"}");
            return;
          }
          ++self->host.account_requests;
          // Password derivation must never block world simulation or socket I/O.
          asio::post(self->host.account_workers, [self]() {
            florr::net::AccountResponse result;
            try {
              const auto& request = self->request;
              const auto method = request.method_string();
              const auto target = request.target();
              const auto type = request[http::field::content_type];
              result = florr::net::handle_account_request(
                  {method.data(), method.size()}, {target.data(), target.size()},
                  {type.data(), type.size()}, request.body(), self->host.guests);
            } catch (const std::exception&) {
              result = {503, "{\"error\":\"account-unavailable\"}"};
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
        unsigned status = 404;
        std::string body = "{\"error\":\"Unknown local World route\"}";
        if (request.target() == "/world/health" && request.method() == http::verb::get) {
          status = 200;
          body =
              florr::app::health_record(self->host.startup, {self->host.router.simulation_threads(),
                                                             self->host.router.worker_threads(),
                                                             self->host.cpu_usage.usage()});
        }
        const std::string_view method(request.method_string().data(),
                                      request.method_string().size());
        const std::string_view target(request.target().data(), request.target().size());
        const auto dev = florr::net::handle_dev_request({method, target}, self->host.dev);
        if (dev.handled) {
          status = dev.status;
          body = dev.body;
        }
        self->respond(status, std::move(body));
      });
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
    if (error) {
      self->stop();
      return;
    }
    if (!self->ws.got_binary()) {
      self->deliver({{}, true, "World requires binary frames"});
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
      self->deliver(self->app.receive(bytes));
    }
    if (!self->stopped && !self->closing) {
      self->read();
    }
  });
}
void Connection::schedule() {
  // G2/G3 run one authoritative world timer in the host. Per-connection timers
  // are retained only for the legacy W1 fixture used by native session tests.
  if (host.sessions.world() != nullptr) {
    return;
  }
  timer.expires_after(std::chrono::nanoseconds(host.intervals.simulation_step));
  timer.async_wait([self = shared_from_this()](beast::error_code error) {
    if (error || self->stopped || self->closing) {
      return;
    }
    self->deliver(self->app.tick());
    if (!self->stopped && !self->closing) {
      self->schedule();
    }
  });
}
void Connection::deliver(florr::app::Result result) {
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
  constexpr std::size_t maximum_frame = 1024 * 1024;
  constexpr std::size_t maximum_queue = 4 * 1024 * 1024;
  constexpr std::size_t maximum_frames = 128;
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
    outgoing.push_back(std::move(frame));
  }
  queued_bytes = total;
  host.maximum_queued_bytes = std::max(host.maximum_queued_bytes, queued_bytes);
  host.maximum_queued_frames = std::max(host.maximum_queued_frames, outgoing.size());
  if (result.close) {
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
  timer.cancel();
  write_deadline.cancel();
  app.disconnect();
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
  try {
    std::string listen_ip = "127.0.0.1";
    unsigned port = 8491;
    std::string database;
    std::string data = "data";
    std::string origin;
    std::size_t world_threads{};
    std::optional<std::int64_t> tick_ms, publish_ms;
    bool manual_clock{};
    std::int64_t publish_elapsed{};
    std::uint64_t queue_overflows{}, projection_failures{};
    std::size_t maximum_queued_bytes{}, maximum_queued_frames{};
    for (int i = 1; i < argc; ++i) {
      const std::string argument = argv[i];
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
      } else if (argument == "--origin") {
        origin = argv[++i];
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
    auto identity = florr::app::load_identity(data_root);
    if (tick_ms) {
      identity.intervals.simulation_step = florr::core::milliseconds(*tick_ms);
    }
    if (publish_ms) {
      identity.intervals.publish = florr::core::milliseconds(*publish_ms);
    }
    (void)florr::core::FixedScheduler(identity.intervals, identity.max_catch_up_steps);
    if (database.empty()) {
      database = (data_root / "local" / "guests.sqlite").string();
    }
    std::cout << florr::app::startup_record(identity) << std::endl;
    Host host(address, static_cast<unsigned short>(port), database, origin, identity,
              world_threads);
    asio::signal_set signals(host.io, SIGINT, SIGTERM);
    signals.async_wait([&host](beast::error_code, int) { host.io.stop(); });
    host.accept();
    std::cout << "{\"event\":\"listening\",\"host\":\""
              << host.listener.local_endpoint().address().to_string()
              << "\",\"port\":" << host.listener.local_endpoint().port() << ",\"build\":\""
              << identity.client.build << "\",\"revision\":\""
              << florr::catalog::build_info().revision
              << "\",\"worldThreads\":" << host.router.simulation_threads() << "}" << std::endl;
    host.io.run();
  } catch (const std::exception& error) {
    std::cerr << error.what() << std::endl;
    return 1;
  }
}
