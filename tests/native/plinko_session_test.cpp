#include "app/session.hpp"
#include "core/plinko.hpp"
#include "test_world.hpp"
#include "wire/identity.hpp"
#include "wire/requests.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>

namespace {
using namespace florr;
using Bytes = app::Bytes;
namespace cc = wire::protocol::client_command;
namespace sc = wire::protocol::server_command;
namespace transport = wire::protocol::transport;

void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}

world::GardenMap map(const std::string& name) {
  return world::GardenMap::load_from_text(
      R"({"schema":"world.compiled-map/1","mapId":")" + name + R"(",
      "source":{"sha256":"plinko-session"},"grid":{"width":8,"height":8,"tileWidth":512},
      "bounds":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "playableRegion":{"minX":0,"minY":0,"maxX":4096,"maxY":4096},
      "spawn":[512,512],"collision":[],"spawnAreas":[],
      "checkpoints":[],"warps":[],"respawnAreas":[]})");
}

Bytes bet(std::uint32_t sequence, std::uint32_t roll, std::uint32_t type = 75,
          std::uint8_t rarity = 0) {
  auto writer = wire::Writer{}.varuint(sequence).varuint(cc::plinko).varuint(roll).varuint(type);
  if (type) writer.u8(rarity);
  return writer.bytes;
}

Bytes reliable(Bytes body, std::uint32_t epoch = 0) {
  wire::transform_reliable_body(body);
  return wire::Writer{}.u8(transport::client_reliable).varuint(epoch).append(body).bytes;
}

std::int64_t count(store::Guests& guests, const std::string& account, int rarity = 0) {
  for (const auto& item : guests.inventory(account))
    if (item.type == 75 && item.rarity == rarity) return item.count;
  return 0;
}

struct Roll {
  std::uint32_t id{};
  std::optional<std::uint16_t> path;
  std::array<std::uint32_t, 10> payouts{};
};

struct Fixture {
  store::Guests guests;
  std::string account;
  world::WorldInstance world;
  app::Sessions sessions;
  app::Session session;
  wire::Codec codec;
  std::vector<Roll> rolls;
  std::uint32_t chips_received{};
  bool profile{};
  Fixture(const std::filesystem::path& path, const std::string& name)
      : guests(path), account(guests.identify("").token),
        world(core::WorldInstanceId(501), map(name), 1, test::current_catalog()),
        sessions(guests, &world), session(sessions) {
    identify(session, codec);
  }
  void identify(app::Session& target, wire::Codec& sender) {
    const auto hello = wire::Writer{}.u8(transport::guest_hello).cstring(wire::identity_build)
        .cstring(account).cstring(wire::identity_build).bytes;
    const auto result = target.receive(sender.encode_client(hello));
    require(!result.close, "Cannot identify Plinko session");
    for (const auto& frame : result.frames) (void)sender.decode_server(frame);
  }
  void send(const Bytes& request) {
    send(session, codec, request);
  }
  void send(app::Session& target, wire::Codec& sender, const Bytes& request) {
    rolls.clear(); profile = false;
    const auto result = target.receive(sender.encode_client(request));
    require(!result.close, "Plinko request closed the session");
    for (const auto& encoded : result.frames) {
      const auto frame = sender.decode_server(encoded);
      wire::Reader envelope(frame);
      require(envelope.u8() == transport::server_reliable, "Unexpected Plinko feedback transport");
      (void)envelope.varuint();
      const auto tail = envelope.take(envelope.remaining());
      Bytes body(tail.begin(), tail.end());
      wire::transform_reliable_body(body);
      wire::Reader fields(body);
      while (!fields.empty()) {
        (void)fields.varuint();
        switch (fields.varuint()) {
          case sc::plinko_result: {
            Roll roll;
            roll.id = fields.varuint();
            if (fields.u8() & 1) roll.path = fields.u16();
            for (auto& payout : roll.payouts) payout = fields.varuint();
            rolls.push_back(roll);
            break;
          }
          case sc::profile:
            (void)fields.take(fields.varuint()); profile = true;
            break;
          case sc::pickup_notice:
            require(!profile && fields.varuint() == 75 && fields.u8() == 0,
                    "The Chip pickup must precede the updated inventory");
            chips_received += fields.varuint();
            break;
          case sc::notice:
            (void)fields.cstring(); (void)fields.take(3);
            break;
          default: throw std::runtime_error("Unexpected Plinko feedback command");
        }
      }
    }
  }
};

