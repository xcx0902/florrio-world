#include "app/session.hpp"
#include "test_world.hpp"
#include "core/json.hpp"
#include "wire/requests.hpp"

#include <algorithm>
#include <iostream>

namespace {
using namespace florr;
using Bytes = app::Bytes;
namespace cc = wire::protocol::client_command;
namespace sc = wire::protocol::server_command;
namespace transport = wire::protocol::transport;

void check(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

Bytes request(std::uint32_t sequence, std::uint32_t command, const Bytes& payload) {
  auto body = wire::Writer{}.varuint(sequence).varuint(command).append(payload).bytes;
  wire::transform_reliable_body(body);
  return wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes;
}

struct Client {
  app::Session session;
  wire::Codec codec;
  std::vector<Bytes> frames;
  std::string token;
  std::uint32_t tick{};
  explicit Client(app::Sessions& sessions) : session(sessions) {}
  void consume(const app::Result& result) {
    check(!result.close, "Feedback fixture unexpectedly closed");
    frames.clear();
    for (const auto& encoded : result.frames) {
      frames.push_back(codec.decode_server(encoded));
      wire::Reader reader(frames.back());
      const auto opcode = reader.u8();
      if (opcode == transport::connection_token) token = reader.cstring();
      if (opcode == transport::world_snapshot) {
        (void)reader.varuint();
        tick = reader.varuint();
      }
    }
  }
  void send(const Bytes& bytes) { consume(session.receive(codec.encode_client(bytes))); }
  void hello(const std::string& account) {
    send(wire::Writer{}.u8(transport::guest_hello).cstring(wire::identity_build)
             .cstring(account).cstring(wire::identity_build).bytes);
  }
  void resume(const std::string& value) {
    send(wire::Writer{}.u8(transport::resume_hello).cstring(value).bytes);
  }
  void receipt(std::uint32_t value, std::uint8_t opcode = transport::client_world_receipt,
               std::uint32_t epoch = 0) {
    send(wire::Writer{}.u8(opcode).varuint(epoch).varuint(value).bytes);
  }
  std::size_t pending() const {
    return static_cast<std::size_t>(core::parse_json(session.diagnostic()).at("pendingReliable").as_number());
  }
  std::vector<wire::ReliableCommand> effects() const {
    std::vector<wire::ReliableCommand> result;
    for (const auto& frame : frames) {
      wire::Reader outer(frame);
      if (outer.u8() != transport::server_reliable) continue;
      check(outer.varuint() == 0, "Reliable replay changed epoch");
      const auto tail = outer.take(outer.remaining());
      Bytes body(tail.begin(), tail.end());
      wire::transform_reliable_body(body);
      wire::Reader reader(body);
      while (!reader.empty()) {
        const auto sequence = reader.varuint();
        const auto start = reader.position();
        switch (reader.varuint()) {
          case sc::craft_result:
            (void)reader.u8();
            if (reader.varuint()) (void)reader.u8();
            (void)reader.varuint(); (void)reader.varuint();
            break;
          case sc::plinko_result:
            (void)reader.varuint();
            if (reader.u8() & 1) (void)reader.u16();
            for (unsigned i = 0; i < 10; ++i) (void)reader.varuint();
            break;
          case sc::profile:
            (void)reader.take(reader.varuint());
            break;
          case sc::notice:
            (void)reader.cstring(); (void)reader.take(3);
            break;
          default: throw std::runtime_error("Unexpected retained feedback command");
        }
        result.push_back({sequence, Bytes(body.begin() + start, body.begin() + reader.position())});
      }
    }
    return result;
  }
};

struct Fixture {
  store::Guests guests{":memory:"};
  std::string account{guests.identify("").token};
  world::WorldInstance world{core::WorldInstanceId(701), world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":"hel","source":{"sha256":"feedback"},
      "grid":{"width":8,"height":8,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "spawn":[512,512],"collision":[],"spawnAreas":[],"checkpoints":[],
      "warps":[],"respawnAreas":[]})"), 1, florr::test::current_catalog()};
  app::Sessions sessions{guests, &world};
  Client primary{sessions};
  Fixture() {
    check(guests.pickup(account, "materials", 48, 0, 100).committed &&
              guests.pickup(account, "chips", 75, 0, 1000).committed, "Cannot seed feedback fixture");
    guests.acknowledge_pickup(account, "materials");
    guests.acknowledge_pickup(account, "chips");
    primary.hello(account);
    primary.receipt(primary.tick);
  }
  std::int64_t count(std::uint32_t type) const {
    for (const auto& item : guests.inventory(account))
      if (item.type == type && item.rarity == 0) return item.count;
    return 0;
  }
};

void lost_results(std::uint32_t command, bool accepted, bool pooled) {
  Fixture fixture;
  auto& primary = fixture.primary;
  const auto payload = command == cc::craft
      ? wire::Writer{}.varuint(5).varuint(100).varuint(48).u8(accepted ? 0 : 7).bytes
      : wire::Writer{}.varuint(0).varuint(75).u8(accepted ? 0 : 8).bytes;
  const auto action = request(1, command, payload);
  primary.send(action);
  const auto original = primary.effects();
  check(original.size() >= 2 && original.front().command.front() ==
            (command == cc::craft ? sc::craft_result : sc::plinko_result),
        "Operation must return its native completion before the absolute profile");
  const auto balance = fixture.count(command == cc::craft ? 48 : 75);
  const auto version = fixture.guests.profile_version(fixture.account);
  primary.send(action);
  check(primary.frames.empty() && fixture.guests.profile_version(fixture.account) == version,
        "Retried request must not settle or draw again");
  primary.consume(primary.session.tick());
  const auto boundary = primary.tick;
  Client successor(fixture.sessions);
  if (pooled) {
    successor.resume(primary.token);
    check(successor.tick == 0, "Joining socket must not advance the publisher stream");
    successor.receipt(boundary);
    check(primary.pending() >= original.size(), "Another socket retired an undelivered result");
    // The next action can already have reached another pool member while its
    // predecessor's reply is still in the publisher's TCP queue.
    successor.send(request(2, cc::initialize, {}));
    check(successor.frames.empty(), "Pool member sent an effect out of publisher order");
  }
  primary.receipt(boundary, transport::client_reliable_receipt);
  primary.receipt(boundary, transport::client_world_receipt, 1);
  primary.receipt(boundary + 100);
  check(primary.pending() >= original.size(), "Opaque, stale or future receipt retired feedback");
  primary.session.disconnect();
  if (pooled) successor.consume(successor.session.tick());
  else successor.resume(primary.token);
  check(successor.frames.size() >= 2 && successor.frames.front().front() == transport::server_reliable,
        "Resume must replay native results before advancing world ticks or request ACKs");
  const auto replay = successor.effects();
  check(replay.size() >= original.size(), "Lost operation result disappeared on resume");
  for (std::size_t i = 0; i < original.size(); ++i) {
    check(replay[i].sequence == original[i].sequence && replay[i].command == original[i].command,
          "Resume changed the operation receipt or assigned it a new effect sequence");
  }
  check(std::is_sorted(replay.begin(), replay.end(), [](const auto& a, const auto& b) {
          return a.sequence < b.sequence;
        }), "Queued replies overtook a lost earlier result");
  check(fixture.count(command == cc::craft ? 48 : 75) == balance &&
            fixture.guests.profile_version(fixture.account) == version,
        "Result recovery repeated an inventory mutation");
  successor.receipt(successor.tick);
  check(successor.pending() == 0, "Confirmed results were retained indefinitely");
  check(core::parse_json(successor.session.diagnostic()).at("pendingReliableBytes").as_number() == 0,
        "Retired results leaked their byte credit");
  successor.session.disconnect();
  Client restored(fixture.sessions);
  restored.resume(primary.token);
  check(restored.effects().empty(), "Confirmed results were replayed on a later connection");
  restored.send(request(pooled ? 3 : 2, command, payload));
  check(!restored.effects().empty(), "A recovered operation blocked the next action");
}

void queued_results_precede_profiles() {
  Fixture fixture;
  auto& primary = fixture.primary;
  Client pooled(fixture.sessions);
  pooled.resume(primary.token);
  pooled.send(request(1, cc::craft, wire::Writer{}.varuint(5).varuint(100).varuint(48).u8(0).bytes));
  check(pooled.frames.empty(), "Nonpublisher emitted reliable feedback");
  primary.send(request(2, cc::initialize, {}));
  const auto effects = primary.effects();
  check(effects.size() >= 3 && effects.front().command.front() == sc::craft_result,
        "A newer profile suppressed an earlier queued craft result");
  primary.consume(primary.session.tick());
  primary.receipt(primary.tick);
  check(primary.pending() == 0, "Publisher receipt failed to retire a pooled action");
}

void bounded_feedback_preserves_commits() {
  Fixture fixture;
  auto& primary = fixture.primary;
  for (unsigned i = 0; i < 1024; ++i) primary.consume(primary.session.notice("waiting"));
  const auto before = fixture.count(48);
  const auto rejected = primary.session.receive(primary.codec.encode_client(request(
      1, cc::craft, wire::Writer{}.varuint(5).varuint(100).varuint(48).u8(0).bytes)));
  check(rejected.close && fixture.count(48) == before,
        "Feedback capacity must be checked before spending materials");
  Client restored(fixture.sessions);
  restored.resume(primary.token);
  check(restored.effects().size() == 1024, "Backpressure discarded previously accepted feedback");
  restored.receipt(restored.tick);
  check(restored.pending() == 0, "Backpressure did not recover after confirmation");
}

void completed_prefix_keeps_its_result() {
  Fixture fixture;
  auto body = wire::Writer{}.varuint(1).varuint(cc::craft).varuint(5).varuint(100)
      .varuint(48).u8(0).varuint(2).varuint(0x7fff).u8(123).bytes;
  wire::transform_reliable_body(body);
  const auto batch = wire::Writer{}.u8(transport::client_reliable).varuint(0).append(body).bytes;
  fixture.primary.send(batch);
  const auto effects = fixture.primary.effects();
  check(effects.size() == 3 && effects.front().command.front() == sc::craft_result &&
            effects.back().command.front() == sc::notice,
        "An unsupported batch tail discarded a committed operation's completion");
  const auto version = fixture.guests.profile_version(fixture.account);
  fixture.primary.send(batch);
  check(fixture.primary.frames.empty() && fixture.guests.profile_version(fixture.account) == version,
        "Unsupported tail retries repeated a completed prefix");
}
}  // namespace

int main() {
  try {
    for (const auto command : {cc::craft, cc::plinko})
      for (const bool accepted : {false, true})
        for (const bool pooled : {false, true}) lost_results(command, accepted, pooled);
    queued_results_precede_profiles();
    bounded_feedback_preserves_commits();
    completed_prefix_keeps_its_result();
    std::cout << "Lost operation results, ordered pool delivery and bounded retention passed\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
