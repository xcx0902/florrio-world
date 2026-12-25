#include "app/session.hpp"
#include "app/world_router.hpp"
#include "app/world_projection.hpp"
#include "auth/rift_reward.hpp"
#include "core/json.hpp"
#include "net/rift_routes.hpp"
#include "wire/projection.hpp"
#include "wire/scoreboard_projection.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>

using namespace florr;
namespace {
void check(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}
world::GardenMap map(std::string name) {
  return world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
      "source":{"sha256":"rift-session"},"grid":{"width":128,"height":128,"tileWidth":64},
      "bounds":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "playableRegion":{"minX":0,"minY":0,"maxX":8192,"maxY":8192},
      "spawn":[2048,1024],"collision":[],"spawnAreas":[],"checkpoints":[],"warps":[],
      "respawnAreas":[]})");
}
app::Bytes request(std::uint32_t sequence, std::uint32_t command, app::Bytes payload = {}) {
  auto body = wire::Writer{}.varuint(sequence).varuint(command).append(payload).bytes;
  for (std::size_t i = 0; i < body.size(); ++i) body[i] ^= wire::reliable_payload_key[i & 255];
  return wire::Writer{}.u8(wire::protocol::transport::client_reliable).varuint(0).append(body).bytes;
}
struct Client {
  app::Sessions& sessions;
  app::Session session;
  wire::Codec codec;
  std::string token;
  std::uint32_t sequence{};
  std::vector<app::Bytes> frames;
  bool closed{};
  Client(app::Sessions& owner, std::string identity)
      : sessions(owner), session(owner), token(std::move(identity)) {
    send(wire::Writer{}.u8(wire::protocol::transport::guest_hello).cstring(wire::identity_build)
             .cstring(token).cstring(wire::identity_build).bytes);
  }
  void consume(const app::Result& result) {
    closed |= result.close;
    frames.clear();
    for (const auto& frame : result.frames) frames.push_back(codec.decode_server(frame));
  }
  void send(const app::Bytes& bytes) { consume(session.receive(codec.encode_client(bytes))); }
  void command(std::uint32_t opcode, app::Bytes payload = {}) {
    send(request(++sequence, opcode, std::move(payload)));
  }
  std::uint32_t tick() const {
    return static_cast<std::uint32_t>(
        core::parse_json(session.diagnostic()).at("tick").as_integer());
  }
  void receipt(std::uint32_t tick) {
    send(wire::Writer{}.u8(wire::protocol::transport::client_world_receipt)
             .varuint(0).varuint(tick).bytes);
  }
  void publish(bool acknowledge = true) {
    app::Publication publication{&session};
    sessions.publish({&publication, 1});
    if (publication.error) std::rethrow_exception(publication.error);
    consume(publication.result);
    if (acknowledge && !closed) receipt(tick());
  }
};
struct Fixture {
  std::shared_ptr<world::WorldCatalog> catalog = std::make_shared<world::WorldCatalog>(
      world::WorldCatalog::load(std::string(WORLD_SOURCE_ROOT) + "/data/catalog/rift.json"));
  store::Guests guests{"/this-path-must-never-be-created/rift.sqlite", true};
  world::WorldInstance world{core::WorldInstanceId(1), map("br/main"), 42, catalog};
  app::WorldRouter router{world, catalog, 1};
  app::Sessions sessions{guests, &world, "rift-test", &router};
  auth::RiftRewardSigner signer;
  Fixture() {
    router.register_map(std::make_shared<world::GardenMap>(map("br/hel")));
    router.register_map(std::make_shared<world::GardenMap>(map("br/victory")));
    router.set_initializer([this](auto& instance) { sessions.configure_rewards(instance); });
    sessions.configure_rewards(world);
    sessions.set_rift_reward_issuer([this](auto type, auto rarity) { return signer.issue(type, rarity); });
  }
  void step(double dt = .05) {
    while (dt > 0) {
      const auto interval = std::min(dt, 1.0);
      router.step(interval);
      sessions.update_rift(interval);
      dt -= interval;
    }
  }
  const sim::PlayerRecord& player(const Client& client) {
    return *router.world_for(client.session.account())->players().find_account(client.session.account());
  }
};
void timer_projection() {
  Fixture f;
  Client client(f.sessions, f.guests.identify("").token);
  client.command(wire::protocol::client_command::ready, {1});
  f.step();
  app::LogicalSession state;
  state.world = &f.world;
  state.account = client.session.account();
  state.life = f.player(client).life;
  state.body = f.player(client).body;
  state.playing = state.rift = true;
  state.rift_time_left = 3599;
  app::PhaseDurations phases;
  app::PublishViews views(f.world);
  std::vector<app::Bytes> commands;
  auto records = app::world_baseline_records(state, phases, true, views);
  const auto timer = [&](unsigned seconds) {
    return wire::scoreboard_timer_delta(state.hel_scoreboard_handle, seconds, 3600);
  };
  check(std::ranges::find(records, timer(3599)) != records.end(),
        "A Rift baseline must install the native remaining time and duration");
  records = app::world_delta_records(state, phases, views, commands);
  check(std::ranges::find(records, timer(3599)) == records.end(),
        "The timer must not retransmit within the same remaining second");
  state.rift_time_left = 3598;
  records = app::world_delta_records(state, phases, views, commands);
  check(std::ranges::find(records, timer(3598)) != records.end(),
        "A changing timer must update even when the scoreboard is unchanged");
  records = app::world_baseline_records(state, phases, true, views);
  check(std::ranges::find(records, timer(3598)) != records.end(),
        "A rebuilt baseline must resend the shared match timer");
  state.rift_time_left = 0;
  records = app::world_delta_records(state, phases, views, commands);
  check(std::ranges::find(records, timer(0)) != records.end(),
        "A settled match must hide the native remaining-time bar");
  std::vector<std::uint32_t> deleted;
  app::collect_region_deletions(state, deleted);
  check(!state.last_rift_time_left,
        "A region transfer must clear the cached timer before recreating its scoreboard");
}
void lifecycle() {
  Fixture f;
  Client a(f.sessions, f.guests.identify("").token), b(f.sessions, f.guests.identify("").token);
  check(f.guests.name(a.token) != f.guests.name(b.token), "Rift names must be unique");
  a.command(wire::protocol::client_command::ready, {1});
  b.command(wire::protocol::client_command::ready, {1});
  f.step(); a.publish(); b.publish();
  check(f.player(a).phase == sim::PlayerPhase::alive && f.player(b).phase == sim::PlayerPhase::alive,
        "Ready must directly join Rift");
  f.guests.add_score(b.token, 100);
  const core::Vec2 death_position{4096, 4096};
  f.world.bodies().find(f.player(b).body)->position = death_position;
  f.world.enqueue_kill(f.player(b).life);
  f.step(); a.publish(); b.publish();
  check(f.router.world_for(a.session.account())->map().map_id() == "br/main",
        "Revive opportunity must precede last-survivor settlement");
  const auto revive = wire::Writer{}.varuint(8).f32(0).f32(0).u8(0).f32(1).bytes;
  b.command(wire::protocol::client_command::input, revive);
  b.command(wire::protocol::client_command::input, revive);
  f.step(14); a.publish(); b.publish();
  check(f.player(b).phase == sim::PlayerPhase::dead, "Revive must wait fifteen seconds");
  f.step(1); f.step(); a.publish(); b.publish();
  check(f.player(b).phase == sim::PlayerPhase::alive && f.guests.experience(b.token) == 0,
        "Revive must reset score and keep the participant");
  const auto revived_body = f.player(b).body;
  const auto* revived_profile = f.world.profile(revived_body);
  check(revived_profile && revived_profile->health == revived_profile->max_health,
        "Revive must restore full health with the new life");
  check((f.world.bodies().find(revived_body)->position - death_position).length() < 1e-9,
        "Revive must restore the participant at the death position");
  f.step(2); a.publish(); b.publish();
  check(f.player(b).phase == sim::PlayerPhase::alive && f.player(b).body == revived_body,
        "Revived participant must remain alive after the respawn tick");
  f.world.enqueue_kill(f.player(b).life);
  f.step(); a.publish(); b.publish();
  b.command(wire::protocol::client_command::input, revive);
  check(f.router.world_for(a.session.account())->map().map_id() == "br/main",
        "An eliminated opponent must not end the match while entry remains open");
  f.sessions.update_rift(600);
  check(f.router.world_for(a.session.account())->map().map_id() == "br/victory" &&
        f.router.world_for(b.session.account())->map().map_id() == "br/hel",
        "Winner and loser must enter their original separate maps");
  check(core::parse_json(a.session.diagnostic()).at("mapId").as_string() == "br/main" &&
        core::parse_json(b.session.diagnostic()).at("mapId").as_string() == "br/main",
        "Queued destination joins must retain the native source until the arrival baseline");
  check(!f.sessions.rift_shutdown_ready(), "Queued reward-room joins must not exit the process");
  f.step(); a.publish(); b.publish();
  check(core::parse_json(a.session.diagnostic()).at("mapId").as_string() == "br/victory" &&
        core::parse_json(b.session.diagnostic()).at("mapId").as_string() == "br/hel",
        "Arrival joins must publish their destination maps");
  auto* victory = f.router.world_for(a.session.account());
  check(victory->drops().size() == 2, "Winner must choose between both reward paths");
  victory->bodies().find(f.player(a).body)->position = {2560, 3072};
  f.step(.6); a.publish(); b.publish();
  const auto receipt = f.sessions.rift_receipt(a.token);
  const auto reward = auth::RiftRewardSigner::verify(receipt, f.signer.public_key());
  check(reward && reward->type == 118 && reward->rarity == 9, "Crown pickup must issue a signed receipt");
  check(!auth::RiftRewardSigner::verify(receipt, std::string(64, '0')),
        "Untrusted Rift issuers must not be accepted");
  f.step(1.1); a.publish(); b.publish();
  check(a.closed, "Reward selection must automatically exit the game");
  a.session.disconnect();
  auto* hel = f.router.world_for(b.session.account());
  hel->enqueue_kill(f.player(b).life);
  f.step(11);
  check(!f.sessions.rift_shutdown_ready(),
        "An unacknowledged reward must prevent shutdown even after timeout and disconnection");
  const auto delivered = net::handle_rift_reward_request(
      "GET", "/world/rift/reward", "Bearer " + a.token, {}, {}, f.guests, f.sessions, {});
  check(delivered.status == 200 && core::parse_json(delivered.body).at("receipt").as_string() == receipt,
        "An unacknowledged receipt must remain available after the winner disconnects");
  check(!f.sessions.rift_shutdown_ready(), "Fetching a receipt must not acknowledge delivery");
  const auto rejected = net::handle_rift_reward_request(
      "POST", "/world/rift/reward/ack", "Bearer " + b.token, {}, {}, f.guests, f.sessions, {});
  check(rejected.status == 404 && !f.sessions.rift_shutdown_ready(),
        "Another participant must not acknowledge the winner's receipt");
  const auto acknowledged = net::handle_rift_reward_request(
      "POST", "/world/rift/reward/ack", "Bearer " + a.token, {}, {}, f.guests, f.sessions, {});
  check(acknowledged.status == 204, "The winner must be able to acknowledge a delayed receipt");
  check(!f.sessions.rift_shutdown_ready(),
        "A dead participant must click Continue before the acknowledged match may shut down");
  b.publish();
  const auto dead_tick = b.tick();
  b.command(wire::protocol::client_command::continue_after_death);
  b.command(wire::protocol::client_command::leave_run);
  f.step();
  check(!f.sessions.rift_shutdown_ready(), "Continue must publish the start page before shutdown");
  b.publish(false);
  check(!b.closed && !b.frames.empty() &&
        !core::parse_json(b.session.diagnostic()).at("playing").as_bool(),
        "Continue must return to the native start page without closing the connection");
  check(!f.sessions.rift_shutdown_ready(), "The start page must be acknowledged before shutdown");
  b.receipt(dead_tick);
  check(!f.sessions.rift_shutdown_ready(), "A receipt from before Continue must not permit shutdown");
  b.receipt(b.tick());
  check(f.sessions.rift_shutdown_ready(),
        "Acknowledged rewards and confirmed returns to the start page must permit shutdown");
}
void all_dead_wait_for_continue() {
  Fixture f;
  Client a(f.sessions, f.guests.identify("").token), b(f.sessions, f.guests.identify("").token);
  a.command(wire::protocol::client_command::ready, {1});
  b.command(wire::protocol::client_command::ready, {1});
  f.step(); a.publish(); b.publish();
  f.step(601);
  f.world.enqueue_kill(f.player(a).life);
  f.world.enqueue_kill(f.player(b).life);
  f.step(); f.step(); a.publish(); b.publish();
  auto* hel = f.router.world_for(a.session.account());
  check(hel->map().map_id() == "br/hel" && hel == f.router.world_for(b.session.account()),
        "A match without survivors must send all participants to Hel");
  hel->enqueue_kill(f.player(a).life);
  hel->enqueue_kill(f.player(b).life);
  f.step(); a.publish(); b.publish();
  check(!f.sessions.rift_shutdown_ready(), "All dead participants must retain their Continue screens");
  a.command(wire::protocol::client_command::continue_after_death);
  f.step(); a.publish();
  check(!a.closed && !f.sessions.rift_shutdown_ready(),
        "One confirmed Continue must not discard another participant's death screen");
  b.command(wire::protocol::client_command::continue_after_death);
  f.step();
  check(!f.sessions.rift_shutdown_ready(), "The last Continue must still deliver the start page");
  b.publish();
  check(!b.closed && f.sessions.rift_shutdown_ready(),
        "A match without rewards may shut down after every Continue is confirmed");
}
void late_join_and_timeout() {
  Fixture f;
  Client a(f.sessions, f.guests.identify("").token);
  a.command(wire::protocol::client_command::ready, {1});
  f.step(); a.publish();
  f.step(599);
  Client b(f.sessions, f.guests.identify("").token);
  b.command(wire::protocol::client_command::ready, {1});
  f.step(); a.publish(); b.publish();
  check(f.player(b).phase == sim::PlayerPhase::alive, "Ready may join during the first ten minutes");
  f.step(1);
  Client late(f.sessions, f.guests.identify("").token);
  late.command(wire::protocol::client_command::ready, {1});
  f.step(); late.publish();
  check(!f.world.players().find_account(late.session.account()) ||
            f.world.players().find_account(late.session.account())->phase != sim::PlayerPhase::alive,
        "Ready must reject a new participant after the ten-minute boundary");
  f.guests.add_score(b.token, 500);
  f.step(3000); a.publish(); b.publish();
  check(f.router.world_for(b.session.account())->map().map_id() == "br/victory",
        "One-hour winner must be highest score");
}
void pvp_and_all_left() {
  Fixture f;
  Client a(f.sessions, f.guests.identify("").token), b(f.sessions, f.guests.identify("").token);
  a.command(wire::protocol::client_command::ready, {1});
  b.command(wire::protocol::client_command::ready, {1});
  f.step(); a.publish(); b.publish();
  f.guests.add_score(b.token, 107);
  const auto victim = f.player(b).body;
  f.world.bodies().find(f.player(a).body)->position = {1024, 1024};
  f.world.bodies().find(victim)->position = {4096, 4096};
  f.world.profile(victim)->status.invulnerable_until = 0;
  const auto shot = f.world.spawn_entity(world::EntityKind::projectile, "Rift PvP fixture",
      {4096, 4096}, 1, 1, a.session.account(), f.player(a).life);
  f.world.profile(shot)->damage = 1000;
  f.world.profile(shot)->lifetime = f.world.elapsed() + 1;
  f.step(); a.publish(); b.publish();
  check(f.player(b).phase == sim::PlayerPhase::dead && f.guests.experience(a.token) == 96,
        "PvP killer must gain floor ninety percent of victim score");
  check(f.world.drops().size() == 3 &&
        std::ranges::all_of(f.world.drops(), [](const auto& drop) { return !drop.owner.valid(); }),
        "Death must drop the three highest equipped petals as public loot");
  const auto death_position = f.world.bodies().find(victim)->position;
  for (const auto& drop : f.world.drops()) {
    check((drop.position - death_position).length() < 1e-9 &&
          std::abs((drop.destination - death_position).length() - 75) < 1e-9,
          "Death cards must start at the corpse and spread to the ordinary mob-drop radius");
  }
  f.step(.5);
  for (const auto& drop : f.world.drops()) {
    check((drop.position - drop.destination).length() < 1 &&
          f.world.bodies().find(drop.entity)->position == drop.position,
          "Death cards must animate toward the same positions used for pickup");
  }
  a.session.disconnect();
  b.session.disconnect();
  f.step();
  check(!f.sessions.rift_shutdown_ready(),
        "All disconnected participants must keep the match open during entry");
  f.step();
  check(f.world.players().live_count() == 0, "Departed participants must not leave hostile bodies");
  Client newcomer(f.sessions, f.guests.identify("").token);
  newcomer.command(wire::protocol::client_command::ready, {1});
  f.step(); newcomer.publish();
  check(f.player(newcomer).phase == sim::PlayerPhase::alive,
        "An empty match must still accept participants during entry");
  newcomer.session.disconnect();
  f.sessions.update_rift(600);
  check(f.sessions.rift_shutdown_ready(),
        "All disconnected participants must end the process after entry closes");
}
void entry_window_settlement() {
  for (const auto survivors : {0, 1}) {
    Fixture f;
    Client a(f.sessions, f.guests.identify("").token), b(f.sessions, f.guests.identify("").token);
    a.command(wire::protocol::client_command::ready, {1});
    b.command(wire::protocol::client_command::ready, {1});
    f.step(1); a.publish(); b.publish();
    if (!survivors) f.world.enqueue_kill(f.player(a).life);
    f.world.enqueue_kill(f.player(b).life);
    f.step(1); a.publish(); b.publish();
    f.sessions.update_rift(597);
    check(f.router.world_for(a.session.account())->map().map_id() == "br/main" &&
          f.router.world_for(b.session.account())->map().map_id() == "br/main",
          "Zero or one survivor must not settle before the entry window closes");
    f.sessions.update_rift(1);
    check(f.router.world_for(a.session.account())->map().map_id() ==
              (survivors ? "br/victory" : "br/hel") &&
          f.router.world_for(b.session.account())->map().map_id() == "br/hel",
          "Existing survivor settlement must resume exactly when entry closes");
  }
}
void simultaneous_deaths() {
  Fixture f;
  Client a(f.sessions, f.guests.identify("").token), b(f.sessions, f.guests.identify("").token),
      c(f.sessions, f.guests.identify("").token);
  for (auto* client : {&a, &b, &c}) client->command(wire::protocol::client_command::ready, {1});
  f.step(); a.publish(); b.publish(); c.publish();
  f.world.enqueue_kill(f.player(b).life);
  f.world.enqueue_kill(f.player(c).life);
  f.step(); a.publish(); b.publish(); c.publish();
  check(f.world.drops().size() == 6, "Simultaneous deaths must each settle three drops");
  f.step(); a.publish(); b.publish(); c.publish();
  check(f.world.drops().size() == 6, "Death settlement must not replay appended drop events");
}
}
int main() {
  try {
    timer_projection();
    lifecycle();
    all_dead_wait_for_continue();
    late_join_and_timeout();
    pvp_and_all_left();
    entry_window_settlement();
    simultaneous_deaths();
  }
  catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