void hel_requests(const std::filesystem::path& path) {
  Fixture fixture(path, "hel");
  require(fixture.guests.pickup(fixture.account, "chips", 75, 0, 100).committed,
          "Cannot seed Plinko session Chips");
  const auto version = fixture.guests.profile_version(fixture.account);
  fixture.send(reliable(bet(1, 0)));
  require(fixture.rolls.size() == 1 && fixture.rolls[0].id == 0 && fixture.rolls[0].path && fixture.profile,
          "Hel's native home tab must accept a roll and return its animation plus profile");
  const auto payout = core::plinko_multiplier(*fixture.rolls[0].path);
  const auto balance = count(fixture.guests, fixture.account);
  require(fixture.chips_received == 100 && fixture.rolls[0].payouts[0] == payout && balance == 99 + payout &&
              fixture.guests.profile_version(fixture.account) == version + 1,
          "Plinko feedback and persisted Chip balance must use the same path");
  fixture.send(reliable(bet(1, 0)));
  require(fixture.rolls.empty() && fixture.chips_received == 100 &&
              count(fixture.guests, fixture.account) == balance &&
              fixture.guests.profile_version(fixture.account) == version + 1,
          "A repeated reliable sequence must not settle a second roll");
  fixture.send(reliable(wire::Writer{}.append(bet(2, 1)).append(bet(3, 2)).append(bet(4, 3)).bytes));
  std::uint32_t total{};
  for (std::size_t i = 0; i < fixture.rolls.size(); ++i) {
    const auto& roll = fixture.rolls[i];
    require(roll.id == i + 1 && roll.path && roll.payouts[0] == core::plinko_multiplier(*roll.path),
            "Auto Plinko rolls must each carry their own identity and authoritative path");
    total += roll.payouts[0];
  }
  require(fixture.rolls.size() == 3 && fixture.profile &&
              count(fixture.guests, fixture.account) == balance - 3 + total,
          "A native Auto batch must settle all complete rolls and publish the final profile");
  const auto after = count(fixture.guests, fixture.account);
  fixture.send(reliable(bet(5, 4, 75, 8)));
  require(fixture.rolls.size() == 1 && !fixture.rolls[0].path && fixture.profile &&
              count(fixture.guests, fixture.account) == after,
          "Forbidden Chip rarities must resolve the pending native roll without spending");
  fixture.send(reliable(bet(6, 5, 74, 0)));
  require(fixture.rolls.size() == 1 && !fixture.rolls[0].path &&
              count(fixture.guests, fixture.account) == after,
          "A forged descriptor must not authorize another petal as a Chip");
  fixture.send(reliable(bet(7, 6), 1));
  require(fixture.rolls.empty() && count(fixture.guests, fixture.account) == after,
          "A stale world epoch must not draw or spend a Chip");
  const auto before_reconnect = fixture.guests.profile_version(fixture.account);
  app::Session reconnected(fixture.sessions);
  wire::Codec reconnected_codec;
  fixture.identify(reconnected, reconnected_codec);
  require(reconnected.group() != fixture.session.group(),
          "A new document must receive a new logical operation namespace");
  fixture.send(reconnected, reconnected_codec, reliable(bet(1, 0)));
  require(fixture.rolls.size() == 1 && fixture.rolls[0].id == 0 && fixture.rolls[0].path &&
              count(fixture.guests, fixture.account) == after - 1 + fixture.rolls[0].payouts[0] &&
              fixture.guests.profile_version(fixture.account) == before_reconnect + 1,
          "A fresh document resetting roll and sequence IDs must settle a new bet");
  const auto reconnected_balance = count(fixture.guests, fixture.account);
  fixture.send(reliable(bet(7, 6)));
  require(fixture.rolls.empty() && count(fixture.guests, fixture.account) == reconnected_balance,
          "A replaced document must not spend Chips after reconnect");
}

void outside_hel(const std::filesystem::path& path) {
  Fixture fixture(path, "garden");
  require(fixture.guests.pickup(fixture.account, "chips", 75, 0, 10).committed,
          "Cannot seed wrong-map Chips");
  fixture.send(reliable(bet(1, 300)));
  require(fixture.rolls.size() == 1 && fixture.rolls[0].id == 300 && !fixture.rolls[0].path &&
              fixture.profile && count(fixture.guests, fixture.account) == 10,
          "A non-Hel session must reject the bet and refresh the native inventory");
}
}  // namespace

int main() {
  const auto folder = std::filesystem::temp_directory_path() /
      ("world-plinko-session-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  try {
    std::filesystem::create_directory(folder);
    hel_requests(folder / "hel.sqlite");
    outside_hel(folder / "garden.sqlite");
    std::filesystem::remove_all(folder);
    std::cout << "Plinko session validation passed\n";
  } catch (const std::exception& error) {
    std::filesystem::remove_all(folder);
    std::cerr << error.what() << '\n';
    return 1;
  }
}
